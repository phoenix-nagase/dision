#include "ovl1/international_title.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

typedef struct {
    int flags;
    short phase, step;
    int status[2];
    int port, slot, count;
} TitleCard;

extern TitleCard *titleCard;
extern TitleStep *titleCardPhases[];
extern void enableMenuLabel(int, int);
extern int playGameSample(int);
extern void unpackMenuSaveSlot(int);
extern int getMenuSaveFlags(void);
extern int getMenuSaveSlot(void);
extern MenuSaveSlot *getOccupiedMenuSlot(int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern int sprintf(char *, const char *, ...);
extern MenuMissionTable titleMissions;

#define CARD titleCard
#define STATUS (CARD->status[CARD->port])

int pollTitleCardPresence(void)
{
    setMenuDrawValue(4, 1);
    if (CARD->status[0] & 1) {
        clearMenuLabels();
        enableMenuLabel(2, 1);
        return 0;
    }
    return 1;
}

int checkTitleCardPresence(void)
{
    if (!(CARD->status[0] & 4)) {
        clearMenuLabels();
        enableMenuLabel(3, 1);
        return 2;
    }
    return 1;
}

int waitTitleCardInsert(void)
{
    setMenuDrawValue(4, 0);
    if (CARD->status[0] & 4)
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int checkTitleCardStatus(void)
{
    if (STATUS & 2) {
        clearMenuLabels();
        enableMenuLabel(4, 1);
        return 2;
    }
    if (!(STATUS & 4))
        return 4;
    return 1;
}

int waitTitleCardStatus(void)
{
    setMenuDrawValue(4, 0);
    if (!(STATUS & 4))
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int checkTitleCardFormat(void)
{
    if (STATUS & 8)
        return 1;
    if (!(STATUS & 4))
        return 4;
    clearMenuLabels();
    enableMenuLabel(5, 1);
    return 2;
}

int waitTitleCardFormat(void)
{
    if (!(STATUS & 4))
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int checkTitleCardFile(void)
{
    if (STATUS & 16)
        return 1;
    if (!(STATUS & 4))
        return 4;
    clearMenuLabels();
    enableMenuLabel(6, 1);
    setMenuDrawValue(4, 0);
    return 2;
}

int waitTitleCardFile(void)
{
    if (!(STATUS & 4))
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int readTitleCardFile(void)
{
    int status;

    clearMenuLabels();
    enableMenuLabel(11, 1);
    status = stepMenuCardRead(CARD->port, 1);
    /* Both error paths set a0 only on the PSX and leave a1 unspecified. */
    if (status == -1) {
        clearMenuLabels();
        ((void (*)(int))enableMenuLabel)(7);
        return 2;
    }
    if (status == 1 || status == 3) {
        CARD->flags &= ~1;
        disableMenuCardEvents();
        return 1;
    }
    if (!status)
        return 0;
    if (status == 2) {
        clearMenuLabels();
        ((void (*)(int))enableMenuLabel)(8);
        return 2;
    }
    return 0;
}

int waitTitleReadError(void)
{
    setMenuDrawValue(4, 0);
    if (!(STATUS & 4))
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int advanceTitleRead(void)
{
    int pad[4]; /* FAKE(pad): both PSX bodies reserve 16 bytes and never access them */

    return 1;
}

int waitTitleReadRetry(void)
{
    setMenuDrawValue(4, 0);
    if (!(STATUS & 4))
        return 4;
    if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    }
    return 0;
}

int restoreTitleAccount(void)
{
    unpackMenuSaveAccount();
#ifdef REGION_USA
    return 16;
#else
    return 1;
#endif
}

int showTitleSlots(void)
{
    int i;
#ifdef REGION_EUR
    MenuRecords *r = MENU_RECORDS;
#else
    int flags;
#endif
    int selected;

    selected = titleFrame->choice = getMenuSaveSlot();
#ifdef REGION_USA
    flags = getMenuSaveFlags();
#endif
    CARD->slot = selected;
#ifdef REGION_USA
    if (flags & 1)
#else
    if (r->flags & 1)
#endif
        CARD->count++;
    selectMenuDrawList(5);
    clearMenuLabels();
    /* The call in this step sets a0 only on both discs. */
    ((void (*)(int))enableMenuLabel)(9);
    for (i = 0; i < 8; i++)
        setMenuDrawValue(i + 1, 2);
#ifdef REGION_USA
    if (!(flags & 1))
#else
    if (!(r->flags & 1))
#endif
        setMenuDrawValue(8, 3);
    setMenuDrawValue(CARD->slot + 1, 1);
    for (i = 0; i < 36; i++)
        setMenuDrawValue(i + 11, 5);
    return 2;
}

int chooseTitleSlot(void)
{
    char time[80], digits[80];
    MenuSaveSlot *save;
    int i, n;
#ifdef REGION_USA
    int flags = getMenuSaveFlags();
#endif

    clearMenuLabels();
    enableMenuLabel(9, 1);
    save = getOccupiedMenuSlot(CARD->slot);
    if (!save) {
        if (CARD->slot == 6)
            enableMenuLabel(22, 1);
        else if (CARD->slot == 7)
            enableMenuLabel(23, 1);
        else
            enableMenuLabel(21, 1);
        for (i = 0; i < 36; i++)
            setMenuDrawValue(i + 11, 0);
    } else {
        titleFrame->packet = drawMenuText(5, titleMissions.data.rows[save->missionSlot].name,
                                         titleFrame->ot, titleFrame->packet, 110, 274, 0x808080);
        enableMenuLabel(16, 1);
        for (i = 0; i < 3; i++) {
            if (i == save->difficulty)
                enableMenuLabel(i + 18, 1);
        }
        enableMenuLabel(27, 1);
#ifdef REGION_USA
        sprintf(digits, "%2d:%2d", save->frames / 1800 % 60, save->frames / 30 % 60);
#else
        sprintf(digits, "%2d:%2d", save->frames / 1500 % 60, save->frames / 25 % 60);
#endif
        n = strlen(digits);
        for (i = 0; i < n; i++)
            if (digits[i] == ' ')
                digits[i] = '0';
#ifdef REGION_USA
        sprintf(time, "%d:", save->frames / 108000);
#else
        sprintf(time, "%d:", save->frames / 90000);
#endif
        strcat(time, digits);
        titleFrame->packet = drawMenuText(5, time, titleFrame->ot, titleFrame->packet, 160, 326, 0x808080);
        for (i = 1; i <= 36; i++)
            setMenuDrawValue(i + 10, (save->packedLastRank[i / 2] >> ((i % 2) * 4)) & 15);
    }
    if (DISPLAY->input.pressed & 16) {
        if (save || (CARD->slot >= 6 && CARD->slot <= 7)) {
            playGameSample(60);
            return 2;
        }
        playGameSample(48);
    } else if (DISPLAY->input.pressed & 32) {
        playGameSample(59);
        return 8;
    } else if (DISPLAY->input.pressed & 8) {
        if (CARD->slot >= CARD->count - 1)
            CARD->slot = 0;
        else
            CARD->slot++;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 4) {
        if (CARD->slot <= 0)
            CARD->slot = CARD->count - 1;
        else
            CARD->slot--;
        playGameSample(61);
    }
    for (i = 0; i < 8; i++)
        setMenuDrawValue(i + 1, 2);
#ifdef REGION_USA
    if (!(flags & 1))
#else
    if (!(MENU_RECORDS->flags & 1))
#endif
        setMenuDrawValue(8, 3);
    setMenuDrawValue(CARD->slot + 1, 1);
    return 0;
}

int applyTitleSlot(void)
{
    if (CARD->slot == 7) {
        titleFrame->choice = 7;
    } else if (CARD->slot == 6) {
        titleFrame->choice = 6;
    } else {
        titleFrame->choice = CARD->slot;
        /* The PSX caller reserves v0 for an unused implicit int. */
        ((int (*)(int))unpackMenuSaveSlot)(titleFrame->choice);
    }
    MENU_RECORDS->selectedSaveSlot = titleFrame->choice;
#ifdef REGION_USA
    return 1;
#else
    return 16;
#endif
}

int initTitleCard(void)
{
    CARD->phase = CARD->step = 0;
    CARD->port = 0;
    CARD->slot = 0;
    CARD->flags = 1;
    enableMenuCardEvents();
    resetMenuCardPorts();
    CARD->count = 7;
    selectMenuDrawList(4);
    setMenuDrawValue(1, 0);
    setMenuDrawValue(2, 0);
    setMenuDrawValue(3, 0);
    setMenuDrawValue(5, 2);
    clearMenuLabels();
    return 1;
}

int stepTitleCard(void)
{
    int result;

    if (CARD->flags & 1) {
        updateMenuCardPortPolling();
        CARD->status[0] = getMenuCardPortStatus(0);
    }
    result = titleCardPhases[CARD->phase][CARD->step]();
    if (result & 2)
        CARD->step++;
    if (result & 1) {
        CARD->phase++;
        CARD->step = 0;
    }
    if (result & 4) {
        CARD->phase = 0;
        CARD->step = 0;
    }
    if (result & 8) {
        disableMenuCardEvents();
        return 0x200;
    }
    if (result & 16) {
        disableMenuCardEvents();
        return 0x100;
    }
    return 0;
}

extern TitleCard titleCardState;
TitleCard *titleCard = &titleCardState;
TitleStep titlePresenceSteps[] = {pollTitleCardPresence};
TitleStep titleInsertSteps[] = {checkTitleCardPresence, waitTitleCardInsert};
TitleStep titleStatusSteps[] = {checkTitleCardStatus, waitTitleCardStatus};
TitleStep titleFormatSteps[] = {checkTitleCardFormat, waitTitleCardFormat};
TitleStep titleFileSteps[] = {checkTitleCardFile, waitTitleCardFile};
TitleStep titleReadSteps[] = {readTitleCardFile, waitTitleReadError};
TitleStep titleRetrySteps[] = {advanceTitleRead, waitTitleReadRetry};
TitleStep titleAccountSteps[] = {restoreTitleAccount};
TitleStep titleSlotSteps[] = {showTitleSlots, chooseTitleSlot, applyTitleSlot};

TitleStep *titleCardPhases[] = {
    titlePresenceSteps, titleInsertSteps, titleStatusSteps, titleFormatSteps,
    titleFileSteps, titleReadSteps, titleRetrySteps,
#ifdef REGION_USA
    titleSlotSteps, titleAccountSteps
#else
    titleAccountSteps, titleSlotSteps
#endif
};
TitleStep titleCardPage[] = {initTitleCard, stepTitleCard};
