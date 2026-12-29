#include "ovl1/international_title.h"

typedef struct {
    int step, frame, row;
} TitleLanguage;

extern TitleLanguage *titleLanguage;
extern char *titleLanguageNames[];
extern int (*titleLanguageSteps[])(void);
extern void setMenuDrawOffset(int, int, int);
extern int playGameSample(int);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

int drawTitleLanguages(int packet, u_long *ot, int row, int frame)
{
    int i, x, offset, value;

    for (i = 0; i < 5; i++) {
        x = frame + (i - 5);
        if (x < 0)
            x = 0;
        x = -x * x;
        offset = x;
        if (row == i) {
            offset += 8;
            value = 1;
        } else {
            value = 2;
        }
        setMenuDrawValue(i + 1, value);
        setMenuDrawOffset(i + 1, x, 0);
        packet = drawMenuText(2, titleLanguageNames[i], ot, packet, offset + 80, i * 59 + 120, 0x808080);
    }
    return packet;
}

int slideTitleLanguages(void)
{
    int frame = titleLanguage->frame;

    titleFrame->packet = drawTitleLanguages(titleFrame->packet, titleFrame->ot, titleLanguage->row, frame);
    if (frame > 0) {
        titleLanguage->frame--;
        return 0;
    }
    return 1;
}

int selectTitleLanguage(void)
{
    titleFrame->packet = drawTitleLanguages(titleFrame->packet, titleFrame->ot, titleLanguage->row, 0);
    if (DISPLAY->input.pressed & 16) {
        switch (titleLanguage->row) {
        case 0: DISPLAY->languageId = 0; break;
        case 2: DISPLAY->languageId = 1; break;
        case 1: DISPLAY->languageId = 2; break;
        case 4: DISPLAY->languageId = 3; break;
        case 3: DISPLAY->languageId = 4; break;
        }
        playGameSample(60);
        return 1;
    }
    if (DISPLAY->input.pressed & 2) {
        if (titleLanguage->row >= 4)
            titleLanguage->row = 0;
        else
            titleLanguage->row++;
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 1) {
        if (titleLanguage->row <= 0)
            titleLanguage->row = 4;
        else
            titleLanguage->row--;
        playGameSample(61);
    }
    return 0;
}

int fadeTitleLanguages(void)
{
    int level = titleLanguage->frame * 255 / 25;
    DR_MODE *mode;
    TILE *tile;

    mode = (DR_MODE *)titleFrame->packet;
    titleFrame->packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 0, 0);
    addPrim(titleFrame->ot, mode);
    tile = (TILE *)titleFrame->packet;
    titleFrame->packet += sizeof(TILE);
    setTile(tile);
    setSemiTrans(tile, 1);
    tile->b0 = tile->g0 = tile->r0 = level;
    tile->y0 = tile->x0 = 0;
    tile->w = 320;
    tile->h = 511;
    addPrim(titleFrame->ot, tile);
    mode = (DR_MODE *)titleFrame->packet;
    titleFrame->packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 64, 0);
    addPrim(titleFrame->ot, mode);
    titleFrame->packet = drawTitleLanguages(titleFrame->packet, titleFrame->ot, titleLanguage->row, 0);
    if (titleLanguage->frame < 25) {
        titleLanguage->frame++;
        return 0;
    }
    selectMenuDrawList(0);
    return 2;
}

int initTitleLanguage(void)
{
    int i;

    titleLanguage->row = DISPLAY->languageId;
    switch (DISPLAY->languageId) {
    case 0: titleLanguage->row = 0; break;
    case 1: titleLanguage->row = 2; break;
    case 2: titleLanguage->row = 1; break;
    case 3: titleLanguage->row = 4; break;
    case 4: titleLanguage->row = 3; break;
    }
    titleLanguage->frame = 25;
    titleLanguage->step = 0;
    selectMenuDrawList(2);
    for (i = 0; i < 5; i++)
        setMenuDrawOffset(i + 1, -625, 0);
    return 1;
}

int stepTitleLanguage(void)
{
    int result = titleLanguageSteps[titleLanguage->step]();

    if (result & 1)
        titleLanguage->step++;
    else if (result & 2) {
        DISPLAY->menuModeFlags |= 1;
        return 0x100;
    }
    return 0;
}

extern TitleLanguage titleLanguageState;
TitleLanguage *titleLanguage = &titleLanguageState;
extern char titleEnglish[], titleFrench[], titleGerman[], titleItalian[], titleSpanish[];
char *titleLanguageNames[] = {titleEnglish, titleFrench, titleGerman, titleItalian, titleSpanish};
TitleStep titleLanguageSteps[] = {slideTitleLanguages, selectTitleLanguage, fadeTitleLanguages};
TitleStep titleLanguagePage[] = {initTitleLanguage, stepTitleLanguage};
