#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_menu_page1.h"

extern void setMenuDrawValue(int, int);
extern void setMenuDrawOffset(int, int, int);
extern void setMenuDrawColor(int, int, int, int);
extern void (*menuPageCommands[])(MenuPageCommand *);
extern char *menuResultLine(int, int, s32 *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern char *menuLanguageText(int, s32 *);
extern void encodeMenuSpaces(char *);
extern int sprintf(char *, const char *, ...);

#ifdef REGION_USA
#define PAGE_LINE_TIME 115
#define PAGE_DELAY 30
#else
#define PAGE_LINE_TIME 95
#define PAGE_DELAY 25
#endif
#define PAGE menuPage1
#define DISPLAY ((GameDisplayState *)gameDisplayState)

MenuPageObject *cycleMenuPageObject(int pressed)
{
    MenuPageObject *obj = &PAGE->objects[PAGE->selectedObject];

    if (obj->flags & 4) {
        obj->flags &= ~4;
        obj->flags |= 32;
        playGameSample(101);
    } else if (obj->flags & 64) {
        obj->flags &= ~0x42;
    } else {
        obj->frame = 25;
        obj->flags |= 32;
        playGameSample(101);
    }
    if (pressed & 8) {
        if (PAGE->selectedObject >= PAGE->objectCount - 1)
            PAGE->selectedObject = 0;
        else
            PAGE->selectedObject++;
    } else if (pressed & 4) {
        if (PAGE->selectedObject <= 0)
            PAGE->selectedObject = PAGE->objectCount - 1;
        else
            PAGE->selectedObject--;
    }
    obj = &PAGE->objects[PAGE->selectedObject];
    if (obj->flags & 32) {
        obj->flags &= ~32;
        obj->flags |= 4;
    } else {
        obj->flags |= 0x42;
        obj->frame = 0;
        obj->x = obj->y = 0;
    }
    return obj;
}

void focusMenuPageItem(int index)
{
    int dx, dz;
    MenuPageItem *item;

    PAGE->moveFrames = 50;
    item = &PAGE->items[index];
    dx = -PAGE->x + item->x;
    dz = -PAGE->z + item->z;
    PAGE->moveSpeed = SquareRoot0(dx * dx + dz * dz) / PAGE->moveFrames;
    PAGE->heading = ratan2(dx, dz);
}

int resetMenuPageView(void)
{
    PAGE->distance = 32767;
    PAGE->viewPitch = PAGE->viewYaw = 0;
    PAGE->viewFrame = 0;
    PAGE->viewOffsetX = PAGE->viewOffsetY = 0;
    return 2;
}

int openMenuPagePanels(void)
{
    int t, y;

    if (DISPLAY->input.pressed & 0x10)
        PAGE->panelFrame = 50;
    if (!PAGE->panelFrame)
        playGameSample(90);
    if (PAGE->panelFrame < 25) {
        PAGE->panelFrame++;
        t = 25 - PAGE->panelFrame;
        y = -t;
        y *= t;
        setMenuDrawOffset(3, 0, y);
        PAGE->topOffset = y;
    } else if (PAGE->panelFrame < 50) {
        if (PAGE->panelFrame == 25)
            playGameSample(92);
        PAGE->panelFrame++;
        t = 50 - PAGE->panelFrame;
        y = t * t;
        setMenuDrawOffset(2, 0, y);
        setMenuDrawOffset(3, 0, 0);
        PAGE->bottomOffset = y;
        PAGE->topOffset = 0;
    } else {
        PAGE->panelFrame = 0;
        setMenuDrawOffset(2, 0, 0);
        setMenuDrawOffset(3, 0, 0);
        PAGE->bottomOffset = 0;
        PAGE->topOffset = 0;
        setMenuDrawValue(9, 4);
        playGameSample(100);
        return 2;
    }
    return 0;
}

int advanceMenuPageReveal(void)
{
    int frame = PAGE->viewFrame;

    setMenuEntryValue(9, frame);
    setMenuEntryValue(10, frame);
    setMenuDrawValue(10, frame / 5);
    if (frame < 25) {
        PAGE->viewFrame++;
        return 0;
    } else {
        PAGE->viewFrame = 0;
        setMenuDrawValue(9, 0);
        setMenuDrawValue(11, 0);
        playGameSample(102);
        return 2;
    }
}

int zoomMenuPageView(void)
{
    int frame = PAGE->viewFrame;
    int remain = 25 - frame;
    int color;

    color = remain * 128 / 25;
    PAGE->flags |= 1;
    PAGE->distance = 32767 - frame * 28067 / 25;
    PAGE->viewPitch = 1024 + frame * -512 / 25;
    PAGE->viewYaw = 2048 + frame * 256 / 25;
    setMenuDrawColor(120, color, color, color);
    PAGE->viewOffsetX = (PAGE->x / 128 - 128) / 4 * remain / 25;
    PAGE->viewOffsetY = (128 - PAGE->z / 128) / 2 * remain / 25;
    if (frame < 25) {
        PAGE->viewFrame++;
        return 0;
    } else {
        return 1;
    }
}

int runMenuPageTimeline(void)
{
    int time, i, count, first;

    if (!(PAGE->flags & 0x20)) {
        while (PAGE->command->time == PAGE->time) {
            menuPageCommands[PAGE->command->opcode](PAGE->command);
            PAGE->command++;
            if (!PAGE->command->opcode) {
                PAGE->flags |= 0x20;
                PAGE->delay = 0;
            }
        }
    }
    if (DISPLAY->input.pressed & 0x20) {
        PAGE->flags |= 4;
        return 16;
    }
    if ((DISPLAY->input.pressed & 0x40) ||
        ((DISPLAY->input.pressed & 0x10) && (PAGE->flags & 16))) {
        if (PAGE->flags & 0x20)
            return 2;
        playGameSample(60);
        PAGE->flags |= 2;
        time = PAGE->time;
        for (;;) {
            while (PAGE->command->time == time) {
                menuPageCommands[PAGE->command->opcode](PAGE->command);
                PAGE->command++;
                if (!PAGE->command->opcode) {
                    PAGE->delay = 0;
                    return 2;
                }
            }
            time++;
            stepMenuMapItems();
            stepMenuMapObjects();
            stepMenuMapOrigin();
        }
    }
    if ((PAGE->flags & 0x30) == 0x30)
        return 2;
    PAGE->time++;
    if (!(PAGE->flags & 16)) {
        if (PAGE->flags & 8) {
            if (DISPLAY->input.pressed & 0x10)
                PAGE->lineFrame = 15;
            if (PAGE->lineFrame >= 15) {
                PAGE->lineIndex++;
                PAGE->lineFrame = 0;
                PAGE->flags &= ~8;
            } else {
                PAGE->lineFrame++;
            }
        } else {
            if (DISPLAY->input.pressed & 0x10)
                PAGE->lineFrame = PAGE_LINE_TIME;
            if (PAGE->lineFrame < PAGE_LINE_TIME) {
                PAGE->lineFrame++;
            } else {
                PAGE->lineFrame = 0;
                if (PAGE->lineIndex < PAGE->lineCount - 1) {
                    if (PAGE->lineIndex % 3 == 2)
                        PAGE->flags |= 8;
                    else
                        PAGE->lineIndex++;
                } else {
                    PAGE->flags |= 16;
                }
            }
        }
    }
    if (!(PAGE->flags & 8)) {
        count = PAGE->lineIndex % 3 + 1;
        first = PAGE->lineIndex - PAGE->lineIndex % 3;
        for (i = 0; i < count; i++) {
            char *text = menuResultLine(2, first + i, menuFrame->resultText);
            menuFrame->packet = drawMenuText(16, text, menuFrame->ot, menuFrame->packet,
                                             25, 320 + i * 20, 0x808080);
        }
    }
    return 0;
}

int waitMenuPageTimeline(void)
{
    if (DISPLAY->input.pressed & 0x10) {
        playGameSample(60);
        return 2;
    }
    if (PAGE->delay < PAGE_DELAY) {
        PAGE->delay++;
        return 0;
    }
    return 2;
}

int dismissMenuPageObjects(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        MenuPageObject *obj = &PAGE->objects[i];
        if (obj->flags & 2) {
            obj->frame = 25;
            obj->flags |= 32;
            playGameSample(101);
        }
    }
    return 2;
}

