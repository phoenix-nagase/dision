#include "common.h"
#include "ovl1/menu_draw.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

u8 menuGlyphWidths4[96] = {
    8, 15, 16, 15, 15, 16, 15, 15, 15, 15, 15, 6, 10, 6, 11, 15,
    12, 15, 15, 15, 15, 15, 13, 15, 15, 6, 6, 15, 15, 15, 16, 15,
    15, 14, 15, 15, 12, 12, 15, 15, 7, 11, 16, 12, 15, 15, 14, 15,
    15, 14, 15, 14, 14, 16, 15, 16, 14, 13, 9, 13, 9, 16, 12, 15,
    14, 14, 15, 14, 15, 10, 15, 15, 7, 9, 15, 7, 16, 14, 14, 14,
    14, 11, 14, 11, 15, 16, 16, 14, 14, 12, 15, 15, 15, 15, 15, 15,
};

u8 menuGlyphWidths3[96] = {
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 3, 5, 2, 7, 6,
    6, 6, 6, 6, 6, 6, 6, 5, 7, 3, 3, 7, 7, 7, 7, 7,
    6, 6, 6, 6, 5, 5, 5, 5, 5, 5, 6, 5, 7, 6, 6, 5,
    7, 6, 6, 6, 6, 6, 6, 6, 6, 6, 4, 6, 4, 7, 7, 7,
    6, 6, 6, 6, 6, 6, 5, 5, 5, 5, 6, 5, 6, 5, 6, 6,
    6, 5, 6, 6, 6, 6, 7, 6, 7, 7, 7, 7, 7, 7, 7, 7,
};

void func_800D8F34(void);
Ovl1Handler D_800DD8D0 = func_800D8F34;

u8 D_800DD8D4[60] = {
    3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 3, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
    2, 3, 2, 2, 2, 2, 1, 2, 2, 1, 1, 3,
};

extern Unk800DD910 D_800DDA70;
Unk800DD910 *D_800DD910 = &D_800DDA70;

s32 func_800DA504(void);
s32 func_800DA520(void);
s32 func_800DA694(void);
s32 func_800DA6B8(void);
s32 (*D_800DD914[4])(void) = {
    func_800DA504, func_800DA520, func_800DA694, func_800DA6B8,
};

s32 func_800DA9D4(void);
s32 func_800DA9DC(void);
s32 func_800DAC98(void);
s32 func_800DACD0(void);
s32 (*D_800DD924[4])(void) = {
    func_800DA9D4, func_800DA9DC, func_800DAC98, func_800DACD0,
};

MenuCommandHandler menuCommandHandlers[7] = {
    appendMenuTile, func_800DB024, func_800DB254, appendMenuTexturedQuad,
    appendMenuDrawArea, func_800DB910, appendMenuLine,
};

void func_800DC42C(void);
void func_800DC434(void);
void func_800DC5E4(void);
void drawKeyboardPage(void);
void func_800DC694(void);
void func_800DC69C(void);
void func_800DC6A4(void);
void func_800DC6AC(void);
void func_800DC6B4(void);
void func_800DC6BC(void);
Ovl1Handler menuPageCallbacks[32] = {
    func_800DC42C, func_800DC42C, func_800DC42C, func_800DC42C,
    func_800DC42C, func_800DC42C, func_800DC42C, func_800DC434,
    func_800DC42C, func_800DC42C, func_800DC5E4, drawKeyboardPage,
    func_800DC694, func_800DC69C, func_800DC6A4, func_800DC42C,
    func_800DC42C, func_800DC6AC, func_800DC6B4, func_800DC6BC,
    func_800DC42C, func_800DC42C, func_800DC42C, func_800DC42C,
    func_800DC42C, func_800DC42C, func_800DC42C, func_800DC42C,
    func_800DC42C, func_800DC42C, func_800DC42C, func_800DC42C,
};
