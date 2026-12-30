#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libcd.h"
#include "psyq/libpress.h"

CdDriveState *cdDriveStatePtr;
CdReadRequest *cdReadRequestPtr;
StreamChannels *streamChannelsPtr;

PadEffect *padEffectSlots;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(GameDisplayState, input.flags) == 0x120, "effect flags");
#endif

short padMapMode1[32] = {
#ifdef REGION_INTERNATIONAL
    16, 64, 128, 32, 16392, 4096, 8, 1,
#else
    16, 64, 128, 32, 8200, 16384, 8, 1,
#endif
    1024, 2048, 0, 16384, 8192, 0, 1, -32768,
    0, 0, 0, 0, 0, 4096, 0, 64,
    16, 128, 32, 2048, 1024, 256, 512, 0,
};
short padMapModes2And4[32] = {
#ifdef REGION_INTERNATIONAL
    16, 64, 128, 32, 16392, 4096, 8, 1,
#else
    16, 64, 128, 32, 8200, 16384, 8, 1,
#endif
    1024, 2048, 0, 16384, 8192, 0, 1, -32768,
    16, 64, 128, 32, 4, 4096, 0, 0,
    0, 0, 0, 2048, 1024, 256, 512, 0,
};
short padMapMode8[32] = {
#ifdef REGION_INTERNATIONAL
    16, 64, 128, 32, -16376, 4096, 8, 1,
#else
    16, 64, 128, 32, -24568, 16384, 8, 1,
#endif
    1024, 2048, 0, -32768, 16384, 0, 1, 4096,
    16, 64, 128, 32, 0, 8192, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
short padMapMode16[32] = {
#ifdef REGION_INTERNATIONAL
    16, 64, 128, 32, 8200, 4096, 8, 0,
#else
    16, 64, 128, 32, 8200, 20480, 8, 0,
#endif
    1024, 2048, 0, 2048, 8192, 0, 0, 4096,
    0, 0, 0, 0, 0, 1024, 0, 64,
    16, 0, 0, 16384, -32768, 128, 32, 0,
};

/* Four low, center, high and dead-zone tuples followed by eight mapping bytes. */
PadAxisOptions padAxesNarrow = {{
    0, 127, 255, 32, 0, 127, 255, 32,
    0, 127, 255, 32, 0, 127, 255, 32,
    0, 0, 2, 3, 255, 255, 0, 1,
}};
PadAxisOptions padAxesWide = {{
    0, 127, 255, 76, 0, 127, 255, 76,
    0, 127, 255, 76, 0, 127, 255, 76,
    0, 0, 2, 3, 255, 255, 0, 1,
}};
PadAxisOptions padAxesAlternate = {{
    0, 127, 255, 32, 0, 127, 255, 32,
    0, 127, 255, 32, 0, 127, 255, 32,
    8, 0, 0, 1, 3, 2, 255, 255,
}};
PadAxisOptions padAxesUnipolar = {{
    0, 0, 255, 32, 0, 127, 255, 32,
    0, 0, 255, 32, 0, 0, 255, 32,
    0, 0, 255, 1, 255, 255, 255, 255,
}};

/* The small motor uses one bit per tick, indexed by intensity >> 4. */
s32 padMotorPatterns[16] = {
    0x00000000, 0x00010001, 0x01010101, 0x08420842,
    0x11111111, 0x24922492, 0x52525252, 0xAAAAAAAA,
    0xB555AAAD, 0xADADADAD, 0xDB6DDB6D, 0xEEEEEEEE,
    0xF7BDF7BD, 0xFEFEFEFE, 0xFFFEFFFE, 0xFFFFFFFF,
};

void initPadProfile(int mode, PadProfile *profile)
{
    profile->flags = 0;
    switch (mode - 1) {
    case 0:
        copyPadButtonMap((short *)profile->buttons, padMapMode1);
        profile->options.flags = 0;
        profile->flags |= 0x18;
        break;
    case 1:
        copyPadButtonMap((short *)profile->buttons, padMapModes2And4);
        copyPadAxisOptions((PadAxisOptions *)&profile->options, &padAxesNarrow);
        profile->flags |= 0x18;
        break;
    case 3:
        copyPadButtonMap((short *)profile->buttons, padMapModes2And4);
        copyPadAxisOptions((PadAxisOptions *)&profile->options, &padAxesWide);
        profile->flags |= 0x18;
        break;
    case 7:
        copyPadButtonMap((short *)profile->buttons, padMapMode8);
        copyPadAxisOptions((PadAxisOptions *)&profile->options, &padAxesAlternate);
        profile->flags |= 0x18;
        break;
    case 15:
        copyPadButtonMap((short *)profile->buttons, padMapMode16);
        copyPadAxisOptions((PadAxisOptions *)&profile->options, &padAxesUnipolar);
        profile->flags |= 0x18;
        break;
    default:
        copyPadButtonMap((short *)profile->buttons, padMapMode1);
        break;
    }
}

void scalePadAxes(short *axis, unsigned char *calibration)
{
    int i;
    short low, high;
    int center, deadZone;
    int delta;

    for (i = 0; i < 4; i++, axis++) {
        low = calibration[i * 4 + 0];
        high = calibration[i * 4 + 2];

        if (*axis < low) {
            *axis = low;
        }
        if (high < *axis) {
            *axis = high;
        }

        center = calibration[i * 4 + 1];
        deadZone = calibration[i * 4 + 3];

        delta = (short)(*axis - center);

        if (deadZone < delta) {
            delta = ((delta - deadZone) * 8192) / ((high - center - deadZone) * 2) - 1;
        } else if (delta < -deadZone) {
            delta = ((delta + deadZone) * 8192) / -((low - center + deadZone) * 2);
        } else {
            delta = 0;
        }

        *axis = delta;
    }
}

int boostPadAxisResponse(int a0)
{
    short y;

    a0 = a0 + rsin(((short)a0 / 2) & 0xFFF) * 7 / 24;
    y = a0;
    if ((short)a0 < -0x1000) {
        y = -0x1000;
    }
    if (y >= 0x1000) {
        y = 0xFFF;
    }
    return y;
}

int softenPadAxisResponse(int x)
{
    int t;
    short r;

    t = x + rsin(-((short)x / 2) & 0xFFF) * 7 / 24;
    r = t;
    if (r < -0x1000) {
        r = -0x1000;
    }
    if (r >= 0x1000) {
        r = 0xFFF;
    }
    return r;
}

void resetPadProfiles(PadProfile *profiles)
{
    clearPadEffects();
    if (profiles != 0)
    {
        initPadProfile(1, &profiles[0]);
        initPadProfile(2, &profiles[1]);
        initPadProfile(4, &profiles[2]);
        initPadProfile(8, &profiles[3]);
        initPadProfile(0x10, &profiles[4]);
    }
}

void mixPadEffects(u8 *out);

/* FAKE(block): the reset macro keeps st in s2 and mapped in s3. */
#define CLEAR_PAD_INPUT(input) do { \
    (input)->held = (input)->pressed = (input)->pressedOrRepeat = 0; \
    (input)->analog = 0; \
    (input)->axis[0] = (input)->axis[1] = (input)->axis[2] = 0; \
    (input)->axis[3] = (input)->axis[4] = (input)->axis[5] = 0; \
    (input)->repeat = 0; \
    (input)->holdA = (input)->holdB = (input)->holdC = 0; \
} while (0)

