#include "ace3/sound_stream.h"

unsigned char soundQueueReadIndex;
unsigned char soundQueueWriteIndex;
unsigned char engineVoicesStarted;
unsigned char engineSampleId0;
unsigned char engineSampleId1;
unsigned char engineSampleId2;
u8 engineVoiceSlot0;
u8 engineVoiceSlot1;
u8 engineVoiceSlot2;

static GameSampleDescriptor gameSampleDescriptors[144];
#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(gameSampleDescriptors) == 0xB40, "record table extent");
#endif

void startGameSpu(void)
{
    SpuStart();
}

void quitGameSpu(void)
{
    SpuQuit();
}

void initGameSound(void) {
    resetGameVoices();
    configureGameSpuMix(0);
    resetSoundTimers();
    initGameReverb();
    resetSoundQueue();
}

void configureGameSpuMix(int arg)
{
    int volume;

    gameSpuCommon.mask = 0x3C3;
    gameSpuCommon.mvol.left = 0x3FFF;
    gameSpuCommon.mvol.right = 0x3FFF;
    if (arg != 0)
        gameSpuCommon.cd.mix = 1;
    else
        gameSpuCommon.cd.mix = 0;
    gameSpuCommon.cd.reverb = 0;
    volume = gameDisplayState->cdVolume >> 1;
    gameSpuCommon.cd.volume.right = volume;
    gameSpuCommon.cd.volume.left = volume;
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameMasterVolume(short arg)
{
    gameSpuCommon.mask = 3;
    gameSpuCommon.mvol.left = arg;
    gameSpuCommon.mvol.right = arg;
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameCdVolume(int a) {
    SpuCommonAttr *p = &gameSpuCommon;

    p->mask = 0xC0;
    a = a << 6;
    p->cd.volume.right = a;
    p->cd.volume.left = a;
    SpuSetCommonAttr(p);
}

void setGameCdMix(int a0)
{
    gameSpuCommon.mask = 0x200;
    if (a0 != 0) {
        gameSpuCommon.cd.mix = 1;
    } else {
        gameSpuCommon.cd.mix = 0;
    }
    SpuSetCommonAttr(&gameSpuCommon);
}

void setGameCdReverb(int a0)
{
    SpuCommonAttr *p;

    gameSpuCommon.mask = 0x100;
    p = &gameSpuCommon;
    if (a0)
        p->cd.reverb = 1;
    else
        p->cd.reverb = 0;
    SpuSetCommonAttr(&gameSpuCommon);
}

void writeGameSpuRam(int addr, unsigned long *buf, unsigned long size)
{
    SpuSetTransferMode(1);
    SpuSetTransferStartAddr(addr);
    SpuWrite((unsigned char *)buf, size);
    SpuIsTransferCompleted(1);
}

typedef struct {
    u8 first, count;
    s16 dataWord;
    s32 address;
    u32 size;
} SampleBankHeader;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SampleBankHeader) == 12, "sample bank header");
_Static_assert(sizeof(GameSampleDescriptor) == 20, "sample descriptor stride");
#endif

void loadSampleBank(void *bank)
{
    SampleBankHeader *header = bank;
    GameSampleDescriptor *src;
    int i;

    src = (GameSampleDescriptor *)(header + 1);
    for (i = 0; i < header->count; i++) {
        gameSampleDescriptors[header->first + i] = src[i];
    }
    writeGameSpuRam(header->address,
                  (unsigned long *)((u8 *)bank + header->dataWord * 4),
                  header->size);
}

void initGameReverb(void)
{
    gameReverb.mask = 1;
    gameReverb.mode = 3;
    gameReverb.left = 0x1999;
    gameReverb.right = 0x1999;
    SpuSetReverbModeParam(&gameReverb);
}

void turnOffGameReverbMode(void)
{
    SpuReverbParam attr;

    attr.depth.mask = 1;
    attr.depth.mode = 0;
    SpuSetReverbModeParam(&attr.depth);
    SpuSetReverb(0);
}

void enableGameVoiceReverb(void)
{
    SpuClearReverbWorkArea(gameReverb.mode);
    gameReverb.mask = 6;
    SpuSetReverbDepth(&gameReverb);
    SpuSetReverb(1);
    SpuSetReverbVoice(1, 0xFFFFFF);
}

void disableGameVoiceReverb(void)
{
    struct {
        SpuReverbDepth depth;
        s32 delay;
        s32 feedback;
    } rev;

    rev.depth.mask = 6;
    rev.depth.left = 0;
    rev.depth.right = 0;
    SpuSetReverbDepth(&rev.depth);
    SpuSetReverb(0);
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuClearReverbWorkArea(gameReverb.mode);
}

int playGameSample(int a0)
{
    int c;

    if ((unsigned)(a0 - 0x2E) < 4)
        restartGameSample(a0);
    c = *(u8 *)&gameSampleDescriptors[a0];
    if (c != 0xFF || (c = reservePooledVoice()) != 0xFF) {
        initGameVoice(a0, c);
        return c;
    }
    return 0xFF;
}

int findPooledVoiceBySample(int);

s32 restartGameSample(s32 id)
{
    int voice = *(u8 *)&gameSampleDescriptors[id];
    /* FAKE(asm): keep the two sentinel lifetimes separate in s1 and s3.
     * Reload the sample ID in a0 after each call for the next delay slot. */
    register int invalid __asm__("$17");
    register int failure __asm__("$19");
    register int arg __asm__("$4");
    __asm__ volatile("" : : : "$4");
    invalid = 0xFF;
    arg = id;

    if (voice == invalid) {
        failure = invalid;
        voice = findPooledVoiceBySample(arg);
        arg = id;

        if (voice == invalid) {
            voice = reservePooledVoice();
            arg = id;
            if (voice == failure)
                goto failed; /* FAKE(goto): the failure exit follows the success path. */
        }
    }
    initGameVoice(arg, voice);
    return voice;

failed:
    /* FAKE(asm): keep the failure return out of the preceding branch slot. */
    __asm__ volatile("" : : : "memory");
    return 0xFF;
}

