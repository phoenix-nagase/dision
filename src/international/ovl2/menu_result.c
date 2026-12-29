#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

typedef struct {
    int flags, ticks, count, line;
    short phase, step;
    int seconds, fade;
} MenuResultPage;

typedef int (*MenuLoadStep)(void);
extern MenuLoadStep *menuLoadSteps[];
extern MenuResultPage *menuResultPage;
extern ReplayData *menuResultReplay;
extern void setMenuLoadList(int);
extern void setMenuDrawValue(int, int);
extern int menuMissionIndex(int);
extern int menuMissionSlot(int);
extern void func_800D1EB0(void);
extern void clearMenuLabels(void);
extern void enableMenuLabel(int, int);
extern int menuResultLineCount(int, s32 *);
extern char *menuResultLine(int, int, s32 *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define PAGE menuResultPage
#ifdef REGION_EUR
#define LINE_TICKS 95
#define LINE_Y 380
#define HEADING_Y 32
#else
#define LINE_TICKS 115
#define LINE_Y 374
#define HEADING_Y 30
#endif

extern void func_800D2138(void);
extern int func_800D24BC(int, u_long *);
extern int func_800D2708(int, u_long *);
extern int func_800D28D0(int, int);
extern int func_800D29A4(int, u_long *);
extern int func_800D2D64(int, u_long *);
extern int func_800D2F6C(int, u_long *);
extern char *menuResultHeading[];

int drawMenuResult(int packet, u_long *ot)
{
    func_800D2138();
    packet = func_800D24BC(packet, ot);
    packet = func_800D2708(packet, ot);
    packet = func_800D28D0(packet, 0);
    packet = func_800D29A4(packet, ot);
    packet = func_800D2D64(packet, ot);
    packet = func_800D2F6C(packet, ot);
    packet = func_800D28D0(packet, 1);
    return drawMenuText(18, menuResultHeading[DISPLAY->languageId], ot, packet,
                         20, HEADING_Y, 0x808080);
}

int initMenuResultPage(void)
{
    PAGE->step = 0;
    PAGE->phase = 0;
    PAGE->seconds = 0;
    PAGE->flags = 0;
    PAGE->line = 0;
    PAGE->count = -1;
    PAGE->ticks = 0;
    setMenuEntryValue(2, 10);
    setMenuEntryValue(1, 0);
    PAGE->fade = 0;
    setMenuLoadList(2);
    setMenuDrawValue(1, 1);
    setMenuDrawValue(2, 0);
    menuFrame->savedMissionSlot = DISPLAY->missionSlot;
    if (!(DISPLAY->menuModeFlags & 0x10))
        DISPLAY->missionSlot = DISPLAY->replay.nextMissionSlot;
    else
        DISPLAY->missionSlot = menuMissionSlot(menuMissionIndex(DISPLAY->missionSlot));
    func_800D1EB0();
    {
        RECT image = {320, 0, 34, 132};
        RECT palette = {320, 348, 16, 1};
        menuResultReplay = &DISPLAY->replay;
        MoveImage(&image, 960, 256);
        DrawSync(0);
        MoveImage(&palette, 960, 384);
        DrawSync(0);
    }
    return 1;
}

int stepMenuResultPage(void)
{
    int i, count, base;
    int result = menuLoadSteps[PAGE->phase][PAGE->step]();

    if (result & 1) {
        PAGE->step++;
    } else if (result & 2) {
        PAGE->step = 0;
        PAGE->phase++;
    } else if (result & 4) {
        clearMenuLabels();
        enableMenuLabel(204, 1);
        enableMenuLabel(205, 1);
        setMenuDrawValue(2, DISPLAY->replay.rank);
        if (*menuFrame->resultText)
            PAGE->count = menuResultLineCount(DISPLAY->resultTextGroup, menuFrame->resultText);
        else
            PAGE->count = -1;
        if (PAGE->count == -1)
            PAGE->flags |= 3;
        if (!(PAGE->flags & 1)) {
            if (PAGE->flags & 2) {
                if (PAGE->ticks < 10)
                    PAGE->ticks++;
                else {
                    PAGE->line++;
                    PAGE->ticks = 0;
                    PAGE->flags &= ~2;
                }
            } else if (PAGE->ticks < LINE_TICKS) {
                PAGE->ticks++;
            } else {
                PAGE->ticks = 0;
                if (PAGE->line < PAGE->count - 1) {
                    if (PAGE->line % 2 == 1)
                        PAGE->flags |= 2;
                    else
                        PAGE->line++;
                } else
                    PAGE->flags |= 1;
            }
        }
        if (!(PAGE->flags & 2)) {
            count = PAGE->line % 2 + 1;
            base = PAGE->line - PAGE->line % 2;
            for (i = 0; i < count; i++) {
                char *text = menuResultLine(DISPLAY->resultTextGroup, base + i, menuFrame->resultText);
                menuFrame->packet = drawMenuText(17, text, menuFrame->ot, menuFrame->packet,
                                                  17, LINE_Y + i * 20, 0x808080);
            }
        }
        {
#ifdef REGION_USA
            int skip = 0;

            if (DISPLAY->input.deviceKind & 0x10) {
                if (DISPLAY->padInput[0].axes[3] > 128 || DISPLAY->padInput[0].axes[0] > 128 ||
                    DISPLAY->padInput[0].axes[2] > 128 || (DISPLAY->padInput[0].pressed & 0x9C08))
                    skip = 1;
            } else if (DISPLAY->padInput[0].pressed & 0xFF08)
                skip = 1;
            if (skip) {
#else
            if (DISPLAY->input.pressed & 0x30) {
#endif
                setMenuDrawValue(1, 0);
                PAGE->fade = 10;
                return 1;
            }
        }
    }
    menuFrame->packet = drawMenuResult(menuFrame->packet, menuFrame->ot);
    if (PAGE->seconds < (u16)(DISPLAY->replay.frames.ticks / 30U))
        PAGE->seconds++;
    return 0;
}

int finishMenuResultPage(void)
{
    setMenuEntryValue(2, PAGE->fade);
    if (PAGE->fade > 0) {
        PAGE->fade--;
        return 0;
    }
    return 0x100;
}

MenuLoadStep menuPage11Steps[3] = {initMenuResultPage, stepMenuResultPage, finishMenuResultPage};
