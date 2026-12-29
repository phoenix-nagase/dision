#include "common.h"
#include "psyq/libapi.h"
#include "ovl2/international_card.h"

int resetMenuCardPorts(void)
{
    menuSaveState->pollingEnabled = 1;
    menuSaveState->pollStep[0] = 1;
    menuSaveState->statusReady[0] = 0;
    menuSaveState->fileOpenSucceeded[0] = 0;
    menuSaveState->loadResult[0] = 0;
    menuSaveState->pollRetryCount[0] = 0;
    menuSaveState->pollStep[1] = 1;
    menuSaveState->statusReady[1] = 0;
    menuSaveState->fileOpenSucceeded[1] = 0;
    menuSaveState->loadResult[1] = 0;
    menuSaveState->pollRetryCount[1] = 0;
    menuSaveState->pollingPort = 0;
    return 1;
}

int stopMenuCardPollingAndCheckIdle(void)
{
    MenuSaveState *p = menuSaveState;

    p->pollingEnabled = 0;
    if (p->pollStep[0])
        return 0;
    return p->pollStep[1] == 0;
}

int pollMenuCardEvent(int index, int value)
{
    if (TestEvent(menuSaveState->events[0]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(menuSaveState->events[1]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(menuSaveState->events[2]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 2;
    }
    if (TestEvent(menuSaveState->events[3]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 3;
    }
    return -1;
}

void drainMenuCardEvents(void)
{
    TestEvent(menuSaveState->events[0]);
    TestEvent(menuSaveState->events[1]);
    TestEvent(menuSaveState->events[2]);
    TestEvent(menuSaveState->events[3]);
}

/* International opens only three clear events. */
void drainMenuCardClearEvents(void)
{
    TestEvent(menuSaveState->events[4]);
    TestEvent(menuSaveState->events[5]);
    TestEvent(menuSaveState->events[6]);
}

int pollMenuCardClearEvent(int index, int value)
{
    if (TestEvent(menuSaveState->events[4]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 0;
    }
    if (TestEvent(menuSaveState->events[5]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 1;
    }
    if (TestEvent(menuSaveState->events[6]) == 1) {
        menuSaveState->pollStep[index] = value;
        return 2;
    }
    return -1;
}

void updateMenuCardPortPolling(void)
{
    int port;

    port = menuSaveState->pollingPort;
    switch (menuSaveState->pollStep[port]) {
    case 0:
        menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
        break;
    case 1:
        drainMenuCardEvents();
        _card_info(port << 4);
        menuSaveState->pollStep[port] = 2;
        menuSaveState->infoPollCountdown = 300;
        break;
    case 2:
        menuSaveState->pollEventResult[port] = pollMenuCardEvent(port, 3);
        if (menuSaveState->infoPollCountdown < 0)
            menuSaveState->pollStep[port] = 1;
        else
            menuSaveState->infoPollCountdown--;
        break;
    case 3:
        switch (menuSaveState->infoOrClearResult[port] = menuSaveState->pollEventResult[port]) {
        case 0:
            if (menuSaveState->statusReady[port] == 1) {
                if (menuSaveState->pollingEnabled != 0)
                    menuSaveState->pollStep[port] = 1;
                else
                    menuSaveState->pollStep[port] = 0;
                menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
            } else {
                drainMenuCardClearEvents();
                _card_clear(port << 4);
                menuSaveState->pollStep[port] = 4;
                menuSaveState->infoOrClearResult[port] = 0;
                menuSaveState->statusReady[port] = 0;
                menuSaveState->pollRetryCount[port] = 0;
                menuSaveState->infoPollCountdown = 1000;
            }
            break;
        case 2:
            if (menuSaveState->pollRetryCount[port] > 0x10) {
                menuSaveState->statusReady[port] = 1;
            } else {
                menuSaveState->statusReady[port] = 0;
                menuSaveState->pollRetryCount[port]++;
            }
            if (menuSaveState->pollingEnabled != 0)
                menuSaveState->pollStep[port] = 1;
            else
                menuSaveState->pollStep[port] = 0;
            menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
            menuSaveState->fileOpenSucceeded[port] = 0;
            break;
        case 3:
            menuSaveState->infoOrClearResult[port] = 0;
            drainMenuCardClearEvents();
            _card_clear(port << 4);
            menuSaveState->pollStep[port] = 4;
            menuSaveState->statusReady[port] = 0;
            menuSaveState->pollRetryCount[port] = 0;
            break;
        case 1:
            if (menuSaveState->pollRetryCount[port] > 0x10) {
                menuSaveState->statusReady[port] = 1;
            } else {
                menuSaveState->statusReady[port] = 0;
                menuSaveState->pollRetryCount[port]++;
            }
            if (menuSaveState->pollingEnabled == 1)
                menuSaveState->pollStep[port] = 1;
            else
                menuSaveState->pollStep[port] = 0;
            menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
            break;
        default:
            menuSaveState->statusReady[port] = 1;
            menuSaveState->pollStep[port] = 1;
            menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
            break;
        }
        break;
    case 4:
        /* The clear wait consumes its countdown within this call. */
        do {
            menuSaveState->pollEventResult[port] = pollMenuCardClearEvent(port, 5);
            if (menuSaveState->infoPollCountdown < 0) {
                menuSaveState->pollStep[port] = 1;
                break;
            }
            menuSaveState->infoPollCountdown--;
        } while (menuSaveState->pollEventResult[port] == 0xFF);
        break;
    case 5:
        menuSaveState->infoOrClearResult[port] = menuSaveState->pollEventResult[port];
        drainMenuCardEvents();
        _card_load(port << 4);
        menuSaveState->pollStep[port] = 6;
        break;
    case 6:
        menuSaveState->pollEventResult[port] = pollMenuCardEvent(port, 7);
        break;
    case 7:
        menuSaveState->loadResult[port] = menuSaveState->pollEventResult[port];
        menuSaveState->statusReady[port] = 1;
        switch (menuSaveState->loadResult[port]) {
        case 0:
            menuSaveState->pollStep[port] = 8;
            break;
        case 1:
        case 2:
            if (menuSaveState->pollRetryCount[port] > 0x10) {
                menuSaveState->statusReady[port] = 1;
            } else {
                menuSaveState->statusReady[port] = 0;
                menuSaveState->pollRetryCount[port]++;
            }
            menuSaveState->pollStep[port] = 1;
            break;
        case 3:
            menuSaveState->statusReady[port] = 1;
            menuSaveState->pollStep[port] = 1;
            menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
            break;
        }
        break;
    case 8:
        if ((menuSaveState->fileDescriptor = open(menuSaveState->saveFilePaths[port], 0x8001)) != -1)
            menuSaveState->fileOpenSucceeded[port] = 1;
        close(menuSaveState->fileDescriptor);
        menuSaveState->pollStep[port] = 1;
        menuSaveState->statusReady[port] = 1;
        menuSaveState->pollingPort = 1 - menuSaveState->pollingPort;
        break;
    }
}

/* International exposes status flags to the menu, including bit 0x10
 * when the save file was opened. */
int getMenuCardPortStatus(s32 i)
{
    if (menuSaveState->statusReady[i] == 0) {
        if (menuSaveState->infoOrClearResult[i] != 2) {
            return 5;
        }
        return 1;
    }
    switch (menuSaveState->infoOrClearResult[i]) {
    case 1:
        return 6;
    case 2:
        return 0;
    case 0:
    case 3:
        switch (menuSaveState->loadResult[i]) {
        case 0:
            if (menuSaveState->fileOpenSucceeded[i] == 1) {
                return 0x1C;
            }
            if (menuSaveState->fileOpenSucceeded[i] == 0) {
                return 0x0C;
            }
            /* fallthrough */
        case 1:
            return 6;
        case 2:
            return 0;
        case 3:
            return 4;
        }
        break;
    }
    return 0x20;
}

void openMenuCardEvents(void)
{
    EnterCriticalSection();
    menuSaveState->events[0] = OpenEvent(0xF4000001, 4, 0x2000, 0);
    menuSaveState->events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, 0);
    menuSaveState->events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, 0);
    menuSaveState->events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, 0);
    menuSaveState->events[4] = OpenEvent(0xF0000011, 4, 0x2000, 0);
    menuSaveState->events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, 0);
    menuSaveState->events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, 0);
    ExitCriticalSection();
}

void enableMenuCardEvents(void)
{
    EnterCriticalSection();
    EnableEvent(menuSaveState->events[0]);
    EnableEvent(menuSaveState->events[1]);
    EnableEvent(menuSaveState->events[2]);
    EnableEvent(menuSaveState->events[3]);
    EnableEvent(menuSaveState->events[4]);
    EnableEvent(menuSaveState->events[5]);
    EnableEvent(menuSaveState->events[6]);
    ExitCriticalSection();
}

void requestMenuCardPollingStop(void)
{
    menuSaveState->pollingEnabled = 0;
}

void disableMenuCardEvents(void)
{
    EnterCriticalSection();
    DisableEvent(menuSaveState->events[0]);
    DisableEvent(menuSaveState->events[1]);
    DisableEvent(menuSaveState->events[2]);
    DisableEvent(menuSaveState->events[3]);
    DisableEvent(menuSaveState->events[4]);
    DisableEvent(menuSaveState->events[5]);
    DisableEvent(menuSaveState->events[6]);
    ExitCriticalSection();
}

void closeMenuCardEventHandles(void)
{
    EnterCriticalSection();
    CloseEvent(menuSaveState->events[0]);
    CloseEvent(menuSaveState->events[1]);
    CloseEvent(menuSaveState->events[2]);
    CloseEvent(menuSaveState->events[3]);
    CloseEvent(menuSaveState->events[4]);
    CloseEvent(menuSaveState->events[5]);
    CloseEvent(menuSaveState->events[6]);
    ExitCriticalSection();
}

extern MenuSaveState menuCardStorage;
MenuSaveState *menuSaveState = &menuCardStorage;

/* The save header starts with the memory card signature. */
const char menuCardMagic[] __attribute__((aligned(4))) = "SC";
