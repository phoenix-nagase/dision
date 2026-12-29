#ifndef INTERNATIONAL_MENU_FONTS_H
#define INTERNATIONAL_MENU_FONTS_H

#include "types.h"

typedef struct {
    u8 u, v, width;
    s8 y;
} MenuGlyph;

typedef struct {
    u8 u, v, width, height;
    s8 lineHeight;
    u16 tpage, clut;
    MenuGlyph *glyphs;
} MenuFont;

extern MenuFont menuFonts[25];
extern u8 menuGlyphIds[256];

/* The shorter European credits records omit the line height. */
typedef struct {
    u8 u, v, width, height;
    u16 tpage, clut;
    MenuGlyph *glyphs;
} CreditsFont;

extern CreditsFont creditsFaces[24];
extern u8 creditsGlyphIds[256];

#endif
