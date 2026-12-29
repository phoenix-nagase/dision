#include "common.h"
#include "ovl4/variables.h"
#include "ovl4/functions.h"
#include "psyq/libgpu.h"


typedef struct {
    char *name;
    int color;
} ConsoleFont;

typedef struct {
    ConsoleFont fonts[25];
} ConsoleStyles;

extern const ConsoleStyles consoleStyles;
extern DisplayControl *displayControl;
extern int sprintf(char *, const char *, ...);

extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern int consoleFont, consoleBackground;
extern const char consoleFormat[];
extern char consolePreview[];

#define STATE ((Ovl4State *)consoleTextState)
#define TEXT(text, x, y) \
    STATE->prim = (u_long *)drawMenuText(consoleFont, text, gameDisplayState->sceneOrderingTableSlot, \
                                        (int)STATE->prim, x, y, 0x808080)

int stepConsoleScene(void)
{
    char text[256];
    int reload = 0;
    ConsoleStyles styles = consoleStyles;

    STATE->prim = STATE->prims[gameDisplayState->frame];
    switch (consoleTextState->phase) {
    case 0:
        if (gameDisplayState->pressed & 8)
            consoleFont = (consoleFont + 1) % 25;
        if (gameDisplayState->pressed & 4)
            consoleFont = (consoleFont + 24) % 25;
        if (gameDisplayState->pressed & 64)
            consoleTextState->phase = 1;
        sprintf(text, consoleFormat, styles.fonts[consoleFont].name, consoleBackground);
        TEXT(text, 20, 10);
        TEXT(consoleMessages, 8, 100);
        break;
    case 1:
        STATE->prim = (u_long *)drawConsoleMessages(consoleFont, (int)STATE->prim);
        if (gameDisplayState->pressed & 64)
            consoleTextState->phase = 2;
        break;
    case 2:
        if (gameDisplayState->pressed & 64)
            consoleTextState->phase = 0;
        if (gameDisplayState->held & 4)
            consoleScroll[0] -= 2;
        else if (gameDisplayState->held & 8)
            consoleScroll[0] += 2;
        if (gameDisplayState->held & 1)
            consoleScroll[1] -= 4;
        else if (gameDisplayState->held & 2)
            consoleScroll[1] += 4;
        TEXT(consolePreview, consoleScroll[0], consoleScroll[1]);
        break;
    case 3:
        consoleTextState->phase = 4;
        break;
    case 4: {
        DisplayControl *flags = displayControl;
        flags->clearR = 0;
        flags->displayMode = 0;
        flags->vsyncMode = 0;
        displayControl->clearG = 0;
        displayControl->clearB = 0;
        displayControl->requestFlags |= 9;
        consoleTextState->phase = 5;
        break;
    }
    case 5:
        return gameDisplayState->returnSceneIndex | 0x60000000;
    }

    if (gameDisplayState->pressed & 1) {
        if (++consoleBackground >= 25)
            consoleBackground = 0;
        reload = 1;
    }
    if (gameDisplayState->pressed & 2) {
        if (--consoleBackground < 0)
            consoleBackground = 24;
        reload = 1;
    }

    if (consoleBackground == 0) {
        /* FAKE(asm): a0 holds the tile while PSX GCC indexes the stack copy of the styles. */
        register TILE *p __asm__("$4") = (TILE *)STATE->prim;
        Ovl4Context *context;

        *(u_long *)&p->r0 = styles.fonts[consoleFont].color | 0x60000000;
        *(u_long *)&p->x0 = 0;
        *(u_long *)&p->w = (511 << 16) | 320;
        context = gameDisplayState;
        p->tag = *context->sceneOrderingTableSlot | 0x03000000;
        *context->sceneOrderingTableSlot = (u_long)p << 8 >> 8;
        STATE->prim = (u_long *)(p + 1);
    } else {
        u_long *p = STATE->prim;
        /* FAKE(asm): keep the unshifted CLUT in s1 across the optional page load. */
        register int clut __asm__("$17") = getClut(704, 511);
        int i;

        if (reload)
            loadConsolePages(consoleBackground);
        for (i = 1; i < 9; i++) {
            SPRT *sprite = (SPRT *)p;
            Ovl4Context *context;
            int tpage;

            p[1] = 0x64808080;
            p[3] = (u_long)clut << 16;
            p[4] = (240 << 16) | 80;
            sprite->x0 = (i - 1) % 4 * 80;
            sprite->y0 = (i - 1 < 4) ? 0 : 240;
            {
                /* FAKE(asm): a0 holds the display state only for the sprite link.
                 * The page link reloads it after computing the texture page. */
                register Ovl4Context *display __asm__("$4") = gameDisplayState;
                *p = *display->sceneOrderingTableSlot | 0x04000000;
                *display->sceneOrderingTableSlot = (u_long)p << 8 >> 8;
            }
            p += 5;

            tpage = getTPage(1, 1, consolePositions[i].x, consolePositions[i].y);
            setlen(p, 1);
            ((DR_TPAGE *)p)->code[0] = 0xE1000000 | tpage;
            context = gameDisplayState;
            addPrim(context->sceneOrderingTableSlot, p);
            p += 2;
        }
        STATE->prim = p;
    }
    return 0;
}

#undef TEXT
#undef STATE