int playGameSampleOnVoice(int a0, int a1)
{
    if (a1 == 0xFF)
        return a1;
    initGameVoice(a0, a1);
    return a1;
}

int playGameSampleOnFreeVoice(int sampleId)
{
    int v;

    v = reservePooledVoice();
    if (v == 0xFF)
        return 0xFF;
    initGameVoice(sampleId, v);
    return v;
}

int findPooledVoiceBySample(int c) {
    int i;
    for (i = 12; i < 0x18; i++) {
        if (gameVoices[i].sampleIndex == c) {
            return i;
        }
    }
    return 0xFF;
}

int reservePooledVoice(void)
{
    int i;

    for (i = 12; i < 0x18; i++) {
        if (gameVoices[i].state == 0) {
            gameVoices[i].state = 2;
            return i;
        }
    }
    return 0xFF;
}

int getGameVoiceState(int a0)
{
    if (a0 == 0xFF)
        return 0xFF;
    return gameVoices[a0].state;
}

int requestGameVoiceKeyOff(s32 idx)
{
    u8 *p;

    if ((unsigned)idx >= 24)
        return 0xFF;
    p = (u8 *)gameVoices + idx * 20;
    p[1] = 2;
    return idx;
}

void stopAllGameVoices(void)
{
    int i;

    for (i = 0; i < 0x18; i++)
        releaseGameVoice(i);

    SpuSetKey(0, 0xFFFFFF);
}

int setGameVoiceNote(int idx, u16 val)
{
    char *base;
    GameVoice *voice;
    u8 flags;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    base = (char *)gameVoices;
    voice = (GameVoice *)(base + idx * sizeof(GameVoice));
    flags = voice->flags;
    voice->note = val;
    voice->flags = flags | 0x10;
    return idx;
}

short getGameSampleDefaultNote(int idx)
{
    return gameSampleDescriptors[idx].defaultNote;
}

int getGameSampleDefaultNoteAndVolumes(int idx, unsigned short *a1, unsigned short *a2)
{
    GameSampleDescriptor *base = gameSampleDescriptors;
    GameSampleDescriptor *p = base + idx;
    *a1 = p->left;
    *a2 = p->right;
    return p->defaultNote;
}

int setGameVoiceVolume(int idx, short x, short y)
{
    GameVoice *p;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    if (x >= 0x4000)
        x = 0x3FFF;
    if (y >= 0x4000)
        y = 0x3FFF;
    p = &gameVoices[idx];
    p->volume.left = x;
    p->volume.right = y;
    p->flags |= 0x10;
    return idx;
}

int setGameVoiceLevelTarget(unsigned i, int x, int y)
{
    char *p;
    int v;

    if (i < 0x18) {
        p = (char *)&gameVoices[i];
        ((GameVoice *)p)->levelFramesRemaining = y;
        v = (x << 7) / 100;
        p[0x10] = v;
        return v;
    }
    return 0xFF;
}

void applyGameVoiceVolumeAndNote(s32 idx)
{
    SpuVoiceAttr attr;
    GameVoice *p;
    s32 scale;
    s32 l;

    scale = gameDisplayState->voiceVolume;
    p = &gameVoices[idx];
    attr.voice = 1 << idx;
    attr.mask = 0x23;
    if (gameDisplayState->audioFlags & 1) {
        l = (abs(p->volume.left) + abs(p->volume.right)) * scale >> 9;
        l = (l * p->currentLevel) >> 7;
        attr.volume.left = l;
        attr.volume.right = l;
    } else {
        l = (p->volume.left * scale) >> 8;
        if (p->currentLevel == 0x80) {
            attr.volume.left = l;
        } else {
            attr.volume.left = (l * p->currentLevel) >> 7;
        }
        l = (p->volume.right * scale) >> 8;
        if (p->currentLevel == 0x80) {
            attr.volume.right = l;
        } else {
            attr.volume.right = (l * p->currentLevel) >> 7;
        }
    }
    attr.note = (u16)p->note;
    SpuSetVoiceAttr(&attr);
}

void applyGameVoiceAttributes(s32 idx)
{
    SpuVoiceAttr attr;
    GameVoice *voice = &gameVoices[idx];
    GameDisplayState *g = gameDisplayState;
    GameSampleDescriptor *sample = &gameSampleDescriptors[voice->sampleIndex];
    int volume = g->voiceVolume;
    int left, right, level;

    attr.voice = 1U << idx;
    attr.mask = 0x600E3;
    if (g->audioFlags & 1) {
        left = voice->volume.left;
        right = voice->volume.right;
        if (left < 0)
            left = -left;
        if (right < 0)
            right = -right;
        left += right;
        level = (volume * left) >> 9;
        attr.volume.left = level;
        attr.volume.right = level;
    } else {
        left = volume;
        attr.volume.left = (voice->volume.left * left) >> 8;
        attr.volume.right = (voice->volume.right * left) >> 8;
    }
    attr.note = voice->note;
    attr.sample_note = sample->sampleNote;
    attr.addr = sample->address;
    attr.adsr1 = sample->adsr1;
    attr.adsr2 = sample->adsr2;
    SpuSetVoiceAttr(&attr);
}

/* The per-frame voice update: sets the volumes for the current mode, keys on
 * the voices flagged 1, steps each level toward its target, reads the key
 * status back to age or release voices, then keys off the ones flagged 2. */