#define MAP_PAD_AXES(pad, cfg, st, scratch, i, index) { \
    scratch[0] = pad->axes[0]; \
    scratch[1] = pad->axes[1]; \
    scratch[2] = pad->axes[2]; \
    scratch[3] = pad->axes[3]; \
    scalePadAxes(scratch, (u8 *)cfg->options.values); \
    for (i = 0; i < 6; i++) { \
        index = cfg->options.axis[i]; \
        if (index != 0xFF) { \
            s32 value; \
            u32 bits = st->analog; \
            value = scratch[index]; \
            st->analog = bits | (1U << i); \
            if (cfg->options.flags & 1) \
                st->axis[i] = (s16)boostPadAxisResponse(value); \
            else if (cfg->options.flags & 2) \
                st->axis[i] = (s16)softenPadAxisResponse(value); \
            else \
                st->axis[i] = value; \
        } else { \
            st->axis[i] = 0; \
        } \
    } \
}

void mapPadInput(PadSample *pad, AxisInput *st, PadProfile *cfg)
{
    s16 axes[4];
    u32 buttons; /* FAKE(var): raw buttons and the previous mapped state share a register. */
    u32 mapped;
    s32 i; /* FAKE(var): the positive axis limit reuses the loop counter. */
    s32 index;
    s32 kind;
    u32 dir;
    u32 prevDir;
    s16 *mask;
    s32 small;
    s32 large;
    s32 motorBits;
    u8 *output;

    buttons = pad->held;
    mapped = 0;
    st->analog = 0;
    st->status = 0;
    switch (pad->device) {
    case 0x41:
    case 0x43:
        st->deviceKind = 1;
        break;
    case 0x53:
    case 0x73:
        if (pad->device == 0x73) {
            if (pad->mode == 7) {
                cfg += 2;
                kind = 4;
            } else {
                cfg += 1;
                kind = 2;
            }
        } else {
            cfg += 3;
            kind = 8;
        }
        st->deviceKind = kind;
        MAP_PAD_AXES(pad, cfg, st, axes, i, index);
        if (pad->device == 0x53) {
            i = 0x600;
            if (axes[0] < -0x600)
                mapped |= 1;
            if (axes[0] > i)
                mapped |= 2;
            if (axes[1] < -0x600)
                mapped |= 4;
            if (axes[1] > i)
                mapped |= 8;
        } else {
            i = 0xEAA;
            if (axes[2] < -0xEAA)
                mapped |= 1;
            if (axes[2] > i)
                mapped |= 2;
            if (axes[3] < -0xEAA)
                mapped |= 4;
            if (axes[3] > i)
                mapped |= 8;
        }
        break;
    case 0x23:
        st->deviceKind = 0x10;
        cfg += 4;
        MAP_PAD_AXES(pad, cfg, st, axes, i, index);
        if (axes[0] > 0x600)
            buttons |= 0x4000;
        if (axes[3] > 0x600)
            buttons |= 0x8000;
        if (axes[2] > 0x600)
            buttons |= 0x400;
        if (buttons & 0x400)
            buttons |= 0x100;
        if (buttons & 0x800)
            buttons |= 0x200;
        break;
    case 0:
        buttons = 0;
        st->deviceKind = 0;
        CLEAR_PAD_INPUT(st);
        break;
    default:
        buttons = 0;
        st->deviceKind = 0x20;
        CLEAR_PAD_INPUT(st);
        break;
    }
    if (pad->status & 1)
        st->status |= 2;
    else if (pad->status & 2)
        st->status |= 8;
    else if (pad->status & 8)
        st->status |= 1;
    mask = (s16 *)cfg->buttons;
    for (i = 0; i < 0x20; i++, mask++) {
        if (*mask != 0 && (buttons & *mask))
            mapped |= 1U << i;
    }
    /* PERFRAME(timer): distinguish taps from holds at 7 and 10 samples. */
    if (cfg->flags & 0x10) {
        if (mapped & 0x200000) {
            mapped &= ~0x200000;
            if (st->holdA >= 7 || ++st->holdA >= 7)
                mapped |= 0x2000;
        } else {
            if (st->holdA != 0 && st->holdA < 7)
                mapped |= 0x200000;
            st->holdA = 0;
        }
    }
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
    if (cfg->flags & 0x10) {
        if (mapped & 0x400000) {
            mapped &= ~0x400000;
            if (st->holdC >= 7 || ++st->holdC >= 7)
                mapped |= 0x2000;
        } else {
            /* The release test really does read the first hold counter. */
            if (st->holdC != 0 && st->holdA < 7)
                mapped |= 0x400000;
            st->holdC = 0;
        }
    }
#endif
    if (cfg->flags & 8) {
        if (mapped & 0x4000) {
            mapped &= ~0x4000;
            if (st->holdB >= 10 || ++st->holdB >= 10)
                mapped |= 0x80000000;
        } else {
            if (st->holdB != 0 && st->holdB < 10)
                mapped |= 0x4000;
            st->holdB = 0;
        }
    }
    buttons = st->held;
    st->held = mapped;
    st->pressedOrRepeat = st->pressed = ~buttons & mapped;
    st->released = buttons & ~mapped;
    dir = mapped & 0xF;
    prevDir = buttons & 0xF;
    /* PERFRAME(every): repeat a held direction every fourth count starting at 24. */
    if (dir != 0 && dir == prevDir)
        st->repeat++;
    else
        st->repeat = 0;
    if (st->repeat >= 0x17 && !(st->repeat & 3))
        st->pressedOrRepeat |= dir;
    if (cfg->options.flags & 4)
        st->axis[0] = -st->axis[0];
    if (cfg->options.flags & 8)
        st->axis[3] = -st->axis[3];
    if (cfg->options.flags & 0x10)
        st->axis[4] = -st->axis[4];
    mixPadEffects(st->motors);
    if ((st->flags & 1) && (~gameDisplayState->flags & 0x20000000)) {
        small = st->motors[0];
        large = st->motors[1];
        motorBits = ~pad->motors;
        if (motorBits & 1)
            large = (large + small) >> 1;
        if (motorBits & 2)
            small = (small + large) >> 1;
        output = pad->output;
        small = padMotorPatterns[(small >> 4) & 0xF];
        /* PERFRAME(every): select one of 32 small motor pattern bits by frame. */
        motorBits = small >> (gameDisplayState->presentationCount & 0x1F);
        small = motorBits & 1;
        if (pad->mode == 0 && pad->device != 0) {
            pad->output[0] = 0x40;
            output = pad->output + 1;
        }
        if (pad->motors & 1)
            *output++ = small;
        if (pad->motors & 2)
            *output = large;
    } else {
        pad->output[0] = 0;
        pad->output[1] = 0;
        pad->output[2] = 0;
        pad->output[3] = 0;
        pad->output[4] = 0;
        pad->output[5] = 0;
    }
}

