#include "types.h"

/* Five profiles share four menu pages. Button 20 in the menu means unbound. */
u8 controlToMenu[24] = {
    13, 12, 17, 19, 16, 8, 9, 10,
    11, 18, 14, 15, 0, 1, 2, 3,
    6, 7, 4, 5, 20, 0, 0, 0,
};
u8 profileToMenu[8] = {
    2, 0, 0, 3, 1, 0, 0, 0,
};
u8 menuToControl[24] = {
    23, 24, 25, 26, 29, 30, 27, 28,
    16, 17, 18, 19, 12, 11, 21, 22,
    15, 13, 20, 14, 31, 0, 0, 0,
};
s16 controlMasks[16] = {
    0x100, 0x400, 0x10, 0x20, 0x80, 0x40, 0x2, 0x200,
    0x800, 0x1000, -32768, 0x2000, 0x4000, 0x4, 0x1, 0x0,
};
s16 axisOrder[4] = {
    2, 3, 0, 1,
};
