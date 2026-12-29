#ifndef INTERNATIONAL_MENU_PAGE1_H
#define INTERNATIONAL_MENU_PAGE1_H

#include "types.h"
#include "psyq/libgte.h"

typedef struct {
    short time;
    u8 opcode, index;
    union {
        short value;
        u8 bytes[2];
    } param;
    short x, y, z, angle, fE;
} MenuPageCommand;

typedef struct {
    int flags;
    u8 value, itemIndex;
    short frame, x, y;
} MenuPageObject;

typedef struct {
    int flags;
    short icon, command, remaining, duration;
    short speed, x, y, z, f14, pitch, yaw, roll, f1C;
    short screenX, screenY, f22;
} MenuPageItem;

typedef struct {
    int flags;
    short phase, step;
    int time;
    MenuPageCommand *command;
    u_long *ot;
    int panelFrame;
    short bottomOffset, topOffset;
    MenuPageItem items[32];
    int f49C;
    int objectCount;
    MenuPageObject objects[8];
    int selectedObject;
    int delay;
    short targetX, targetY, targetZ, f512;
    int targetTime;
    int moveFrames;
    int x, y, z, f528;
    int moveSpeed;
    short f530, heading, f534;
    short f536;
    int distance;
    short viewPitch, viewYaw;
    int viewFrame;
    short viewOffsetX, viewOffsetY;
    int lineFrame, lineCount, lineIndex;
    MATRIX view;
} MenuPage1;

extern MenuPage1 *menuPage1;

int stepMenuMapItems(void);
void drawMenuMapLine(MenuPageObject *);
void stepMenuMapObjects(void);
int stepMenuMapOrigin(void);
int drawMenuMap(int, u_long *);

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuPageCommand) == 16, "menu command stride");
_Static_assert(sizeof(MenuPageItem) == 36, "menu item stride");
_Static_assert(sizeof(MenuPageObject) == 12, "menu object stride");
_Static_assert(__builtin_offsetof(MenuPage1, objects) == 0x4A4, "menu objects");
_Static_assert(__builtin_offsetof(MenuPage1, lineCount) == 0x54C, "menu line count");
_Static_assert(__builtin_offsetof(MenuPage1, view) == 0x554, "briefing view");
_Static_assert(sizeof(MenuPage1) == 0x574, "briefing state");
#endif
#endif