#undef MAP_PAD_AXES
#undef CLEAR_PAD_INPUT

void clearPadEffects(void)
{
    s32 i;
    PadEffect *p = padEffectSlots;

    for (i = 5; i >= 0; i--, p++)
        p->frames = 0;
}

PadEffect *claimPadEffect(int arg)
{
    PadEffect *p = padEffectSlots;
    int i;

    for (i = 0; i < 6; i++)
    {
        if (p->frames == 0 || arg >= p->type)
        {
            p->type = arg;
            return p;
        }
        p++;
    }
    return 0;
}

void playFlightPadEffect(int arg)
{
    if (arg < 0x20)
        return;
    {
        PadEffect *p = claimPadEffect(5);
        if (p == 0)
            return;
        p->frames = 1;
        arg = arg >> 5;
        if (arg >= 0x6D)
            arg = 0x69;
        p->strength = arg;
    }
}

void playWeaponLaunchPadEffect(int arg)
{
    PadEffect *p;

    if ((gameDisplayState->input.flags & 3) == 3 && arg != 7 && arg != 0xB)
    {
        p = claimPadEffect(9);
        if (p != 0)
        {
            p->strength = 0xFF;
            if (arg == 6 || arg == 0xA)
                p->frames = 2;
            else
                p->frames = 1;
        }
    }
}

