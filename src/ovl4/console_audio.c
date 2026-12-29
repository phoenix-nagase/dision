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
#ifdef REGION_INTERNATIONAL
/* The European stream IDs are seven lower throughout this table. */
#ifdef REGION_EUR
#define SAMPLE_REQUEST(id) {(id) - 7, 0, 0}
#else
#define SAMPLE_REQUEST(id) {id, 0, 0}
#endif

int sampleRequests[34][3] = {
    SAMPLE_REQUEST(0x817), SAMPLE_REQUEST(0x818), SAMPLE_REQUEST(0x819), SAMPLE_REQUEST(0x81A),
    SAMPLE_REQUEST(0x81B), SAMPLE_REQUEST(0x81C), SAMPLE_REQUEST(0x81D), SAMPLE_REQUEST(0x81E),
    SAMPLE_REQUEST(0x81F), SAMPLE_REQUEST(0x84E), SAMPLE_REQUEST(0x821), SAMPLE_REQUEST(0x823),
    SAMPLE_REQUEST(0x824), SAMPLE_REQUEST(0x825), SAMPLE_REQUEST(0x826), SAMPLE_REQUEST(0x827),
    SAMPLE_REQUEST(0x828), SAMPLE_REQUEST(0x829), SAMPLE_REQUEST(0x80D), SAMPLE_REQUEST(0x80E),
    SAMPLE_REQUEST(0x80F), SAMPLE_REQUEST(0x810), SAMPLE_REQUEST(0x811), SAMPLE_REQUEST(0x812),
    SAMPLE_REQUEST(0x813), SAMPLE_REQUEST(0x814), SAMPLE_REQUEST(0x815), SAMPLE_REQUEST(0x816),
    SAMPLE_REQUEST(0x80A), SAMPLE_REQUEST(0x80B), SAMPLE_REQUEST(0x80C), SAMPLE_REQUEST(0x82C),
    SAMPLE_REQUEST(0x82A), SAMPLE_REQUEST(0x82B),
};
#undef SAMPLE_REQUEST
#else
int sampleRequests[34][3] = {
    {0x831, 0, 0}, {0x832, 0, 0}, {0x833, 0, 0}, {0x834, 0, 0}, {0x835, 0, 0},
    {0x836, 0, 0}, {0x837, 0, 0}, {0x838, 0, 0}, {0x839, 0, 0}, {0x83A, 0, 0},
    {0x83B, 0, 0}, {0x83D, 0, 0}, {0x83E, 0, 0}, {0x83F, 0, 0}, {0x840, 0, 0},
    {0x841, 0, 0}, {0x842, 0, 0}, {0x843, 0, 0}, {0x827, 0, 0}, {0x828, 0, 0},
    {0x829, 0, 0}, {0x82A, 0, 0}, {0x82B, 0, 0}, {0x82C, 0, 0}, {0x82D, 0, 0},
    {0x82E, 0, 0}, {0x82F, 0, 0}, {0x830, 0, 0}, {0x824, 0, 0}, {0x825, 0, 0},
    {0x826, 0, 0}, {0x846, 0, 0}, {0x844, 0, 0}, {0x845, 0, 0},
};
#endif

/* The sample label pointers visit the slots in reverse storage order. */
extern const char sampleTrackCodes[34][8];

