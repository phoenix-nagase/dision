#include "common.h"
#include "ovl2/variables.h"
#include "ace3/packets.h"
#include "ovl2/international_draw.h"

#define SCRIPT menuDrawScript
#define DRAW menuDrawState

void menuCmdEnd(MenuCommand *cmd)
{
}

void menuCmdTile(MenuCommand *cmd)
{
    MenuDrawScript *s = SCRIPT;
    MenuDrawRect *rect = &s->rect;
    CVECTOR *rgb = &s->rgb;
    MenuDrawRect *args = (MenuDrawRect *)cmd->args;

    short x = DRAW->offsets[s->offset].x + s->x;
    short y = DRAW->offsets[s->offset].y + s->y;
    MenuEntry16 *entry = &s->entry;

    *rgb = DRAW->colors[s->color];
    rect->x = args->x + x;
    rect->y = args->y + y;
    *(int *)&rect->w = *(int *)&args->w;
    *entry = DRAW->entries[DRAW->activeEntry];
    entry->originX += SCRIPT->savedX;
    entry->originY += SCRIPT->savedY;
    if (clipMenuRectangle(rect, entry) == 1) {
        TILE *tile = (TILE *)DRAW->packet;
        u_long *ot, tag;

        DRAW->packet += sizeof(TILE) / sizeof(u_long);
        *(u32 *)&tile->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
        setlen(tile, 3);
        setcode(tile, 0x60);
        if (SCRIPT->blend != -1)
            setcode(tile, 0x62);
        *(int *)&tile->x0 = *(int *)&rect->x;
        *(int *)&tile->w = *(int *)&rect->w;
        ot = DRAW->cursor;
        linkPacketChainBlock_l(ot, tile, tile, tag);
    }
}

void menuCmdSprite(MenuCommand *cmd)
{
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    SPRT *sprite;
    u_long *ot, tag;
    short *args;
    short x, y;

    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode && entry->end > entry->value)
        return;
    x = DRAW->offsets[SCRIPT->offset].x + SCRIPT->x;
    y = DRAW->offsets[SCRIPT->offset].y + SCRIPT->y;
    args = (short *)cmd->args;
    *rgb = DRAW->colors[SCRIPT->color];
    sprite = (SPRT *)DRAW->packet;
    DRAW->packet += sizeof(SPRT) / sizeof(u_long);
    *(u32 *)&sprite->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(sprite, 4);
    setcode(sprite, 0x64);
    if (SCRIPT->blend != -1)
        setcode(sprite, 0x66);
    *(u32 *)&sprite->x0 = ((args[0] + x) & 0xFFFF) | ((u32)(args[1] + y) << 16);
    *(u32 *)&sprite->w = (u16)args[2] | ((u32)args[3] << 16);
    if (args[9] == 0) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (short)((args[4] % 64) * 4);
    } else if (args[9] == 1) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (short)((args[4] % 64) * 2);
    } else if (args[9] == 2) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (args[4] % 64);
    }
    sprite->clut = args[8];
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, sprite, sprite, tag);
}

#define PACK_XY(x, y) (((u32)(y) << 16) | ((x) & 0xFFFF))
#define U ((short)(args[4] % 64) * scale)
#define V (args[5] % 256)
#define PACK_UV(u, v) (((u32)(v) << 8) | ((u) & 255))