const S12 padEffectLevels = {{64, 3, 96, 3, 255, 2, 56, 3, 255, 2, 48, 3}};

void playGunFirePadEffect(int arg)
{
    PadEffect *p;
    S12 buf;
    u8 *t;

    if ((gameDisplayState->input.flags & 3) != 3)
        return;
    p = claimPadEffect(3);
    if (p == 0)
        return;
    buf = padEffectLevels;
    arg = arg - 1;
    if ((unsigned)arg >= 6) {
        p->frames = 0;
        return;
    }
    t = &buf.d[arg * 2];
    p->strength = t[0];
    p->frames = t[1];
    if (arg == 2)
        return;
    p->type = 1;
}

void playEnvironmentalDamagePadEffect(void)
{
    PadEffect *s;

    s = claimPadEffect(0x10);
    if (s != 0) {
        s->frames = 10;
        s->strength = (rand() & 0x3F) + 0xA8U;
    }
}

void playGunHitPadEffect(void)
{
    PadEffect *p;

    p = claimPadEffect(0x14);
    if (p != 0) {
        p->frames = 3;
        p->strength = 0xE6;
    }
}

void playWeaponHitPadEffect(void)
{
    PadEffect *p = claimPadEffect(30);

    if (p != 0) {
        p->frames = 15;
        p->strength = 0xFA;
    }
}

void playCrashImpactPadEffect(void)
{
    PadEffect *p = claimPadEffect(0xFA);

    if (p != 0)
    {
        p->frames = 0x3C;
        p->strength = 0xFF;
    }
}

