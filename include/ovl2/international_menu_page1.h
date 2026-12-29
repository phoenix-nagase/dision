#ifndef INTERNATIONAL_MENU_PAGE1_H
#define INTERNATIONAL_MENU_PAGE1_H

#include "types.h"

typedef struct {
    short time;
    u8 opcode, args[13];
} MenuPageCommand;

typedef struct {
    int flags;
    u8 f4, f5;
    short f6, f8, fA;
} MenuPageObject;

typedef struct {
    int flags;
    short f4, f6, f8, fA;
    char padC[0x12];
    short f1E, f20, f22;
} MenuPageItem;

typedef struct {
    int flags;
    short phase, step;
    int f8;
    MenuPageCommand *command;
    u_long *ot;
    int f14;
    short f18, f1A;
    MenuPageItem items[32];
    int f49C;
    int f4A0;
    MenuPageObject objects[8];
    int f504;
    char pad508[12];
    int f514;
    int f518;
    char pad51C[16];
    int f52C;
    short f530, f532, f534;
    char pad536[0x548 - 0x536];
    int f548, lineCount, f550;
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