void menuCmdQuad(MenuCommand *cmd)
{
    MenuDrawScript *s = SCRIPT;
    MenuDrawRect *rect = &s->rect;
    CVECTOR *rgb = &s->rgb;
    short x = DRAW->offsets[s->offset].x + s->x;
    short y = DRAW->offsets[s->offset].y + s->y;
    short *args = (short *)cmd->args;
    MenuEntry16 *entry = &s->entry;
    int scale = 4;
    int visible;
    POLY_FT4 *quad;
    u_long *ot, tag;

    *rgb = DRAW->colors[s->color];
    if (args[9] == 0)
        scale = 4;
    else if (args[9] == 1)
        scale = 2;
    else if (args[9] == 2)
        scale = 1;
    rect->x = args[0] + x;
    rect->y = args[1] + y;
    *(int *)&rect->w = *(int *)&args[2];
    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode) {
        entry->originX += SCRIPT->savedX;
        entry->originY += SCRIPT->savedY;
        visible = clipMenuRectangle(rect, entry);
    } else
        visible = 1;
    if (visible != 1)
        return;
    quad = (POLY_FT4 *)DRAW->packet;
    DRAW->packet += sizeof(POLY_FT4) / sizeof(u_long);
    *(u32 *)&quad->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(quad, 9);
    setcode(quad, 0x2C);
    if (SCRIPT->blend == -1)
        quad->tpage = getTPage(args[9], 0, args[4], args[5]);
    else {
        setcode(quad, 0x2E);
        quad->tpage = getTPage(args[9], SCRIPT->blend, args[4], args[5]);
    }
    quad->clut = args[8];
    if (!DRAW->activeSmallEntry) {
        *(u32 *)&quad->x0 = PACK_XY(rect->x, rect->y);
        *(u32 *)&quad->x1 = PACK_XY(rect->x + rect->w, rect->y);
        *(u32 *)&quad->x2 = PACK_XY(rect->x, rect->y + rect->h);
        *(u32 *)&quad->x3 = PACK_XY(rect->x + rect->w, rect->y + rect->h);
    } else {
        MenuEntry8 small = DRAW->smallEntries[DRAW->activeSmallEntry];
        small.originX += x;
        small.originY += y;
        placeMenuQuad(quad, rect, &small, DRAW->activeSmallEntry);
    }
    *(u16 *)&quad->u0 = PACK_UV(U, V);
    *(u16 *)&quad->u1 = PACK_UV(U + (args[6] * scale - 1), V);
    *(u16 *)&quad->u2 = PACK_UV(U, V - 1 + args[7]);
    *(u16 *)&quad->u3 = PACK_UV(U + (args[6] * scale - 1), V - 1 + args[7]);
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, quad, quad, tag);
}

#undef U
#undef V
#undef PACK_XY
#undef PACK_UV

void menuCmdDrawMode(MenuCommand *cmd)
{
    DR_MODE *mode = (DR_MODE *)DRAW->packet;
    u_long *ot, tag;

    DRAW->packet += sizeof(DR_MODE) / sizeof(u_long);
    SetDrawMode(mode, 0, 0, cmd->args[0].word, 0);
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, mode, mode, tag);
}

#ifdef REGION_USA
#define CLIP_HEIGHT 480
#else
#define CLIP_HEIGHT 511
#endif

void menuCmdArea(MenuCommand *cmd)
{
    RECT clip;
    short x = DRAW->offsets[SCRIPT->offset].x + SCRIPT->x;
    short y = DRAW->offsets[SCRIPT->offset].y + SCRIPT->y;
    RECT *src = (RECT *)cmd->args;
    DR_AREA *area;
    u_long *ot, tag;

    if (src->x == -1) {
        clip.y = clip.x = 0;
        clip.w = 320;
        clip.h = CLIP_HEIGHT;
    } else {
        if (src->x + x >= 320)
            return;
        if (src->x + x + src->w >= 320) {
            clip.x = src->x + x;
            clip.w = 320 - src->x - x;
        } else if (src->x + x < 0) {
            if (src->x + x + src->w < 0)
                return;
            clip.x = 0;
            clip.w = src->w + (src->x + x);
        } else {
            clip.x = src->x + x;
            clip.w = src->w;
        }
        if (src->y + y > CLIP_HEIGHT)
            return;
        /* Both discs use width when checking the bottom edge. */
        if (src->y + y + src->w > CLIP_HEIGHT) {
            clip.y = src->y + y;
            clip.h = CLIP_HEIGHT - src->y - y;
        } else if (src->y + y < 0) {
            if (src->y + y + src->h < 0)
                return;
            clip.y = 0;
            clip.h = src->h + (src->y + y);
        } else {
            clip.y = src->y + y;
            clip.h = src->h;
        }
    }
    area = (DR_AREA *)DRAW->packet;
    DRAW->packet += sizeof(DR_AREA) / sizeof(u_long);
    SetDrawArea(area, &clip);
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, area, area, tag);
}

#undef CLIP_HEIGHT