void playCrashDescentPadEffect(void) {
    PadEffect *p = claimPadEffect(0xA0);
    if (p) {
        p->frames = 1;
        p->strength = (rand() & 0x3F) + 0x41;
    }
}

void playCrashStartPadEffect(void)
{
    PadEffect *p = claimPadEffect(0xB4);
    if (p) {
        p->frames = 9;
        p->strength = 0xFF;
    }
}

void pulseBothPadMotorsRandomly(void)
{
    PadEffect *s;

    s = claimPadEffect(0xA1);
    if (s != 0) {
        s->frames = 1;
        s->strength = (rand() & 0x3F) + 0x61;
    }
}

void mixPadEffects(u8 *out)
{
    int max1 = 0;
    int max2 = 0;
    PadEffect *p = padEffectSlots;
    int i;
    int count;
    int type;
    int val;

    for (i = 0; i < 6; i++, p++) {
        count = p->frames;
        if (count == 0)
            continue;
        type = p->type;
        val = p->strength;
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 9:
            if (p->type & 1) {
                if (max1 < val)
                    max1 = val;
            }
            if (p->type & 2) {
                if (max2 < val)
                    max2 = val;
                p->strength = val - (val >> 2);
            }
            break;
        case 16:
            if (max2 < val)
                max2 = val;
            p->strength = val - (val >> 3);
            break;
        case 20:
            if (max1 < val)
                max1 = val;
            if (max2 < (val >> 1))
                max2 = val >> 1;
            p->strength = val - (val >> 4);
            break;
        case 30:
            if (max1 < (val >> 1))
                max1 = val >> 1;
            if (max2 < val)
                max2 = val;
            p->strength = val - (val >> 5);
            break;
        case 180:
            if (max1 < val)
                max1 = val;
            if (max2 < val)
                max2 = val;
            if (count < 6)
                p->strength = val - (val >> 4);
            break;
        case 161:
            if (max1 < val)
                max1 = val;
            /* fall through */
        case 5:
        case 160:
            if (max2 < val)
                max2 = val;
            break;
        case 250:
            if (max1 < val)
                max1 = val;
            if (max2 < val)
                max2 = val;
            if (count < 0x39)
                p->strength = val - (val >> 5);
            break;
        default:
            break;
        }
        count--;
        p->frames = count;
        if (count == 0)
            p->type = 0;
    }
    if (max1 >= 0x100)
        max1 = 0xFF;
    if (max2 >= 0x100)
        max2 = 0xFF;
    out[0] = max1;
    out[1] = max2;
}

int getCdIndexEntryAddress(s32 packedIndex)
{
    s32 i = packedIndex & 0x7FF;

    if (packedIndex & 0x800)
        return cdDriveStatePtr->streamIndexBase + i * 8;
    else
        return cdDriveStatePtr->gameIndexBase + i * 8;
}

void setSpuCdMixMuted(int mute)
{
    SpuCommonAttr attr;

    attr.mask = 0x200;
    if (mute)
        attr.cd.mix = 0;
    else
        attr.cd.mix = 1;
    SpuSetCommonAttr(&attr);
}

void setCdMixMatrix(int vol, int flag)
{
    CdlATV mix;

    if (vol >= 0x97)
        vol = 0x96;
    else if (vol < 0)
        vol = 0;

    if (flag)
    {
        vol = vol >> 1;
        mix.val3 = vol;
        mix.val2 = vol;
        mix.val1 = vol;
        mix.val0 = vol;
    }
    else
    {
        mix.val2 = vol;
        mix.val0 = vol;
        mix.val3 = 0;
        mix.val1 = 0;
    }

    CdMix(&mix);
}