const char *sampleLabels[34] = {
    sampleTrackCodes[33], sampleTrackCodes[32], sampleTrackCodes[31],
    sampleTrackCodes[30], sampleTrackCodes[29], sampleTrackCodes[28],
    sampleTrackCodes[27], sampleTrackCodes[26], sampleTrackCodes[25],
    sampleTrackCodes[24], sampleTrackCodes[23], sampleTrackCodes[22],
    sampleTrackCodes[21], sampleTrackCodes[20], sampleTrackCodes[19],
    sampleTrackCodes[18], sampleTrackCodes[17], sampleTrackCodes[16],
    sampleTrackCodes[15], sampleTrackCodes[14], sampleTrackCodes[13],
    sampleTrackCodes[12], sampleTrackCodes[11], sampleTrackCodes[10],
    sampleTrackCodes[9], sampleTrackCodes[8], sampleTrackCodes[7],
    sampleTrackCodes[6], sampleTrackCodes[5], sampleTrackCodes[4],
    sampleTrackCodes[3], sampleTrackCodes[2], sampleTrackCodes[1],
    sampleTrackCodes[0],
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

extern char samplePlayerHeading[];
extern char samplePausedLabel[];
extern char samplePlayingLabel[];
extern char sampleSeekingLabel[];
extern char sampleBlankLabel[];
extern char sampleStoppedLabel[];

static const char sampleTrackFormat[] = " TRACK %02d %02d:%02d [%s]";
static const char sampleLineBreak[] = "\n";
static const char sampleVolumeFormat[] = "VOLUME : %3d%%[%04XH]\n";
static const char sampleAttenuationFormat[] = "AT-VOL : %3d%%[%02XH] %s\n";

extern char sampleMonoLabel[];
extern char sampleStereoLabel[];

#define SAMPLE_TRANSFER_FORMAT "TRF : %4d %4d %4d [%2d %2d %2d %2d %2d %2d %2d]\n"
#ifdef REGION_INTERNATIONAL
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/ovl4/console_audio", sampleMonoLabel);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/ovl4/console_audio", sampleStereoLabel);
const char sampleTransferFormat[] __attribute__((aligned(4))) = SAMPLE_TRANSFER_FORMAT;
#if defined(REGION_USA) && __GNUC__ == 2 && !defined(M2CTX)
/* FAKE(asm): the US disc has three nonzero bytes after the terminating NUL.
 * Preserve them as unmatched data before the next word-aligned input. */
__asm__(".pushsection .rodata, 1\n"
        "nonmatching sampleTransferTail, 3\n"
        "dlabel sampleTransferTail\n"
        ".incbin \"disc/usa/ovl4.text\", 0x201, 3\n"
        "enddlabel sampleTransferTail\n"
        ".popsection\n");
#endif
#else
#define sampleTransferFormat SAMPLE_TRANSFER_FORMAT
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_audio", sampleMonoLabel);
INCLUDE_RODATA("asm/jpn1/ovl4/nonmatchings/console_audio", sampleStereoLabel);
#endif

#ifdef REGION_EUR
#define SAMPLE_HZ 50
#else
#define SAMPLE_HZ 60
#endif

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
    queueTextf(samplePlayerHeading);
    if (PLAYER->flags & 1) {
        if (PLAYER->flags & 2) queueTextf(samplePausedLabel);
        else if (PLAYER->playing == PLAYER->selected) queueTextf(samplePlayingLabel);
        else if (gameDisplayState->vsyncTick & 4) queueTextf(sampleSeekingLabel);
        else queueTextf(sampleBlankLabel);
    } else queueTextf(sampleStoppedLabel);
    if ((~PLAYER->flags & 2) || (gameDisplayState->vsyncTick & 0x10)) {
        time = getCdStreamTicks();
        queueTextf((char *)sampleTrackFormat, PLAYER->selected, time / (60 * SAMPLE_HZ),
                   time / SAMPLE_HZ - (time / (60 * SAMPLE_HZ)) * 60, sampleLabels[PLAYER->playing]);
    }
    queueTextf((char *)sampleLineBreak);
    queueTextf((char *)sampleVolumeFormat, PLAYER->volume * 100 / 32767, PLAYER->volume);
    queueTextf((char *)sampleAttenuationFormat, PLAYER->attenuation * 100 / 255, PLAYER->attenuation,
               PLAYER->mono ? sampleMonoLabel : sampleStereoLabel);
    tr = (Transfer *)getBusyStreamSlot();
    if (tr) {
        queueTextf((char *)sampleTransferFormat,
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

#ifndef REGION_INTERNATIONAL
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
#endif
