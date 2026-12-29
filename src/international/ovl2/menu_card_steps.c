#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"
#include "ovl2/international_card_page.h"

extern void setMenuClearColor(int, int, int);
extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern void setMenuLabelFont(int, int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void resetMenuSaveAccount(void);
extern int scanMenuCardDirectory(int);
extern int stepMenuCardRead(int, int);
extern MenuSaveSlot *getOccupiedMenuSlot(int);
extern int getMenuSaveSlot(void);
extern void setMenuLabelValue(int);
extern char *menuLanguageText(int, s32 *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern int sprintf(char *, const char *, ...);
extern int stepMenuCardWrite(int, int);
extern void mergeMenuSaveRecords(void);
extern void packMenuSaveAccount(int);
extern void packMenuSaveSlot(int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define CARD menuCardPage
#define STATUS CARD->status[CARD->port]
#define PRESSED DISPLAY->input.pressed

int beginMenuCardFade(void)
{
    if (DISPLAY->menuModeFlags & 8) {
        setMenuClearColor(0, 0, 0);
        return 2;
    }
    CARD->fade = 50;
    setMenuTrailState(3);
#ifdef REGION_EUR
    retractMenuPathSprites();
#endif
    setMenuClearColor(143, 135, 83);
    return 1;
}

int stepMenuCardFade(void)
{
    int frame = CARD->fade;

    if (frame > 0) {
        setMenuClearColor(143 * frame / 50, 135 * frame / 50, 83 * frame / 50);
        CARD->fade--;
        return 0;
    }
    setMenuClearColor(0, 0, 0);
    return 2;
}

int beginMenuCardSlide(void)
{
    setMenuDrawOffset(1, 0, 625);
    setMenuDrawOffset(2, 320, 0);
    selectMenuDrawList(12);
    CARD->slide = 25;
    playGameSample(90);
    startSaveMenuTrails();
    return 1;
}

int stepMenuCardSlide(void)
{
    int frame = CARD->slide;

    if (frame > 0) {
        setMenuDrawOffset(1, 0, frame * frame);
        CARD->slide--;
        return 0;
    }
    setMenuDrawOffset(1, 0, 0);
    setMenuDrawOffset(2, 0, 0);
    playGameSample(92);
    return 2;
}

int showMenuCardPrompt(void)
{
    selectMenuDrawList(12);
    CARD->choice = 0;
    setMenuDrawValue(1, 1);
    setMenuDrawValue(2, 2);
    setMenuLabelFont(42, 2);
    setMenuLabelFont(43, 3);
    clearMenuLabels();
    enableMenuLabel(22, 1);
    enableMenuLabel(42, 1);
    enableMenuLabel(43, 1);
    return 1;
}

int chooseMenuCardAccess(void)
{
    if (PRESSED & 32) {
        setMenuDrawValue(1, 0);
        setMenuDrawValue(2, 0);
        clearMenuLabels();
        enableMenuLabel(22, 1);
        playGameSample(59);
        CARD->choice = 1;
        return 128;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice)
            return 2;
        return 128;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int pollMenuCardPresence(void)
{
    CARD->result = 0;
    selectMenuDrawList(12);
    setMenuDrawValue(1, 0);
    setMenuDrawValue(2, 0);
    clearMenuLabels();
    enableMenuLabel(24, 1);
    if (!(CARD->status[0] & 4))
        return 2;
    if (CARD->status[0] & 1)
        return 0;
#ifdef REGION_USA
    resetMenuSaveAccount();
#endif
    return 2;
}

int showMenuCardMissing(void)
{
    if (!(CARD->status[0] & 4)) {
        clearMenuLabels();
        enableMenuLabel(25, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        return 1;
    }
    return 2;
}

int chooseMenuCardMissing(void)
{
    if (CARD->status[0] & 4)
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        setMenuDrawValue(1, 0);
        setMenuDrawValue(2, 0);
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            return 128;
        }
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int showMenuCardStatus(void)
{
    if (STATUS & 2) {
        clearMenuLabels();
        enableMenuLabel(26, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        return 1;
    }
    if (!(STATUS & 4))
        return 16;
    return 2;
}

int chooseMenuCardStatus(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        setMenuDrawValue(1, 0);
        setMenuDrawValue(2, 0);
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            CARD->result |= 2;
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            return 128;
        }
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int showMenuFormatPrompt(void)
{
    if (STATUS & 8)
        return 2;
    if (!(STATUS & 4))
        return 16;
    CARD->choice = 0;
    setMenuDrawValue(1, 1);
    setMenuDrawValue(2, 2);
    setMenuLabelFont(42, 2);
    setMenuLabelFont(43, 3);
    clearMenuLabels();
    enableMenuLabel(27, 1);
    enableMenuLabel(42, 1);
    enableMenuLabel(43, 1);
    return 1;
}

int chooseMenuCardFormat(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        CARD->choice = 1;
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            clearMenuLabels();
            enableMenuLabel(29, 1);
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            return 1;
        }
        if (CARD->choice == 1)
            return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int runMenuCardFormat(void)
{
    int result = stepCardFormat(CARD->port);

    if (!result)
        return 0;
    if (result == 1) {
        CARD->delay = 100;
        CARD->result |= 1;
        clearMenuLabels();
#ifdef REGION_USA
        enableMenuLabel(44, 1);
#else
        /* The European PSX call sets a0 only. Leave a1 unspecified. */
        ((void (*)(int))enableMenuLabel)(44);
#endif
        return 1;
    }
    if (result == -1) {
        clearMenuLabels();
        enableMenuLabel(30, 1);
        return 64;
    }
    return 0;
}

int waitMenuCardFormat(void)
{
    if (CARD->delay > 0) {
        CARD->delay--;
        return 0;
    }
    CARD->delay = 0;
    return 2;
}

int waitMenuCardFormatError(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    }
    return 0;
}

int checkMenuCardAccount(void)
{
    if (STATUS & 16)
        return 2;
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 1) {
        CARD->result |= 2;
        return 2;
    }
    return 1;
}

int checkMenuCardDirectory(void)
{
    int result = scanMenuCardDirectory(0);

    if (!result) {
        clearMenuLabels();
        enableMenuLabel(34, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        return 1;
    }
    if (result == -1)
        return 0;
    return 2;
}

int chooseMenuCardDirectory(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        setMenuDrawValue(1, 0);
        setMenuDrawValue(2, 0);
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            CARD->result |= 2;
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            return 128;
        }
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int showMenuNewAccount(void)
{
    if (STATUS & 16)
        return 2;
    if (!(STATUS & 4))
        return 16;
    if (!(CARD->result & 1)) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        clearMenuLabels();
        enableMenuLabel(33, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        return 1;
    }
    CARD->result |= 2;
    return 2;
}

int chooseMenuNewAccount(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        setMenuDrawValue(1, 0);
        setMenuDrawValue(2, 0);
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            CARD->result |= 2;
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            clearMenuLabels();
            enableMenuLabel(33, 1);
            return 2;
        }
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int beginMenuAccountRead(void)
{
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 2)
        return 2;
    clearMenuLabels();
    enableMenuLabel(24, 1);
    return 1;
}

int runMenuAccountRead(void)
{
    int result = stepMenuCardRead(CARD->port, 1);

    if (result == 0)
        return 0;
    if (result == 1)
        return 2;
    if (result == -1) {
        clearMenuLabels();
        enableMenuLabel(30, 1);
        return 1;
    }
    if (result == 2) {
        CARD->result |= 4;
        return 2;
    }
    if (result == 3) {
        CARD->result |= 16;
        return 2;
    }
    return 0;
}

int waitMenuAccountReadError(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    }
    return 0;
}

int showMenuAccountConflict(void)
{
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 4) {
        CARD->result &= ~4;
        clearMenuLabels();
        enableMenuLabel(32, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        return 1;
    }
    return 2;
}

int chooseMenuAccountConflict(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice) {
            setMenuDrawValue(1, 0);
            setMenuDrawValue(2, 0);
            return 128;
        }
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

int showMenuAccountWarning(void)
{
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 16) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        clearMenuLabels();
        enableMenuLabel(41, 1);
        enableMenuLabel(42, 1);
        enableMenuLabel(43, 1);
        return 1;
    }
    return 2;
}

int chooseMenuAccountWarning(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        CARD->result &= ~16;
        return 4;
    } else if (PRESSED & 16) {
        playGameSample(60);
        if (!CARD->choice)
            return 2;
        CARD->result &= ~16;
        return 4;
    } else if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        setMenuDrawValue(1, 2);
        setMenuDrawValue(2, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        setMenuDrawValue(1, 1);
        setMenuDrawValue(2, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
        playGameSample(61);
    }
    return 0;
}

void showMenuSlotRanks(int slot)
{
    MenuSaveSlot *save = getOccupiedMenuSlot(slot);
    int i;

    if (!save) {
        for (i = 0; i < 36; i++)
            setMenuDrawValue(i + 11, 0);
    } else {
        for (i = 1; i < 37; i++)
            setMenuDrawValue(i + 10, (save->packedLastRank[i / 2] >> ((i % 2) * 4)) & 15);
    }
    for (i = 1; i < 7; i++)
        setMenuDrawValue(i, 2);
    setMenuDrawValue(slot + 1, 1);
}

void drawMenuSlotDetails(int slot)
{
    char time[80], digits[80];
    MenuSaveSlot *save = getOccupiedMenuSlot(slot);
    int i, n;

    if (!save) {
        enableMenuLabel(15, 1);
        return;
    }
    menuFrame->packet = drawMenuText(5, menuMissions.data.rows[save->missionSlot].name,
                                     menuFrame->ot, menuFrame->packet, 100, 274, 0x808080);
    enableMenuLabel(10, 1);
    for (i = 0; i < 3; i++) {
        if (i == save->difficulty)
            enableMenuLabel(i + 12, 1);
    }
    enableMenuLabel(21, 1);
#ifdef REGION_USA
    /* The US display also divides by 25 for seconds. */
    sprintf(digits, "%2d:%2d", save->frames / 1800 % 60, save->frames / 25 % 60);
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
    menuFrame->packet = drawMenuText(5, time, menuFrame->ot, menuFrame->packet, 150, 326, 0x808080);
}

#ifdef REGION_USA
int beginMenuSlotDelay(void)
{
    if (!(STATUS & 4))
        return 16;
    CARD->delay = 100;
    return 1;
}

int waitMenuSlotDelay(void)
{
    if (!(STATUS & 4))
        return 16;
    if (CARD->delay > 0) {
        CARD->delay--;
        return 0;
    }
    return 1;
}
#endif

int openMenuSlotList(void)
{
    int i;

    if (!(STATUS & 4))
        return 16;
    if (CARD->flags & 1)
        return 2;
    if (!(CARD->result & 32))
        CARD->slot = getMenuSaveSlot();
    selectMenuDrawList(13);
    CARD->slide = 0;
    for (i = 0; i < 6; i++)
        setMenuEntryValue(i + 1, CARD->slide);
    showMenuSlotRanks(CARD->slot);
    drawMenuSlotDetails(CARD->slot);
    clearMenuLabels();
    return 1;
}

int chooseMenuSaveSlot(void)
{
    clearMenuLabels();
    enableMenuLabel(35, 1);
    drawMenuSlotDetails(CARD->slot);
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 16) {
        playGameSample(60);
        return 2;
    }
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    }
    if (DISPLAY->input.pressedOrRepeat & 8) {
        playGameSample(61);
        if (CARD->slot >= 5)
            CARD->slot = 0;
        else
            CARD->slot++;
        showMenuSlotRanks(CARD->slot);
    } else if (DISPLAY->input.pressedOrRepeat & 4) {
        playGameSample(61);
        if (CARD->slot <= 0)
            CARD->slot = 5;
        else
            CARD->slot--;
        showMenuSlotRanks(CARD->slot);
    }
    return 0;
}