int waitMenuPageObjects(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        MenuPageObject *obj = &PAGE->objects[i];
        if (obj->flags & 32)
            return 0;
    }
    return 1;
}

int selectMenuPageObject(void)
{
    MenuPageObject *obj;
    MenuPageItem *item;

    PAGE->flags &= ~2;
    obj = &PAGE->objects[PAGE->selectedObject];
    obj->flags |= 0x42;
    obj->frame = 0;
    obj->x = obj->y = 0;
    item = &PAGE->items[obj->itemIndex];
    PAGE->x = item->x;
    PAGE->y = 0;
    PAGE->z = item->z;
    return 2;
}

static const char menuMissionFormat[] __attribute__((aligned(4))) = ": %s";
#ifdef REGION_USA
extern char menuUnitTypeLabel[];
INCLUDE_RODATA(INTL_OVL2_ASM "/menu_page1_steps", menuUnitTypeLabel);
#endif
static const char menuCoordinatesFormat[] __attribute__((aligned(4))) = "(%4d,%4d)";
#ifdef REGION_USA
extern char menuCoordinatesLabel[];
INCLUDE_RODATA(INTL_OVL2_ASM "/menu_page1_steps", menuCoordinatesLabel);
#endif

int inspectMenuPageObject(void)
{
    char buf[80];
    short x, z;
    char *text;

    text = menuLanguageText(9, menuFrame->f200B4);
#ifdef REGION_USA
    menuFrame->packet = drawMenuText(16, text, menuFrame->ot, menuFrame->packet, 26, 320, 0x808080);
#else
    menuFrame->packet = drawMenuText(16, text, menuFrame->ot, menuFrame->packet, 25, 320, 0x808080);
#endif
    sprintf(buf, menuMissionFormat, menuMissions.data.rows[DISPLAY->missionSlot].name);
#ifdef REGION_USA
    menuFrame->packet = drawMenuText(16, buf, menuFrame->ot, menuFrame->packet, 85, 320, 0x808080);
    menuFrame->packet = drawMenuText(16, menuUnitTypeLabel, menuFrame->ot, menuFrame->packet, 35, 340, 0x808080);
    menuFrame->packet = drawMenuText(16, (char *)menuFrame->briefingUnitNames[PAGE->selectedObject], menuFrame->ot,
                                     menuFrame->packet, 92, 340, 0x808080);
#else
    menuFrame->packet = drawMenuText(16, buf, menuFrame->ot, menuFrame->packet, 115, 320, 0x808080);
    {
        s32 **names = menuFrame->briefingUnitNames;
        menuFrame->packet = drawMenuText(16, (char *)names[PAGE->selectedObject], menuFrame->ot,
                                         menuFrame->packet, 25, 340, 0x808080);
    }
#endif
    x = PAGE->x / 128 + 128;
    z = PAGE->z / 128 + 128;
    sprintf(buf, menuCoordinatesFormat, x, z);
    encodeMenuSpaces(buf);
#ifdef REGION_USA
    menuFrame->packet = drawMenuText(16, menuCoordinatesLabel, menuFrame->ot, menuFrame->packet, 25, 360, 0x808080);
    menuFrame->packet = drawMenuText(16, buf, menuFrame->ot, menuFrame->packet, 91, 360, 0x808080);
#else
    menuFrame->packet = drawMenuText(16, buf, menuFrame->ot, menuFrame->packet, 25, 360, 0x808080);
#endif
    if (DISPLAY->input.pressed & 0x20) {
        PAGE->flags |= 4;
        playGameSample(59);
        return 16;
    } else if (DISPLAY->input.pressed & 0x10) {
        playGameSample(60);
        return 16;
    } else if (DISPLAY->input.pressed & 8) {
        /* GCC combines the two calls but keeps the separate input tests. */
        focusMenuPageItem(cycleMenuPageObject(DISPLAY->input.pressed)->itemIndex);
        playGameSample(61);
    } else if (DISPLAY->input.pressed & 4) {
        focusMenuPageItem(cycleMenuPageObject(DISPLAY->input.pressed)->itemIndex);
        playGameSample(61);
    }
    return 0;
}