void updateGameVoices(void)
{
    void tickSoundTimers(void);
    void stepSoundQueue(void);
    char status[24];
    s32 i;
    u32 keys;
    s32 mode;

    mode = getActiveStreamId() & 0x7FF;
#if defined(REGION_USA)
    if (mode < 49 || mode == 75 || mode == 77 || mode == 78 || mode == 87) {
#elif defined(REGION_EUR)
    if (mode < 42 || mode == 68 || mode == 70 || mode == 71) {
#else
    if (mode == 0x1E6 || (u32)(mode - 0x23) < 0x24) {
#endif
        setGameCdVolume(gameDisplayState->cdVolume);
    } else {
        setGameCdVolume(gameDisplayState->voiceVolume);
    }
    if (gameDisplayState->flags & 0x20000000) {
        setGameMasterVolume(0);
    } else {
        setGameMasterVolume(0x3FFF);
    }
    if (~gameDisplayState->flags & 0x20000000) {
        tickSoundTimers();
    }
    stepSoundQueue();
    keys = 0;
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 1) {
            keys |= 1 << i;
            gameVoices[i].flags &= 0xFE;
            applyGameVoiceAttributes(i);
            if (gameVoices[i].flags & 0x10) {
                gameVoices[i].flags &= 0xEF;
            }
        }
        if (gameVoices[i].levelFramesRemaining > 0) {
            gameVoices[i].currentLevel += (gameVoices[i].targetLevel - gameVoices[i].currentLevel) / gameVoices[i].levelFramesRemaining;
            if (gameVoices[i].levelFramesRemaining > 0) {
                gameVoices[i].levelFramesRemaining--;
            }
        } else {
            gameVoices[i].currentLevel = gameVoices[i].targetLevel;
        }
        if (gameVoices[i].currentLevel != 0x80) {
            gameVoices[i].flags |= 0x10;
        }
        if (gameVoices[i].flags & 0x10) {
            applyGameVoiceVolumeAndNote(i);
            gameVoices[i].flags &= 0xEF;
        }
    }
    SpuSetKey(1, keys);
    SpuGetAllKeysStatus(status);
    for (i = 0; i < 24; i++) {
        u8 *timer = &gameVoices[i].keyOffTimer;

        if (status[i] == 1) {
            *timer = 8;
        } else if (status[i] != 2) {
            if (status[i] == 0) {
                if (gameVoices[i].state != 0) {
                    gameVoices[i].flags = 4;
                }
            } else if (*timer == 0 || --*timer == 0) {
                requestGameVoiceKeyOff(i);
            }
        }
    }
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 4) {
            releaseGameVoice(i);
        }
    }
    keys = 0;
    for (i = 0; i < 24; i++) {
        if (gameVoices[i].flags & 2) {
            keys |= 1 << i;
        }
    }
    SpuSetKey(0, keys);
}

int initGameVoice(int sample, int idx)
{
    GameVoice *p;
    GameSampleDescriptor *q;
    s16 t;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags = 1;
    p->keyOffTimer = 0x10;
    p->state = 1;
    q = &gameSampleDescriptors[sample];
    p->sampleIndex = sample;
    p->initialVolume.left = p->volume.left = q->left;
    p->initialVolume.right = p->volume.right = q->right;
    p->note = t = q->defaultNote;
    p->initialNote = t;
    p->targetLevel = 0x80;
    p->currentLevel = 0x80;
    p->levelFramesRemaining = 0;
    return idx;
}

int releaseGameVoice(int idx)
{
    GameVoice *p;

    if (idx == 0xFF)
        return 0xFF;

    p = &gameVoices[idx];
    p->sampleIndex = 0xFF;
    p->flags = 0;
    p->keyOffTimer = 0;
    p->targetLevel = 0x80;
    p->currentLevel = 0x80;
    p->levelFramesRemaining = 0;
    p->state = 0;
    return idx;
}

void resetGameVoices(void)
{
    int i;
    GameVoice *p;

    for (i = 0; i < 24; i++) {
        p = &gameVoices[i];
        p->sampleIndex = 0xFF;
        p->flags = 0;
        p->keyOffTimer = 0;
        p->state = 0;
        p->targetLevel = 0x80;
        p->currentLevel = 0x80;
        p->levelFramesRemaining = 0;
    }
}

int offsetPackedNote(int a0, int a1)
{
    int v;

    v = ((a0 & 0xFF00) >> 1) | (a0 & 0x7F);
    a1 += v;
    return (short)(((a1 & 0x7F80) << 1) | (a1 & 0x7F));
}

int restoreGameVoice(int idx)
{
    GameVoice *p;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags |= 0x10;
    p->volume = p->initialVolume;
    p->note = p->initialNote;
    return idx;
}

/* PROTO: Callers discard v0. A void signature shortens the final clamp. */
s32 updateSoundDirection(void *a0, s32 *a1, VECTOR *a2)
{
    MATRIX m;
    VECTOR v;
    VECTOR out;
    s32 d;
    s32 t;

    d = worldDistance(a1, a2);
    if (((VoiceSourceMotion *)a0)->distance == 0 || ((VoiceSourceMotion *)a0)->distance == 0x100000) {
        ((VoiceSourceMotion *)a0)->closingDelta = 0;
    } else {
        ((VoiceSourceMotion *)a0)->closingDelta = ((VoiceSourceMotion *)a0)->distance - d;
    }
    t = ((VoiceSourceMotion *)a0)->closingDelta;
    if (t < 0) {
        t = -t;
    }
    if (t >= 0x12D) {
        ((VoiceSourceMotion *)a0)->closingDelta = 0;
    }
    ((VoiceSourceMotion *)a0)->distance = d;
    buildTransposedYxzRotationQ12((SVECTOR *)(a1 + 4), &m);
    v.vx = (a2->vx - a1[0]) >> 12;
    v.vy = (a2->vy - a1[1]) >> 12;
    v.vz = (a2->vz - a1[2]) >> 12;
    ApplyMatrixLV(&m, &v, &out);
    ((VoiceSourceMotion *)a0)->listenerAngle = angleAtan2(out.vz, out.vx) & 0x3FFF;
    if (out.vz >= 0) {
        ((VoiceSourceMotion *)a0)->blendOffset += 0x100;
    } else {
        ((VoiceSourceMotion *)a0)->blendOffset -= 0x100;
    }
    if (((VoiceSourceMotion *)a0)->blendOffset > 0x400) {
        ((VoiceSourceMotion *)a0)->blendOffset = 0x400;
    } else if (((VoiceSourceMotion *)a0)->blendOffset < -0x400) {
        ((VoiceSourceMotion *)a0)->blendOffset = -0x400;
    }
}

