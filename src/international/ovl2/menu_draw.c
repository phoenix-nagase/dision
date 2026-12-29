#include "common.h"
#include "ovl2/variables.h"
#include "ace3/resident.h"
#include "ace3/offset_list.h"

typedef struct { s16 index, f2, f4, f6, f8, fA, fC, fE; } MenuEntry16;
typedef struct { s16 index, f2, f4, f6; } MenuEntry8;
typedef struct {
    int flags;
    u_long *packet, *ot, *cursor;
    u_long tables[2][16];
    int bufferIndex, f94;
    CVECTOR colors[128];
    struct { short x, y; } offsets[32];
    MenuEntry16 entries[16];
    MenuEntry8 smallEntries[16];
    int f498, f49C, selection;
    u8 values[128];
    s32 **list;
} MenuDrawState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuDrawState) == 0x528, "draw state allocation");
_Static_assert(__builtin_offsetof(MenuDrawState, selection) == 0x4A0, "draw list selection");
#endif

extern MenuDrawState *menuDrawState;

void setMenuDrawValue(int i, int value)
{
    menuDrawState->values[i] = value;
}

void setMenuDrawColor(int i, int r, int g, int b)
{
    menuDrawState->colors[i].r = r;
    menuDrawState->colors[i].g = g;
    menuDrawState->colors[i].b = b;
}

#ifdef REGION_EUR
#define COLOR_PERIOD 50
#else
#define COLOR_PERIOD 60
#endif

void pulseMenuDrawColor(int i, CVECTOR *a, CVECTOR *b)
{
    int t = ((GameDisplayState *)gameDisplayState)->vsyncTick;

    t = __builtin_abs((t % COLOR_PERIOD) - COLOR_PERIOD / 2);
    menuDrawState->colors[i].r = a->r + (b->r - a->r) * t / (COLOR_PERIOD / 2);
    menuDrawState->colors[i].g = a->g + (b->g - a->g) * t / (COLOR_PERIOD / 2);
    menuDrawState->colors[i].b = a->b + (b->b - a->b) * t / (COLOR_PERIOD / 2);
}

void setMenuDrawOffset(int i, int x, int y)
{
    menuDrawState->offsets[i].x = x;
    menuDrawState->offsets[i].y = y;
}

void getMenuDrawOffset(int i, short *x, short *y)
{
    *x = menuDrawState->offsets[i].x;
    *y = menuDrawState->offsets[i].y;
}

void setMenuEntryValue(int i, int value)
{
    menuDrawState->entries[i].fE = value;
}

void setSmallMenuEntryValue(int i, int value)
{
    menuDrawState->smallEntries[i].f6 = value;
}

void selectMenuDrawList(int index)
{
    menuDrawState->selection = index;
}

void initMenuDrawState(void)
{
    int i;

    menuDrawState = allocResidentBytes(sizeof(MenuDrawState));
    menuDrawState->bufferIndex = 0;
    menuDrawState->flags = 0;
    for (i = 0; i < 128; i++)
        menuDrawState->values[i] = 0;
    for (i = 0; i < 128; i++)
        menuDrawState->colors[i].r = menuDrawState->colors[i].g =
            menuDrawState->colors[i].b = 128;
    for (i = 0; i < 32; i++)
        menuDrawState->offsets[i].x = menuDrawState->offsets[i].y = 0;
    menuDrawState->f498 = 0;
    for (i = 0; i < 16; i++) {
        menuDrawState->entries[i].index = i;
        menuDrawState->entries[i].f2 =
            menuDrawState->entries[i].f4 = menuDrawState->entries[i].f6 =
            menuDrawState->entries[i].f8 = menuDrawState->entries[i].fA =
            menuDrawState->entries[i].fC = menuDrawState->entries[i].fE = 0;
    }
    menuDrawState->f49C = 0;
    for (i = 0; i < 16; i++) {
        menuDrawState->smallEntries[i].index = i;
        menuDrawState->smallEntries[i].f2 = menuDrawState->smallEntries[i].f4 =
            menuDrawState->smallEntries[i].f6 = 0;
    }
}

void bindMenuDrawList(void *list)
{
    if (!list) {
        menuDrawState->list = 0;
        menuDrawState->flags &= ~1;
    } else {
        menuDrawState->list = relocateOffsetList(list);
        menuDrawState->flags |= 1;
    }
}

void linkMenuDrawTable(u_long *parent)
{
    menuDrawState->bufferIndex = ((GameDisplayState *)gameDisplayState)->displayBufferIndex;
    menuDrawState->ot = menuDrawState->tables[menuDrawState->bufferIndex];
    ClearOTagR(menuDrawState->ot, 16);
    setaddr(menuDrawState->ot, getaddr(parent));
    setaddr(parent, &menuDrawState->ot[15]);
}

u_long *getMenuDrawTable(void)
{
    return menuDrawState->ot;
}
