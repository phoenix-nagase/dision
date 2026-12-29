#ifndef INTERNATIONAL_MENU_PAGE1_H
#define INTERNATIONAL_MENU_PAGE1_H

#include "types.h"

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
    short f6, f8, fA;
} MenuPageObject;

typedef struct {
    int flags;
    short f4, f6, f8, fA;
    short speed, x, y, z, f14, pitch, yaw, roll, f1C;
    short f1E, f20, f22;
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
    int f514;
    int moveFrames;
    int x, y, z, f528;
    int moveSpeed;
    short f530, heading, f534;
    short f536;
    int distance;
    short f53C, f53E;
    int viewFrame;
    short f544, f546;
    int lineFrame, lineCount, lineIndex;
} MenuPage1;

extern MenuPage1 *menuPage1;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuPageCommand) == 16, "menu command stride");
_Static_assert(sizeof(MenuPageItem) == 36, "menu item stride");
_Static_assert(sizeof(MenuPageObject) == 12, "menu object stride");
_Static_assert(__builtin_offsetof(MenuPage1, objects) == 0x4A4, "menu objects");
_Static_assert(__builtin_offsetof(MenuPage1, lineCount) == 0x54C, "menu line count");
#endif
#endif
