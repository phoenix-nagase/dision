#include "common.h"
#include "ovl2/variables.h"
#include "ace3/resident.h"
#include "ace3/offset_list.h"
#include "ovl2/international_draw.h"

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
    menuDrawState->entries[i].value = value;
}

void setSmallMenuEntryValue(int i, int value)
{
    menuDrawState->smallEntries[i].angle = value;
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
    menuDrawState->activeEntry = 0;
    for (i = 0; i < 16; i++) {
        menuDrawState->entries[i].index = i;
        menuDrawState->entries[i].mode =
            menuDrawState->entries[i].originX = menuDrawState->entries[i].originY =
            menuDrawState->entries[i].start = menuDrawState->entries[i].middle =
            menuDrawState->entries[i].end = menuDrawState->entries[i].value = 0;
    }
    menuDrawState->activeSmallEntry = 0;
    for (i = 0; i < 16; i++) {
        menuDrawState->smallEntries[i].index = i;
        menuDrawState->smallEntries[i].originX = menuDrawState->smallEntries[i].originY =
            menuDrawState->smallEntries[i].angle = 0;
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

extern int menuCommandLengths[28];
extern u8 menuCommandConditions[28];
#ifdef REGION_USA
#define TOP_Y (-1)
#else
#define TOP_Y (-2)
#endif

int drawMenuList(int packet)
{
    int i;
    TILE *tile;

    menuDrawScript = (MenuDrawScript *)0x1F800000;
    menuDrawState->packet = (u_long *)packet;
    menuDrawScript->flags = 0;
    menuDrawScript->y = 0;
    menuDrawScript->x = 0;
    menuDrawScript->condition.match.expected = 0;
    menuDrawScript->condition.match.index = 0;
    menuDrawScript->blend = -1;
    menuDrawScript->value = 0;
    menuDrawScript->color = 0;
    menuDrawScript->offset = 0;
    for (i = 0; i < 28; i++) {
        menuDrawScript->lengths[i] = menuCommandLengths[i];
        menuDrawScript->conditional[i] = menuCommandConditions[i];
    }
    menuDrawState->cursor = &menuDrawState->ot[1];
    runMenuDrawCommands(menuDrawState->selection);
    tile = (TILE *)menuDrawState->packet;
    menuDrawState->packet += sizeof(TILE) / sizeof(u_long);
    setTile(tile);
    tile->r0 = displayControl->clearR;
    tile->g0 = displayControl->clearG;
    tile->b0 = displayControl->clearB;
    tile->x0 = 0;
    tile->y0 = TOP_Y;
    tile->w = 320;
    tile->h = 4;
    addPrim(&menuDrawState->ot[15], tile);
    tile = (TILE *)menuDrawState->packet;
    menuDrawState->packet += sizeof(TILE) / sizeof(u_long);
    setTile(tile);
    tile->r0 = displayControl->clearR;
    tile->g0 = displayControl->clearG;
    tile->b0 = displayControl->clearB;
    tile->x0 = 0;
    tile->y0 = 511;
    tile->w = 320;
    tile->h = 4;
    addPrim(&menuDrawState->ot[15], tile);
    return (int)menuDrawState->packet;
}
