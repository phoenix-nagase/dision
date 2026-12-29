#include "common.h"
#include "ovl2/variables.h"
#include "psyq/string.h"

typedef struct {
    short font;
    u8 offset, flags;
    struct { short x, y; } positions[5];
} MenuLabel;

typedef struct {
    MenuLabel *rows;
    s32 *text;
    MenuLabel *current;
    int value;
    u8 enabled[256];
} MenuLabels;

extern MenuLabels *menuLabels;
extern char *menuLanguageText(int, s32 *);
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern void getMenuDrawOffset(int, short *, short *);
extern int sprintf(char *, const char *, ...);

void initMenuLabels(void)
{
    int i;

    menuLabels->rows = 0;
    for (i = 0; i < 256; i++)
        menuLabels->enabled[i] = 0;
}

void bindMenuLabels(s32 *rows, s32 *text)
{
    menuLabels->rows = (MenuLabel *)rows;
    menuLabels->text = text;
}

void enableMenuLabel(int index, int enabled)
{
    menuLabels->enabled[index] = enabled;
}

void setMenuLabelFont(int index, int font)
{
    /* The PSX compiler keeps the base in v0 for this byte address calculation. */
    MenuLabel *row = (MenuLabel *)((u_long)menuLabels->rows + index * sizeof(MenuLabel));

    row->font = font;
}

void clearMenuLabels(void)
{
    int i;

    for (i = 0; i < 256; i++)
        menuLabels->enabled[i] = 0;
}

void setMenuLabelValue(int value)
{
    menuLabels->value = value;
}

void encodeMenuSpaces(char *text)
{
    int n = strlen(text);
    int i;

    for (i = 0; i < n; i++) {
        if (text[i] == ' ')
            text[i] = 7;
    }
}

int drawMenuLabels(int packet, u_long *ot)
{
    int i;
    char buffer[80];
    short dx, dy;

    menuLabels->current = menuLabels->rows;
    for (i = 0; i < 256; i++) {
        if (menuLabels->enabled[i]) {
            MenuLabel *row = menuLabels->current;
            short x, y;

            getMenuDrawOffset(row->offset, &dx, &dy);
            if (row->flags & 2) {
                int language = ((GameDisplayState *)gameDisplayState)->languageId;

                x = row->positions[language].x + dx;
                y = row->positions[language].y + dy;
            } else {
                x = row->positions[0].x + dx;
                y = row->positions[0].y + dy;
            }

            /* Separate calls let the PSX compiler share the draw setup with the string in a1. */
            if (row->flags & 1) {
                sprintf(buffer, menuLanguageText(i, menuLabels->text), menuLabels->value);
                packet = drawMenuText(row->font, buffer, ot, packet, x, y, 0x808080);
            } else {
                packet = drawMenuText(row->font, menuLanguageText(i, menuLabels->text),
                                      ot, packet, x, y, 0x808080);
            }
        }
        menuLabels->current++;
    }
    return packet;
}