int showMenuSlotConfirmation(void)
{
    int i;
    MenuSaveSlot *save;

    if (CARD->flags & 1)
        return 2;
    save = getOccupiedMenuSlot(CARD->slot);
    clearMenuLabels();
    CARD->slide = 0;
    CARD->result |= 32;
    for (i = 0; i < 6; i++)
        setMenuEntryValue(i + 1, CARD->slide);
    if (!save)
        enableMenuLabel(36, 1);
    else
        enableMenuLabel(37, 1);
    drawMenuSlotDetails(CARD->slot);
    setMenuLabelValue(CARD->slot + 1);
    CARD->choice = 1;
    setMenuDrawValue(51, 2);
    setMenuDrawValue(52, 1);
    setMenuLabelFont(42, 3);
    setMenuLabelFont(43, 2);
    return 1;
}

int openMenuSlotConfirmation(void)
{
    drawMenuSlotDetails(CARD->slot);
    if (CARD->slide < 10) {
        CARD->slide++;
        setMenuEntryValue(CARD->slot + 1, CARD->slide);
        return 0;
    }
    return 1;
}

int confirmMenuSaveSlot(void)
{
#ifdef REGION_USA
    if (!(STATUS & 4))
        return 16;
#endif
    drawMenuSlotDetails(CARD->slot);
    {
        u8 yes[5] = {2, 4, 3, 5, 5};
        u8 no[5] = {4, 0, 2, 4, 4};
        int slot = CARD->slot;
        int lang = DISPLAY->languageId;
        short x1, x2;
        int font1, font2;
        char *text;

        if (slot < 3) {
            x1 = slot * 33 + (yes[lang] + 101);
            x2 = slot * 33 + (no[lang] + 101);
        } else {
            x1 = (slot - 3) * 33 + (yes[lang] + 129);
            x2 = (slot - 3) * 33 + (no[lang] + 129);
        }
        if (!CARD->choice) {
            font1 = 7;
            font2 = 10;
        } else {
            font1 = 10;
            font2 = 7;
        }
        text = menuLanguageText(42, menuFrame->f200B4);
        menuFrame->packet = drawMenuText(font1, text, menuFrame->ot, menuFrame->packet, x1, 154, 0x808080);
        text = menuLanguageText(43, menuFrame->f200B4);
        menuFrame->packet = drawMenuText(font2, text, menuFrame->ot, menuFrame->packet, x2, 183, 0x808080);
    }
    if (!CARD->choice) {
        setMenuDrawValue(51, 1);
        setMenuDrawValue(52, 2);
        setMenuLabelFont(42, 2);
        setMenuLabelFont(43, 3);
    } else {
        setMenuDrawValue(51, 2);
        setMenuDrawValue(52, 1);
        setMenuLabelFont(42, 3);
        setMenuLabelFont(43, 2);
    }
    if (PRESSED & 32) {
        playGameSample(59);
        CARD->choice = 1;
        return 1;
    }
    if (PRESSED & 16) {
        if (!CARD->choice) {
            playGameSample(60);
            return 2;
        }
        playGameSample(59);
        return 1;
    }
    if ((PRESSED & 2) && !CARD->choice) {
        CARD->choice = 1;
        playGameSample(61);
    } else if ((PRESSED & 1) && CARD->choice == 1) {
        CARD->choice = 0;
        playGameSample(61);
    }
    return 0;
}

