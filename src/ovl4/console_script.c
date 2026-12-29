#include "common.h"
#include "ace3/resident.h"
#include "ovl4/functions.h"
#include "ovl4/variables.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/string.h"

/* Used by this file alone; defined in another. */
extern RECT consoleFrameRects[2];

void handleConsoleControl(int arg)
{
    switch (arg) {
    case 13:
        consoleCarriageReturn();
        break;
    case 10:
        advanceConsoleLine();
        break;
    case 8:
        consoleBackspace();
        break;
    case 1:
        consoleTextState->cursorMode = 1;
        break;
    case 2:
        consoleTextState->cursorMode = 2;
        break;
    }
}

extern s32 restartGameSample(s32);

void writeConsoleChar(int arg)
{
    u8 column;
    Ovl4Text *p;
    int row;

    if (arg < 0x20) {
        handleConsoleControl(arg);
        if (arg != 0)
            restartGameSample(0x3F);
    } else {
        p = consoleTextState;
        row = p->row;
        p->text.cells[row * 44 + p->column] = arg;
        column = consoleTextState->column + 1;
        consoleTextState->column = column;
        if (column >= 44)
            advanceConsoleLine();
        consoleTextState->cursorFrame = 0;
        restartGameSample(0x3F);
    }
}

void writeConsoleString(u8 *s)
{
    int c;
    u8 column;

    c = *s++;
    if (c != 0) {
        do {
            if (c < 0x20) {
                handleConsoleControl(c);
            } else {
                consoleTextState->text.cells[consoleTextState->row * 44 + consoleTextState->column] = c;
                column = consoleTextState->column + 1;
                consoleTextState->column = column;
                if (column >= 44)
                    advanceConsoleLine();
            }
            c = *s++;
        } while (c != 0);
    }
}


extern const char purgeFirstGroupText[];
extern const char purgeSecondGroupText[];
extern const char purgeParameterText[];
extern const char purgeSubsystemText[];
extern const char purgeLineEndText[];
extern char *purgeNames[];

int writeConsolePurgeLine(int arg)
{
    char buf[256] = "\n";
    u8 *s;
    int c;
    u8 column;

    s = (u8 *)buf;
    strcat((char *)s, purgeNames[arg]);
    if (arg >= 0 && arg < 10)
        strcat((char *)s, purgeFirstGroupText);
    if (arg >= 10 && arg < 0x53)
        strcat((char *)s, purgeSecondGroupText);
    if (arg >= 0x53 && arg < 0x68)
        strcat((char *)s, purgeParameterText);
    if (arg >= 0x68)
        strcat((char *)s, purgeSubsystemText);
    strcat((char *)s, purgeLineEndText);
    s = (u8 *)buf;
    c = *s++;
    if (c != 0) {
        do {
            if (c < 0x20) {
                handleConsoleControl(c);
            } else {
                consoleTextState->text.cells[consoleTextState->row * 44 + consoleTextState->column] = c;
                column = consoleTextState->column + 1;
                consoleTextState->column = column;
                if (column >= 44)
                    advanceConsoleLine();
            }
            c = *s++;
        } while (c != 0);
    }
    /* The trailing null ends the two-name purge loop. */
    return purgeNames[arg + 1] == 0;
}

INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", purgeFirstGroupText);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", purgeSecondGroupText);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", purgeParameterText);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", purgeSubsystemText);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", purgeLineEndText);
#define CONTEXT gameDisplayState

/* The wait belongs to the command about to run. Opcodes 2 and 3
 * index consoleLines and the player name, respectively. */
typedef struct {
    u8 opcode;
    u8 wait;
    u8 character;
    u8 index;
} ConsoleCommand;
#if defined(__clang__)
_Static_assert(sizeof(ConsoleCommand) == 4, "console command stride");
#endif