void menuCmdLine2(MenuCommand *cmd)
{
    short *points;
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    LINE_F2 *line;
    u_long *ot, tag;

    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode && entry->end > entry->value)
        return;
    points = (short *)cmd->args;
    *rgb = DRAW->colors[SCRIPT->color];
    line = (LINE_F2 *)DRAW->packet;
    DRAW->packet += sizeof(LINE_F2) / sizeof(u_long);
    *(u32 *)&line->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(line, 3);
    setcode(line, 0x40);
    if (SCRIPT->blend != -1)
        setcode(line, 0x42);
    line->x0 = points[0] + SCRIPT->x;
    line->y0 = points[1] + SCRIPT->y;
    line->x1 = points[2] + SCRIPT->x;
    line->y1 = points[3] + SCRIPT->y;
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, line, line, tag);
}

void menuCmdLine3(MenuCommand *cmd)
{
    short *points;
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    LINE_F3 *line;
    u_long *ot, tag;

    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode && entry->end > entry->value)
        return;
    points = (short *)cmd->args;
    *rgb = DRAW->colors[SCRIPT->color];
    line = (LINE_F3 *)DRAW->packet;
    DRAW->packet += sizeof(LINE_F3) / sizeof(u_long);
    *(u32 *)&line->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(line, 5);
    setcode(line, 0x48);
    line->pad = 0x55555555;

    if (SCRIPT->blend != -1)
        setSemiTrans(line, 1);
    line->x0 = points[0] + SCRIPT->x;
    line->y0 = points[1] + SCRIPT->y;
    line->x1 = points[2] + SCRIPT->x;
    line->y1 = points[3] + SCRIPT->y;
    line->x2 = points[4] + SCRIPT->x;
    line->y2 = points[5] + SCRIPT->y;
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, line, line, tag);
}

void menuCmdLine4(MenuCommand *cmd)
{
    short *points;
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    LINE_F4 *line;
    u_long *ot, tag;

    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode && entry->end > entry->value)
        return;
    points = (short *)cmd->args;
    *rgb = DRAW->colors[SCRIPT->color];
    line = (LINE_F4 *)DRAW->packet;
    DRAW->packet += sizeof(LINE_F4) / sizeof(u_long);
    *(u32 *)&line->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(line, 6);
    setcode(line, 0x4C);
    line->pad = 0x55555555;

    if (SCRIPT->blend != -1)
        setSemiTrans(line, 1);
    line->x0 = points[0] + SCRIPT->x;
    line->y0 = points[1] + SCRIPT->y;
    line->x1 = points[2] + SCRIPT->x;
    line->y1 = points[3] + SCRIPT->y;
    line->x2 = points[4] + SCRIPT->x;
    line->y2 = points[5] + SCRIPT->y;
    line->x3 = points[6] + SCRIPT->x;
    line->y3 = points[7] + SCRIPT->y;
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, line, line, tag);
}

void menuCmdSelectColor(MenuCommand *cmd)
{
    SCRIPT->color = cmd->args[0].word;
}

void menuCmdColor(MenuCommand *cmd)
{
    u8 *data = cmd->args[0].bytes;
    *(u32 *)&DRAW->colors[data[0]] = data[1] | (data[2] << 8) | (data[3] << 16);
}

void menuCmdBlend(MenuCommand *cmd)
{
    SCRIPT->blend = cmd->args[0].word;
}

void menuCmdOrderingTable(MenuCommand *cmd)
{
    DRAW->cursor = DRAW->ot + cmd->args[0].word;
}

void menuCmdCondition(MenuCommand *cmd)
{
    SCRIPT->condition.pair = cmd->args[0].word;
    SCRIPT->value = DRAW->values[SCRIPT->condition.match.index];
}

void menuCmdConditionIndex(MenuCommand *cmd)
{
    SCRIPT->condition.match.index = cmd->args[0].halves[0];
    SCRIPT->value = DRAW->values[SCRIPT->condition.match.index];
}

void menuCmdExpectedValue(MenuCommand *cmd)
{
    SCRIPT->condition.match.expected = cmd->args[0].word >> 16;
}

void menuCmdBeginRange(MenuCommand *cmd)
{
    SCRIPT->condition.match.expected = cmd->args[0].halves[0] - 1;
    DRAW->flags |= 8;
}

void menuCmdEndRange(MenuCommand *cmd)
{
    DRAW->flags &= ~8;
}