void cdSectorReady(u_char com, u_char *response)
{
    int *param = (int *)response;
    CdDriveState *p1;
    int status;
    int size;
    int pos;
    int tmp;
    union { CdlLOC pos; u32 words[3]; } header;

    p1 = cdDriveStatePtr;
    p1->result[0] = param[0];
    p1->result[1] = param[1];
    status = 0;
    size = 0x200;
    if (com == 1) {
        tmp = cdReadRequestPtr->flags | 0x1000000;
        cdReadRequestPtr->flags = tmp;
        if (tmp & 0x10)
            cdReadRequestPtr->flags = tmp & ~0x10;
        CdGetSector(header.words, 3);
        pos = CdPosToInt(&header.pos);
        if (cdReadRequestPtr->lastSector == 0) {
            if (pos != cdReadRequestPtr->startSector)
                status = 3;
        } else {
            if (pos != cdReadRequestPtr->lastSector + 1)
                status = 4;
        }
        cdReadRequestPtr->lastSector = pos;
        if (cdReadRequestPtr->remaining < size)
            size = cdReadRequestPtr->remaining;
        CdGetSector((void *)(unsigned long)cdReadRequestPtr->readCursor, size);
        cdReadRequestPtr->readCursor += size * 4;
        cdReadRequestPtr->remaining -= size;
        if (cdReadRequestPtr->remaining <= 0) {
            CdReadyCallback(0);
            CdControlF(9, 0);
        }
    } else {
        status = 2;
    }
    if (status != 0) {
        cdReadRequestPtr->state = 0xFF;
        cdReadRequestPtr->callbackStatus = status;
        cdReadRequestPtr->flags = (cdReadRequestPtr->flags | 0x20) & ~0x10;
        if (cdReadRequestPtr->lastSector != 0) {
            cdReadRequestPtr->startSector = cdReadRequestPtr->lastSector + 1;
            cdReadRequestPtr->lastSector = 0;
        }
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}

void readStreamSector(void)
{
    union {
        struct { CdlLOC pos; u8 sub[8]; } xa;
        u32 words[3];
    } header;
    int channel = 0x100;
    int pos, flags;

    flags = cdReadRequestPtr->flags | 0x1000000;
    cdReadRequestPtr->flags = flags;
    if (flags & 0x10)
        cdReadRequestPtr->flags = flags & ~0x10;
    CdGetSector(header.words, 3);
    if (~header.xa.sub[2] & 8)
        return;
    pos = CdPosToInt(&header.xa.pos);
    if (cdReadRequestPtr->flags & 0x1000)
        channel = header.xa.sub[1];
    cdReadRequestPtr->remaining = cdReadRequestPtr->endSector - pos;
    cdReadRequestPtr->lastSector = pos;
    cdReadRequestPtr->lastSectorTick = *cdDriveStatePtr->tick;
    cdReadRequestPtr->deadlineTick = cdReadRequestPtr->lastSectorTick + 2;
#ifdef REGION_EUR
    /* 50 ticks per second at 150 sectors per second. */
    cdReadRequestPtr->deadlineTick += cdReadRequestPtr->remaining / 3;
#else
    cdReadRequestPtr->deadlineTick += (cdReadRequestPtr->remaining * 6) / 15;
#endif
    if (channel == 0 && (cdReadRequestPtr->flags & 0x4000)) {
        CdGetSector2(streamChannelsPtr, 0x81);
    } else if ((~cdReadRequestPtr->flags & 0x400) &&
               ((~cdReadRequestPtr->flags & 0x2000) || channel == cdReadRequestPtr->channel)) {
        readStreamChunkSector(header.xa.sub);
    }
    if (cdReadRequestPtr->remaining <= 0) {
        setSpuCdMixMuted(1);
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}

int streamSectorPending;

void cdStreamSectorReady(u_char a0, u_char *response)
{
    int *a1 = (int *)response;
    int v;

    cdDriveStatePtr->result[0] = a1[0];
    cdDriveStatePtr->result[1] = a1[1];
    v = a0 & 0xFF;
    if (v == 1) {
        if (cdDriveStatePtr->deferWhileMdecBusy != 0) {
            if (DecDCToutSync(1) != 0) {
                streamSectorPending = v;
                return;
            }
        }
        readStreamSector();
    } else {
        cdReadRequestPtr->callbackStatus = 5;
    }
}

void handleCdRequestSync(u_char, u_char *);

void startCdRequest(void)
{
    CdlLOC loc;
    CdReadRequest *p;
    int *q;

    p = cdReadRequestPtr;
    streamSectorPending = 0;
    p->state = 0;
    p->flags = (p->flags | 0x80000000) & 0xFCFFEFEF;
    CdIntToPos(p->startSector, &loc);
    CdSyncCallback(handleCdRequestSync);
    q = cdDriveStatePtr->result;
    *q++ = 0;
    *q = 0;
    streamChannelsPtr->busy = 0;
    CdControlF(2, (u_char *)&loc);
}

void advanceCdRead(int *result)
{
    CdReadRequest *s = cdReadRequestPtr;
    u_char param[8];
    int f;

    switch (s->state) {
    case 0:
        param[0] = 0xA0;
        s->state = 1;
        CdControlF(0xE, param);
        break;
    case 1:
        s->lastSector = 0;
        CdReadyCallback(cdSectorReady);
        cdReadRequestPtr->state = 2;
        CdControlF(6, 0);
        break;
    case 2:
        s->timeoutCounter = 0x12C;
        s->state = 3;
        s->flags |= 0x10;
        break;
    case 3:
        if (s->remaining > 0)
            break;
        s->flags &= 0x7EFFFFFF;
        CdSyncCallback(0);
        if (cdReadRequestPtr->complete)
            cdReadRequestPtr->complete(0);
        break;
    default:
        f = cdReadRequestPtr->flags;
        if (f & 0x20) {
            cdReadRequestPtr->flags = f & ~0x20;
            startCdRequest();
        } else {
            cdReadRequestPtr->flags = f | 0x80;
            CdSyncCallback(0);
            if (cdReadRequestPtr->complete)
                cdReadRequestPtr->complete(-2);
        }
        break;
    }
}

void advanceCdStream(int *result)
{
    CdReadRequest *s = cdReadRequestPtr;
    u_char buf[8];

    switch (s->state) {
    case 0:
        s->state = 0x10;
        CdControlF(0xD, &s->filterByte0);
        break;
    case 0x10:
        buf[0] = 0xE8;
        s->state = 0x20;
        s->flags = s->flags | 0x1000;
        CdControlF(0xE, buf);
        break;
    case 0x20:
        s->lastSector = 0;
        CdReadyCallback(cdStreamSectorReady);
        cdReadRequestPtr->state = 0x30;
        CdControlF(0x1B, 0);
        break;
    case 0x30:
        setSpuCdMixMuted(0);
        cdReadRequestPtr->timeoutCounter = 0x12C;
        cdReadRequestPtr->state = 0x40;
        cdReadRequestPtr->flags = (cdReadRequestPtr->flags & 0xBFFFFFFF) | 0x10;
        break;
    case 0x40:
        if (s->remaining <= 0) {
            s->flags = s->flags & 0x7EFFFFFF;
            CdSyncCallback(0);
            cdReadRequestPtr->poll = 0;
            streamChannelsPtr->busy = 0;
            if (cdReadRequestPtr->complete != 0)
                cdReadRequestPtr->complete(0);
        } else {
            unsigned f = s->flags;
            if (f & 0x40000000) {
                if (f & 0x2000000) {
                    s->flags = f & 0xFCFFFFFF;
                    /* Resume after callback installation. */
                    s->state = 0x30;
                    CdControlF(0x1B, 0);
                } else {
                    s->flags = f | 0x2000000;
                }
            }
        }
        break;
    default: {
        CdReadRequest *p = cdReadRequestPtr;
        unsigned f = p->flags;
        if (f & 0x20) {
            p->flags = f & ~0x20;
            startCdRequest();
        } else {
            p->flags = f | 0x80;
            CdSyncCallback(0);
            cdReadRequestPtr->poll = 0;
            streamChannelsPtr->busy = 0;
            if (cdReadRequestPtr->complete != 0)
                cdReadRequestPtr->complete(-2);
        }
        break;
    }
    }
}

void handleCdRequestSync(unsigned char a0, u_char *response)
{
    int *a1 = (int *)response;
    CdReadRequest *p;
    void (*fn)(int *);

    cdDriveStatePtr->result[0] = a1[0];
    cdDriveStatePtr->result[1] = a1[1];

    if (a0 == 5)
    {
        p = cdReadRequestPtr;
        if (~p->flags & 0x80)
        {
            p->state = 0xFF;
            p->callbackStatus = 1;
            p->flags = (p->flags | 0x20) & ~0x10;
            if (p->lastSector)
            {
                p->startSector = p->lastSector + 1;
                p->lastSector = 0;
            }
        }
        else
        {
            return;
        }
    }
    else if (a0 != 2)
    {
        return;
    }

    fn = cdReadRequestPtr->advance;
    if (fn)
        fn(a1);
}
