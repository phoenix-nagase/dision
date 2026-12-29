#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/international_menu_page1.h"

extern const RECT menuMapFullArea;
#define PAGE menuPage1

/* The ordering table runs in reverse. Clip the map first and restore
 * the full drawing area after the markers. */
int drawMenuMapInset(int packet, u_long *ot)
{
    RECT full = menuMapFullArea;
    RECT clip;
    DR_AREA *area, *last;
    TILE *tile;
    POLY_FT4 *quad;
    short x;
    int y, tx, ty;
    int i;
    /* GCC holds the horizontal bias across the marker loop. */
    int centerX = 128, centerY;

    area = (DR_AREA *)packet;
    packet += sizeof(*area);
    SetDrawArea(area, &full);
    addPrim(ot, area);
    x = PAGE->x / 128 + 128;
    y = -PAGE->z / 128 + 128;
    for (i = 0; i < 32; i++) {
        MenuPageItem *item;

        centerY = 128;
        item = &PAGE->items[i];

        if (!(item->flags & 1) || item->icon == 9 || item->icon >= 11)
            continue;
        tx = (item->x / 128 - (x - centerX)) / 2;
        ty = -item->z / 128 - (y - centerY);
        tile = (TILE *)packet;
        packet += sizeof(*tile);
        setTile(tile);
        tile->x0 = tx + 275;
        tile->y0 = ty + (short)(PAGE->bottomOffset + 164);
        tile->w = 3;
        tile->h = 6;
        switch (item->icon) {
        case 0: case 1: case 10:
            tile->r0 = 56;
            tile->g0 = 96;
            tile->b0 = 200;
            break;
        case 2: case 3:
            tile->r0 = 255;
            tile->g0 = 255;
            tile->b0 = 255;
            break;
        case 4: case 5:
            tile->r0 = 232;
            tile->g0 = 208;
            tile->b0 = 104;
            break;
        case 6: case 7:
            tile->r0 = 240;
            tile->g0 = 80;
            tile->b0 = 104;
            break;
        case 8:
            tile->r0 = 144;
            tile->g0 = 208;
            tile->b0 = 208;
            break;
        }
        addPrim(ot, tile);
    }

    quad = (POLY_FT4 *)packet;
    packet += sizeof(*quad);
    setPolyFT4(quad);
    quad->r0 = 128;
    quad->g0 = 128;
    quad->b0 = 128;
    setXY4(quad, 275 - x / 2, (short)(PAGE->bottomOffset + 164) - y, 403 - x / 2, (short)(PAGE->bottomOffset + 164) - y,
                 275 - x / 2, PAGE->bottomOffset - y + 420, 403 - x / 2, PAGE->bottomOffset - y + 420);
    setUV4(quad, 0, 0, 128, 0, 0, 128, 128, 128);
    quad->tpage = 5;
    quad->clut = 0x5714;
    /* The low 24 bits link packets. A word store keeps the page reload
     * after the link update with GCC 2.8.1. */
    setaddr(quad, getaddr(ot));
    *ot = (*ot & 0xFF000000) | ((u_long)quad & 0xFFFFFF);

    last = (DR_AREA *)packet;
    packet += sizeof(*last);
    {
        RECT bounds;
        MenuPage1 *page = PAGE;

        bounds.x = 243;
        bounds.y = page->bottomOffset + 100;
        bounds.w = 64;
        bounds.h = 128;
        clip = bounds;
    }
    SetDrawArea(last, &clip);
    addPrim(ot, last);
    return packet;
}