void resetSoundDirection(void *a0)
{
    *(int *)(a0 + 4) = 0;
    *(int *)(a0 + 0) = 0x100000;
    *(short *)(a0 + 8) = 0;
    *(short *)(a0 + 0xA) = 0;
}

s32 attenuateGameVoiceByDistance(s32 idx, VoiceSourceMotion *src, s32 shift)
{
    GameVoice *p;
    s32 v, result;

    if (idx == 0xFF)
        return 0xFF;
    p = &gameVoices[idx];
    p->flags |= 0x10;
    v = (u32)src->distance << shift;
    v = 0x3FFFU - (u32)v;
    if (v < 0)
        v = 0;
    if (v > 0x4000)
        v = 0x4000;
    v = v * v;
    v >>= 14;
    result = p->volume.left * v;
    p->volume.right = result >> 14;
    p->volume.left = p->volume.right;
    return idx;
}

#include "angle_tables.inc"

s32 panGameVoiceByDirection(s32 idx, void *arg)
{
    GameVoice *p;
    s32 x, a, lim, px, py;

    if (idx == 0xFF) {
        return 0xFF;
    }
    p = &gameVoices[idx];
    p->flags |= 0x10;
    x = p->volume.left;
    a = (((VoiceSourceMotion *)arg)->listenerAngle >> 1) & 0x3FFF;
    px = x * angleSinTable[a];
    py = x * angleSinTable[a + 0x1000];
    p->volume.left = px >> 14;
    p->volume.right = py >> 14;
    if (p->volume.left < 0) {
        p->volume.left = -p->volume.left;
    }
    if (p->volume.right < 0) {
        p->volume.right = -p->volume.right;
    }
    lim = 0x4000 - (((VoiceSourceMotion *)arg)->distance << 6);
    if (lim < 0) {
        lim = 0;
    }
    x = (x * lim) >> 14;
    if (p->volume.left < x) {
        p->volume.left = x;
    }
    if (p->volume.right < x) {
        p->volume.right = x;
    }
    if (p->volume.left >= 0x4000) {
        p->volume.left = 0x3FFF;
    }
    if (p->volume.right >= 0x4000) {
        p->volume.right = 0x3FFF;
    }
    return idx;
}

int invertLeftVolumeForNegativeOffset(int idx, int a1)
{
    char *p;
    unsigned short h;

    if (idx == 0xFF) return 0xFF;
    p = (char *)&gameVoices[idx];
    p[1] |= 0x10;
    if (a1 < 0) {
        h = *(unsigned short *)(p + 4);
        h = -h;
        *(unsigned short *)(p + 4) = h;
    }
    return idx;
}

s32 mixVoicePair(s32 src, s32 dst, VoiceSourceMotion *source)
{
    GameVoice *from;
    GameVoice *to;
    u8 negative;
    s32 co, si;
    s16 offset;
    int angle;

    if (src == 0xFF) {
        return src;
    }
    if (dst == 0xFF) {
        return 0xFF;
    }
    from = &gameVoices[src];
    from->flags |= 0x10;
    to = &gameVoices[dst];
    to->flags |= 0x10;
    to->note = from->note;
    if (to->volume.left < 0) {
        negative = 1;
    } else {
        negative = ((u16)to->volume.right >> 14) & 2;
    }
    offset = source->blendOffset;
    if (offset > 0x400) {
        to->volume.left = 0;
        to->volume.right = 0;
    } else if (offset < -0x400) {
        to->volume.left = from->volume.left;
        to->volume.right = from->volume.right;
        from->volume.left = 0;
        from->volume.right = 0;
    } else {
        angle = (offset + 0x400) * 2;
        to->volume.left = (from->volume.left * (co = angleSinTable[(angle & 0x3FFF) + 0x1000])) >> 14;
        to->volume.right = (from->volume.right * co) >> 14;
        from->volume.left = (from->volume.left * (si = angleSinTable[angle & 0x3FFF])) >> 14;
        from->volume.right = (from->volume.right * si) >> 14;
    }
    if (negative == 1) {
        to->volume.left = -to->volume.left;
    } else if (negative == 2) {
        to->volume.right = -to->volume.right;
    } else if (to->volume.left > to->volume.right) {
        to->volume.right = -to->volume.right;
    } else {
        to->volume.left = -to->volume.left;
    }
    return src;
}

int adjustVoiceNoteForDistanceChange(int idx, int *arg) {
    char *s0;
    int v1;

    if (idx == 0xFF) return idx;
    s0 = (char *)gameVoices + idx * 20;
    ((GameVoice *)s0)->flags |= 0x10;
    v1 = ((arg[1] + 0x470) * 0x200) / 0x8E0;
    if (v1 < 0) v1 = 0;
    if (v1 >= 0x200) v1 = 0x1FF;
    ((GameVoice *)s0)->note = offsetPackedNote(((GameVoice *)s0)->initialNote, audioPitchCurve[v1]);
    return idx;
}

void initApproachSound(u8 *p, u8 a, u8 b, s16 c, u8 d)
{
    int t;

    t = 0xFF;
    p[0] = 0;
    p[1] = a;
    p[2] = b;
    *(s16 *)(p + 4) = c;
    p[3] = t;
    p[6] = d;
}

