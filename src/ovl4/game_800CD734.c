#include "common.h"
#include "ovl4/functions.h"
#include "ovl4/variables.h"

extern void *allocResidentBytes(int);

void initSamplePlayer(void)
{
    samplePlayer = allocResidentBytes(sizeof(Ovl4Player));
    samplePlayer->volume = 0x3FFF;
    samplePlayer->playing = 0;
    samplePlayer->selected = 0;
    samplePlayer->flags = 0;
    samplePlayer->attenuation = 0xFF;
    samplePlayer->mono = 0;
}

/* One three-word stream request per track. */
int sampleRequests[34][3] = {
    {0x831, 0, 0}, {0x832, 0, 0}, {0x833, 0, 0}, {0x834, 0, 0}, {0x835, 0, 0},
    {0x836, 0, 0}, {0x837, 0, 0}, {0x838, 0, 0}, {0x839, 0, 0}, {0x83A, 0, 0},
    {0x83B, 0, 0}, {0x83D, 0, 0}, {0x83E, 0, 0}, {0x83F, 0, 0}, {0x840, 0, 0},
    {0x841, 0, 0}, {0x842, 0, 0}, {0x843, 0, 0}, {0x827, 0, 0}, {0x828, 0, 0},
    {0x829, 0, 0}, {0x82A, 0, 0}, {0x82B, 0, 0}, {0x82C, 0, 0}, {0x82D, 0, 0},
    {0x82E, 0, 0}, {0x82F, 0, 0}, {0x830, 0, 0}, {0x824, 0, 0}, {0x825, 0, 0},
    {0x826, 0, 0}, {0x846, 0, 0}, {0x844, 0, 0}, {0x845, 0, 0},
};

char *sampleLabels[34] = {
    "BGNK01", "BGNK02", "BGNK03", "BGNK04", "BGNK06",
    "BGNK08", "BGNK09", "BGNK10", "BGNK11", "BGNK13",
    "BGNK14", "BGNK17", "BGNK18", "BGNK19", "BGNK20",
    "BGNK21", "BGNK23", "BGNK24", "BGKJ01", "BGKJ02",
    "BGKJ03", "BGKJ06", "BGKJ07", "BGKJ08", "BGKK01",
    "BGKK02", "BGKK03", "BGKK04", "BGCN01", "BGCN02",
    "BGCN03", "BGTT01", "BGOK01", "BGOK02",
};

extern int getCdRequestFlags(void);
extern int getCdStreamTicks(void);
extern s32 *getBusyStreamSlot(void);
extern int getStreamVolume(void);
extern s32 getStreamMono(void);
extern void setStreamMono(s32);
extern void setStreamVolume(int);
extern void applyStreamMix(void);
extern int syncStreamQueue(int);
extern void requestStreamMode(s32);
extern void requestStreamFadeOut(int);
extern void setGameCdVolume(int);
extern int queueTextf(char *, ...);

typedef struct {
    u16 valid;
    s16 id;
    s32 value;
    s16 f8;
    u8 fA[6];
} Transfer;

#define PLAYER samplePlayer

