#include "common.h"
#include "ovl4/variables.h"
#include "ovl4/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

extern void clearConsoleText(void);
extern void uploadTim(void *);
extern void *allocResidentBytes(int);
extern int sprintf(char *, const char *, ...);
extern DisplayControl *displayControl;
extern const char consoleFontPath[];
extern const char consoleMessageFile[];
typedef struct {
    u_long *bufs[2];
    u_long *cur;
} Ovl4Buffers;
extern Ovl4Buffers *consoleDrawBuffers;
extern u32 transitionPages[];
#define STATE ((Ovl4State *)consoleTextState)

extern const char consoleFont0[], consoleFont1[], consoleFont2[], consoleFont3[];

int initConsoleScene(void)
{
    u32 image[8208];
    int fd;

    displayControl->displayMode = 1;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 1;
    gameDisplayState->flags |= 0x10000000;
    consoleTextState = allocResidentBytes(sizeof(Ovl4State));
    consoleDrawBuffers = allocResidentBytes(sizeof(Ovl4Buffers));
    STATE->prims[0] = allocResidentBytes(0xA010);
    STATE->prims[1] = allocResidentBytes(0xA010);
    consoleDrawBuffers->bufs[0] = allocResidentBytes(0x11C);
    consoleDrawBuffers->bufs[1] = allocResidentBytes(0x11C);
    clearConsoleText();
    consoleTextState->phase = 0;
    consoleTextState->cursorMode = 0;
    consoleTextState->cursorFrame = 0;
    STATE->wait = 0;
    STATE->pc = 0;
    /* Original simulator files. As in the message browser, a failed
     * open is logged and the read and close calls still run. */
    {
        const char *fonts[4] = {consoleFont0, consoleFont1, consoleFont2, consoleFont3};
        char file[256];
        int i;

        for (i = 0; i < 4; i++) {
            sprintf(file, consoleFontPath, fonts[i]);
            fd = open(file, 1);
            if (fd == -1)
                printf(consoleOpenError, file);
            read(fd, image, sizeof(image));
            close(fd);
            uploadTim(image);
        }
    }
    fd = open((char *)consoleMessageFile, 1);
    if (fd == -1)
        printf(consoleOpenError, consoleMessageFile);
    read(fd, consoleMessages, sizeof(consoleMessages));
    close(fd);
    {
        int i;

        purgeIndex = 0;
        consoleFade = 0;
        transitionStep = 0;
        for (i = 0; i < 5; i++)
            transitionPages[i] = (u32)GetTPage(2, 1, 704 + i * 64, 0) << 16;
    }
    consoleScroll[0] = 160;
    consoleScroll[1] = 400;
    return 0x4000000;
}

int consoleScroll[2] = {0};
Ovl4Buffers *consoleDrawBuffers = 0;
