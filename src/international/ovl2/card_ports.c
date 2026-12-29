#include "common.h"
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
