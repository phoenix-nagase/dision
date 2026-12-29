#include "common.h"
#include "psyq/string.h"

typedef struct { u8 u, v, width; s8 dy; } CreditGlyph;
typedef struct { CreditGlyph glyphs[364]; } CreditFont;
typedef struct { u8 index[256]; } CreditMap;

extern CreditFont creditsFont;
extern CreditMap creditsMap;

#ifdef REGION_USA
#define CREDITS_FONT 21
#else
#define CREDITS_FONT 20
#endif

/* Retail copies both tables to the stack, even though only the widths are read. */
int measureCreditsText(int font, char *text)
{
    CreditFont metrics = creditsFont;
    int width = 0;
    int n = strlen(text);
    CreditMap map = creditsMap;
    CreditGlyph *glyphs;
    int i;

    if (font == CREDITS_FONT)
        glyphs = metrics.glyphs;
    else if (font == CREDITS_FONT + 1)
        glyphs = metrics.glyphs;
    else
        glyphs = 0;
    for (i = 0; i < n; i++) {
        width += glyphs[map.index[(u8)*text++]].width;
    }
    return width;
}
