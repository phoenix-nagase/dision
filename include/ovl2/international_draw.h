#ifndef INTERNATIONAL_DRAW_H
#define INTERNATIONAL_DRAW_H

#include "types.h"
#include "psyq/libgpu.h"

typedef struct { s16 index, mode, originX, originY, start, middle, end, value; } MenuEntry16;
typedef struct { s16 index, originX, originY, angle; } MenuEntry8;
typedef struct {
    int flags;
    u_long *packet, *ot, *cursor;
    u_long tables[2][16];
    int bufferIndex, f94;
    CVECTOR colors[128];
    struct { short x, y; } offsets[32];
    MenuEntry16 entries[16];
    MenuEntry8 smallEntries[16];
    int activeEntry, activeSmallEntry, selection;
    u8 values[128];
    s32 **list;
} MenuDrawState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuDrawState) == 0x528, "draw state allocation");
_Static_assert(__builtin_offsetof(MenuDrawState, selection) == 0x4A0, "draw list selection");
#endif

extern MenuDrawState *menuDrawState;

typedef struct { short x, y, w, h; } MenuDrawRect;

/* A command starts with a word opcode. Lengths count words including the opcode. */
typedef union {
    int word;
    short halves[2];
    u8 bytes[4];
} MenuOperand;
typedef struct {
    int opcode;
    MenuOperand args[0]; /* GCC 2.8.1 trailing array. */
} MenuCommand;

typedef struct {
    int flags;
    short x, y, savedX, savedY;
    union {
        int pair;
        struct { short index, expected; } match;
    } condition;
    int value, color, offset, blend;
    short extra;
    char pad22[6];
    MenuEntry16 entry;
    MenuDrawRect rect;
    CVECTOR rgb;
    u8 lengths[28], conditional[28];
} MenuDrawScript;

extern MenuDrawScript *menuDrawScript;
extern void runMenuDrawCommands(int);

extern int clipMenuRectangle(MenuDrawRect *, MenuEntry16 *);
extern int placeMenuQuad(POLY_FT4 *, MenuDrawRect *, MenuEntry8 *, int);

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuDrawScript) == 0x7C, "draw scratchpad layout");
_Static_assert(__builtin_offsetof(MenuDrawScript, entry) == 0x28, "draw entry snapshot");
_Static_assert(__builtin_offsetof(MenuDrawScript, lengths) == 0x44, "draw command lengths");
#endif
#endif