u8 updateApproachSound(void *a_, void *b_)
{
    VoiceSourceMotion *a = a_;
    ApproachVoiceState *b = b_;
    u8 t;

    if (b->triggered == 0 && (u32)a->distance < b->distanceLimit) {
        t = b->closingThreshold;
        if (t < a->closingDelta) {
            b->triggered = 1;
            if (a->blendOffset >= 0) {
                b->voiceIndex = playGameSampleOnFreeVoice(b->nonnegativeSample);
            } else {
                b->voiceIndex = playGameSampleOnFreeVoice(b->negativeSample);
            }
        } else if ((t >> 1) < a->closingDelta) {
            b->triggered = 1;
            b->voiceIndex = playGameSample(rand() % 3 + 10);
        }
        offsetGameVoiceNote(b->voiceIndex, -(rand() & 0x3FF));
    }
    if (b->triggered == 1) {
        if (b->voiceIndex != 0xFF) {
            if (gameVoices[b->voiceIndex].state == 0) {
                b->voiceIndex = 0xFF;
                b->triggered = 0;
            }
        }
    }
    return b->voiceIndex;
}

void initVoiceModulation(u8 *modulation, u8 initialValue)
{
    modulation[0] = 0;
    modulation[1] = initialValue;
}

void setVoiceVolumeModulation(unsigned char *a0, unsigned char a1, unsigned char a2)
{
    unsigned char v = a0[0];
    a0[2] = a1;
    *(short *)(a0 + 4) = a2;
    *(short *)(a0 + 8) = 0;
    a0[0] = v | 1;
}

void setVoiceNoteModulation(u8 *a0, u8 a1, unsigned short a2)
{
    unsigned char v = a0[0];
    a0[3] = a1;
    *(short *)(a0 + 6) = a2 & 0xFF;
    *(short *)(a0 + 0xA) = 0;
    a0[0] = v | 2;
}

int stepVoiceModulation(EffA *p)
{
    GameVoice *q;

    if (p->idx == 0xFF)
        return 0xFF;
    q = &gameVoices[p->idx];
    if (p->flags & 1) {
        int t = ((p->c << 14) / p->n1);
        int d = (angleSinTable[t & 0x3FFF] * p->a) >> 14;
        q->volume.left += d;
        q->volume.right += d;
        if (q->volume.left >= 0x4000)
            q->volume.left = 0x3FFF;
        if (q->volume.right >= 0x4000)
            q->volume.right = 0x3FFF;
        if (q->volume.left < 0)
            q->volume.left = 0;
        if (q->volume.right < 0)
            q->volume.right = 0;
        p->c++;
        if (!(p->c < p->n1))
            p->c = 0;
    }
    if (p->flags & 2) {
        int t = ((p->d << 14) / p->n2);
        int m = angleSinTable[t & 0x3FFF] * p->b;
        q->note = offsetPackedNote(q->note, (m << 2) >> 16);
        p->d++;
        if (!(p->d < p->n2))
            p->d = 0;
    }
    return p->idx;
}

int offsetGameVoiceNote(int id, int arg)
{
    short a1 = arg;
    GameVoice *p;
    int v;

    if (id == 0xFF)
        return id;
    p = &gameVoices[id];
    p->flags |= 0x10;
    v = offsetPackedNote(p->note, a1);
    p->note = v;
    return id;
}

void resetSoundTimers(void)
{
    int i;

    for (i = 0; i < 8; i++)
        clearSoundTimer(i);
}

void clearSoundTimer(int i)
{
    soundTimers[i].id = 0xFF;
    soundTimers[i].frames = -1;
}

int scheduleGameSample(unsigned char a0, short a1)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (soundTimers[i].frames == -1) {
            soundTimers[i].id = a0;
            soundTimers[i].frames = a1;
            return i;
        }
    }
    return -1;
}

void tickSoundTimers(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        int t = soundTimers[i].frames;
        unsigned short u = soundTimers[i].frames;
        if (t >= 0 && (soundTimers[i].frames = u - 1) == 0) {
            playGameSample(soundTimers[i].id);
            clearSoundTimer(i);
        }
    }
}

void resetSoundQueue(void)
{
    int i;

    soundQueueReadIndex = 0;
    soundQueueWriteIndex = 0;
    for (i = 0; i < 32; i++) {
        queuedSounds[i].sound = 0xFF;
        queuedSounds[i].voice = 0xFF;
        queuedSounds[i].frames = -1;
    }
}

void queueDelayedSound(s32 delay, s32 sound)
{
    QueuedSound *p = &queuedSounds[soundQueueWriteIndex];
    s16 *frames = &p->frames;

    *frames = delay;
    p->sound = sound;
    soundQueueWriteIndex = (soundQueueWriteIndex + 1) & 31;
}

void stepSoundQueue(void)
{
    QueuedSound *p = &queuedSounds[soundQueueReadIndex];
    s16 *frames = &p->frames;

    if (p->voice != 0xFF) {
        if (!gameVoices[p->voice].state) {
            /* FAKE(asm): keep the -1 load out of the active-voice branch delay slot. */
            __asm__ volatile("" : : : "memory");
            p->voice = 0xFF;
            p->sound = 0xFF;
            *frames = -1;
            soundQueueReadIndex = (soundQueueReadIndex + 1) & 31;
        }
    } else if (*frames != -1) {
        if (~gameDisplayState->flags & 0x20000000) {
            if (*frames == 0)
                p->voice = playGameSample(p->sound);
            (*frames)--;
        }
    } else {
        soundQueueWriteIndex = soundQueueReadIndex;
    }
}

void playGameSampleAtPosition(s32 a0, void *a1, s32 a2)
{
    VoiceSourceMotion v;
    int h;
    unsigned char t = a2;
    void *p = a1;

    h = playGameSample(a0);
    if (h != 0xFF) {
        updateSoundDirection(&v, &stageScene->activeCamera->positionX, p);
        attenuateGameVoiceByDistance(h, &v, t);
        panGameVoiceByDirection(h, &v);
        invertLeftVolumeForNegativeOffset(h, v.blendOffset);
        offsetGameVoiceNote(h, (rand() & 0x3FF) - 0x200);
    }
}