int closeMenuSlotConfirmation(void)
{
    drawMenuSlotDetails(CARD->slot);
    if (CARD->slide > 0) {
        CARD->slide--;
        setMenuEntryValue(CARD->slot + 1, CARD->slide);
        return 0;
    }
    return 256;
}

int showMenuCardWrite(void)
{
    selectMenuDrawList(12);
    setMenuDrawValue(1, 0);
    setMenuDrawValue(2, 0);
    clearMenuLabels();
    enableMenuLabel(38, 1);
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 2)
        return 1;
    return 2;
}

int createMenuCardFile(void)
{
    int result = stepSaveFileCreation(CARD->port);

    if (!result)
        return 0;
    if (result == 1)
        return 2;
    if (result == -1) {
        clearMenuLabels();
        enableMenuLabel(39, 1);
        return 1;
    }
    return 0;
}

int waitMenuCardCreateError(void)
{
    if (!(STATUS & 4))
        return 16;
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    }
    return 0;
}

int checkMenuCardMerge(void)
{
    if (!(STATUS & 4))
        return 16;
    if (CARD->result & 16)
        return 1;
    return 2;
}

int mergeMenuCardAccount(void)
{
    if (!(STATUS & 4))
        return 16;
    mergeMenuSaveRecords();
    return 2;
}