void menuCmdReadValue(MenuCommand *cmd)
{
    if (cmd->args[0].word == 1)
        SCRIPT->value = SCRIPT->condition.match.expected;
    else
        SCRIPT->value = DRAW->values[SCRIPT->condition.match.index];
}

void menuCmdSelectOffset(MenuCommand *cmd)
{
    SCRIPT->offset = cmd->args[0].word;
}

void menuCmdMove(MenuCommand *cmd)
{
    SCRIPT->x += cmd->args[0].halves[0];
    SCRIPT->y += cmd->args[0].halves[1];
}

void menuCmdEntry(MenuCommand *cmd)
{
    MenuEntry16 *src = (MenuEntry16 *)cmd->args;
    MenuEntry16 *dst = &DRAW->entries[src->index];

    dst->index = src->index;
    dst->mode = src->mode;
    dst->originX = src->originX;
    dst->originY = src->originY;
    dst->start = src->start;
    dst->middle = src->middle;
    dst->end = src->end;
}

void menuCmdSelectEntry(MenuCommand *cmd)
{
    DRAW->activeEntry = cmd->args[0].word;
    SCRIPT->savedY = 0;
    SCRIPT->savedX = 0;
}

void menuCmdSmallEntry(MenuCommand *cmd)
{
    MenuEntry8 *src = (MenuEntry8 *)cmd->args;
    DRAW->smallEntries[src->index] = *src;
}

void menuCmdSelectSmallEntry(MenuCommand *cmd)
{
    DRAW->activeSmallEntry = cmd->args[0].word;
}

void menuCmdSublist(MenuCommand *cmd)
{
    MenuEntry16 *entry = &DRAW->entries[DRAW->activeEntry];
    short *args = (short *)cmd->args;

    if (args[3] == 1) {
        if (SCRIPT->value != SCRIPT->condition.match.expected)
            return;
        if (DRAW->activeEntry && entry->value <= entry->start)
            return;
    }
#ifdef REGION_USA
    if (args[3] == 2 && DRAW->activeEntry && entry->value <= entry->start)
        return;
#endif
    SCRIPT->x += args[1];
    SCRIPT->y += args[2];
    if (!*(int *)&SCRIPT->savedX) {
        SCRIPT->savedX = SCRIPT->x;
        SCRIPT->savedY = SCRIPT->y;
    }
    runMenuDrawCommands(args[0]);
    SCRIPT->x -= args[1];
    SCRIPT->y -= args[2];
    SCRIPT->savedY = 0;
    SCRIPT->savedX = 0;
}

void menuCmdSpriteList(MenuCommand *cmd)
{
    int opaque = -1;
    int count = cmd->args[0].halves[0];
    short first = cmd->args[0].word >> 16;
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    int value, offset;
    short x, y;
    short *args;
    SPRT *sprite;
    DR_MODE *mode;
    u_long *ot, tag;

    /* Skip the entire table even when no sprite is selected. */
    s->extra = count * 6;
    value = s->value;
    offset = (value - first) * 6;
    if (value < first || value >= first + count)
        return;
    *entry = DRAW->entries[DRAW->activeEntry];
    if (entry->mode && entry->end > entry->value)
        return;
    x = DRAW->offsets[SCRIPT->offset].x + SCRIPT->x;
    y = DRAW->offsets[SCRIPT->offset].y + SCRIPT->y;
    args = (short *)((s32 *)cmd + offset) + 6;
    *rgb = DRAW->colors[SCRIPT->color];
    sprite = (SPRT *)DRAW->packet;
    DRAW->packet += sizeof(SPRT) / sizeof(u_long);
    *(u32 *)&sprite->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
    setlen(sprite, 4);
    setcode(sprite, 0x64);
    if (SCRIPT->blend != opaque)
        setcode(sprite, 0x66);
    *(u32 *)&sprite->x0 = ((args[0] + x) & 0xFFFF) | ((u32)(args[1] + y) << 16);
    *(u32 *)&sprite->w = (u16)args[2] | ((u32)args[3] << 16);
    if (args[9] == 0) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (short)((args[4] % 64) * 4);
    } else if (args[9] == 1) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (short)((args[4] % 64) * 2);
    } else if (args[9] == 2) {
        *(u16 *)&sprite->u0 = ((args[5] % 256) << 8) | (args[4] % 64);
    }
    sprite->clut = args[8];
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, sprite, sprite, tag);
    mode = (DR_MODE *)DRAW->packet;
    DRAW->packet += sizeof(DR_MODE) / sizeof(u_long);
    SetDrawMode(mode, 0, 0, getTPage(args[9], SCRIPT->blend, args[4], args[5]), 0);
    ot = DRAW->cursor;
    linkPacketChainBlock_l(ot, mode, mode, tag);
}