void retriggerGameSampleAtPosition(s32 a0, void *a1, s32 a2)
{
    VoiceSourceMotion v;
    int h;
    unsigned char t = a2;
    void *p = a1;

    h = restartGameSample(a0);
    if (h != 0xFF) {
        updateSoundDirection(&v, &stageScene->activeCamera->positionX, p);
        attenuateGameVoiceByDistance(h, &v, t);
        panGameVoiceByDirection(h, &v);
        invertLeftVolumeForNegativeOffset(h, v.blendOffset);
        offsetGameVoiceNote(h, (rand() & 0x3FF) - 0x200);
    }
}

/* Both callers discard the result. The int signature preserves the loop delay slots. */
int initTrackedSlots(int count)
{
    int i;

    slotChannels.count = count;
    for (i = 0; i < count; i++) {
        slotChannels.ids[0][i] = 3 * i + 6;
        slotChannels.ids[1][i] = 3 * i + 7;
        slotChannels.ids[2][i] = 3 * i + 8;
        trackedSlots[i].pendingVoiceFlags = 0;
        trackedSlots[i].objectIndex = -1;
        resetSoundDirection(&trackedSlots[i].direction);
        trackedSlots[i].alternate[0] = 0;
        trackedSlots[i].thirdVolume.right = 0;
        trackedSlots[i].thirdVolume.left = 0;
        trackedSlots[i].secondVolume.right = 0;
        trackedSlots[i].secondVolume.left = 0;
        trackedSlots[i].firstVolume.right = 0;
        trackedSlots[i].firstVolume.left = 0;
    }
    for (; i < 4; i++) {
        slotChannels.ids[0][i] = 0xFF;
        slotChannels.ids[1][i] = 0xFF;
        slotChannels.ids[2][i] = 0xFF;
    }
}

void resetTrackedSlots(void)
{
    int i;

    slotChannels.count = 0;
    for (i = 0; i < 4; i++) {
        requestGameVoiceKeyOff(slotChannels.ids[0][i]);
        requestGameVoiceKeyOff(slotChannels.ids[1][i]);
        requestGameVoiceKeyOff(slotChannels.ids[2][i]);
        slotChannels.ids[0][i] = 0xFF;
        slotChannels.ids[1][i] = 0xFF;
        slotChannels.ids[2][i] = 0xFF;

        trackedSlots[i].pendingVoiceFlags = 0;
        trackedSlots[i].objectIndex = -1;
        resetSoundDirection(&trackedSlots[i].direction);
        trackedSlots[i].alternate[0] = 0;
    }
}

void setTrackedSlotDistance(int idx, int val)
{
    trackedSlots[idx].direction.distance = val;
}

#ifdef REGION_INTERNATIONAL
extern u16 movieFramesLeft;
extern u8 trackedVoiceByType[64];
#else
extern u8 trackedVoiceByType[48];
#endif

void selectTrackedVoicePreset(int a0, int a1)
{
    unsigned short v;

    v = sceneObjectSlots[a1]->objectTypeId;
    if (v < sizeof(trackedVoiceByType)) {
        trackedSlots[a0].preset = trackedVoiceByType[v & 0x3F];
    }
}

/* Assigns the wanted objects to the tracked slots: a slot already holding an
 * object keeps it, the rest take the remaining objects in order (-1 frees the
 * slot). out[j] receives the slot used for ids[j]. */
void assignTrackedSlots(s32 *ids, s32 *out)
{
    s32 i;
    s32 j;
    u8 slots;
    u8 taken;

    slots = 0;
    taken = 0;
    for (i = 0; i < slotChannels.count; i++) {
        if (!((slots >> i) & 1)) {
            for (j = 0; j < slotChannels.count; j++) {
                if (!((taken >> j) & 1) && trackedSlots[i].objectIndex == ids[j]) {
                    out[j] = i;
                    slots |= 1 << i;
                    taken |= 1 << j;
                    break;
                }
            }
        }
    }
    for (i = 0; i < slotChannels.count; i++) {
        if (!((slots >> i) & 1)) {
            for (j = 0; j < slotChannels.count; j++) {
                if (!((taken >> j) & 1)) {
                    trackedSlots[i].objectIndex = ids[j];
                    if (ids[j] == -1) {
                        trackedSlots[i].pendingVoiceFlags |= 2;
                        resetSoundDirection(&trackedSlots[i].direction);
                    } else {
                        trackedSlots[i].pendingVoiceFlags |= 1;
                        selectTrackedVoicePreset(i, ids[j]);
                    }
                    out[j] = i;
                    slots |= 1 << i;
                    taken |= 1 << j;
                    break;
                }
            }
        }
    }
}

extern TrackedVoicePreset trackedVoicePresets[5];
void limitGameVoiceVolumeStep(unsigned char a0, VoiceVolume *p1, VoiceVolume *p2, int a3);