int prepareMenuCardAccount(void)
{
    packMenuSaveAccount(CARD->slot);
    return 1;
}

int prepareMenuCardSlot(void)
{
    if (CARD->flags & 1)
        return 1;
    packMenuSaveSlot(CARD->slot);
    return 1;
}

int writeMenuCardAccount(void)
{
    int result = stepMenuCardWrite(CARD->port, 1);

    if (!result)
        return 0;
    if (result == 1)
        return 2;
    if (result == -1) {
        clearMenuLabels();
        enableMenuLabel(39, 1);
        return 1;
    }
    return 0;
}

int waitMenuCardWriteError(void)
{
#ifdef REGION_USA
    if (!(STATUS & 4))
        return 16;
#endif
    if (PRESSED & 32) {
        playGameSample(59);
        return 4;
    }
    return 0;
}

int showMenuCardSaved(void)
{
    CARD->delay = 100;
    clearMenuLabels();
    enableMenuLabel(40, 1);
    return 1;
}

int waitMenuCardSaved(void)
{
    if (CARD->delay > 0) {
        CARD->delay--;
        return 0;
    }
    CARD->delay = 0;
    return 2;
}

int beginMenuCardClose(void)
{
    CARD->slide = 0;
    clearMenuLabels();
    setMenuDrawOffset(2, 320, 0);
    playGameSample(91);
    requestSaveMenuTrailStop();
    return 1;
}

