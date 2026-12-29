#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

#define DISPLAY ((GameDisplayState *)gameDisplayState)
#define PAGE menuResultPage

int drawMenuResultMarkers(int packet, u_long *ot)
{
    int sample = PAGE->seconds / 4;
    int i;
    short cx, cy, x, y;
    CVECTOR color __attribute__((aligned(4)));
    DR_MODE *mode;

    if (sample >= DISPLAY->replay.samples)
        sample = DISPLAY->replay.samples;
    if (sample < 0)
        sample = 0;
    cx = menuResultReplay->path[sample][0];
    cy = 255 - menuResultReplay->path[sample][1];
    for (i = 0; i < 64; i++) {
        MenuResultMarker *marker = &PAGE->markers[i];

        if (!marker->active)
            break;
        x = marker->x - cx + 83;
        y = (255 - marker->y - cy) * 2 + 192;

        mode = (DR_MODE *)packet;
        packet += sizeof(DR_MODE);
        SetDrawMode(mode, 0, 0, 0, 0);
        addPrim(ot, mode);

        /* recordDebriefEvent supplies colors 0 through 4. */
        if (marker->color == 0)
            *(u32 *)&color = 0xFFFFFF;
        if (marker->color == 1)
            *(u32 *)&color = 0xFF0000;
        if (marker->color == 2)
            *(u32 *)&color = 0;
        if (marker->color == 3)
            *(u32 *)&color = 0x00FFFF;
        if (marker->color == 4)
            *(u32 *)&color = 0x0000FF;
        packet = drawMenuLine(packet, ot, x - 3, y - 8, x + 5, y + 8, 1, (u8 *)&color);
        packet = drawMenuLine(packet, ot, x - 5, y - 8, x + 3, y + 8, 1, (u8 *)&color);
        packet = drawMenuLine(packet, ot, x - 3, y + 8, x + 5, y - 8, 1, (u8 *)&color);
        packet = drawMenuLine(packet, ot, x - 5, y + 8, x + 3, y - 8, 1, (u8 *)&color);

        /* Double the packed RGB word, including carries between channels. */
        *(u32 *)&color = (color.r << 1) | (color.g << 9) | (color.b << 17);
        packet = drawMenuLine(packet, ot, x - 4, y - 8, x + 4, y + 8, 1, (u8 *)&color);
        packet = drawMenuLine(packet, ot, x - 4, y + 8, x + 4, y - 8, 1, (u8 *)&color);

        mode = (DR_MODE *)packet;
        packet += sizeof(DR_MODE);
        SetDrawMode(mode, 0, 0, 0, 0);
        addPrim(ot, mode);
    }
    return packet;
}

int drawMenuResultTrail(int packet, u_long *ot)
{
    u8 pad[8]; /* FAKE(pad): untouched bytes between outgoing arguments and saved registers on both discs */
    int sample = PAGE->seconds / 4;
    int i;
    int cx, cy;
    DR_MODE *mode;

    if (sample >= DISPLAY->replay.samples)
        sample = DISPLAY->replay.samples;
    if (sample < 0)
        sample = 0;
    cx = menuResultReplay->path[sample][0];
    cy = menuResultReplay->path[sample][1];
    for (i = 0; i < 40; i++) {
        int k = sample - i;

        if (k > 0 && k < menuResultReplay->samples) {
            short hi = 128 - 2 * i, lo = 128 - 2 * (i + 1);
            int x0 = menuResultReplay->path[k][0];
            int y0 = menuResultReplay->path[k][1];
            int x1 = menuResultReplay->path[k - 1][0];
            int y1 = menuResultReplay->path[k - 1][1];
            LINE_G2 *line = (LINE_G2 *)packet;

            packet += sizeof(LINE_G2);
            setLineG2(line);
            setSemiTrans(line, 1);
            line->r0 = hi;
            line->g0 = hi;
            line->b0 = hi;
            line->r1 = lo;
            line->g1 = lo;
            line->b1 = lo;
            line->x0 = x0 - cx + 83;
            line->y0 = (cy - y0) * 2 + 192;
            line->x1 = x1 - cx + 83;
            line->y1 = (cy - y1) * 2 + 192;
            addPrim(ot, line);
        }
    }
    mode = (DR_MODE *)packet;
    packet += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 32, 0);
    addPrim(ot, mode);
    return packet;
}

int drawMenuResultMap(int packet, u_long *ot)
{
    int sample = PAGE->seconds / 4;
    int x, y;
    POLY_FT4 *map;

    if (sample >= DISPLAY->replay.samples)
        sample = DISPLAY->replay.samples;
    if (sample < 0)
        sample = 0;
    x = menuResultReplay->path[sample][0];
    y = (255 - menuResultReplay->path[sample][1]) * 2;
    map = (POLY_FT4 *)packet;
    packet += sizeof(POLY_FT4);
    setPolyFT4(map);
    map->u0 = 0;
    map->v0 = 0;
    map->u1 = 128;
    map->v1 = 0;
    map->u2 = 0;
    map->v2 = 64;
    map->u3 = 128;
    map->v3 = 64;
    map->tpage = 31;
    map->clut = 24636;
    map->r0 = 128;
    map->g0 = 128;
    map->b0 = 128;
    setXY4(map, 84 - x, 190 - y, 340 - x, 190 - y,
           84 - x, 446 - y, 340 - x, 446 - y);
    addPrim(ot, map);
    map = (POLY_FT4 *)packet;
    packet += sizeof(POLY_FT4);
    setPolyFT4(map);
    map->u0 = 0;
    map->v0 = 64;
    map->u1 = 128;
    map->v1 = 64;
    map->u2 = 0;
    map->v2 = 128;
    map->u3 = 128;
    map->v3 = 128;
    map->tpage = 31;
    map->clut = 24636;
    map->r0 = 128;
    map->g0 = 128;
    map->b0 = 128;
    setXY4(map, 84 - x, 446 - y, 340 - x, 446 - y,
           84 - x, 702 - y, 340 - x, 702 - y);
    addPrim(ot, map);
    return packet;
}