void writeConsolePlayerNameChar(ConsoleCommand *script)
{
    u8 column;
    Ovl4Text *p;
    int row;
    int c;
    u8 *ctx;

    ctx = (u8 *)CONTEXT;
#ifdef REGION_JPN
    /* The original release reads the character before checking the name length. */
    {
        u8 index = script->index;
        c = *(ctx + index + 0x948);
        if (strlen((char *)ctx + 0x948) < index)
            return;
    }
#else
    c = *(ctx + script->index + 0x948);
#endif
    if (c == 0)
        return;
    if (c >= 0x20) {
        p = consoleTextState;
        row = p->row;
        p->text.cells[row * 44 + p->column] = c;
        column = consoleTextState->column + 1;
        consoleTextState->column = column;
        if (column >= 44)
            advanceConsoleLine();
        consoleTextState->cursorFrame = 0;
        restartGameSample(0x3F);
    }
}

/* Close the packet run with the font's texture page. */
#define ADD_TPAGE(ot, tp, prim) \
    ((tp) = (DR_TPAGE *)(prim), setlen(tp, 1), (tp)->code[0] = 0xE1000006, addPrim(ot, tp))

u_long *drawConsoleText(u_long *ot, u_long *prim, int x, int y, int color)
{
    u8 *text;
    int px, py;
    DR_TPAGE *tp;

    text = consoleTextState->text.cells;
    for (py = y; py < y + 400; py += 16) {
        for (px = x; px < x + 264; px += 6) {
            int c = *text++;

            if (c > 0x20) {
                c -= 0x20;
                prim[1] = color | 0x66000000;
                prim[3] = ((c & 0xF) << 3) | ((c >> 4) << 12) | 0x18580000;
                prim[4] = 0x100006;
                ((s16 *)prim)[4] = px;
                ((s16 *)prim)[5] = py;
                *prim = *ot | 0x04000000;
                *ot = (u_long)prim << 8 >> 8;
                prim += 5;
            }
        }
    }
    consoleTextState->cursorFrame++;
    if (consoleTextState->cursorMode == 0) {
        ADD_TPAGE(ot, tp, prim);
    } else {
        int spinner[4] = { '|', '/', '-', '\\' };
        Ovl4Text *state = consoleTextState;
        int c;

        switch (state->cursorMode) {
        case 1:
            c = 0x7F;
            if (state->cursorFrame & 0x10)
                c = 0x20;
            break;
        case 2:
            c = spinner[(state->cursorFrame >> 3) & 3];
            break;
        default:
            c = 0x20;
            break;
        }
        c -= 0x20;
        py = y + consoleTextState->row * 16;
        x += consoleTextState->column * 6;
        if (c != 0) {
            prim[1] = color | 0x66000000;
            prim[3] = ((c & 0xF) << 3) | ((c >> 4) << 12) | 0x18580000;
            ((s16 *)prim)[4] = x;
            ((s16 *)prim)[5] = py;
            prim[4] = 0x100006;
            *prim = *ot | 0x04000000;
            *ot = (u_long)prim << 8 >> 8;
            prim += 5;
        }
        ADD_TPAGE(ot, tp, prim);
    }
    return (u_long *)(tp + 1);
}

/* The text state with the packet cursors that follow the cells. */
typedef struct {
    Ovl4Text base;
    u_long *prims[2];
    u_long *prim;
    s16 wait;
    s16 pc;
} Ovl4State;
#define STATE ((Ovl4State *)consoleTextState)

extern Track consoleTrack;
extern void writeConsoleString(u8 *s);
extern void requestStreamReset(void *, void (*)(s32));

int stepConsoleScript(ConsoleCommand *script, u8 **strings)
{
    if (STATE->wait == 0 || --STATE->wait == 0) {
        script += STATE->pc;
        switch (script->opcode) {
        case 0:
            return 1;
        case 1:
            writeConsoleChar(script->character);
            break;
        case 2:
            writeConsoleString(strings[script->index]);
            break;
        case 3:
            writeConsolePlayerNameChar(script);
            break;
        case 4:
            if (writeConsolePurgeLine(purgeIndex) != 0 || writeConsolePurgeLine(++purgeIndex) != 0) {
                STATE->pc++;
                script++;
            } else {
                purgeIndex++;
            }
            break;
        case 5:
            requestStreamReset(0, 0);
            enqueueStreamTrackList(&consoleTrack, 0, 0);
            break;
        }
        if (script->opcode != 4) {
            STATE->pc++;
            script++;
        }
        STATE->wait = script->wait;
    }
    return 0;
}

