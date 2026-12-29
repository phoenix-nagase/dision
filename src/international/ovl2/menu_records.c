#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "psyq/string.h"

static const char menuCountFormat[] __attribute__((aligned(4))) = "%10d";
static const char menuProgressFormat[] __attribute__((aligned(4))) = "%2d/%2d";
extern char menuNoTime[];
INCLUDE_RODATA(INTL_OVL2_ASM "/menu_records", menuNoTime);

extern int menuMissionSlot(int);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern void setMenuDrawValue(int, int);
extern int sprintf(char *, const char *, ...);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

#ifdef REGION_USA
#define FPS 30
#define FRAC(t) ((t) % 30 * 100 / 30)
#else
#define FPS 25
#define FRAC(t) ((t) % 25 * 4)
#endif
#define TEXT(mode, str, x, y) \
    menuFrame->packet = drawMenuText(mode, str, menuFrame->ot, menuFrame->packet, x, y, 0x808080)
#define PAGE menuPage7

void drawMenuRecords(int frame)
{
    MenuRecords *records = MENU_RECORDS;
    int i, ticks, rank, length;
    int slot;
    short right = frame * frame;
    short left = -(frame * frame);
    char total[80], buf[80];

    slot = menuMissionSlot(PAGE->index);
    clearMenuLabels();
    setMenuDrawValue(1, records->selectedSaveSlot + 1);
    rank = ticks = 0;
    if (PAGE->flags & 1) {
        setMenuDrawValue(3, PAGE->index + PAGE->difficulty * 40);
        for (i = 1; i <= 36; i++) {
            setMenuDrawValue(i + 10, records->bestRank[0][i]);
            setMenuDrawValue(i + 50, records->bestRank[1][i]);
            setMenuDrawValue(i + 90, records->bestRank[2][i]);
        }
    } else {
        setMenuDrawValue(3, PAGE->index);
        for (i = 1; i <= 36; i++)
            setMenuDrawValue(i + 10, records->lastRank[i]);
    }
    setMenuDrawValue(2, PAGE->difficulty + 1);
    enableMenuLabel(198, 1);
    for (i = 0; i < 3; i++)
        if (i == PAGE->difficulty)
            enableMenuLabel(i + 194, 1);
    enableMenuLabel(189, 1);
    sprintf(buf, menuCountFormat, records->totalDebriefEvents);
    TEXT(6, buf, left + 130, 120);
    enableMenuLabel(191, 1);
    sprintf(buf, menuCountFormat, records->menuCrashTotal);
    TEXT(6, buf, left + 130, 138);
    enableMenuLabel(190, 1);
    sprintf(buf, menuProgressFormat, PAGE->stages, 21);
    TEXT(6, buf, left + 155, 156);
    enableMenuLabel(192, 1);
    sprintf(buf, menuProgressFormat, PAGE->options, 14);
    TEXT(6, buf, left + 155, 174);
    if (PAGE->flags & 1) {
        if (PAGE->difficulty == 0)
            rank = records->bestRank[0][PAGE->index];
        if (PAGE->difficulty == 1)
            rank = records->bestRank[1][PAGE->index];
        if (PAGE->difficulty == 2)
            rank = records->bestRank[2][PAGE->index];
    } else {
        enableMenuLabel(200, 1);
        sprintf(buf, menuCountFormat, records->lastDebriefEventCount[PAGE->index]);
        TEXT(8, buf, right + 168, 274);
        enableMenuLabel(201, 1);
        sprintf(buf, menuCountFormat, records->missionCrashes[PAGE->index]);
        TEXT(8, buf, right + 168, 292);
        ticks = records->lastFrames[PAGE->index];
        enableMenuLabel(199, 1);
        if (!records->lastRank[PAGE->index]) {
            TEXT(8, menuNoTime, right + 254, 250);
        } else {
            sprintf(buf, "%2d:%2d.%2d", ticks / (60 * FPS), ticks / FPS % 60, FRAC(ticks));
            length = strlen(buf);
            for (i = 0; i < length; i++)
                if (buf[i] == ' ')
                    buf[i] = '0';
            TEXT(8, buf, right + 254, 250);
        }
        rank = records->lastRank[PAGE->index];
    }
    enableMenuLabel(197, 1);
    TEXT(7, menuMissions.lookup[slot].name, right + 170, 214);
    enableMenuLabel(202, 1);
    setMenuDrawValue(4, rank);
    if (PAGE->difficulty == 0) {
        ticks = records->bestFrames[0][PAGE->index];
        rank = records->bestRank[0][PAGE->index];
    }
    if (PAGE->difficulty == 1) {
        ticks = records->bestFrames[1][PAGE->index];
        rank = records->bestRank[1][PAGE->index];
    }
    if (PAGE->difficulty == 2) {
        ticks = records->bestFrames[2][PAGE->index];
        rank = records->bestRank[2][PAGE->index];
    }
    enableMenuLabel(193, 1);
    if (rank && rank != 5) {
        sprintf(buf, "%2d:%2d.%2d", ticks / (60 * FPS), ticks / FPS % 60, FRAC(ticks));
        length = strlen(buf);
        for (i = 0; i < length; i++)
            if (buf[i] == ' ')
                buf[i] = '0';
        TEXT(11, buf, left + 240, 154);
    } else {
        TEXT(11, menuNoTime, left + 240, 154);
    }
    enableMenuLabel(203, 1);
    if (PAGE->flags & 1)
        ticks = records->savedMissionFrames;
    else
        ticks = records->totalMissionFrames;
    sprintf(total, "%3d:", ticks / (3600 * FPS));
    sprintf(buf, "%2d:%2d", ticks / (60 * FPS) % 60, ticks / FPS % 60);
    length = strlen(buf);
    for (i = 0; i < length; i++)
        if (buf[i] == ' ')
            buf[i] = '0';
    strcat(total, buf);
    TEXT(8, total, right + 160, 360);
}