/* Each slot drives three channels. The first and third also run effect envelopes. */
void updateTrackedVoices(void *listener)
{
#ifdef REGION_INTERNATIONAL
    enum { TRACKED_VOLUME_PERCENT = 60 };
#else
    enum { TRACKED_VOLUME_PERCENT = 30 };
#endif
    s32 i;
    s32 step;
    TrackedSlot *slot;
    TrackedVoicePreset *pre;
    VECTOR *pos;
    u8 first, second, third;
    VoiceSourceMotion *dir;
    u8 *alternate;
    u8 *firstEffect;
    u8 *thirdEffect;

    for (i = 0; i < slotChannels.count; i++) {
        slot = &trackedSlots[i];
        pre = &trackedVoicePresets[slot->preset];
        pos = &trackedSlots[i].pose.position;
        dir = &trackedSlots[i].direction;
        alternate = trackedSlots[i].alternate;
        firstEffect = (u8 *)&trackedSlots[i].firstEffect;
        thirdEffect = (u8 *)&trackedSlots[i].thirdEffect;
        first = slotChannels.ids[0][i];
        second = slotChannels.ids[1][i];
        third = slotChannels.ids[2][i];
        if (first == 0xFF || second == 0xFF || third == 0xFF) {
            continue;
        }
        if (slot->pendingVoiceFlags & 1) {
            slot->pendingVoiceFlags &= ~1;
            playGameSampleOnVoice(pre->samples[0], first);
            playGameSampleOnVoice(pre->samples[1], second);
            playGameSampleOnVoice(pre->samples[2], third);
            gameVoices[first].initialNote = offsetPackedNote(gameVoices[first].initialNote, (s16)(first << 4));
            gameVoices[second].initialNote = offsetPackedNote(gameVoices[second].initialNote, (s16)(second << 4));
            gameVoices[third].initialNote = offsetPackedNote(gameVoices[third].initialNote, (s16)(third << 4));
            initApproachSound(alternate, pre->alternate[0], pre->alternate[1], pre->distanceLimit, pre->levelThreshold);
            initVoiceModulation(firstEffect, first);
            setVoiceVolumeModulation(firstEffect, pre->counts[0], pre->parameters[0]);
            setVoiceNoteModulation(firstEffect, pre->counts[1], pre->parameters[2]);
            initVoiceModulation(thirdEffect, third);
            setVoiceVolumeModulation(thirdEffect, pre->counts[2], pre->parameters[4]);
            setVoiceNoteModulation(thirdEffect, pre->counts[3], pre->parameters[6]);
        } else if (slot->pendingVoiceFlags & 2) {
            slot->pendingVoiceFlags &= ~2;
            setGameVoiceVolume(first, 0, 0);
            setGameVoiceVolume(second, 0, 0);
            setGameVoiceVolume(third, 0, 0);
            continue;
        }
        if (slot->objectIndex == -1) {
            setGameVoiceVolume(first, 0, 0);
            setGameVoiceVolume(second, 0, 0);
            setGameVoiceVolume(third, 0, 0);
            continue;
        }
        updateSoundDirection(dir, listener, pos);
        setGameVoiceVolume(third, 0x1000, 0x1000);
        stepVoiceModulation((EffA *)thirdEffect);
        attenuateGameVoiceByDistance(third, dir, 4);
        panGameVoiceByDirection(third, dir);
        restoreGameVoice(first);
        stepVoiceModulation((EffA *)firstEffect);
        attenuateGameVoiceByDistance(first, dir, 2);
        panGameVoiceByDirection(first, dir);
        adjustVoiceNoteForDistanceChange(first, (int *)dir);
        mixVoicePair(first, second, dir);
        if (pos->vy < (s32)0xFF400000) {
            updateApproachSound(dir, alternate);
            if (alternate[0] == 1) {
                restoreGameVoice(alternate[3]);
                panGameVoiceByDirection(alternate[3], dir);
                adjustVoiceNoteForDistanceChange(alternate[3], (int *)dir);
                if (stageScene->sceneState & 0x20) {
                    gameVoices[alternate[3]].volume.left /= 2;
                    gameVoices[alternate[3]].volume.right /= 2;
                }
            }
        }
        if (stageScene->sceneState & 0x20) {
            gameVoices[first].volume.left = gameVoices[first].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[first].volume.right = gameVoices[first].volume.right * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[second].volume.left = gameVoices[second].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[second].volume.right = gameVoices[second].volume.right * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[third].volume.left = gameVoices[third].volume.left * TRACKED_VOLUME_PERCENT / 100;
            gameVoices[third].volume.right = gameVoices[third].volume.right * TRACKED_VOLUME_PERCENT / 100;
            step = 0x800;
#ifdef REGION_INTERNATIONAL
            if (gameDisplayState->stageIndex == 4 && movieFramesLeft < 30) {
                int left = gameVoices[first].volume.left;
                int gain = movieFramesLeft;

                gameVoices[first].volume.left = left * gain / 80;
                gameVoices[first].volume.right = gameVoices[first].volume.right * gain / 80;
                gameVoices[second].volume.left = gameVoices[second].volume.left * gain / 80;
                gameVoices[second].volume.right = gameVoices[second].volume.right * gain / 80;
                gameVoices[third].volume.left = gameVoices[third].volume.left * gain / 80;
                gameVoices[third].volume.right = gameVoices[third].volume.right * gain / 80;
            } else if (gameDisplayState->stageIndex == 10) {
                gameVoices[first].volume.left = 0;
                gameVoices[first].volume.right = 0;
                gameVoices[second].volume.left = 0;
                gameVoices[second].volume.right = 0;
                gameVoices[third].volume.left = 0;
                gameVoices[third].volume.right = 0;
            }
#endif
        } else {
            step = 0x200;
        }
        limitGameVoiceVolumeStep(first, &gameVoices[first].volume, &trackedSlots[i].firstVolume, step);
        limitGameVoiceVolumeStep(second, &gameVoices[second].volume, &trackedSlots[i].secondVolume, step);
        limitGameVoiceVolumeStep(third, &gameVoices[third].volume, &trackedSlots[i].thirdVolume, step);
        slot->firstVolume = gameVoices[first].volume;
        slot->secondVolume = gameVoices[second].volume;
        slot->thirdVolume = gameVoices[third].volume;
    }
}

void limitGameVoiceVolumeStep(unsigned char a0, VoiceVolume *p1, VoiceVolume *p2, int a3)
{
    int dx, dy;
    int m = -a3;

    dx = p1->left - p2->left;
    if (dx < m)
        dx = m;
    if (a3 < dx)
        dx = a3;
    dx += p2->left;
    dy = p1->right - p2->right;
    if (dy < m)
        dy = m;
    if (a3 < dy)
        dy = a3;
    dy += p2->right;
    setGameVoiceVolume(a0, (short)dx, (short)dy);
}

