#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/international_menu.h"

int drawMenuLine(int packet, u_long *ot, int x0, int y0, int endX, int endY, int blend, u8 *color)
{
    /* The PSX caller passes words. Narrow here so the callee loads
     * their low halves from sp+16 and sp+20. */
    short x1 = endX, y1 = endY;
    LINE_F2 *line = (LINE_F2 *)packet;

    packet += sizeof(LINE_F2);
    setLineF2(line);
    setSemiTrans(line, blend);
    line->r0 = color[0];
    line->g0 = color[1];
    line->b0 = color[2];
    line->x0 = x0;
    line->y0 = y0;
    line->x1 = x1;
    line->y1 = y1;
    addPrim(ot, line);
    return packet;
}

int drawMenuTile(int packet, u_long *ot, int x, int y, int w, int h, int r, int g, int b)
{
    TILE *tile = (TILE *)packet;

    setTile(tile);
    tile->x0 = x;
    tile->y0 = y;
    tile->w = w;
    tile->h = h;
    tile->r0 = r;
    tile->g0 = g;
    tile->b0 = b;
    addPrim(ot, tile);
    return packet + sizeof(TILE);
}
