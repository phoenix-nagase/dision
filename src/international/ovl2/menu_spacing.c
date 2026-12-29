#include "common.h"
#include "psyq/libgpu.h"
#include "psyq/string.h"

/* Font IDs group the spacing rules. Arguments are string bytes, independent of the glyph ID table. */
int menuGlyphSpacing(int font, int current, int next)
{
    switch (font) {
    case 0:
    case 1:
        switch (current) {
        case 'S':
        case 'a':
#ifdef REGION_USA
        case 'e':
#endif
        case 'f':
        case 'n':
        case 's':
        case 'u':
            if (next == 't')
                return -1;
            return 0;
        case 'c':
            if (next == 'o')
                return -1;
#ifdef REGION_EUR
            return 0;
        case 'e':
            if (next == 'x' || next == 'l')
                return -1;
            if (next == 't')
                return -2;
#endif
            return 0;
        case 'o':
            if (next == 't')
                return -2;
            return 0;
        case 'r':
            if (next == 's' || next == 'a' || next == 'd' || next == 'p' || next == 'o' || next == 'e' ||
                next == 'f' || next == 't')
                return -1;
            return 0;
        case 't':
            if (next == 'y' || next == 't' || next == 'u' || next == 'o' || next == 'e')
                return -1;
            return 0;
        case 'x':
            if (next == 'c')
                return -1;
            return 0;
        case 'F':
            if (next == 'o')
                return -1;
            return 0;
        case 'P':
            if (next == 'a')
                return -1;
            return 0;
        case 'R':
            if (next == 'e')
                return -1;
            return 0;
        }
        return 0;
    case 2:
    case 3:
    case 4:
        switch (current) {
        case 'c':
            if (next == 'h' || next == 'i')
                return -1;
            return 0;
        case 'd':
            if (next == 'e')
                return -1;
            return 0;
        case 'e':
            if (next == 'u' || next == 'w' || next == 'n')
                return -1;
            if (next == 's')
                return -2;
            return 0;
#ifdef REGION_EUR
        case 'f':
            if (next == 0xe1)
                return -1;
            return 0;
#endif
        case 'g':
            if (next == 'e')
                return -1;
            return 0;
        case 'i':
            if (next == 'd')
                return 1;
            return 0;
        case 'j':
            if (next == 'e')
                return -1;
            return 0;
        case 'l':
            if (next == 'i' || next == 'o' || next == 'e')
                return -1;
            return 0;
        case 'n':
            if (next == 0xe7 || next == 'f' || next == 'e' || next == 'u')
                return -1;
            return 0;
        case 'o':
            if (next == 'c')
                return -1;
            return 0;
        case 'p':
            if (next == 'e')
                return -1;
            return 0;
        case 'r':
            if (next == 'e')
                return -1;
            return 0;
        case 's':
            /* Both releases compare c twice, on either side of p. */
#ifdef REGION_EUR
            if (next == 'c' || next == 'p' || next == 'c' || next == 'y' || next == 0xed)
#else
            if (next == 'c' || next == 'p' || next == 'c' || next == 'y')
#endif
                return -1;
            return 0;
        case 'u':
            if (next == 'e')
                return -1;
            return 0;
        case 'y':
            if (next == 'e')
                return -1;
            return 0;
        case 'w':
            if (next == 'i')
#ifdef REGION_EUR
                return -1;
            return 0;
        case 0xed:
            if (next == 'c')
#endif
                return -1;
            return 0;
        case 'N':
            if (next == 'e')
                return -1;
            return 0;
        case 'S':
            if (next == 'c')
                return -1;
            return 0;
        }
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        switch (current) {
        case 'a':
            if (next == 's' || next == 't' || next == 'v' || next == 'y' || next == 'j')
                return -1;
            return 0;
        case 'd':
            if (next == '!')
                return -1;
            return 0;
        case 'e':
            if (next == 'v')
                return -1;
            return 0;
        case 'g':
            if (next == 'i' || next == 'a' || next == 'o')
                return -1;
            if (next == 't' || next == 'e')
                return -2;
            return 0;
        case 'i':
            if (next == 's' || next == 't' || next == 'v')
                return -1;
            return 0;
        case 'l':
#ifdef REGION_EUR
            if (next == 'o' || next == 0xf3)
#else
            if (next == 'o')
#endif
                return -1;
            return 0;
        case 'n':
            return -1;
        case 'o':
            if (next == 's' || next == 'v' || next == 'r' || next == 'u' || next == 'n' || next == 'g' ||
                next == 'p')
                return -1;
            return 0;
        case 'r':
#ifdef REGION_EUR
            if (next == 's' || next == 'd' || next == 'c' || next == 't' || next == 'o' || next == 'e' ||
                next == 'u' || next == 'i' || next == 0xe9 || next == 'm' || next == 'f' ||
                next == 'r' || next == 'a' || next == 0xfc)
#else
            if (next == 's' || next == 'd' || next == 'c' || next == 't' || next == 'o' || next == 'e' ||
                next == 'u' || next == 'i' || next == 0xe9 || next == 'm' || next == 'f' ||
                next == 'r' || next == 'a')
#endif
                return -2;
            return -1;
        case 't':
            if (next == '!')
                return -1;
            return 0;
        case 'v':
            if (next == 'e')
                return -1;
            return 0;
        case 'w':
            if (next == 'h' || next == 'i')
                return 1;
            return 0;
        case 'C':
            if (next == 'h')
                return 0;
            return -1;
        case 'D':
            return -1;
        case 'E':
            if (next == 'S' || next == 'T' || next == 'V' || next == 'R')
                return -1;
            return 0;
        case 'F':
#ifdef REGION_EUR
            if (next == 'A' || next == 0xc1)
#else
            if (next == 'A')
#endif
                return -1;
            return 0;
        case 'I':
#ifdef REGION_EUR
            if (next == 0xd3 || next == 'S')
#else
            if (next == 'S')
#endif
                return -1;
            return 0;
        case 'L':
            if (next == 'O' || next == 'e' || next == 'U' || next == 'S')
                return -1;
            return 0;
        case 'M':
            if (next == 'A')
                return -1;
            return 0;
        case 'N':
            if (next == 'e' || next == 'o' || next == 'A' || next == 'C' || next == 'Y' || next == 'S' ||
                next == 'O')
                return -1;
            return 0;
        case 'O':
            if (next == 'S' || next == 'T' || next == 'P' || next == 'R' || next == 'b' || next == 'v')
                return -1;
            if (next == 'Y')
                return -2;
            return 0;
        case 'P':
#ifdef REGION_EUR
            if (next == 'R' || next == 'o' || next == 'E' || next == 0xc9 || next == 'O')
#else
            if (next == 'R' || next == 'o' || next == 'E' || next == 'O')
#endif
                return -1;
            return 0;
        case 'R':
            return -1;
        case 'T':
#ifdef REGION_EUR
            if (next == 'A' || next == 0xd3)
#else
            if (next == 'A')
#endif
                return -1;
            return 0;
        case 'U':
            if (next == 'T')
                return -1;
            return 0;
#ifdef REGION_EUR
        case 0xf1:
            return -1;
#endif
        case '0':
            if (next == '1')
                return -1;
            return 0;
        case '1':
            if (font != 6 && font != 8)
                return -1;
            return 0;
        case '.':
            return 1;
        }
        return 0;
    case 16:
    case 17:
        switch (current) {
        case 'a':
#ifdef REGION_EUR
            if (next == 't' || next == 'u' || next == 'b' || next == '/' || next == 'w' || next == 's' ||
                next == 'r' || next == 'm' || next == 'a' || next == 'n' || next == 'l' || next == 'o' ||
                next == 'e' || next == 'k' || next == 0xf1 || next == 'z' || next == 'i' ||
                next == ';' || next == 'v' || next == 't' || next == 'p' || next == 'g' ||
                next == 0xe9 || next == 'f' || next == 'q' || next == 0xdf)
#else
            if (next == 't' || next == 'u' || next == 'b' || next == '/' || next == 'w' || next == 's' ||
                next == 'r' || next == 'm' || next == 'a' || next == 'n' || next == 'l' || next == 'o' ||
                next == 'e' || next == 'k' || next == 'z' || next == 'i' || next == ';' || next == 'v' ||
                next == 't' || next == 'p' || next == 'g' || next == 'f' || next == 'q')
#endif
                return 0;
            return -1;
        case 'c':
            if (next == 'h')
                return -1;
            return 0;
        case 'e':
            if (next == 'd')
                return -1;
            if (next == 's' || next == 't' || next == 'e')
                return 1;
            return 0;
        case 'g':
            if (next == 'z')
                return -1;
            return 0;
        case 'h':
            if (next == 'y')
                return -1;
            return 0;
        case 'i':
#ifdef REGION_EUR
            if (next == 'b' || next == 'r' || next == 'z' || next == 'e' || next == 'o' || next == 's' ||
                next == 'a' || next == 'v' || next == 0xe8 || next == 'q' || next == 'u' ||
                next == 'p' || next == 'l' || next == 'm' || next == 'n' || next == 0xe9 ||
                next == 'i' || next == 'k')
#else
            if (next == 'b' || next == 'r' || next == 'z' || next == 'e' || next == 'o' || next == 's' ||
                next == 'a' || next == 'v' || next == 'q' || next == 'u' || next == 'p' || next == 'l' ||
                next == 'm' || next == 'n' || next == 'i')
#endif
                return 0;
#ifdef REGION_EUR
            if (next == 0xf9)
                return 1;
#endif
            return -1;
        case 'k':
            if (next == 's' || next == 'e' || next == 'a' || next == 't' || next == 'p' || next == 'i' ||
                next == 'b' || next == 'u' || next == 'k')
                return 1;
            return 0;
#ifdef REGION_EUR
        case 'l':
            if (next == 0xd3)
                return -1;
            return 0;
#endif
        case 'n':
#ifdef REGION_EUR
            if (next == 't' || next == '/' || next == 'k' || next == 'e' || next == 's' || next == 'o' ||
                next == 'z' || next == 'a' || next == 'p' || next == 'i' || next == 0xf6 ||
                next == 'u' || next == 'b' || next == 'q' || next == 0xe9 || next == 'm')
#else
            if (next == 't' || next == '/' || next == 'k' || next == 'e' || next == 's' || next == 'o' ||
                next == 'z' || next == 'a' || next == 'p' || next == 'i' || next == 'u' || next == 'b' ||
                next == 'q' || next == 'm')
#endif
                return 0;
            return -1;
        case 'o':
#ifdef REGION_EUR
            if (next == '/' || next == 'b' || next == 'a' || next == 'm' || next == 'k' || next == 'i' ||
                next == 'u' || next == 's' || next == 'r' || next == 'e' || next == 0xf9 ||
                next == 0xdf || next == 'z' || next == 'p')
#else
            if (next == '/' || next == 'b' || next == 'a' || next == 'm' || next == 'k' || next == 'i' ||
                next == 'u' || next == 's' || next == 'r' || next == 'e' || next == 'z' ||
                next == 'p')
#endif
                return 1;
            return 0;
        case 'p':
            if (next == '/' || next == 'e' || next == 'u' || next == 'o' || next == 'a' || next == 'r' ||
                next == 'i' || next == 'm')
                return 0;
            return -1;
        case 'r':
            if (next == '.' || next == 'm' || next == 'a' || next == 'i' || next == 'e' || next == 's' ||
                next == 'S' || next == 'k' || next == 'b' || next == 'c')
                return 0;
            return -1;
        case 's':
#ifdef REGION_EUR
            if (next == 'e' || next == 'i' || next == 'a' || next == 'o' || next == 's' || next == 'm' ||
                next == 'p' || next == 'u' || next == 'k' || next == 0xfa)
#else
            if (next == 'e' || next == 'i' || next == 'a' || next == 'o' || next == 's' || next == 'm' ||
                next == 'p' || next == 'u' || next == 'k')
#endif
                return 1;
            return 0;
        case 't':
#ifdef REGION_EUR
            if (next == 0xf3 || next == 'y' || next == 0xed)
#else
            if (next == 'y')
#endif
                return -1;
            if (next == 'i' || next == '/' || next == 'a')
                return 1;
            return 0;
        case 'u':
            if (next == 'y')
                return -1;
            if (next == 'a' || next == 's' || next == 'e' || next == 'i')
                return 1;
            return 0;
        case 'v':
            if (next == 'i' || next == 'e')
                return 1;
            return 0;
        case 'w':
            if (next == 'i' || next == 'p' || next == 'e' || next == 'k' || next == 'a')
                return 1;
            return 0;
        case 'x':
            if (next == 'p' || next == 'i')
#ifdef REGION_EUR
                return 1;
            return 0;
        case 0xdf:
            if (next == 'e' || next == 'b')
                return 1;
            return 0;
        case 0xe1:
            if (next == 'i')
                return 1;
            return 0;
        case 0xe4:
            if (next == 'r' || next == 'h' || next == 'u')
                return 1;
            return 0;
        case 0xe8:
            if (next == 't')
                return 1;
            return 0;
        case 0xe9:
            if (next == 'r' || next == 'e' || next == 's' || next == 'a' || next == 'q' || next == 'u' ||
                next == 'p')
                return 1;
            return 0;
        case 0xf6:
            if (next == 's')
#endif
                return 1;
            return 0;
        case 'A':
            if (next == 'U' || next == 'R' || next == 'i' || next == 's')
                return 1;
            return 0;
        case 'B':
            if (next == 'M')
                return 1;
            return 0;
        case 'E':
            if (next == 'n' || next == 'S' || next == 'x')
                return -1;
            return 0;
        case 'F':
            if (next == 'F')
                return 1;
            return 0;
        case 'G':
            if (next == 'a' || next == 'u' || next == 'e')
                return 1;
            return 0;
        case 'J':
            if (next == 'u')
                return 1;
            return 0;
        case 'M':
            if (next == 'o' || next == 'i' || next == 'a' || next == 'e' || next == 'u' || next == 'S' ||
                next == 'r' || next == 'R')
                return 0;
            return -1;
        case 'N':
            if (next == 'a' || next == 'e' || next == 'U')
                return 1;
            return 0;
        case 'O':
            if (next == 'p' || next == 'U' || next == 'N' || next == 'f' || next == 'F' || next == 'u')
                return 1;
            return 0;
        case 'P':
            if (next == 'u' || next == 'E')
                return 1;
            return 0;
        case 'R':
            if (next == 'a' || next == 'e' || next == 'i' || next == 'O' || next == 'B')
                return 1;
            return 0;
        case 'S':
            if (next == 'p' || next == 'a' || next == '/' || next == 'e' || next == 'i')
                return 1;
            return 0;
        case 'V':
            if (next == 'i')
                return 1;
            return 0;
        case 'W':
            if (next == 'a')
                return 1;
            if (next == 'i')
                return 2;
            return 0;
        case '-':
            return 1;
        }
        return 0;
    case 18:
    case 19:
    case 20:
        switch (current) {
        case 'C':
            if (next == 'T')
                return -1;
            return 0;
        case 'r':
            if (next == 'l')
                return -1;
            return 0;
        case 'e':
            if (next == 'l')
                return -1;
            return 0;
        }
        return 0;
    case 21:
        switch (current) {
        case 'a':
            return -1;
        case 'e':
            if (next == 's')
                return -1;
            return 0;
        case 'g':
            if (next == 'o')
                return -1;
            return 0;
        case 'h':
            if (next == 'i')
                return 1;
            return 0;
        case 'u':
            if (next == 'k')
                return -1;
            return 0;
        case 'E':
            if (next == 'S' || next == 'D')
                return -1;
            return 0;
        case 'L':
            if (next == 'T')
                return -2;
            return 0;
        case 'M':
            if (next == 'C')
                return -1;
            return 0;
        case 'T':
            if (next == 'o')
                return -1;
            return 0;
        case '(':
            if (next == 'M')
                return 1;
            return 0;
        }
        return 0;
    case 22:
        switch (current) {
        case 'c':
            if (next == 'u')
                return -1;
            return 0;
        case 'e':
            if (next == 'n')
                return -1;
#ifdef REGION_USA
            if (next == 'l' || next == 'r')
                return 1;
#endif
            return 0;
        case 'i':
            if (next == 'a' || next == 'd' || next == 'c' || next == 'z')
                return -1;
            return 0;
        case 'k':
            if (next == 's' || next == 'a')
#ifdef REGION_USA
                return -1;
            return 0;
        case 'l':
            if (next == 'e')
#endif
                return -1;
            return 0;
        case 'o':
            if (next == 'd' || next == 'z' || next == 's')
                return -1;
            if (next == 'j')
                return -2;
            return 0;
        case 'p':
            if (next == 'e')
                return -1;
            return 0;
        case 'r':
            if (next == 'e' || next == 'a')
                return -1;
            return 0;
        case 'u':
            if (next == 'c')
                return -1;
            return 0;
        case 'A':
            if (next == 'L')
                return 1;
            return 0;
        case 'G':
            if (next == 'r')
                return 1;
            return 0;
        case 'H':
            if (next == 'a')
                return -1;
            return 0;
        case 'L':
            if (next == 'T')
                return -1;
            return 0;
        case 'T':
            if (next == 'a')
                return -1;
            return 0;
        case 'V':
        case 'Y':
            return -1;
        case '(':
            if (next == 'C')
                return -1;
            return 0;
        }
        return 0;
    }
    return 0;
}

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