void initEngineVoiceState(void)
{
    engineVoiceSlot2 = 0xFF;
    engineVoiceSlot1 = 0xFF;
    engineVoiceSlot0 = 0xFF;
    engineSampleId1 = 0x54;
    engineVoicesStarted = 0;
    engineSampleId0 = 0;
    engineSampleId2 = 0x55;
}

void stopEngineVoices(void)
{
    requestGameVoiceKeyOff(engineVoiceSlot0);
    requestGameVoiceKeyOff(engineVoiceSlot1);
    requestGameVoiceKeyOff(engineVoiceSlot2);
    engineVoiceSlot2 = 0xFF;
    engineVoiceSlot1 = 0xFF;
    engineVoiceSlot0 = 0xFF;
}

/* Updates the three engine sounds from the flight state: starts them on the
 * first call, then sets each one's pitch and stereo volume. Retail keeps v0
 * live to the exit, so it is not a void function, though it sets no value. */
s32 updateEngineVoices(FlightAudio *audio)
{
    /* The fields of a gameSampleDescriptors record this function reads. */
    typedef struct {
        char pad0[4];
        u16 left;
        u16 right;
        s16 pitch;
        char padA[10];
    } Sound;
#define SOUNDS ((Sound *)gameSampleDescriptors)
    s32 t;
    s32 v;
    s32 u;

    if (engineVoicesStarted == 0) {
        engineVoiceSlot0 = playGameSample(engineSampleId0);
        engineVoiceSlot1 = playGameSample(engineSampleId1);
        engineVoiceSlot2 = playGameSample(engineSampleId2);
        engineVoicesStarted++;
    }
    if (engineVoiceSlot2 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot2, offsetPackedNote(SOUNDS[engineSampleId2].pitch, (s16)audio->throttle >> 4));
        t = (s16)audio->throttle >> 2;
        setGameVoiceVolume(engineVoiceSlot2, SOUNDS[engineSampleId2].left + t, SOUNDS[engineSampleId2].right + t);
    }
    if (engineVoiceSlot1 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot1, offsetPackedNote(SOUNDS[engineSampleId1].pitch, ((audio->speed - 0x24000) << 9) >> 16));
        t = audio->retainedRollRate << 2;
        setGameVoiceVolume(engineVoiceSlot1, SOUNDS[engineSampleId1].left - t, SOUNDS[engineSampleId1].right + t);
    }
    if (engineVoiceSlot0 != 0xFF) {
        setGameVoiceNote(engineVoiceSlot0, offsetPackedNote(SOUNDS[engineSampleId0].pitch, (abs(audio->retainedPitchRate) << 18) >> 16));
        t = abs(audio->retainedPitchRate) << 3;
        v = audio->groundClearance - 0x200000;
        if (v < 0) {
            v = 0;
        }
        if (v > 0x400000) {
            v = 0x400000;
        }
        u = t + 0x1000;
        t = u - (v >> 10);
        setGameVoiceVolume(engineVoiceSlot0, SOUNDS[engineSampleId0].left + t, SOUNDS[engineSampleId0].right + t);
    }
#undef SOUNDS
}

int initFlightSounds(void)
{
    initEngineVoiceState();
    initTrackedSlots(2);
    return 0;
}

int resetFlightSounds(void)
{
    stopEngineVoices();
    resetTrackedSlots();
    stopAllGameVoices();
    resetSoundTimers();
    resetSoundQueue();
    return 0;
}

int resetTrackedSounds(void)
{
    resetTrackedSlots();
    return 0;
}

s32 missionSoundTransitionNoOp(void)
{
    return 0;
}

int initMovieSounds(void)
{
    VECTOR *p = &slotOrigin;

    initTrackedSlots(2);
    p->vz = 0;
    p->vy = 0;
    p->vx = 0;
    return 0;
}

typedef struct {
    s16 id;
    u16 rx, ry, rz;
    s32 x, y, z, value;
} SlotSource;

typedef struct {
    s32 f0;
    u16 rx, ry, rz;
    s32 x, y, z;
    SlotSource entries[5];
} SlotInput;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SlotSource) == 24, "movie slot stride");
_Static_assert(__builtin_offsetof(SlotInput, entries) == 24, "movie slot header");
#endif

int applyMovieSlots(void *data)
{
    SlotInput *p = data;
    ObjectPose pose;
    VECTOR pos;
    s32 ids[4], order[4];
    int i;
    SlotSource *base = p->entries;
    TrackedSlot *slot;
    int index;

    pose.position.vx = (u32)p->x << 12;
    pose.position.vy = (u32)p->y << 12;
    pose.position.vz = (u32)p->z << 12;
    pose.rotation.vx = p->rx;
    pose.rotation.vy = p->ry;
    pose.rotation.vz = p->rz;
    worldDistance(&pose, &slotOrigin);
    slotOrigin = pose.position;
    for (i = 0; i < slotChannels.count; i++) {
        ids[i] = base[i].id;
    }
    assignTrackedSlots(ids, order);
    for (i = 0; i < slotChannels.count; i++) {
        index = order[i];
        slot = &trackedSlots[index];
        slot->pose.position.vx = (u32)base[i].x << 12;
        slot->pose.position.vy = (u32)base[i].y << 12;
        slot->pose.position.vz = (u32)base[i].z << 12;
        setTrackedSlotDistance(index, base[i].value);
        slot->pose.rotation.vx = base[i].rx;
        slot->pose.rotation.vy = base[i].ry;
        slot->pose.rotation.vz = base[i].rz;
    }
    updateTrackedVoices(&pose);
    /* The stream checks entry four again after each call, without advancing. */
    i = 4;
    while (base[i].id != -1) {
        pos.vx = (u32)base[i].x << 12;
        pos.vy = (u32)base[i].y << 12;
        pos.vz = (u32)base[i].z << 12;
        playGameSampleAtPosition(base[i].id, &pos, 4);
    }
    return 0;
}

int stopMovieSounds(void)
{
    stopAllGameVoices();
    resetTrackedSlots();
    return 0;
}
