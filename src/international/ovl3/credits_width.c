#include "common.h"
#include "psyq/string.h"

typedef struct { u8 u, v, width; s8 dy; } CreditGlyph;
typedef struct { CreditGlyph glyphs[2][182]; } CreditFont;
typedef struct { u8 index[256]; } CreditMap;

/* Each face occupies four rows of 17 cells in the 4-bit atlas. The
 * stored U coordinate rounds each 15-pixel cell down to an even texel.
 * The two spaces share the last cell of the first face. */
#define GLYPH(cell, w, dy) {(((cell) % 17) * 15) & ~1, ((cell) / 17) * 22, w, dy}
#define UPPER(c, w, dy) [(c) - ' '] = GLYPH(BASE + 27 + ((c) - 'A'), w, dy)
#define LOWER(c, w) [64 + ((c) - 'a')] = GLYPH(BASE + ((c) - 'a'), w, 0)

const CreditFont creditsFont = {{
#define BASE 0
    {
        [' ' - ' '] = GLYPH(67, 9, 0),
        ['#' - ' '] = GLYPH(BASE + 54, 10, -1),
        ['(' - ' '] = GLYPH(BASE + 55, 6, 0),
        [')' - ' '] = GLYPH(BASE + 56, 6, 0),
#ifdef REGION_EUR
        ['-' - ' '] = GLYPH(BASE + 57, 8, 0),
#else
        ['-' - ' '] = GLYPH(BASE + 57, 11, 0),
#endif
        ['.' - ' '] = GLYPH(BASE + 26, 3, 0),
        ['@' - ' '] = GLYPH(BASE + 53, 8, -1),
        UPPER('A', 10, -1), UPPER('B', 8, -1), UPPER('C', 9, -1), UPPER('D', 10, -1),
        UPPER('E', 8, -1), UPPER('F', 7, -1), UPPER('G', 9, -1), UPPER('H', 9, -1),
        UPPER('I', 3, -1), UPPER('J', 7, -1), UPPER('K', 8, -1), UPPER('L', 8, -1),
        UPPER('M', 11, -1), UPPER('N', 9, -1), UPPER('O', 11, -1), UPPER('P', 8, -1),
        UPPER('Q', 10, -1), UPPER('R', 7, -1), UPPER('S', 9, -1), UPPER('T', 8, -1),
        UPPER('U', 8, -1), UPPER('V', 10, -1), UPPER('W', 13, -1), UPPER('X', 8, -1),
        UPPER('Y', 8, -1), UPPER('Z', 8, -1),
        LOWER('a', 8), LOWER('b', 8), LOWER('c', 8), LOWER('d', 8),
        LOWER('e', 8), LOWER('f', 5), LOWER('g', 9), LOWER('h', 7),
        LOWER('i', 3), LOWER('j', 5), LOWER('k', 8), LOWER('l', 3),
        LOWER('m', 12), LOWER('n', 8), LOWER('o', 8), LOWER('p', 9),
        LOWER('q', 8), LOWER('r', 5), LOWER('s', 7), LOWER('t', 5),
        LOWER('u', 8), LOWER('v', 9), LOWER('w', 10), LOWER('x', 8),
        LOWER('y', 8), LOWER('z', 7),
    },
#undef BASE
#define BASE 68
    {
        [' ' - ' '] = GLYPH(67, 9, 0),
        ['#' - ' '] = GLYPH(BASE + 54, 9, 0),
        ['(' - ' '] = GLYPH(BASE + 55, 6, 0),
        [')' - ' '] = GLYPH(BASE + 56, 6, 0),
        ['-' - ' '] = GLYPH(BASE + 57, 9, 0),
        ['.' - ' '] = GLYPH(BASE + 26, 3, 0),
        ['1' - ' '] = GLYPH(BASE + 58, 7, 0),
#ifdef REGION_EUR
        ['3' - ' '] = GLYPH(BASE + 59, 8, 0),
#else
        ['3' - ' '] = GLYPH(BASE + 59, 8, 1),
#endif
        ['9' - ' '] = GLYPH(BASE + 60, 8, 0),
        ['@' - ' '] = GLYPH(BASE + 53, 8, 0),
        UPPER('A', 8, 0), UPPER('B', 7, 0), UPPER('C', 8, 0), UPPER('D', 8, 0),
        UPPER('E', 6, 0), UPPER('F', 6, 0), UPPER('G', 7, 0), UPPER('H', 8, 0),
        UPPER('I', 2, 0), UPPER('J', 6, 0), UPPER('K', 8, 0), UPPER('L', 6, 0),
        UPPER('M', 9, 0), UPPER('N', 8, 0), UPPER('O', 8, 0), UPPER('P', 7, 0),
        UPPER('Q', 9, 0), UPPER('R', 7, 0), UPPER('S', 7, 0), UPPER('T', 8, 0),
        UPPER('U', 7, 0), UPPER('V', 10, 0), UPPER('W', 11, 0), UPPER('X', 8, 0),
        UPPER('Y', 8, 1), UPPER('Z', 6, 1),
        LOWER('a', 7), LOWER('b', 7), LOWER('c', 6), LOWER('d', 7),
        LOWER('e', 6), LOWER('f', 5), LOWER('g', 7), LOWER('h', 6),
        LOWER('i', 3), LOWER('j', 5), LOWER('k', 6), LOWER('l', 3),
        LOWER('m', 10), LOWER('n', 6), LOWER('o', 8), LOWER('p', 7),
        LOWER('q', 7), LOWER('r', 4), LOWER('s', 6), LOWER('t', 5),
        LOWER('u', 7), LOWER('v', 7), LOWER('w', 9), LOWER('x', 7),
        LOWER('y', 7), LOWER('z', 6),
    },
#undef BASE
}};