extern MenuFont menuFonts[];
extern u8 menuGlyphIds[];

int drawMenuText(int font, char *text, u_long *ot, int packet, int left, int top, int color)
{
    int i;
    int x = left, y = top;
    int count;
    MenuFont *face = &menuFonts[font];
    SPRT *sprite = (SPRT *)packet;
    DR_TPAGE *page;
    int c, id, previous;
    int u, v, width, dy;
    MenuGlyph *glyph;
    int lineFeed = '\n'; /* The PSX compiler reloads the line feed in t5. */

    count = strlen(text);
    for (i = 0; i < count; i++) {
        c = (unsigned char)*text++;
        if (c == lineFeed) {
            x = left;
            y += 1 + face->lineHeight;
            continue;
        }
        if (c == '\r')
            continue;

        id = menuGlyphIds[c];
        glyph = &face->glyphs[id];
        u = face->u + glyph->u;
        v = face->v + glyph->v;
        width = glyph->width;
        dy = glyph->y;
        *(u_long *)&sprite->r0 = color | 0x66000000;
        *(u_long *)&sprite->u0 = u | (v << 8) | ((u_long)face->clut << 16);

        /* Each font group writes the size. The compiler shares the tails of the
         * preceding-character tests and the final store. */
        switch (font) {
        case 6:
        case 8:
            if (id == 0 || (id >= 16 && id <= 25))
                width = 5;
            /* fall through */
        case 5:
        case 7:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            if (i > 0) {
                previous = (unsigned char)text[-2];
                if (c == 'l' && previous != 'l' && previous != 'b' && previous != 'd' &&
                    previous != 'e' && previous != 'f' && previous != 'i' && previous != 'j' &&
                    previous != 'u')
                    x--;
                if (c == 't' && previous != 'B' && previous != 'L' && previous != 'Q' &&
                    previous != 'W' && previous != 'Z' && previous != 'a' && previous != 'd' &&
                    previous != 'f' && previous != 'g' && previous != 'i' && previous != 'j' &&
                    previous != 'r' && previous != 'w' && previous != 'x' && previous != 'y' &&
                    previous != 'z')
                    x--;
                if (c == '.')
                    x++;
            }
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        case 16:
        case 17:
            if (c >= 1 && c <= 6) {
                *(u_long *)&sprite->w = width | (20 << 16);
                break;
            }
            if (c == 7)
                width = 6;
            if (i > 0) {
                previous = (unsigned char)text[-2];
                switch (c) {
                case 'i':
                    /* Both tests for 'r' occur in the original comparison chain. */
                    if (previous != 'l' && previous != 'v' && previous != 'g' && previous != 'M' &&
                        previous != 'm' && previous != 'r' && previous != 'L' && previous != 'G' &&
                        previous != 'c' && previous != 'V' && previous != '/' && previous != 's' &&
                        previous != 'o' && previous != 'w' && previous != 'f' && previous != 'a' &&
                        previous != 'd' && previous != 'E' && previous != 'u' && previous != 'r' &&
                        previous != 'n' && previous != 'R' && previous != 'e' && previous != 'h' &&
                        previous != 'z' && previous != 'b' && previous != 'Z' && previous != 'p' &&
                        previous != 'N' && previous != 'B' && previous != 'k' && previous != 'D' &&
                        previous != 'S' && previous != 'A' && previous != 'C' && previous != 'x' &&
#ifdef REGION_EUR
                        previous != 'T' && previous != 'H')
#else
                        previous != 'T')
#endif
                        x--;
                    break;
                case 't':
                    if (previous != 'i' && previous != 'u' && previous != 'o' && previous != 'p' &&
                        previous != 's' && previous != 'r' && previous != 'x' && previous != 'k' &&
                        previous != 'a' && previous != 'S' &&
#ifdef REGION_EUR
                        previous != 0xe9 && previous != 0xc9 && previous != 0xe4 &&
#endif
                        previous != 'A')
                        x--;
                    break;
                case 'g':
                    if (previous != 'i' && previous != 'n' &&
#ifdef REGION_EUR
                        previous != 0xe4 &&
#endif
                        previous != 'r' && previous != 'a' && previous != 'o' &&
#ifdef REGION_EUR
                        previous != 'e' && previous != 0xe9)
#else
                        previous != 'e')
#endif
                        x--;
                    break;
                case 'c':
                    if (previous != 'a' && previous != 'o' &&
#ifdef REGION_EUR
                        previous != 0xe9 &&
#endif
                        previous != 'i' && previous != 'p' && previous != 's' && previous != 'n' &&
                        previous != 'r' &&
#ifdef REGION_EUR
                        previous != 0xe4 &&
#endif
                        previous != 'A')
                        x--;
                    break;
                case '!':
                    x++;
                    break;
                }
            }
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        case 18:
        case 19:
        case 20:
            if (id >= 156) {
                *(u_long *)&sprite->w = width | (20 << 16);
                break;
            }
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        case 21:
            if (i > 0 && c == 'j')
                x--;
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        case 22:
            if (i > 0 && (c == 'T' || c == 'V'))
                x--;
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        default:
            *(u_long *)&sprite->w = width | (face->height << 16);
            break;
        }

        sprite->x0 = x;
        sprite->y0 = y + dy;
        sprite->tag = *ot | 0x04000000;
        *ot = (u_long)sprite << 8 >> 8;
        sprite++;
        x += width + menuGlyphSpacing(font, c, (unsigned char)*text);
    }

    page = (DR_TPAGE *)sprite;
    setlen(page, 1);
    page->code[0] = 0xE1000000 | (face->tpage & 0x9FF);
    addPrim(ot, page);
    /* Returning through packet keeps the sprite field cursor in s1 and the tag base in s5. */
    packet = (int)(page + 1);
    return packet;
}