int captureConsoleFrame(void)
{
    int v;

    v = CONTEXT->frame;
    return MoveImage(&consoleFrameRects[v], 0x2C0, 0);
}

extern u32 transitionPages[];

u_long *drawConsoleTransition(u_long *ot, u_long *prim)
{
    int w = 0x20;
    int h;
    int color;
    int i;
    int x;
    u_long top;
    u_long *next;
    int base;
    int word;
    u_long *line;

    x = transitionStep;
    if (x < 11) {
        h = 0xF0 - rsin((x << 10) / 10) * 0xF0 / 4096;
        color = 0x808080 + (transitionStep << 19) + (transitionStep << 11) + (transitionStep << 3);
    } else {
        h = 1;
        w -= (x - 10) << h;
        if (w < 2) {
            w = 1;
            consoleTextState->phase = 2;
        }
        color = 0xD8D8D8;
    }
    next = prim;
    if (h >= 2) {
        prim[1] = 0x4EA0A0A0;
        prim[2] = (0xA0 - w * 5) | ((0xF0 - h) << 16);
        prim[3] = (w * 5 + 0x9F) | ((0xF0 - h) << 16);
        prim[4] = (w * 5 + 0x9F) | ((h + 0xEF) << 16);
        prim[5] = (0xA0 - w * 5) | ((h + 0xEF) << 16);
        prim[6] = 0x55555555;
        *prim = *ot | 0x06000000;
        *ot = (u_long)prim << 8 >> 8;
        line = prim + 7;
        line[3] = (0xA0 - w * 5) | ((h + 0xEF) << 16);
        line[1] = 0x42A0A0A0;
        line[2] = (0xA0 - w * 5) | ((0xF0 - h) << 16);
        *line = *ot | 0x03000000;
        *ot = (u_long)line << 8 >> 8;
        next = prim + 11;
        SetDrawMode((DR_MODE *)next, 0, 1, 0x120, 0);
        addPrim(ot, next);
        next = prim + 14;
    }
    prim = next;
    for (i = 0; i < 5; i++) {
        prim[1] = color | 0x2C000000;
        prim[3] = 0;
        word = transitionPages[i];
        word |= 0x40;
        prim[5] = word;
        prim[7] = 0xF000;
        prim[9] = 0xF040;
        if (w < 2)
            w = i == 2;
        base = w * 5 - 0xA0;
        x = i * w * 2;
        x -= base;
        top = x | ((0xF0 - h) << 16);
        prim[2] = top;
        word = x + w;
        word += w;
        top = word | ((0xF0 - h) << 16);
        prim[4] = top;
        x |= ((h + 0xEF) << 16);
        prim[6] = x;
        word |= ((h + 0xEF) << 16);
        prim[8] = word;
        *prim = *ot | 0x09000000;
        *ot = (u_long)prim << 8 >> 8;
        prim += 10;
    }
    prim[1] = 0x62000000;
    prim[2] = 0;
    prim[3] = 0x01E00140;
    *prim = *ot | 0x03000000;
    *ot = (u_long)prim << 8 >> 8;
    next = prim + 4;
    SetDrawMode((DR_MODE *)next, 0, 1, 0x100, 0);
    addPrim(ot, next);
    return prim + 7;
}

typedef struct {
    u_long *bufs[2];
    u_long *cur;
} Ovl4Buffers;

extern DisplayControl *displayControl;
extern ConsoleCommand consoleScript[157];
extern u8 *consoleLines[];
extern u_long *drawConsoleText(u_long *, u_long *, int, int, int);
extern u_long *drawSignedFadeRect(u_long *ot, u_long *prim, u_long *a2, int a3);

u32 transitionPages[5] = {0};
Ovl4Text *consoleTextState = 0;
Ovl4Buffers *consoleDrawBuffers = 0;
extern u_long overlayTim[];
extern void *allocResidentBytes(int);
extern void clearConsoleText(void);

extern const char consoleFallbackName[5] __attribute__((aligned(4)));

INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_script", consoleFallbackName);