int stepMenuCardClose(void)
{
    int frame = CARD->slide;

    if (frame < 25) {
        setMenuDrawOffset(1, 0, frame * frame);
        CARD->slide++;
        return 0;
    }
    return 2;
}

int beginMenuCardReturn(void)
{
    if (DISPLAY->menuModeFlags & 8) {
        return 32;
    } else {
        CARD->fade = 0;
        setMenuTrailState(1);
        startMenuPathSprites();
        return 1;
    }
}

int stepMenuCardReturn(void)
{
    int frame = CARD->fade;

    if (frame < 50) {
        setMenuClearColor(143 * frame / 50, 135 * frame / 50, 83 * frame / 50);
        CARD->fade++;
        return 0;
    }
    setMenuClearColor(143, 135, 83);
    return 32;
}

extern MenuCardPage menuCardPageState;
MenuCardPage *menuCardPage = &menuCardPageState;

MenuPageStep menuCardFadeSteps[] = {
    beginMenuCardFade,
    stepMenuCardFade,
};
MenuPageStep menuCardSlideSteps[] = {
    beginMenuCardSlide,
    stepMenuCardSlide,
};
MenuPageStep menuCardPromptSteps[] = {
    showMenuCardPrompt,
    chooseMenuCardAccess,
};
MenuPageStep menuCardPresenceSteps[] = {
    pollMenuCardPresence,
};
MenuPageStep menuCardMissingSteps[] = {
    showMenuCardMissing,
    chooseMenuCardMissing,
};
MenuPageStep menuCardStatusSteps[] = {
    showMenuCardStatus,
    chooseMenuCardStatus,
};
MenuPageStep menuCardFormatSteps[] = {
    showMenuFormatPrompt,
    chooseMenuCardFormat,
    runMenuCardFormat,
    waitMenuCardFormat,
    waitMenuCardFormatError,
};
MenuPageStep menuCardDirectorySteps[] = {
    checkMenuCardAccount,
    checkMenuCardDirectory,
    chooseMenuCardDirectory,
};
MenuPageStep menuCardNewAccountSteps[] = {
    showMenuNewAccount,
    chooseMenuNewAccount,
};
MenuPageStep menuCardReadSteps[] = {
    beginMenuAccountRead,
    runMenuAccountRead,
    waitMenuAccountReadError,
};
MenuPageStep menuCardConflictSteps[] = {
    showMenuAccountConflict,
    chooseMenuAccountConflict,
};
MenuPageStep menuCardWarningSteps[] = {
    showMenuAccountWarning,
    chooseMenuAccountWarning,
};
MenuPageStep menuCardSlotsSteps[] = {
#ifdef REGION_USA
    beginMenuSlotDelay,
    waitMenuSlotDelay,
#endif
    openMenuSlotList,
    chooseMenuSaveSlot,
};
MenuPageStep menuCardConfirmSteps[] = {
    showMenuSlotConfirmation,
    openMenuSlotConfirmation,
    confirmMenuSaveSlot,
    closeMenuSlotConfirmation,
};
MenuPageStep menuCardCreateSteps[] = {
    showMenuCardWrite,
    createMenuCardFile,
    waitMenuCardCreateError,
};
MenuPageStep menuCardMergeSteps[] = {
    checkMenuCardMerge,
    mergeMenuCardAccount,
};
MenuPageStep menuCardWriteSteps[] = {
    prepareMenuCardAccount,
    prepareMenuCardSlot,
    writeMenuCardAccount,
    waitMenuCardWriteError,
};
MenuPageStep menuCardSavedSteps[] = {
    showMenuCardSaved,
    waitMenuCardSaved,
};
MenuPageStep menuCardCloseSteps[] = {
    beginMenuCardClose,
    stepMenuCardClose,
};
MenuPageStep menuCardReturnSteps[] = {
    beginMenuCardReturn,
    stepMenuCardReturn,
};

MenuPageStep *menuCardHandlers[20] = {
    menuCardFadeSteps,
    menuCardSlideSteps,
    menuCardPromptSteps,
    menuCardPresenceSteps,
    menuCardMissingSteps,
    menuCardStatusSteps,
    menuCardFormatSteps,
    menuCardDirectorySteps,
    menuCardNewAccountSteps,
    menuCardReadSteps,
    menuCardConflictSteps,
    menuCardWarningSteps,
    menuCardSlotsSteps,
    menuCardConfirmSteps,
    menuCardCreateSteps,
    menuCardMergeSteps,
    menuCardWriteSteps,
    menuCardSavedSteps,
    menuCardCloseSteps,
    menuCardReturnSteps,
};