#undef LOWER
#undef UPPER
#undef GLYPH

/* The width lookup uses glyph 94 for unmapped bytes. ASCII skips the
 * grave accent, which has its own slot after the extended characters. */
#define RUN8(n) (n), (n)+1, (n)+2, (n)+3, (n)+4, (n)+5, (n)+6, (n)+7
#define RUN32(n) RUN8(n), RUN8((n)+8), RUN8((n)+16), RUN8((n)+24)
#define MISSING 94
const CreditMap creditsMap = {{
    [0 ... 31] = MISSING,
    [32] = RUN32(0), RUN32(32),
    [96] = 175, RUN8(64), RUN8(72), RUN8(80), 88, 89, 90, 91, 92, 93, MISSING,
    [128 ... 130] = MISSING,
    [131] = 159, MISSING, 174,
    [134 ... 137] = MISSING,
    [138] = 160, MISSING, 162,
    [141 ... 144] = MISSING,
    [145] = 167, 168, 169, 170, 173,
    [150 ... 153] = MISSING,
    [154] = 161, MISSING, 163, MISSING, MISSING, 164, MISSING, 165,
    [162 ... 170] = MISSING,
    [171] = 171,
    [172 ... 186] = MISSING,
    [187] = 172, MISSING, MISSING, MISSING, 166,
    [192] = RUN32(95), RUN32(127),
}};
#undef MISSING
#undef RUN32
#undef RUN8

#ifdef REGION_USA
#define CREDITS_FONT 21
#else
#define CREDITS_FONT 20
#endif

/* Retail copies both tables to the stack and uses the first face for
 * both font IDs, even when the renderer draws the second face. */
int measureCreditsText(int font, char *text)
{
    CreditFont metrics = creditsFont;
    int width = 0;
    int n = strlen(text);
    CreditMap map = creditsMap;
    CreditGlyph *glyphs;
    int i;

    if (font == CREDITS_FONT)
        glyphs = metrics.glyphs[0];
    else if (font == CREDITS_FONT + 1)
        glyphs = metrics.glyphs[0];
    else
        glyphs = 0;
    for (i = 0; i < n; i++) {
        width += glyphs[map.index[(u8)*text++]].width;
    }
    return width;
}
