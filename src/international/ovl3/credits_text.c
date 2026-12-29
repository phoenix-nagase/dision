#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/string.h"

typedef struct {
    u8 u, v, width;
    s8 dy;
} CreditsGlyph;

typedef struct {
    u8 u, v, width, height;
    u16 tpage, clut;
    CreditsGlyph *glyphs;
} CreditsFont;

extern CreditsFont creditsFaces[];
extern u8 creditsGlyphIds[];

u_long *drawMenuText(int font, char *text, u_long *ot, u_long *packet, int left, int top, int color)
{
    int i;
    int x = left, y = top;
    int count;
    CreditsFont *face = &creditsFaces[font];
    SPRT *sprite = (SPRT *)packet;
    DR_TPAGE *page;
    int c, id;
    int u, v, width, dy;
    CreditsGlyph *glyph;
    u8 lineFeed;

    count = strlen(text);
    /* With a byte assigned after strlen, PSX GCC uses t7 for LF and adds 10 to the sprite base directly. */
    lineFeed = '\n';
    for (i = 0; i < count; i++) {
        c = (unsigned char)*text++;
        if (c == lineFeed) {
            x = left;
            y += 1 + face->height;
            continue;
        }
        if (c == '\r')
            continue;

        id = creditsGlyphIds[c];
        glyph = &face->glyphs[id];
        u = face->u + glyph->u;
        v = face->v + glyph->v;
        width = glyph->width;
        dy = glyph->dy;
        *(u_long *)&sprite->r0 = color | 0x66000000;
        *(u_long *)&sprite->u0 = u | (v << 8) | ((u_long)face->clut << 16);

        /* The fixed-size sprites still advance by the glyph width plus one. */
        if ((font == 15 || font == 16) && (c >= 1 && c <= 6))
            *(u_long *)&sprite->w = (20 << 16) | 12;
        else
            *(u_long *)&sprite->w = width | (face->height << 16);

        sprite->x0 = x;
        sprite->y0 = y + dy;
        sprite->tag = *ot | 0x04000000;
        *ot = (u_long)sprite << 8 >> 8;
        sprite++;
        x += width + 1;
    }

    page = (DR_TPAGE *)sprite;
    setlen(page, 1);
    page->code[0] = 0xE1000000 | (face->tpage & 0x9FF);
    addPrim(ot, page);
    /* Returning through packet keeps the PSX y0 cursor in a3 and the tag base in s1. */
    packet = (u_long *)(page + 1);
    return packet;
}
