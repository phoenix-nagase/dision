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

INCLUDE_ASM(INTL_OVL2_ASM "/menu_labels", drawMenuLabels);