void menuCmdTileList(MenuCommand *cmd)
{
    int opaque = -1;
    int count = cmd->args[0].halves[0];
    short first = cmd->args[0].word >> 16;
    MenuDrawScript *s = SCRIPT;
    MenuEntry16 *entry = &s->entry;
    CVECTOR *rgb = &s->rgb;
    MenuDrawRect *rect = &s->rect;
    int value, offset;
    MenuDrawRect *args;
    short x, y;

    /* Each tile record starts with a word before its rectangle. */
    s->extra = count * 3;
    value = s->value;
    offset = (value - first) * 3;
    if (value < first || value >= first + count)
        return;
    args = (MenuDrawRect *)&cmd->args[2 + offset];
    x = DRAW->offsets[s->offset].x + s->x;
    y = DRAW->offsets[s->offset].y + s->y;
    *rgb = DRAW->colors[s->color];
    rect->x = args->x + x;
    rect->y = args->y + y;
    *(int *)&rect->w = *(int *)&args->w;
    *entry = DRAW->entries[DRAW->activeEntry];
    entry->originX += SCRIPT->savedX;
    entry->originY += SCRIPT->savedY;
    if (clipMenuRectangle(rect, entry) == 1) {
        TILE *tile = (TILE *)DRAW->packet;
        u_long *ot, tag;

        DRAW->packet += sizeof(TILE) / sizeof(u_long);
        *(u32 *)&tile->r0 = rgb->r | rgb->g << 8 | rgb->b << 16;
        setlen(tile, 3);
        setcode(tile, 0x60);
        if (SCRIPT->blend != opaque)
            setcode(tile, 0x62);
        *(int *)&tile->x0 = *(int *)&rect->x;
        *(int *)&tile->w = *(int *)&rect->w;
        ot = DRAW->cursor;
        linkPacketChainBlock_l(ot, tile, tile, tag);
    }
}

/* In opcode order. Lengths include the opcode and count words. */
int menuCommandLengths[28] = {
    0, 3, 2, 2, 2, 2, 2, 6, 2, 6, 2, 3, 2, 5,
    2, 3, 2, 3, 4, 5, 2, 2, 2, 3, 2, 1, 2, 2,
};

u8 menuCommandConditions[28] = {
    0, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0,
};

void (*menuCommands[28])(MenuCommand *) = {
    menuCmdEnd,
    menuCmdTile,
    menuCmdSelectColor,
    menuCmdColor,
    menuCmdBlend,
    menuCmdOrderingTable,
    menuCmdCondition,
    menuCmdSprite,
    menuCmdDrawMode,
    menuCmdQuad,
    menuCmdMove,
    menuCmdSublist,
    menuCmdSelectOffset,
    menuCmdEntry,
    menuCmdSelectEntry,
    menuCmdSmallEntry,
    menuCmdSelectSmallEntry,
    menuCmdLine2,
    menuCmdLine3,
    menuCmdLine4,
    menuCmdConditionIndex,
    menuCmdExpectedValue,
    menuCmdReadValue,
    menuCmdArea,
    menuCmdBeginRange,
    menuCmdEndRange,
    menuCmdSpriteList,
    menuCmdTileList,
};

void runMenuDrawCommands(int index)
{
    s32 *command;

    if (DRAW->flags & 1) {
        command = DRAW->list[index];
        for (;;) {
            if (SCRIPT->conditional[*command] && SCRIPT->value != SCRIPT->condition.match.expected) {
                command += SCRIPT->lengths[*command];
                continue;
            }
            SCRIPT->extra = 0;
            if (!*command)
                break;
            menuCommands[*command]((MenuCommand *)command);
            command += SCRIPT->lengths[*command] + SCRIPT->extra;
        }
    }
}