int closeMenuPagePanels(void)
{
    int t, top, bottom;

    if (PAGE->panelFrame > 0) {
        t = 25 - PAGE->panelFrame;
        top = -t * t;
        bottom = t * t;
        setMenuDrawOffset(3, 0, top);
        setMenuDrawOffset(2, 0, bottom);
        PAGE->topOffset = top;
        PAGE->bottomOffset = bottom;
        PAGE->panelFrame--;
        return 0;
    }
    if (PAGE->flags & 4)
        return 8;
    return 4;
}

int startMenuPageExit(void)
{
    int i;

    PAGE->panelFrame = 25;
    playGameSample(91);
    for (i = 0; i < 8; i++) {
        if (PAGE->objects[i].flags & 2)
            PAGE->objects[i].flags |= 32;
    }
    return 2;
}

int finishMenuPageExit(void)
{
    int t, top, bottom;

    if (PAGE->panelFrame > 0) {
        t = 25 - PAGE->panelFrame;
        top = -t * t;
        bottom = t * t;
        PAGE->topOffset = top;
        PAGE->bottomOffset = bottom;
        setMenuDrawOffset(3, 0, top);
        setMenuDrawOffset(2, 0, bottom);
        PAGE->panelFrame--;
        return 0;
    }
    if (PAGE->flags & 4)
        return 8;
    return 4;
}

typedef int (*MenuPageStep)(void);

MenuPageStep menuPageOpening[4] = {
    resetMenuPageView, openMenuPagePanels, advanceMenuPageReveal, zoomMenuPageView,
};
MenuPageStep menuPageTimeline[4] = {
    runMenuPageTimeline, waitMenuPageTimeline, dismissMenuPageObjects, waitMenuPageObjects,
};
MenuPageStep menuPageInspection[3] = {
    selectMenuPageObject, inspectMenuPageObject, closeMenuPagePanels,
};
MenuPageStep menuPageExit[2] = {startMenuPageExit, finishMenuPageExit};
MenuPageStep *menuPage1Handlers[4] = {
    menuPageOpening, menuPageTimeline, menuPageInspection, menuPageExit,
};
