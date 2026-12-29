#include "common.h"
#include "ovl4/variables.h"
#include "ovl4/functions.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

extern int sprintf(char *, const char *, ...);

extern int drawMenuText(int, char *, u_long *, int, int, int, int);
extern char *menuLanguageText(int, s32 *);
extern char consoleLang0[], consoleLang1[], consoleLang2[], consoleLang3[], consoleLang4[];
extern const char consoleFileError[], consoleMessageCount[];
extern const char missionMessagePath[], extraMessagePath[], networkMessagePath[], titleMessagePath[];
extern int consoleFile, consoleLine;
extern s32 consoleBank[];

#define DRAW(text, y) packet = drawMenuText(font, text, gameDisplayState->sceneOrderingTableSlot, packet, 8, y, 0x808080)

int drawConsoleMessages(int font, int prim)
{
    /* Retail draws this stack buffer even on frames that skip the file load. */
    char file[256];
    int load = 0;
    int packet = prim;
    int held = gameDisplayState->held;
    int pressed = gameDisplayState->pressed;
    int *language = &gameDisplayState->languageId;

    if (held & 16) {
        if (pressed & 8) {
            if (++*language >= 5)
                *language = 0;
        }
        if (pressed & 4) {
            if (--*language < 0)
                *language = 4;
        }
    } else if (held & 32) {
        if (pressed & 8) {
            if (++consoleFile >= 34)
                consoleFile = 1;
            consoleLine = 0;
            load = 1;
        }
        if (pressed & 4) {
            if (--consoleFile <= 0)
                consoleFile = 33;
            consoleLine = 0;
            load = 1;
        }
    } else {
        char count[256];
        int *table = consoleBank;
        table += (u32)table[*language + 1] >> 2;

        if (pressed & 8) {
            if (++consoleLine >= *table)
                consoleLine = 0;
        }
        if (pressed & 4) {
            if (--consoleLine < 0)
                consoleLine = *table - 1;
        }
        sprintf(count, consoleMessageCount, consoleLine, *table);
        DRAW(count, 60);
    }
    {
        char *names[] = {consoleLang0, consoleLang1, consoleLang2, consoleLang3, consoleLang4};
        DRAW(names[*language], 10);
    }
    if (load) {
        int fd;
        if ((u32)(consoleFile - 1) < 30)
            sprintf(file, missionMessagePath, consoleFile);
        else if (consoleFile == 31)
            sprintf(file, extraMessagePath);
        else if (consoleFile == 32)
            sprintf(file, networkMessagePath);
        else if (consoleFile == 33)
            sprintf(file, titleMessagePath);
        fd = open(file, 1);
        if (fd == -1)
            printf(consoleFileError, file);
        read(fd, consoleBank, 32768);
        close(fd);
    }
    DRAW(file, 30);
    DRAW(menuLanguageText(consoleLine, consoleBank), 100);
    return packet;
}

#undef DRAW