void updateSamplePlayer(void)
{
    int action = 0;
    int volume, att, mono, status, time;
    Transfer *tr;

    if (gameDisplayState->pressedOrRepeat & 4) PLAYER->selected--;
    if (gameDisplayState->pressedOrRepeat & 8) PLAYER->selected++;
    volume = PLAYER->volume;
    if (gameDisplayState->held & 1) volume += 128;
    if (gameDisplayState->held & 2) volume -= 128;
    att = getStreamVolume();
    if (gameDisplayState->held & 0x100) att--;
    if (gameDisplayState->held & 0x200) att++;
    mono = getStreamMono();
    if (gameDisplayState->pressed & 0x800) mono ^= 1;
    if (gameDisplayState->pressed & 0x10) {
        action = 1;
        if (PLAYER->flags & 1) action = 2;
    }
    if ((gameDisplayState->pressed & 0x80) && (PLAYER->flags & 1)) action = 3;
    status = syncStreamQueue(1);
    if (!status && (PLAYER->flags & 1)) PLAYER->selected++;
    if (PLAYER->selected < 0) PLAYER->selected = 33;
    if (PLAYER->selected >= 34) PLAYER->selected = 0;
    if (volume < 0) volume = 0;
    if (volume > 32767) volume = 32767;
    if (volume != PLAYER->volume) {
        setGameCdVolume(volume);
        PLAYER->volume = volume;
    }
    if (PLAYER->attenuation != att) {
        if (att < 0) att = 0;
        if (att > 255) att = 255;
        setStreamVolume(att);
        applyStreamMix();
        PLAYER->attenuation = att;
    }
    if (PLAYER->mono != mono) {
        setStreamMono(mono);
        applyStreamMix();
        PLAYER->mono = mono;
    }
    if (getCdRequestFlags() & 0x40000000) PLAYER->flags |= 2;
    else PLAYER->flags &= ~2;
    /* An explicit transport command takes priority over a selection change. */
    switch (action) {
    case 1:
        if (!status) {
            enqueueStreamTrackList(&sampleRequests[PLAYER->selected], 1, 0);
            PLAYER->playing = PLAYER->selected;
            PLAYER->flags |= 1;
        }
        break;
    case 2:
        if (PLAYER->flags & 2) requestStreamMode(0);
        else requestStreamMode(1);
        break;
    case 3:
        requestStreamFadeOut(0);
        PLAYER->flags &= ~1;
        PLAYER->flags &= ~2;
        break;
    }
    if (PLAYER->playing != PLAYER->selected && status < 2 && !(gameDisplayState->held & 0xC) && !action) {
        requestStreamFadeOut(0);
        enqueueStreamTrackList(&sampleRequests[PLAYER->selected], 1, 0);
        PLAYER->playing = PLAYER->selected;
        PLAYER->flags |= 1;
        PLAYER->flags &= ~2;
    }
    queueTextf("\n_ MUSIC PLAYER (SAMPLE) _\n");
    if (PLAYER->flags & 1) {
        if (PLAYER->flags & 2) queueTextf("PAUSE  :");
        else if (PLAYER->playing == PLAYER->selected) queueTextf("PLAY   :");
        else if (gameDisplayState->vsyncTick & 4) queueTextf("SEARCH :");
        else queueTextf("       :");
    } else queueTextf("-------:");
    if ((~PLAYER->flags & 2) || (gameDisplayState->vsyncTick & 0x10)) {
        time = getCdStreamTicks();
        queueTextf(" TRACK %02d %02d:%02d [%s]", PLAYER->selected, time / 3600,
                   time / 60 - (time / 3600) * 60, sampleLabels[PLAYER->playing]);
    }
    queueTextf("\n");
    queueTextf("VOLUME : %3d%%[%04XH]\n", PLAYER->volume * 100 / 32767, PLAYER->volume);
    queueTextf("AT-VOL : %3d%%[%02XH] %s\n", PLAYER->attenuation * 100 / 255, PLAYER->attenuation,
               PLAYER->mono ? "MONO" : "STREO");
    tr = (Transfer *)getBusyStreamSlot();
    if (tr) {
        queueTextf("TRF : %4d %4d %4d [%2d %2d %2d %2d %2d %2d %2d]\n",
                       tr->valid, tr->id, tr->value, tr->f8, tr->fA[0], tr->fA[1], tr->fA[2],
                       tr->fA[3], tr->fA[4], tr->fA[5]);
    }
}

#undef PLAYER

void clearConsoleText(void)
{
    unsigned i;
    int *p;
    Ovl4Text *b = consoleTextState;

    b->row = 0;
    b->column = 0;
    p = consoleTextState->text.words;
    for (i = 0; i < 0x113; i++) {
        *p = 0;
        p++;
    }
}

void scrollConsoleUp(void)
{
    Ovl4Text *base;
    int *src;
    int *dst;
    unsigned i;

    base = consoleTextState;
    dst = base->text.words;
    src = base->text.words + 11;
    for (i = 0; i < 0x108; i++)
    {
        *dst = *src;
        dst++;
        src++;
    }
    for (i = 0; i < 0xB; i++)
    {
        *dst = 0;
        dst++;
    }
}

void advanceConsoleLine(void)
{
    Ovl4Text *p;
    u8 row;

    consoleTextState->column = 0;
    p = consoleTextState;
    row = p->row;
    if (row >= 24) {
        scrollConsoleUp();
    } else {
        p->row = row + 1;
    }
}

void consoleCarriageReturn(void)
{
    consoleTextState->column = 0;
}

void moveConsoleCursorBack(void)
{
    Ovl4Text *p = consoleTextState;
    unsigned char v;

    v = p->column;
    if (v == 0)
    {
        p->column = 0x2B;
        p = consoleTextState;
        v = p->row;
        if (v == 0)
        {
            p->column = 0;
            return;
        }
        p->row = v - 1;
        return;
    }
    p->column = v - 1;
}

void consoleBackspace(void)
{

    moveConsoleCursorBack();
    writeConsoleChar(0x20);
    moveConsoleCursorBack();
}

void setConsoleCursor(int a0, int a1)
{
    if (a0 < 0)
        a0 = 0;
    if (a0 >= 0x2C)
        a0 = 0x2B;
    if (a1 < 0)
        a1 = 0;
    if (a1 >= 0x19)
        a1 = 0x18;
    consoleTextState->column = a0;
    consoleTextState->row = a1;
}