int initConsoleScene(void)
{
    int i;

    displayControl->displayMode = 1;
    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 1;
    CONTEXT->flags |= 0x10000000;
    consoleTextState = allocResidentBytes(0x464);
    consoleDrawBuffers = allocResidentBytes(0xC);
    STATE->prims[0] = allocResidentBytes(0x65F0);
    STATE->prims[1] = allocResidentBytes(0x65F0);
    consoleDrawBuffers->bufs[0] = allocResidentBytes(0x11C);
    consoleDrawBuffers->bufs[1] = allocResidentBytes(0x11C);
    clearConsoleText();
    consoleTextState->phase = 0;
    consoleTextState->cursorMode = 0;
    consoleTextState->cursorFrame = 0;
    STATE->wait = 0;
    STATE->pc = 0;
    uploadTim(overlayTim);
    if (*((u8 *)CONTEXT + 0x948) == 0)
        memcpy((char *)CONTEXT + 0x948, consoleFallbackName, sizeof(consoleFallbackName));
    purgeIndex = 0;
    consoleFade = 0;
    transitionStep = 0;
    for (i = 0; i < 5; i++)
        transitionPages[i] = (u32)GetTPage(2, 1, 0x2C0 + i * 0x40, 0) << 16;
    captureConsoleFrame();
    return 0x4000000;
}

int updateConsoleScene(void)
{
    RECT *rect = (RECT *)0x1F800000;
    Ovl4Context *ctx;
    Ovl4State *st;
    Ovl4Buffers *bufs;
    DisplayControl *fade;
    int frame;

    rect->w = 0x140;
    rect->h = 0x1E0;
    rect->x = 0;
    rect->y = 0;
    ctx = CONTEXT;
    st = STATE;
    bufs = consoleDrawBuffers;
    frame = ctx->frame;
    st->prim = st->prims[frame];
    bufs->cur = bufs->bufs[frame];
    STATE->prim = drawConsoleText(ctx->sceneOrderingTableSlot, st->prim, 4, 0x28, 0x808080);
    switch (consoleTextState->phase) {
    case 0:
        consoleFade = 0;
        transitionStep = 0;
        consoleTextState->phase = 1;
        break;
    case 1:
        consoleDrawBuffers->cur = drawConsoleTransition(CONTEXT->sceneOrderingTableSlot, consoleDrawBuffers->cur);
        consoleFade = 0;
        transitionStep++;
        break;
    case 2:
        consoleFade -= 0x88;
        if (consoleFade < -0x1000)
            consoleTextState->phase = 3;
        break;
    case 3:
        displayControl->clearR = 0;
        displayControl->clearG = 0;
        displayControl->clearB = 0;
        displayControl->requestFlags |= 8;
        consoleFade = -0x1000;
        consoleTextState->phase = 4;
        break;
    case 4:
        consoleFade = -0x1000;
        consoleTextState->phase = 5;
        break;
    case 5:
        stepConsoleScript(consoleScript, consoleLines);
        consoleFade = -0x1000;
        consoleTextState->phase = 6;
        consoleTextState->cursorMode = 1;
        break;
    case 6:
        consoleTextState->cursorMode = 1;
        consoleFade += 0x2A;
        if (consoleFade >= 0) {
            consoleFade = 0;
            consoleTextState->phase = 7;
        }
        break;
    case 7:
        if (stepConsoleScript(consoleScript, consoleLines))
            consoleTextState->phase = 8;
        consoleFade = 0;
        break;
    case 8:
        consoleTextState->cursorMode = 1;
        consoleFade -= 0x2A;
        if (consoleFade < -0xFFF) {
            consoleFade = -0x1000;
            consoleTextState->phase = 9;
        }
        break;
    case 9:
        consoleFade = -0x1000;
        consoleTextState->phase = 10;
        break;
    case 10:
        requestStreamReset(0, 0);
        fade = displayControl;
        fade->clearR = 0;
        fade->displayMode = 0;
        fade->vsyncMode = 0;
        displayControl->clearG = 0;
        displayControl->clearB = 0;
        displayControl->requestFlags |= 9;
        consoleFade = -0x1000;
        consoleTextState->phase = 11;
        break;
    case 11:
        return CONTEXT->returnSceneIndex | 0x60000000;
    }
    STATE->prim = drawSignedFadeRect(CONTEXT->ot, STATE->prim, (u_long *)rect, consoleFade);
    return 0;
}
