#ifndef OVL2_INTERNATIONAL_PAGES_H
#define OVL2_INTERNATIONAL_PAGES_H

#include "types.h"
#include "psyq/libgpu.h"

typedef struct {
    int step, mode, reveal, slide;
    short count, index;
    u8 aircraft[8];
    RECT area;
    char *name, *detail;
} MenuPage12;

typedef struct {
    short phase, step, selection, slide, flags;
} MenuPage10;

typedef struct {
    short phase, step;
    int loadStep, difficulty, flags, slide;
} MenuDifficultyPage;

typedef struct {
    short phase, step;
    u8 missions[36];
    int count, index, flags, flash;
} MenuPage5;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuPage12) == 0x2C, "reward state");
_Static_assert(sizeof(MenuPage10) == 10, "grid state");
_Static_assert(sizeof(MenuDifficultyPage) == 20, "difficulty state");
_Static_assert(sizeof(MenuPage5) == 56, "mission list state");
#endif

#endif
