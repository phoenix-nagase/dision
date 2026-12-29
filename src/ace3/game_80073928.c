#include "common.h"
#include "psyq/string.h"
#include "ace3/structs.h"
#include "ace3/axes.h"
#include "ace3/chase_view.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

s32 flightTargetMode;
Unk800B3B94 *selectedTargetSite;
Unk800B3E6C *selectedTargetObject;
Unk800B3EBC *selectedTargetAircraft;
extern ParticlePools *particlePools;
extern PlayerFlightState *playerFlightState;
extern PlayerFlightOutput *playerFlightOutput;
ChaseView *playerChaseView;
extern char cameraDebugLabel[];
extern u16 *hitNormal;
extern s32 hitSurface;
ReplayRing *replayRing;
MessageChannels *messageChannels;

SVECTOR wideChannelOffsets[4] = {
    {0, 0, -2560, 0},
    {0, -2560, -2560, 0},
    {-2560, 2560, -2560, 0},
    {2560, 2560, -2560, 0},
};

SVECTOR narrowChannelOffsets[TRAIL_OFFSET_COUNT / 2][2] = {
#ifdef REGION_INTERNATIONAL
    {{16384, 512, -4096, 0}, {-16384, 512, -4096, 0}},
    {{13760, 1344, -7232, 0}, {-13760, 1344, -7232, 0}},
    {{14272, -64, -9472, 0}, {-14272, -64, -9472, 0}},
    {{16960, 128, -6848, 0}, {-16960, 128, -6848, 0}},
    {{12096, 0, -6784, 0}, {-12096, 0, -6784, 0}},
    {{16448, 1856, -9216, 0}, {-16448, 1856, -9216, 0}},
    {{27008, 704, -1664, 0}, {-27008, 704, -1664, 0}},
    {{12096, 0, -12992, 0}, {-12096, 0, -12992, 0}},
    {{16768, -576, -7616, 0}, {-16768, -576, -7616, 0}},
    {{16448, 0, -5120, 0}, {-16448, 0, -5120, 0}},
    {{13568, 832, -13056, 0}, {-13568, 832, -13056, 0}},
    {{18944, 0, -8768, 0}, {-18944, 0, -8768, 0}},
    {{16768, 1344, -10432, 0}, {-16768, 1344, -10432, 0}},
    {{14144, 0, -10624, 0}, {-14144, 0, -10624, 0}},
    {{19520, 0, 3072, 0}, {-19520, 0, 3072, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
    {{13312, 0, -11776, 0}, {-13312, 0, -11776, 0}},
    {{19648, 0, -27456, 0}, {-19648, 0, -27456, 0}},
    {{13952, -6464, -1728, 0}, {-13952, -6464, -1728, 0}},
    {{32767, 3648, -20928, 0}, {-32768, 3648, -20928, 0}},
    {{32767, 2944, -12992, 0}, {-32768, 2944, -12992, 0}},
    {{18176, 0, -17856, 0}, {-18176, 0, -17856, 0}},
    {{16960, 128, -6848, 0}, {-16960, 128, -6848, 0}},
    {{12096, 0, -6784, 0}, {-12096, 0, -6784, 0}},
    {{12096, 0, -12992, 0}, {-12096, 0, -12992, 0}},
    {{16768, -576, -7616, 0}, {-16768, -576, -7616, 0}},
    {{16448, 0, -5120, 0}, {-16448, 0, -5120, 0}},
    {{13568, 832, -13056, 0}, {-13568, 832, -13056, 0}},
    {{13312, 0, -11776, 0}, {-13312, 0, -11776, 0}},
    {{19648, 0, -27456, 0}, {-19648, 0, -27456, 0}},
    {{18176, 0, -11008, 0}, {-18176, 0, -11008, 0}},
    {{16448, 1856, -9216, 0}, {-16448, 1856, -9216, 0}},
    {{27008, 704, -1664, 0}, {-27008, 704, -1664, 0}},
    {{16768, 1344, -10432, 0}, {-16768, 1344, -10432, 0}},
    {{14144, 0, -10624, 0}, {-14144, 0, -10624, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
    {{13952, -6464, -1728, 0}, {-13952, -6464, -1728, 0}},
    {{7680, 1024, -15808, 0}, {-7680, 1024, -15808, 0}},
    {{16448, 1856, -9216, 0}, {-16448, 1856, -9216, 0}},
    {{27008, 704, -1664, 0}, {-27008, 704, -1664, 0}},
    {{13312, 0, -11776, 0}, {-13312, 0, -11776, 0}},
    {{19520, 0, -3072, 0}, {-19520, 0, -3072, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
    {{16768, -576, -7616, 0}, {-16768, -576, -7616, 0}},
    {{16448, 0, -5120, 0}, {-16448, 0, -5120, 0}},
    {{18944, 0, -8768, 0}, {-18944, 0, -8768, 0}},
    {{16768, 1344, -10432, 0}, {-16768, 1344, -10432, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
#else
    {{16384, 512, -4096, 0}, {-16384, 512, -4096, 0}},
    {{16960, 128, -6848, 0}, {-16960, 128, -6848, 0}},
    {{12096, 0, -6784, 0}, {-12096, 0, -6784, 0}},
    {{12096, 0, -12992, 0}, {-12096, 0, -12992, 0}},
    {{16768, -576, -7616, 0}, {-16768, -576, -7616, 0}},
    {{18176, 0, -11008, 0}, {-18176, 0, -11008, 0}},
    {{16448, 0, -5120, 0}, {-16448, 0, -5120, 0}},
    {{13568, 832, -13056, 0}, {-13568, 832, -13056, 0}},
    {{13312, 0, -11776, 0}, {-13312, 0, -11776, 0}},
    {{19648, 0, -27456, 0}, {-19648, 0, -27456, 0}},
    {{13760, 1344, -7232, 0}, {-13760, 1344, -7232, 0}},
    {{14272, -64, -9472, 0}, {-14272, -64, -9472, 0}},
    {{16960, 128, -6848, 0}, {-16960, 128, -6848, 0}},
    {{12096, 0, -6784, 0}, {-12096, 0, -6784, 0}},
    {{16448, 1856, -9216, 0}, {-16448, 1856, -9216, 0}},
    {{27008, 704, -1664, 0}, {-27008, 704, -1664, 0}},
    {{18944, 0, -8768, 0}, {-18944, 0, -8768, 0}},
    {{19520, 0, 3072, 0}, {-19520, 0, 3072, 0}},
    {{16448, 1856, -9216, 0}, {-16448, 1856, -9216, 0}},
    {{27008, 704, -1664, 0}, {-27008, 704, -1664, 0}},
    {{16768, 1344, -10432, 0}, {-16768, 1344, -10432, 0}},
    {{14144, 0, -10624, 0}, {-14144, 0, -10624, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
    {{7680, 1024, -15808, 0}, {-7680, 1024, -15808, 0}},
    {{13952, -6464, -1728, 0}, {-13952, -6464, -1728, 0}},
    {{32767, 3648, -20928, 0}, {-32768, 3648, -20928, 0}},
    {{32767, 2944, -12992, 0}, {-32768, 2944, -12992, 0}},
    {{18176, 0, -17856, 0}, {-18176, 0, -17856, 0}},
    {{13312, 0, -11776, 0}, {-13312, 0, -11776, 0}},
    {{19520, 0, -3072, 0}, {-19520, 0, -3072, 0}},
    {{18048, 1856, -19008, 0}, {-18048, 1856, -19008, 0}},
#endif
};

/* Default track followed by six fallbacks. Each repeats independently. */
Track replayTracks[7] = {
#if defined(REGION_USA)
#define REPLAY_TRACK(id) ((id) - 0x1A)
#elif defined(REGION_EUR)
#define REPLAY_TRACK(id) ((id) - 0x21)
#else
#define REPLAY_TRACK(id) (id)
#endif
    {REPLAY_TRACK(0x843), 0, 0, 0, &replayTracks[0]},
    {REPLAY_TRACK(0x836), 0, 0, 0, &replayTracks[1]},
    {REPLAY_TRACK(0x838), 0, 0, 0, &replayTracks[2]},
    {REPLAY_TRACK(0x839), 0, 0, 0, &replayTracks[3]},
    {REPLAY_TRACK(0x829), 0, 0, 0, &replayTracks[4]},
    {REPLAY_TRACK(0x82B), 0, 0, 0, &replayTracks[5]},
    {REPLAY_TRACK(0x82E), 0, 0, 0, &replayTracks[6]},
};
#undef REPLAY_TRACK

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Track) == 12, "stream track stride");
_Static_assert(sizeof(narrowChannelOffsets[0]) == 16, "paired channel offsets");
#endif

struct BF {
    unsigned a : 4;
    unsigned b : 3;
    unsigned c : 2;
    unsigned d : 8;
    unsigned e : 12;
    unsigned f : 3;
};

void selectMissionFlightControl(s32 arg0)
{
    s32 kind = sceneObjectSlots[0]->objectTypeId;
    s32 idx = arg0 & 0xFF;

    if (arg0 & 0x100) {
        flightTargetMode = 0;
        selectedTargetSite = &targetSites[idx];
    } else if (arg0 & 0x200) {
        flightTargetMode = 1;
        selectedTargetSite = &targetSites[idx];
    } else if (arg0 & 0x400) {
        flightTargetMode = 2;
        selectedTargetObject = &targetObjectOffsets[idx];
        selectedTargetAircraft = &targetAircraftOffsets[kind];
    } else if (arg0 & 0x800) {
        flightTargetMode = 3;
        selectedTargetObject = &targetObjectOffsets[idx];
        selectedTargetAircraft = &targetAircraftOffsets[kind];
    } else if (arg0 & 0x1000) {
        flightTargetMode = 4;
    } else if (arg0 & 0x2000) {
        flightTargetMode = 5;
        selectedTargetSite = &targetSites[idx];
    } else if (arg0 & 0x4000) {
        flightTargetMode = 6;
        selectedTargetSite = &targetSites[idx];
    }
}

void engageFlightAutopilot(void)
{
    PlayerFlightState *p = playerFlightState;
    PlayerFlightOutput *q = playerFlightOutput;

    p->flightEventFlags = 0;
    q->damageAndAuthorityFlags = 0;
    switch (p->flightMode) {
    case 8:
        if (flightTargetMode == 0)
            setSiteApproachControl(0, 1);
        else
            setSiteApproachControl(1, 1);
        break;
    case 0x100:
        if (flightTargetMode == 2)
            setObjectApproachControl(0, 1);
        else
            setObjectApproachControl(1, 1);
        break;
    case 0x4000:
        setTakeoffControl(0, 1);
        break;
    case 0x8000:
        setTakeoffControl(1, 1);
        break;
    case 0x4000000:
        setZeroGravityDescentControl(1);
        break;
    }
}

void updateAutoLevelAxes(Unk800BCE4C *player, AxisState *p, AxisOutput *out, AxisFilter *f, int climb)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    s32 scaled;
    s32 roll;
    SVECTOR *rot;

    throttle = 0;
    x = 0;
    rot = &player->rotation;
    z = -rot->vz << 2;
    y = 0;
    if (player->position.vy < -0xBB8000 || climb == 0) {
        if (AXIS_ABS(rot->vz) < 0x800)
            x = -player->rotation.vx << 4;
        if (AXIS_ABS(player->rotation.vx) < 0xB6)
            x >>= 1;
    } else {
        if (AXIS_ABS(rot->vz) < 0x800) {
            if (player->rotation.vx < 0x800)
                x = (0x800 - player->rotation.vx) << 4;
            throttle = 0x1000;
        }
    }
    roll = AXIS_ABS(rot->vz);
    if (roll < 0x1C7)
        z >>= 1;
    if (roll < 0x111)
        z >>= 1;
    if (roll < 0x88)
        z >>= 1;
    if (x < -0x1000)
        x = -0x1000;
    else if (x > 0x1000)
        x = 0x1000;
    if (z < -0x1000)
        z = -0x1000;
    else if (z > 0x1000)
        z = 0x1000;
    maxX = AXIS_ABS(x);
    maxY = AXIS_ABS(y);
    maxZ = AXIS_ABS(z);

    if (maxX < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (maxY < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (maxZ < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 200;
        p->z = scaled;
    }
    if (throttle < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 3;
    p->y += y >> 2;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}

void updateZeroGravityPitchAssistAxes(Unk800BCE4C *player, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    s32 scaled;
    s32 roll;
    SVECTOR *rot;

    throttle = 0;
    rot = &player->rotation;
    x = 0;
    y = 0;
    z = -rot->vz << 2;
    if (AXIS_ABS(rot->vz) < 0x800) {
        if (player->rotation.vx != 0x800)
            x = (0x800 - player->rotation.vx) << 4;
        throttle = 0x1000;
    }
    roll = AXIS_ABS(rot->vz);
    if (roll < 0x1C7)
        z >>= 1;
    if (roll < 0x111)
        z >>= 1;
    if (roll < 0x88)
        z >>= 1;
    if (x < -0x1000)
        x = -0x1000;
    else if (x > 0x1000)
        x = 0x1000;
    if (z < -0x1000)
        z = -0x1000;
    else if (z > 0x1000)
        z = 0x1000;
    maxX = AXIS_ABS(x);
    maxY = AXIS_ABS(y);
    maxZ = AXIS_ABS(z);

    if (maxX < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (maxY < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (maxZ < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 200;
        p->z = scaled;
    }
    if (throttle < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 3;
    p->y += y >> 2;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}

void stepPlayerCrash(Unk800BCE4C *o, PlayerFlightState *s)
{
    s32 v;
    s16 pitch;

    switch (s->modeStep) {
    case 0:
        s->stepProgress = 0;
        if (gameDisplayState->presentationCount & 4)
            s->modeStep = 1;
        else
            s->modeStep = 2;
        if (s->retainedRollRate == 0)
            s->retainedRollRate += (gameDisplayState->presentationCount & 0x7F) - 64;
        else if (AXIS_ABS(s->retainedRollRate) < 32)
            s->retainedRollRate = (u32)s->retainedRollRate << 2;
        recordAndEmitPlayerCrashExplosion(&o->position, &o->velocity);
        playCrashStartPadEffect();
        playGameSample(0x20);
        break;
    case 1:
        if (!(s->flightEventFlags & 15))
            o->velocity.vy += (s->stepProgress >> 5) * 669;
        pitch = o->rotation.vx;
        v = -0x1000 - pitch;
        v = v * 30 / 4096;
        o->rotation.vx = pitch + v;
        v = s->retainedRollRate;
        v += v / 8;
        if (v > 512)
            v = 512;
        if (v < -512)
            v = -512;
        s->retainedRollRate = v;
        o->rotation.vz += v;
        break;
    case 2:
        if (!(s->flightEventFlags & 15))
            o->velocity.vy += (s->stepProgress >> 5) * 669;
        pitch = o->rotation.vx;
        v = -0x1000 - pitch;
        v = v * 15 / 4096;
        o->rotation.vx = pitch + v;
        o->rotation.vz += angleSinTable[((u32)s->stepProgress << 8) & 0x3FFF] >> 6;
        break;
    case 0x10:
        recordAndEmitAlternatingParticles(&o->position, s->stepProgress);
        o->flags &= ~0x10000;
        break;
    }

    s->stepProgress++;
    if (s->modeStep & 3) {
        recordAndEmitPlayerCrashTrail(&o->position, &o->velocity, s->stepProgress);
        playCrashDescentPadEffect();
        if (s->flightEventFlags & 15) {
            s->stepProgress = 0;
            s->modeStep = 0x10;
            recordAndEmitPlayerCrashExplosion(&o->position, &o->velocity);
            playCrashImpactPadEffect();
            playGameSample(0x22);
            o->velocity.vx = 0;
            o->velocity.vy = 0;
            o->velocity.vz = 0;
        }
    }
}

void setSiteDecelerationCamera(s32 arg0);

void stepSiteDeceleration(Unk800BCE4C *player, PlayerFlightState *st, s32 fast)
{
    s32 vx, vy, vz;
    s32 k;
    s32 damp, lift, pitch;

    vx = player->velocity.vx;
    vy = player->velocity.vy;
    vz = player->velocity.vz;
    k = 0xFF4;
    if (fast)
        k = 0xF60;
    vx = vx * k / 4096;
    vz = vz * k / 4096;
    if (st->flightEventFlags & 0xF) {
        damp = 0xF00;
        lift = 0x400;
        if (vy <= 0x400)
            lift = vy;
        if (lift < 0)
            lift = 0;
        if (AXIS_ABS(player->rotation.vz) < 0x600)
            damp = (lift >> 3) + 0xEC0;
        player->rotation.vz = player->rotation.vz * damp / 4096;
        pitch = player->rotation.vx;
        if (st->modeStep == 0) {
            if (pitch < 0) {
                st->modeStep = 1;
            } else if (pitch < 0xB6) {
                st->modeStep = 3;
                st->stepProgress = pitch * 1024 / 0xB6 + 0x1000;
            } else {
                st->modeStep = 2;
            }
        }
        switch (st->modeStep) {
        case 1: {
            s32 target = 0xB6;

            k = target - pitch;
            k /= 2;
            if (k < 2)
                k = 2;
            player->rotation.vx += k;
            if (pitch >= 0xB6) {
                player->rotation.vx = target;
                st->stepProgress = 0x1400;
                st->modeStep = 3;
            }
            break;
        }
        case 2: {
            s32 target = 0xB6;
            s32 pitchError = target - pitch;

            k = -pitchError * (lift << 1) / 4096;
            if (k < 8)
                k = 8;
            player->rotation.vx -= k;
            if (pitch <= 0xB6) {
                player->rotation.vx = target;
                st->stepProgress = 0x1400;
                st->modeStep = 3;
            }
            break;
        }
        case 3:
            k = 0x1000;
            if (st->stepProgress <= 0x1000) {
                k = 0;
                if (st->stepProgress >= 0)
                    k = st->stepProgress;
            }
            pitch = rsin(st->stepProgress) * 0xB6 / 4096;
            pitch = pitch * k / 4096;
            player->rotation.vx = pitch;
            if (fast)
                st->stepProgress -= 0x80;
            else
                st->stepProgress -= 0x40;
            if (st->stepProgress < -0x200) {
                setSiteDecelerationCamera(1);
                st->modeStep = 4;
            }
            break;
        }
    } else {
        vy += 0x29D;
    }
    player->velocity.vx = vx;
    player->velocity.vy = vy;
    player->velocity.vz = vz;
    updateRelativeAimAngles(player, st);
}

s32 stepSiteLaunch(Unk800BCE4C *player, PlayerFlightState *st, AxisFilter *filter, Unk800B3B94 *site)
{
    s32 px, pz, distance;
    s32 yaw;
    s32 speed, launchSpeed;
    s32 height, index, frame, phase, pitch, sine, blend, climbAngle;
    s32 sinYaw, cosYaw;

    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->throttle = 0x800;
    filter->brake = 0;
    filter->fA = 0;
    filter->fC = 0;

    switch (st->modeStep) {
    case 0:
        distance = -0x780000;
        height = -0x2DA000;
        if (flightTargetMode == 0)
            height = -0x33E000;
        launchSpeed = 0x10000;
        yaw = site->rotation.vy;
        index = yaw & 0x3FFF;
        sinYaw = (short)angleSinTable[index] >> 2;
        cosYaw = (short)angleSinTable[index + 0x1000] >> 2;
        px = sinYaw * (distance >> 12);
        pz = cosYaw * (distance >> 12);
        px += site->position.vx;
        height += site->position.vy;
        pz += site->position.vz;
        player->position.vx = px;
        player->position.vy = height;
        player->position.vz = pz;
        px = sinYaw * (launchSpeed >> 12);
        pz = cosYaw * (launchSpeed >> 12);
        sine = rsin(-0x13E);
        player->velocity.vy = (-sine * launchSpeed) >> 12;
        player->rotation.vx = -0x111;
        player->velocity.vx = px;
        player->velocity.vz = pz;
        player->rotation.vy = yaw;
        player->rotation.vz = 0;
        st->speed = launchSpeed;
        st->stepProgress = 0;
        st->modeStep = 1;
        break;
    case 1:
        st->stepProgress++;
        if (st->stepProgress >= 0x1F) {
            st->stepProgress = 0;
            st->modeStep = 2;
        }
        break;
    case 2:
        speed = 0x10000;
        frame = st->stepProgress;
        if (frame < 0x4C)
            phase = (frame << 12) / 75;
        else
            phase = 0x1000;
        blend = (rsin((phase >> 1) + 0x400) >> 1) + 0x800;
        climbAngle = -(blend * 182) / 4096 - 0x88;
        pitch = -(blend * 409) / 4096 + 0x88;
        sine = rsin(climbAngle);
        player->rotation.vx = pitch;
        player->velocity.vy = (-sine * speed) >> 12;
        if (st->stepProgress >= 0x79)
            return 1;
        if (st->flightEventFlags & 9)
            return 1;
        st->stepProgress++;
        break;
    }
    vectorToPitchYaw(&player->velocity, &st->referenceAngles);
    updateRelativeAimAngles(player, st);
    return 0;
}

void initObjectApproachPose(Unk800BCE4C *a0, PlayerFlightState *flight, s16 *a2, s32 *a3)
{
    VECTOR v;
    SVECTOR sv;
    MATRIX m;
    Unk800BCE4C *p;
    VECTOR *pos;
    s32 *q;
    Unk800BCE4C *p2;
    s32 r;
    MATRIX *pm;
    SVECTOR *psv;
    VECTOR *pv;

    a2[0] = 0;
    a2[1] = 0;
    a2[2] = 0;
    a2[3] = 0x800;
    a2[4] = 0;
    a2[5] = 0;
    *(s32 *)(a2 + 6) = 0;
    p = sceneObjectSlots[a3[0]];
    q = a3 + 1;
    pm = &m;
    buildYxzRotationQ12(&p->rotation, pm);
    sv.vx = a3[1] >> 6;
    sv.vy = q[1] >> 6;
    sv.vz = (q[2] - 0x64000) >> 6;
    pos = &p->position;
    gte_SetRotMatrix(pm);
    psv = &sv;
    gte_ldv0(psv);
    gte_rtv0();
    pv = &v;
    gte_stlvnl(pv);
    a0->position.vx = p->position.vx + (v.vx << 6);
    a0->position.vy = pos->vy + (v.vy << 6);
    a0->position.vz = pos->vz + (v.vz << 6);
    p2 = sceneObjectSlots[a3[0]];
    r = gteVectorLength(p2->velocity.vx >> 6, p2->velocity.vy >> 6, p2->velocity.vz >> 6);
    r = r << 6;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = r >> 5;
    flight->speed = r;
#if defined(REGION_JPN) || defined(REGION_INTERNATIONAL)
    flight->controlAuthority = 0x1000;
#endif
    gte_ldv0(psv);
    gte_rtv0();
    gte_stlvnl(pv);
    a0->velocity.vx = v.vx << 5;
    a0->velocity.vy = v.vy << 5;
    a0->velocity.vz = v.vz << 5;
    a0->rotation.vx = ((SVECTOR *)(pos + 1))->vx;
    a0->rotation.vy = ((SVECTOR *)(pos + 1))->vy;
    a0->rotation.vz = ((SVECTOR *)(pos + 1))->vz;
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(Unk800B3E6C) == 0x14, "target record stride");
_Static_assert(sizeof(Unk800B3EBC) == 0x10, "aircraft offset stride");
_Static_assert(sizeof(TargetView) == 0x40, "target view");
_Static_assert(sizeof(CamPose) == 0x18, "target delta");
_Static_assert(__builtin_offsetof(Unk800BCE4C, position) == 8, "object position");
_Static_assert(__builtin_offsetof(Unk800BCE4C, rotation) == 0x18, "object rotation");
_Static_assert(__builtin_offsetof(TargetView, delta) == 0x24, "relative position");
_Static_assert(__builtin_offsetof(TargetView, delta.rot) == 0x34, "relative angles");
#endif

s32 stepObjectApproachAlignment(Unk800BCE4C *player, PlayerFlightState *st, CamPose *d, VECTOR *target)
{
    s32 dx, dy, dz;
    s32 rx, ry, rz;
    s32 id;

    dx = d->pos.vx >> 5;
    dy = d->pos.vy >> 5;
    dz = d->pos.vz >> 5;
    if (dx > 0x1000)
        dx = 0x1000;
    if (dx < -0x1000)
        dx = -0x1000;
    if (dy > 0x1000)
        dy = 0x1000;
    if (dy < -0x1000)
        dy = -0x1000;
    if (dz > 0x1000)
        dz = 0x1000;
    if (dz < -0x1000)
        dz = -0x1000;
    rx = -d->rot.vx >> 6;
    ry = -d->rot.vy >> 6;
    rz = -d->rot.vz >> 6;
    if (rx == 0 && d->rot.vx > 0)
        rx = -1;
    if (rx == 0 && d->rot.vx < 0)
        rx = 1;
    if (ry == 0 && d->rot.vy > 0)
        ry = -1;
    if (ry == 0 && d->rot.vy < 0)
        ry = 1;
    if (rz == 0 && d->rot.vz > 0)
        rz = -1;
    if (rz == 0 && d->rot.vz < 0)
        rz = 1;
    player->rotation.vx += rx;
    player->rotation.vy += ry;
    player->rotation.vz += rz;
    switch (st->modeStep) {
    case 0:
        if (player->velocity.vx < target->vx)
            player->velocity.vx += 0x100;
        if (player->velocity.vx > target->vx)
            player->velocity.vx -= 0x100;
        if (player->velocity.vy < target->vy)
            player->velocity.vy += 0x100;
        if (player->velocity.vy > target->vy)
            player->velocity.vy -= 0x100;
        if (player->velocity.vz < target->vz)
            player->velocity.vz += 0x100;
        if (player->velocity.vz > target->vz)
            player->velocity.vz -= 0x100;
        if (AXIS_ABS(player->velocity.vx - target->vx) < 0x100
            && AXIS_ABS(player->velocity.vy - target->vy) < 0x100
            && AXIS_ABS(player->velocity.vz - target->vz) < 0x100) {
            st->modeStep = 1;
            st->stepProgress = 0;
        }
        break;
    case 1:
        player->velocity.vx = target->vx - dx;
        player->velocity.vy = target->vy - dy;
        player->velocity.vz = target->vz - dz;
        if (AXIS_ABS(dx) + AXIS_ABS(dy) + AXIS_ABS(dz) < 0x3000) {
            if (st->stepProgress == 0x96) {
#ifdef REGION_EUR
                id = 0x37;
                if (flightTargetMode == 2)
                    id = 0x61;
#else
                id = 0x5F;
                if (flightTargetMode == 2)
                    id = 0x5E;
#endif
                playGameSample(id);
            }
            st->stepProgress++;
            if (st->stepProgress > 300)
                return 1;
        }
        break;
    }
    updateRelativeAimAngles(player, st);
    return 0;
}

void updateObjectBreakawayAxes(Unk800BCE4C *player, PlayerFlightState *st, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    s32 scaled;
    SVECTOR *rot;

    throttle = 0;
    z = 0;
    x = 0;
    rot = &player->rotation;
    y = 0;
    switch (st->modeStep) {
    case 0:
        st->modeStep = 1;
        st->stepProgress = 0;
        p->x = 0;
        p->y = 0;
        p->z = 0;
        p->throttle = 0;
        break;
    case 1:
        throttle = -0x800;
        if (st->stepProgress >= 0x4C) {
            st->modeStep = 2;
            st->stepProgress = 0;
        } else {
            st->stepProgress++;
        }
        break;
    case 2:
        throttle = -0x800;
        z = (0x71C - rot->vz) << 1;
        if (st->stepProgress >= 0x79) {
            st->modeStep = 3;
            st->stepProgress = 0;
        } else {
            st->stepProgress++;
        }
        break;
    case 3:
        z = -rot->vz << 1;
        x = -player->rotation.vx << 4;
        break;
    }
    if (x < -0x1000)
        x = -0x1000;
    else if (x > 0x1000)
        x = 0x1000;
    if (z < -0x1000)
        z = -0x1000;
    else if (z > 0x1000)
        z = 0x1000;
    maxX = AXIS_ABS(x);
    maxY = AXIS_ABS(y);
    maxZ = AXIS_ABS(z);

    if (maxX < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (maxY < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (maxZ < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 200;
        p->z = scaled;
    }
    if (AXIS_ABS(throttle) < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 3;
    p->y += y >> 2;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}

void placePlayerAtTakeoffSite(Unk800BCE4C *player, PlayerFlightState *st, const Unk800B3B94 *site)
{
    u16 *t;
    s32 v[3];
    s32 w[3];

    st->speed = 0;
    v[0] = site->position.vx;
    v[1] = site->position.vy - 0x64000;
    v[2] = site->position.vz;
    w[0] = site->position.vx;
    w[1] = site->position.vy + 0x64000;
    w[2] = site->position.vz;
    if (castTerrainAtStart(v, w, &st->contact.vx, 0x1F800000) <= 0x7FFFFFFE) {
        t = hitNormal;
        st->normal.vx = t[0];
        st->normal.vy = t[1];
        st->normal.vz = t[2];
        st->surface = hitSurface;
    } else {
        st->contact.vx = site->position.vx;
        st->contact.vy = site->position.vy;
        st->contact.vz = site->position.vz;
    }
    player->position.vy = st->contact.vy - 0x42000;
    player->position.vx = st->contact.vx;
    player->position.vz = st->contact.vz;
    player->rotation.vx = 0;
    player->rotation.vy = site->rotation.vy;
    player->rotation.vz = 0;
    st->referenceAngles.vx = player->rotation.vx;
    st->referenceAngles.vy = player->rotation.vy;
    st->referenceAngles.vz = player->rotation.vz;
    updateRelativeAimAngles(player, st);
}

s32 stepTakeoffRoll(Unk800BCE4C *player, PlayerFlightState *st, AxisOutput *outAxes,
                    AxisFilter *filter, const Unk800B3B94 *site, s32 late)
{
    SVECTOR rot;
    MATRIX m;
    VECTOR out;
    MATRIX *pm;
    s32 t;
    s32 lim; /* FAKE(var): -0x1000 loaded once, right after the call, for both stores */

    switch (st->modeStep) {
    case 0:
        placePlayerAtTakeoffSite(player, st, site);
        lim = -0x1000;
        st->speed = 0;
        player->velocity.vx = 0;
        player->velocity.vy = 0;
        player->velocity.vz = 0;
        st->retainedPitchRate = 0;
        st->retainedYawRate = 0;
        st->retainedRollRate = 0;
        st->relativeAimPitch = 0;
        st->relativeAimYaw = 0;
        st->relativeAimRoll = 0;
        st->controlAuthority = 0;
        /* FAKE(dead): both arms are the same; late read after the call above keeps
           it in a saved register (s5), and the test itself leaves no code. */
        if (late) {
            outAxes->x = 0;
            outAxes->y = 0;
            outAxes->z = 0;
            outAxes->fA = 0;
            outAxes->fC = 0;
            outAxes->throttle = lim;
            filter->z = 0;
            filter->x = 0;
            filter->y = 0;
            filter->throttle = lim;
            filter->brake = 0;
            st->stepProgress = 0;
            st->modeStep = 1;
        } else {
            outAxes->x = 0;
            outAxes->y = 0;
            outAxes->z = 0;
            outAxes->fA = 0;
            outAxes->fC = 0;
            outAxes->throttle = lim;
            filter->z = 0;
            filter->x = 0;
            filter->y = 0;
            filter->throttle = lim;
            filter->brake = 0;
            st->stepProgress = 0;
            st->modeStep = 1;
        }
        break;
    case 1:
        outAxes->throttle = (st->stepProgress << 13) / 90 - 0x1000;
        if (outAxes->throttle > 0x1000) {
            outAxes->throttle = 0x1000;
        }
        filter->throttle = outAxes->throttle;
        st->stepProgress++;
        if (st->stepProgress >= 0x5B) {
            st->modeStep = 2;
            st->stepProgress = 0;
            if (playerFlightState->takeoffVoice >= 0) {
                requestGameVoiceKeyOff(playerFlightState->takeoffVoice);
            }
#ifdef REGION_EUR
            if (!late)
                playerFlightState->takeoffVoice = playGameSample(0x60);
            else
                playerFlightState->takeoffVoice = playGameSample(0x63);
#else
            playerFlightState->takeoffVoice = playGameSample(0x5C);
#endif
        }
        break;
    case 2:
        t = 0x30C;
        if (late == 0) {
            t = 0x11C;
        }
        st->speed += t;
        rot.vx = 0;
        rot.vy = 0;
        rot.vz = t;
        pm = &m;
        buildYxzRotationQ12(&player->rotation, pm);
        gte_SetRotMatrix(pm);
        gte_ldv0(&rot);
        gte_rtv0();
        gte_stlvnl(&out);
        player->velocity.vx += out.vx;
        player->velocity.vy += out.vy;
        player->velocity.vz += out.vz;
        player->position.vx += player->velocity.vx;
        player->position.vy += player->velocity.vy;
        player->position.vz += player->velocity.vz;
        if (st->speed > 0xF000) {
            st->modeStep = 3;
            st->stepProgress = 0;
            if (playerFlightState->takeoffVoice >= 0) {
                requestGameVoiceKeyOff(playerFlightState->takeoffVoice);
            }
        }
        break;
    case 3:
        return 1;
    }
    updateRelativeAimAngles(player, st);
    return 0;
}

void initAirborneTakeoffPose(Unk800BCE4C *player, PlayerFlightState *st, AxisOutput *outAxes,
                             AxisFilter *filter, const Unk800B3B94 *site, s32 late)
{
    SVECTOR sv;
    MATRIX m;
    VECTOR v;
    MATRIX *pm;
    s32 one; /* FAKE(var): 0x1000 for the three stores; the vector's own 0x1000 is loaded again */

    placePlayerAtTakeoffSite(player, st, site);
    one = 0x1000;
    st->retainedPitchRate = 0;
    st->retainedYawRate = 0;
    st->retainedRollRate = 0;
    st->relativeAimPitch = 0;
    st->relativeAimYaw = 0;
    st->relativeAimRoll = 0;
    st->controlAuthority = one;
    outAxes->x = 0;
    outAxes->y = 0;
    outAxes->z = 0;
    outAxes->fA = 0;
    outAxes->fC = 0;
    outAxes->throttle = one;
    filter->throttle = one;
    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->brake = 0;
    st->speed = 0x20000;
    st->stepProgress = 0;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = 0x1000;
    pm = &m;
    buildYxzRotationQ12(&player->rotation, pm);
    gte_SetRotMatrix(pm);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    v.vx <<= 5;
    v.vy <<= 5;
    v.vz <<= 5;
    player->velocity.vx = v.vx;
    player->velocity.vy = v.vy;
    player->velocity.vz = v.vz;
    if (late) {
        sv.vy = -0x7D0;
        sv.vx = 0;
        sv.vz = 0x1388;
    } else {
        sv.vy = -0xDAC;
        sv.vx = 0;
        sv.vz = 0x32C8;
    }
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    v.vx <<= 12;
    v.vy <<= 12;
    v.vz <<= 12;
    player->position.vx += v.vx;
    player->position.vy += v.vy;
    player->position.vz += v.vz;
    updateRelativeAimAngles(player, st);
}

void stepZeroGravityDescent(Unk800BCE4C *player, PlayerFlightState *st)
{
    s32 t, speed;
    VECTOR saved;

    switch (st->modeStep) {
    case 0:
        if (st->flightMode == 0x4000000) {
            st->modeStep = 1;
            st->stepProgress = 0;
            st->modeCounter = 0;
            st->f50 = 0;
            st->controlFlags = 0x10;
        }
        break;
    case 1:
        t = st->stepProgress;
        if (t > 300)
            t = 300;
        speed = t * 0x1400 / 300;
        speed <<= 6;
        player->velocity.vy = player->velocity.vy * (t - 300) / 300;
        player->velocity.vz = player->velocity.vz * (t - 300) / 300;
        if (player->position.vy < 0xEA60000) {
            player->position.vy += speed >> 1;
            player->position.vz += speed << 1;
        } else {
            player->position.vy = 0xEA60000;
        }
        saved = player->velocity;
        player->velocity.vy = speed;
        updateRelativeAimAngles(player, st);
        st->speed = gteVectorLength(-player->velocity.vx >> 6, -player->velocity.vy >> 6,
                                -player->velocity.vz >> 6) << 6;
        player->velocity = saved;
        st->stepProgress++;
        if (player->position.vy > 0) {
            st->modeCounter++;
            if (st->modeCounter > 300 && st->flightMode == 0x4000000)
                player->hitPoints = -1;
            else if (st->modeCounter > 30 && st->flightMode == 0x8000000)
                st->controlFlags |= 0x200;
        }
        break;
    }
}

void enterArmedFlight(void)
{
    int *p = (int *)playerFlightState;

    p[0] = 1;
    p[1] = 1;
    p[2] = 0;
}

void setZeroGravityFlightControl(void)
{
    playerFlightState->controlFlags = 1;
    playerFlightState->flightMode = 0x1000000;
    playerFlightState->modeStep = 0;
}

void setZeroGravityTransitionControl(void)
{
    playerFlightState->controlFlags = 1;
    playerFlightState->flightMode = 0x2000000;
    playerFlightState->modeStep = 0;
}

void enterWeaponInhibitedFlight(void)
{
    playerFlightState->controlFlags = 0x800;
    playerFlightState->flightMode = 4;
    playerFlightState->modeStep = 0;
}

void setNeutralOrLevelFlightControl(int arg)
{
    if (arg) {
        PlayerFlightState *p = playerFlightState;
        int f0 = p->controlFlags;
        p->flightMode = 2;
        p->modeStep = 0;
        p->controlFlags = f0 | 0x40;
    } else {
        PlayerFlightState *p = playerFlightState;
        int f0 = p->controlFlags;
        p->flightMode = 0x400000;
        p->modeStep = 0;
        p->controlFlags = f0 | 0x40;
    }
}

void setClimbAndLevelControl(void)
{
    PlayerFlightState *p = playerFlightState;
    p->flightMode = 0x200000;
    p->modeStep = 0;
    p->controlFlags |= 0x40;
}

void setZeroGravityDescentControl(int arg)
{
    if (arg == 0)
    {
        playerFlightState->controlFlags = 0x10;
        playerFlightState->flightMode = 0x4000000;
        playerFlightState->modeStep = 0;
        playerFlightState->modeCounter = 0;
        playerFlightState->f50 = 0;
    }
    else if (arg == 1)
    {
        playerFlightState->flightMode = 0x8000000;
        playerFlightState->controlFlags |= 0x40;
    }
    else
    {
        playerFlightState->flightMode = 0x10000000;
    }
}

void beginPlayerCrash(int unused)
{
    int a0;

    a0 = playerFlightState->controlFlags;
    playerFlightState->flightMode = 0x100000;
    playerFlightState->modeStep = 0;
    a0 |= 0x1000;
    playerFlightState->controlFlags = a0;
    stopEngineVoices();
}

void setFlightAudioOnlyControl(void)
{
    playerFlightState->controlFlags = 0x20;
    playerFlightState->flightMode = 0x20000000;
    playerFlightState->modeStep = 0;
}

s32 classifySitePose(CamPose *pose, Unk800B3B94 *site)
{
    s32 result, x, y, z;
    s32 heading;

    x = pose->rot.vx;
    z = pose->rot.vz;
    if (x > 682 || pose->rot.vx < -364 || AXIS_ABS(z) > 1365)
        return 0;
    x = pose->pos.vx;
    y = pose->pos.vy;
    z = pose->pos.vz;
    result = 1;
    if (x < site->allowed.x)
        return 0;
    if (x > site->allowed.x + site->allowed.width)
        return 0;
    if (z < site->allowed.z)
        return 0;
    if (z > site->allowed.z + site->allowed.depth)
        return 0;
    if (y > site->position.vy)
        return 0;
    if (x < site->preferred.x)
        result = 2;
    if (x > site->preferred.x + site->preferred.width)
        result = 2;
    if (z < site->preferred.z)
        result = 2;
    if (z > site->preferred.z + site->preferred.depth)
        result = 2;
    y = pose->rot.vy;
    heading = site->rotation.vy;
    /* Both thresholds are positive in the original. */
    if (heading - y < 0x2000)
        y -= 0x4000;
    if (heading - y > 0x2000)
        y += 0x4000;
    if (AXIS_ABS(heading - y) > 682)
        result = 2;
    return result;
}

/* Rotate both local offsets into world space and measure the difference. */
void measureOffsetPoseDelta(CamPose *a, VECTOR *offsetA, CamPose *b, VECTOR *offsetB, TargetView *out)
{
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv1;
    SVECTOR sv2;
    VECTOR o1;
    VECTOR o2;
    s32 dx, dy, dz; /* FAKE(var): the second object's angles and the position deltas share these three; apart, the angles leave a1-a3 */

    dx = b->rot.vx;
    dy = b->rot.vy;
    dz = b->rot.vz;
    if (a->rot.vx - dx < 0x2000) {
        dx -= 0x4000;
    }
    if (a->rot.vx - dx > 0x2000) {
        dx += 0x4000;
    }
    if (a->rot.vy - dy < 0x2000) {
        dy -= 0x4000;
    }
    if (a->rot.vy - dy > 0x2000) {
        dy += 0x4000;
    }
    if (a->rot.vz - dz < 0x2000) {
        dz -= 0x4000;
    }
    if (a->rot.vz - dz > 0x2000) {
        dz += 0x4000;
    }
    out->delta.rot.vx = dx - a->rot.vx;
    out->delta.rot.vy = dy - a->rot.vy;
    out->delta.rot.vz = dz - a->rot.vz;
    buildYxzRotationQ12(&a->rot, &m1);
    buildYxzRotationQ12(&b->rot, &m2);
    sv1.vx = offsetA->vx >> 6;
    sv1.vy = offsetA->vy >> 6;
    sv1.vz = offsetA->vz >> 6;
    sv2.vx = offsetB->vx >> 6;
    sv2.vy = offsetB->vy >> 6;
    sv2.vz = offsetB->vz >> 6;
    gte_SetRotMatrix(&m1);
    gte_ldv0(&sv1);
    gte_rtv0();
    gte_stlvnl(&o1);
    gte_SetRotMatrix(&m2);
    gte_ldv0(&sv2);
    gte_rtv0();
    gte_stlvnl(&o2);
    dx = (b->pos.vx - a->pos.vx) >> 6;
    dy = (b->pos.vy - a->pos.vy) >> 6;
    dz = (b->pos.vz - a->pos.vz) >> 6;
    dx += o2.vx - o1.vx;
    dy += o2.vy - o1.vy;
    dz += o2.vz - o1.vz;
    out->delta.pos.vx = (u32)dx << 6;
    out->delta.pos.vy = (u32)dy << 6;
    out->delta.pos.vz = (u32)dz << 6;
    dx >>= 6;
    dy >>= 6;
    dz >>= 6;
    out->pos.vx = ((u32)o1.vx << 6) + a->pos.vx;
    out->pos.vy = ((u32)o1.vy << 6) + a->pos.vy;
    out->pos.vz = ((u32)o1.vz << 6) + a->pos.vz;
    /* Retail writes all three coordinates a second time at 0x8007688C. */
    out->pos.vx = ((u32)o1.vx << 6) + a->pos.vx;
    out->pos.vy = ((u32)o1.vy << 6) + a->pos.vy;
    out->pos.vz = ((u32)o1.vz << 6) + a->pos.vz;
    if (abs(dx) + abs(dy) + abs(dz) > 0xB000) {
        out->distance = 0x10000;
    } else {
        out->distance = gteVectorLength(dx, dy, dz);
    }
}

s32 checkObjectApproachAlignment(Unk800BCE4C *player, Unk800B3E6C *target, Unk800B3EBC *local, TargetView *arg3)
{
    s32 ret;
    s32 a;
    s32 b;

    measureOffsetPoseDelta((CamPose *)&sceneObjectSlots[target->objectIndex]->position, &target->offset,
                  (CamPose *)&player->position, &local->offset, arg3);
    a = abs(arg3->delta.rot.vx);
    b = abs(arg3->delta.rot.vy);
    ret = a < 0x16D;
    if (b >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->delta.rot.vz) >= 0x16D) {
        ret = 0;
    }
    if (abs(arg3->delta.pos.vx) > 0x32000) {
        ret = 0;
    }
    if (abs(arg3->delta.pos.vy) > 0x50000) {
        ret = 0;
    }
    if (abs(arg3->delta.pos.vz) > 0x96000) {
        ret = 0;
    }
    return ret;
}

int isOutsideTakeoffBounds(const VECTOR *p, const Unk800B3B94 *site)
{
    int x = p->vx;
    int left = site->preferred.x;
    int width = site->preferred.width;
    int z = p->vz;
    int outside = 0;

    if (x < left) outside = 1;
    if (left + width < x) outside = 1;
    if (z < site->preferred.z) outside = 1;
    if (site->preferred.z + site->preferred.depth < z) outside = 1;
    if (p->vy - site->position.vy < -0x64000) outside = 1;
    return outside;
}

/* The player rotation follows the position vector. */
s32 isZeroGravityDescentAligned(VECTOR *pos, Unk800B3B94 *camera)
{
    int x, y;

    if (pos->vy < 0)
        return 0;
    x = ((SVECTOR *)(pos + 1))->vx - 0x71C;
    y = ((SVECTOR *)(pos + 1))->vz;
    if (abs(x) >= 0xE4)
        return 0;
    return abs(y) < 0x1C8;
}

void setSiteApproachControl(s32 arg0, s32 arg1)
{
    s32 modes[] = {8, 8, 0x10, 0x10, 0x20, 0x40};
    s32 i = arg1 * 2 + arg0;

    if (modes[i] == 8) {
        playerFlightState->controlFlags = 4;
    }
    if (modes[i] == 0x10) {
        playerFlightState->controlFlags |= 0x40;
    } else if (modes[i] == 0x20 || modes[i] == 0x40) {
        playerFlightState->controlFlags |= 0x200;
        playerFlightState->controlFlags &= ~0x40;
    }
    playerChaseView->pose.position.vx = selectedTargetSite->position.vx;
    playerChaseView->pose.position.vy = selectedTargetSite->position.vy;
    playerChaseView->pose.position.vz = selectedTargetSite->position.vz;
    playerChaseView->pose.rotation.vx = selectedTargetSite->rotation.vx;
    playerChaseView->pose.rotation.vy = selectedTargetSite->rotation.vy;
    playerChaseView->pose.rotation.vz = selectedTargetSite->rotation.vz;
    playerFlightState->flightMode = modes[i];
    playerFlightState->modeStep = 0;
}

void setObjectApproachControl(s32 arg0, s32 arg1)
{
    s32 modes[] = {0x100, 0x100, 0x200, 0x200, 0x400, 0x400, 0x800, 0x1000};
    s32 i = arg1 * 2 + arg0;

    if (modes[i] == 0x100) {
        playerFlightState->controlFlags = 8;
    }
    if (modes[i] == 0x200 || modes[i] == 0x400 || modes[i] == 0x1000) {
        playerFlightState->controlFlags |= 0x40;
    } else if (modes[i] == 0x800) {
        playerFlightState->controlFlags &= ~0x40;
    }
    if (modes[i] == 0x800 || modes[i] == 0x1000) {
        playerFlightState->controlFlags |= 0x200;
    }
    playerChaseView->pose.position.vx = 0;
    playerChaseView->pose.position.vy = 0;
    playerChaseView->pose.position.vz = 0;
    playerChaseView->pose.rotation.vx = 0;
    playerChaseView->pose.rotation.vy = 0;
    playerChaseView->pose.rotation.vz = 0;
    playerFlightState->flightMode = modes[i];
    playerFlightState->modeStep = 0;
}

void setTakeoffHoldControl(void)
{
    PlayerFlightState *a = playerFlightState;
    PlayerFlightOutput *b = playerFlightOutput;
    a->flightEventFlags = 0;
    b->damageAndAuthorityFlags = 0;
    a->controlFlags = 0x400;
    a->flightMode = 0x2000;
    a->modeStep = 0;
}

void setTakeoffControl(s32 arg0, s32 arg1)
{
    s32 modes[] = {0x4000, 0x8000, 0x10000, 0x10000, 4, 4};
    s32 i = arg1 * 2 + arg0;

    if (modes[i] == 0x4000 || modes[i] == 0x8000) {
        playerFlightState->takeoffVoice = -1;
    }
    playerFlightState->controlFlags = 2;
    if (modes[i] == 0x10000) {
        playerFlightState->controlFlags |= 0x40;
        if (playerFlightState->takeoffVoice >= 0) {
            requestGameVoiceKeyOff(playerFlightState->takeoffVoice);
        }
    } else if (modes[i] == 4) {
        enterArmedFlight();
        playerFlightState->controlFlags |= 0x280;
        if (playerFlightState->takeoffVoice >= 0) {
            requestGameVoiceKeyOff(playerFlightState->takeoffVoice);
        }
    }
    playerFlightState->flightMode = modes[i];
    playerFlightState->modeStep = 0;
}

void startSelectedFlightControl(void)
{
    switch (flightTargetMode) {
    case 0:
        setSiteApproachControl(0, 0);
        break;
    case 1:
        setSiteApproachControl(1, 0);
        break;
    case 2:
        setObjectApproachControl(0, 0);
        break;
    case 3:
        setObjectApproachControl(1, 0);
        break;
    case 4:
        setZeroGravityDescentControl(0);
        break;
    case 5:
        setTakeoffControl(0, 0);
        break;
    case 6:
        setTakeoffControl(1, 0);
        break;
    }
}

void applyPlayerHazardDamage(void) {
    if ((playerFlightState->controlFlags & 0x7000) == 0) {
        Unk800BCE4C *q = *sceneObjectSlots;
        q->hitPoints = q->hitPoints - 1;
        playEnvironmentalDamagePadEffect();
        addCameraShake(2);
    }
}

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);

void moveFreeCameraFromPad(Unk800B3B94 *cam, Unk800B3B94 *step, VECTOR *move, s32 buttons)
{
    SVECTOR rot;
    VECTOR mov;
    s32 shift;
    SVECTOR *camRot;

    memset(&rot, 0, sizeof(rot));
    memset(&mov, 0, sizeof(mov));
    shift = (buttons << 1) & 4;
    if (buttons & 0x10)
        rot.vx -= 0x40;
    if (buttons & 0x40)
        rot.vx += 0x40;
    if (buttons & 0x20)
        rot.vz += 0x40;
    if (buttons & 0x80)
        rot.vz -= 0x40;
    if (buttons & 0x200)
        rot.vy += 0x40;
    if (buttons & 0x100)
        rot.vy -= 0x40;
    if ((buttons & 0x14) == 0x14)
        rot.vx += 0x3C;
    if ((buttons & 0x44) == 0x44)
        rot.vx -= 0x3C;
    if ((buttons & 0x24) == 0x24)
        rot.vz -= 0x3C;
    if ((buttons & 0x84) == 0x84)
        rot.vz += 0x3C;
    if ((buttons & 0x204) == 0x204)
        rot.vy -= 0x3C;
    if ((buttons & 0x104) == 0x104)
        rot.vy += 0x3C;
    rot.vx <<= shift;
    rot.vy <<= shift;
    rot.vz <<= shift;
    if (buttons & 0x1000)
        mov.vz += 0x40000;
    if (buttons & 0x4000)
        mov.vz -= 0x40000;
    if (buttons & 0x8000)
        mov.vx -= 0x40000;
    if (buttons & 0x2000)
        mov.vx += 0x40000;
    if (buttons & 0x400)
        mov.vy -= 0x40000;
    if (buttons & 0x800)
        mov.vy += 0x40000;
    if ((buttons & 0x1004) == 0x1004)
        mov.vz -= 0x3F000;
    if ((buttons & 0x4004) == 0x4004)
        mov.vz += 0x3F000;
    if ((buttons & 0x8004) == 0x8004)
        mov.vx += 0x3F000;
    if ((buttons & 0x2004) == 0x2004)
        mov.vx -= 0x3F000;
    if ((buttons & 0x404) == 0x404)
        mov.vy += 0x3F000;
    if ((buttons & 0x804) == 0x804)
        mov.vy -= 0x3F000;
    camRot = &cam->rotation;
    mov.vx <<= shift;
    mov.vy <<= shift;
    mov.vz <<= shift;
    step->position = mov;
    step->rotation = rot;
    applyOrientationDelta(camRot, &step->rotation);
    rotateVectorByAngles(&step->position, camRot, move);
    if ((buttons & 0xC00) == 0xC00) {
        cam->rotation.vx = -0x1000;
        cam->rotation.vy = 0;
        cam->rotation.vz = 0;
    }
    if ((buttons & 6) == 6) {
        cam->rotation.vx = 0;
        cam->rotation.vy = 0;
        cam->rotation.vz = 0;
    }
    cam->position.vx += move->vx;
    cam->position.vy += move->vy;
    cam->position.vz += move->vz;
}

void queueCameraDebugValues(char *arg)
{
    int x;

    x = queueText(0xE6, 0xB4, cameraDebugLabel) + 0xC;
    queueHex(x, 0xB4, ((Unk800BCE54_28 *)arg)->flagsAndSlot, 8);
    queueHex(x, 0xBA, ((Unk800BCE54_28 *)arg)->mode, 8);
    queueDecimal(x, 0xC0, ((Unk800BCE54_28 *)arg)->positionX >> 12, 0x207);
    queueDecimal(x, 0xC6, ((Unk800BCE54_28 *)arg)->positionY >> 12, 0x207);
    queueDecimal(x, 0xCC, ((Unk800BCE54_28 *)arg)->positionZ >> 12, 0x207);
    queueDecimal(x, 0xD2, ((Unk800BCE54_28 *)arg)->angleX, 0x207);
    queueDecimal(x, 0xD8, ((Unk800BCE54_28 *)arg)->angleY, 0x207);
    queueDecimal(x, 0xDE, ((Unk800BCE54_28 *)arg)->angleZ, 0x207);
}

void adjustCameraOrbitFromPad(Unk800BCE54_28 *p, int flags)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and the speed term share one variable; a pointer local set once is loaded after the angles, and apart the subtractions move ahead of the fE4 load */
    s32 tx, ty, tz;
    u16 t;
    s32 dx, dy, dz;

    if (flags & 0x40) {
        if (p->fD4 < 0x1000) {
            p->fD4 += 0x80;
        }
    }
    if (flags & 0x10) {
        if (p->fD4 >= -0xFFF) {
            p->fD4 -= 0x80;
        }
    }
    if (flags & 0x80) {
        t = p->fD6;
        p->fD6 = t - 0x80;
        if (p->fD6 < -0x2000) {
            p->fD6 = t + 0x3F80;
        }
    }
    if (flags & 0x20) {
        t = p->fD6;
        p->fD6 = t + 0x80;
        if (p->fD6 > 0x2000) {
            p->fD6 = t - 0x3F80;
        }
    }
    if (flags & 0x400) {
        if (p->fE4 <= 0x31FFFF) {
            p->fE4 += 0xA000;
        }
    }
    if (flags & 0x800) {
        if (p->fE4 > 0) {
            p->fE4 -= 0xA000;
        }
    }
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    tz = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    q = -p->fE4 >> 7;
    dx -= tx;
    dy -= ty;
    dz -= tz;
    in.vz = q;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 7;
    p->positionOffsetY = o.vy << 7;
    p->positionOffsetZ = o.vz << 7;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void setCameraScale(Unk800BCE54_28 *view, int scale)
{
    view->projectionScale = (short)scale;
    func_800A7138(scale);
    setDepthCueRange(view->depthCueNear, view->depthCueFar, scale);
}

int setCameraRange(Unk800BCE54_28 *view, int lower, int upper, int scale, s16 *thresholds)
{
    if (upper < lower)
        return 0;

    if (lower < 1000)
        lower = 1000;
    if (lower >= 31768)
        lower = 31767;

    if (upper < 1000)
        upper = 1000;
    if (upper >= 31768)
        upper = 31767;

    buildRangeThresholds(lower, upper, thresholds);

    view->depthCueNear = lower;
    view->depthCueFar = upper;

    if (scale == 0)
        scale = view->projectionScale;

    setCameraScale(view, scale);
    return 1;
}

void requestCameraDeltaReset(Unk800BCE54_28 *arg0)
{
    arg0->flagsAndSlot |= 0x400;
}

void initCamera(Unk800BCE54_28 *arg0, s32 arg1, s32 arg2, s32 arg3, SVECTOR *arg4)
{
    arg0->flagsAndSlot = 0;
    arg0->projectionScale = arg1;
    arg0->fC4 = 0;
    arg0->fC8 = 0;
    arg0->f1C = -0xA0;
    arg0->f1E = -RENDER_CENTER_Y;
    arg0->screenWidth = 0x140;
    arg0->screenHeight = RENDER_HEIGHT;
    arg0->depthCueNear = arg2;
    arg0->depthCueFar = arg3;
    arg0->f2C = arg4->vx << 6;
    arg0->f2E = arg4->vy << 6;
    arg0->f30 = arg4->vz << 6;
    arg0->positionX = 0;
    arg0->positionY = 0xFFB50000;
    arg0->positionZ = 0;
    arg0->angleX = 0;
    arg0->angleY = 0;
    arg0->angleZ = 0;
    arg0->fB4 = 0;
    arg0->fB6 = 0;
    arg0->fB8 = 0;
    arg0->fBC = -1;
    arg0->fC0 = -1;
    arg0->fEC = 0;
    arg0->fF0 = 0;
    arg0->f11C = 0;
    arg0->f11E = 0;
    arg0->f120 = 0;
    arg0->f10C = 0;
    arg0->f110 = 0;
    arg0->f114 = 0;
    arg0->f144 = 0;
    arg0->f146 = 0;
    arg0->f148 = 0;
    arg0->f134 = 0;
    arg0->f138 = 0;
    arg0->f13C = 0;
    arg0->f124 = 0;
    arg0->f128 = 0;
    arg0->f12C = 0;
    arg0->f14C = 0;
    arg0->f150 = 0;
    arg0->f154 = 0;
    arg0->f15C = 0;
    arg0->f15E = 0;
    if (gameDisplayState->playerCameraChoice != 0) {
        arg0->mode = 2;
    } else {
        arg0->mode = 1;
    }
    setCameraMode(arg0, arg0->mode, sceneObjectSlots[arg0->fC8]);
}

void getCameraTargetAngles(s32 *a0, s32 n, short *out)
{
    Unk800BCE4C *p;

    if (n > 0 && ((p = sceneObjectSlots[n])->flags & 0x4000)) {
        getTargetAnglesWithRoll(a0, &p->position, out);
        out[2] = 0;
    } else {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    }
}


/* The distance between two values, each side written out as the game has it (no abs). */
#define ADIFF(a, b) ((a) - (b) < 0 ? (b) - (a) : (a) - (b))

void updateCameraLookRotation(Unk800BCE54_28 *arg0)
{
    SVECTOR r;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = arg0->fBC;
    } else {
        n = -1;
    }
    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, n, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) >> 2) + 2;
        sy = (ADIFF(arg0->fB6, dy) >> 2) + 2;
        sz = (ADIFF(arg0->fB8, dz) >> 2) + 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    rot = (SVECTOR *)&arg0->fB4;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void updateCameraBoomAndRotation(Unk800BCE54_28 *arg0)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;
    s32 n;

    if (gameDisplayState->input.held & 0x2000) {
        n = arg0->fBC;
    } else {
        n = -1;
    }
    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, n, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->f2C);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void updateTargetTrackingCamera(Unk800BCE54_28 *arg0, s32 arg1)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 dx, dy, dz; /* FAKE(var): the target angles and the tail's angle deltas share these three; apart, the targets leave a3/a2/a1 */
    s32 sx, sy, sz;
    s32 f;
    s32 b;

    getCameraTargetAngles((arg0->flagsAndSlot & 0x100) ? (s32 *)arg0->sourcePose : &arg0->positionX, arg1, (short *)&r);
    dx = r.vx;
    dy = r.vy;
    dz = r.vz;
    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    gte_SetRotMatrix(pm1);
    gte_ldv0(&arg0->f2C);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void applyCameraInput(Unk800BCE54_28 *arg0)
{
    int dx = 0, dy = 0, dz = 0;
    int f, b, sx, sy, sz;

    f = gameDisplayState->input.analog;
    if (f & 0x10) {
        dx -= gameDisplayState->input.axis[PAD_CAMERA_PITCH];
    }
    if (f & 0x20) {
        dy += gameDisplayState->input.axis[PAD_CAMERA_YAW];
    }
    b = gameDisplayState->input.held;
    if (b & 0x100000) {
        dy += 0x2000;
    }
    if (b & 0x10000) {
        dx += 0x1000;
    }
    if (b & 0x20000) {
        dx -= 0x1000;
    }
    if (b & 0x40000) {
        dy -= 0x1000;
    }
    if (b & 0x80000) {
        dy += 0x1000;
    }
    if (arg0->fB6 - dy < -0x2000) {
        arg0->fB6 += 0x4000;
    }
    if (arg0->fB6 - dy > 0x2000) {
        arg0->fB6 -= 0x4000;
    }
    if ((gameDisplayState->input.pressed & 0x100000) || (gameDisplayState->input.released & 0x100000)) {
        arg0->fB4 = dx;
        arg0->fB6 = dy;
        arg0->fB8 = dz;
        requestCameraDeltaReset(arg0);
    } else {
        sx = (ADIFF(arg0->fB4, dx) + 2) >> 2;
        sy = (ADIFF(arg0->fB6, dy) + 2) >> 2;
        sz = (ADIFF(arg0->fB8, dz) + 2) >> 2;
        if (arg0->fB4 < dx) {
            arg0->fB4 += sx;
        }
        if (dx < arg0->fB4) {
            arg0->fB4 -= sx;
        }
        if (arg0->fB6 < dy) {
            arg0->fB6 += sy;
        }
        if (dy < arg0->fB6) {
            arg0->fB6 -= sy;
        }
        if (arg0->fB8 < dz) {
            arg0->fB8 += sz;
        }
        if (dz < arg0->fB8) {
            arg0->fB8 -= sz;
        }
        if (ADIFF(arg0->fB4, dx) < sx) {
            arg0->fB4 = dx;
        }
        if (ADIFF(arg0->fB6, dy) < sy) {
            arg0->fB6 = dy;
        }
        if (ADIFF(arg0->fB8, dz) < sz) {
            arg0->fB8 = dz;
        }
    }
    composeOrientationDelta((SVECTOR *)&arg0->angleX, (SVECTOR *)&arg0->fB4, (SVECTOR *)&arg0->angleX);
}


void updateOscillatingCameraBoom(Unk800BCE54_28 *arg0)
{
    SVECTOR r;
    VECTOR out;
    MATRIX m1;
    MATRIX m2;
    SVECTOR v;
    MATRIX *pm1;
    MATRIX *pm2;
    SVECTOR *rot;
    s32 x;
    s32 dx, dy, dz;
    s32 sx, sy, sz;

    x = stageScene->sceneTicks << 6;
    arg0->fB8 = 0;
    x = ((u16 *)angleSinTable)[x & 0xFC0];
    dy = 0x1000 - ((s16)x >> 2);
    dx = -dy;
    dy *= 2;
    arg0->fB4 = dx;
    arg0->fB6 = dy;
    pm1 = &m1;
    buildYxzRotationQ12((SVECTOR *)((char *)arg0->sourcePose + 0x10), pm1);
    rot = (SVECTOR *)&arg0->fB4;
    pm2 = &m2;
    buildYxzRotationQ12(rot, pm2);
    MulMatrix(pm1, pm2);
    sx = arg0->f2C;
    sy = arg0->f2E;
    sz = arg0->f30;
    v.vx = sx;
    v.vy = sy;
    v.vz = sz;
    gte_SetRotMatrix(pm1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    arg0->positionOffsetX = out.vx << 6;
    arg0->positionOffsetY = out.vy << 6;
    arg0->positionOffsetZ = out.vz << 6;
    if (arg0->flagsAndSlot & 0x100) {
        composeOrientationDelta((SVECTOR *)((char *)arg0->sourcePose + 0x10), rot, &r);
        dx = r.vx - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vx;
        dy = r.vy - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vy;
        dz = r.vz - ((SVECTOR *)((char *)arg0->sourcePose + 0x10))->vz;
    } else {
        composeOrientationDelta((SVECTOR *)&arg0->angleX, rot, &r);
        dx = r.vx - arg0->angleX;
        dy = r.vy - arg0->angleY;
        dz = r.vz - arg0->angleZ;
    }
    arg0->angleOffsetX = dx;
    arg0->angleOffsetY = dy;
    arg0->angleOffsetZ = dz;
}

void stepReverseYawCrashOrbit(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    u16 t;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = -p->f30 << 6;
        t = p->angleY;
        p->fD6 = t + 0x2000;
        if (p->fD6 < -0x2000) {
            p->fD6 = t + 0x6000;
        }
        if (p->fD6 > 0x2000) {
            p->fD6 -= 0x4000;
        }
    }
    if (p->fE4 <= 0xAEFFFF) {
        p->fE4 += a * 10 / 4096 * 4096;
    }
    if (p->fD4 >= -0x7FF) {
        p->fD4 -= a / 128;
    }
    p->fD6 += a / 128;
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepRollDampedCrashOrbit(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = 0x190000 - (p->f30 << 6);
        p->fD6 = p->angleY;
        p->fD8 = p->angleZ;
    }
    if (p->fE4 <= 0xAEFFFF) {
        p->fE4 += a * 20 / 4096 * 4096;
    }
    if (p->fD4 >= -0x7FF) {
        p->fD4 -= a / 128;
    }
    if (p->fD8 > 0x10) {
        p->fD8 -= 0x10;
    }
    if (p->fD8 < -0x10) {
        p->fD8 += 0x10;
    }
    if (abs(p->fD8) < 0x10) {
        p->fD8 = 0;
    }
    p->fD6 += a / 128;
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepCrashPullback(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 7;
    if (a > 0x1000) {
        a = 0x1000;
    }
    if (p->fD0 == 0) {
        p->fE4 = 0x190000 - (p->f30 << 6);
        p->fD6 = p->angleY;
        p->fD8 = p->angleZ;
    }
    if (p->fE4 <= 0x3E7FFF) {
        p->fE4 += a * 10 / 4096 * 4096;
    }
    if (p->fD8 > 0x10) {
        p->fD8 -= 0x10;
    }
    if (p->fD8 < -0x10) {
        p->fD8 += 0x10;
    }
    if (abs(p->fD8) < 0x10) {
        p->fD8 = 0;
    }
    n = p->fD0;
    q = (s32)p->sourcePose;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void stepSiteCameraSweep(Unk800BCE54_28 *p)
{
    MATRIX m;
    SVECTOR in;
    VECTOR o;
    s32 q; /* FAKE(var): the object pointer and its third angle share one variable; a pointer local set once is loaded three instructions later */
    s32 tx, ty;
    s32 n; /* FAKE(var): the frame count and the speed term share one variable; apart, the subtractions move ahead of the fE4 load */
    s32 a;
    s32 b;
    s32 v;
    s16 h;
    s32 dx, dy, dz;

    if (gameDisplayState->flags & 0x20000000) {
        return;
    }
    a = p->fD0 << 5;
    if (a > 0x1000) {
        a = 0x1000;
    }
    v = -(rsin(a >> 1) << 9);
    b = a >> 2;
    a = v / 4096;
    a -= 0xE00;
    b = 0x2000 - (rsin(b) << 1);
    p->fD4 = a;
    h = ((Unk800B3B94 *)p->sourcePose)->rotation.vy + b;
    p->fD6 = h;
    if (h < -0x2000) {
        p->fD6 = h + 0x4000;
    }
    if (p->fD6 > 0x2000) {
        p->fD6 -= 0x4000;
    }
    n = p->f30;
    dx = p->fD4;
    dy = p->fD6;
    dz = p->fD8;
    n = (-n << 10) - (b << 9);
    p->fE4 = n;
    n = p->fD0;
    q = (s32)p->sourcePose;
    p->fD0 = n + 1;
    tx = ((Unk800B3B94 *)q)->rotation.vx;
    ty = ((Unk800B3B94 *)q)->rotation.vy;
    q = ((Unk800B3B94 *)q)->rotation.vz;
    in.vx = 0;
    in.vy = 0;
    n = -p->fE4 >> 9;
    dx -= tx;
    dy -= ty;
    dz -= q;
    in.vz = n;
    buildYxzRotationQ12((SVECTOR *)&p->fD4, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&in);
    gte_rtv0();
    gte_stlvnl(&o);
    p->positionOffsetX = o.vx << 9;
    p->positionOffsetY = o.vy << 9;
    p->positionOffsetZ = o.vz << 9;
    p->angleOffsetX = dx;
    p->angleOffsetY = dy;
    p->angleOffsetZ = dz;
}

void setCameraMode(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2)
{
    s32 sel = -1;
    s32 idx = -1;

    requestCameraDeltaReset(arg0);
    if (arg1 & 0x401) {
        sel = arg2->flags & 0x3F;
    }
    if (arg1 & 0xDFF) {
        arg0->flagsAndSlot &= ~0x3F;
        arg0->flagsAndSlot |= (arg2->flags & 0x3F) | 0x100;
        arg0->fC8 = arg2->flags & 0x3F;
        arg0->sourcePose = &arg2->position;
        arg0->positionOffsetX = 0;
        arg0->positionOffsetY = 0;
        arg0->positionOffsetZ = 0;
        arg0->angleOffsetX = 0;
        arg0->angleOffsetY = 0;
        arg0->angleOffsetZ = 0;
        idx = arg2->flags & 0x3F;
        arg0->fC8 = idx;
        arg0->fC4 = sel;
    } else {
        arg0->fC4 = idx;
        arg0->flagsAndSlot &= ~0x100;
    }
    arg0->mode = arg1;
    arg0->fD0 = 0;
    arg0->fCC = 0;
    arg0->fD4 = 0;
    arg0->fD6 = 0;
    arg0->fD8 = 0;
    arg0->fDC = 0;
    arg0->fE0 = 0;
    arg0->fE4 = 0;
}

void setPlayerCameraMode(int arg0)
{
    Unk800BCE54_28 *temp;
    int flag;

    temp = stageScene->activeCamera;
    flag = temp->mode;
    if (!(flag & 0x800)) {
        int mode = 1;
        if (arg0)
            mode = 2;
        setCameraMode(temp, mode, sceneObjectSlots[0]);
        setStageHudVisible(1);
    }
}

void restorePlayerCameraMode(void)
{
    setPlayerCameraMode(gameDisplayState->playerCameraChoice);
}

const CameraModeTable cameraPresetModes = {{16, 32, 64}};

void setCrashCameraPreset(s32 arg0)
{
    CameraModeTable local = cameraPresetModes;

    setCameraMode(stageScene->activeCamera, local.modes[arg0], *sceneObjectSlots);
    setStageHudVisible(0);
}

void setSiteDecelerationCamera(s32 arg0)
{
    s32 n;
    s32 a;

    if (arg0 != 0) {
        n = 0x100;
        a = 0;
    } else {
        n = 0x80;
        a = 1;
    }
    setStageHudVisible(a);
    setCameraMode(stageScene->activeCamera, n, *sceneObjectSlots);
}

void setInitialFlightCamera(s32 arg0)
{
    s32 arg1;

    arg0 &= 0x6300;
    if (arg0 != 0) {
        arg1 = 0x400;
    } else {
        if (gameDisplayState->playerCameraChoice != 0) {
            arg1 = 2;
        } else {
            arg1 = 1;
        }
    }

    setCameraMode(stageScene->activeCamera, arg1, sceneObjectSlots[0]);
    setStageHudVisible(1);
}

void setReplayCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x200, *sceneObjectSlots);
    setStageHudVisible(0);
}

void setReplayPlayerPoseAndDelta(T_796B8 *p, T2_796B8 *q)
{
    Unk800BCE54_28 *d = stageScene->activeCamera;
    D_796B8 *v;
    T2_796B8 *r;

    d->f10C = p->w0;
    v = (D_796B8 *)&d->f10C;
    v->w4 = p->w4;
    v->w8 = p->w8;
    v->h10 = p->h10;
    v->h12 = p->h12;
    v->h14 = p->h14;

    d->f124 = q->w0;
    r = (T2_796B8 *)&d->f124;
    r->w4 = q->w4;
    r->w8 = q->w8;
}

void setReplayTarget(T_796B8 *p, T2_796B8 *q, int mode)
{
    Unk800BCE54_28 *d;
    D_796B8 *v;
    T2_796B8 *r;

    if (p && mode) {
        d = stageScene->activeCamera;
        d->f134 = p->w0;
        v = (D_796B8 *)&d->f134;
        v->w4 = p->w4;
        v->w8 = p->w8;
        v->h10 = p->h10;
        v->h12 = p->h12;
        v->h14 = p->h14;

        d->f14C = q->w0;
        r = (T2_796B8 *)&d->f14C;
        r->w4 = q->w4;
        r->w8 = q->w8;
        if (!stageScene->activeCamera->f15C)
            stageScene->activeCamera->f15E = 1;
        stageScene->activeCamera->f15C = mode;
    } else {
        stageScene->activeCamera->f15C = 0;
    }
}

void tryStartTargetTrackingCamera(s32 arg0)
{
    Unk800BCE4C **tbl;
    Unk800BCE54_28 *p;
    s32 idx;

    if (~playerFlightState->controlFlags & 1)
        return;
    if (arg0 < 0)
        return;
    idx = arg0 & 0x3F;
    if (gameDisplayState->f39D == 0)
        return;
    tbl = sceneObjectSlots;
    if (~tbl[idx]->flags & 0x4000)
        return;
    p = stageScene->activeCamera;
    p->fC0 = idx;
    setCameraMode(p, 0x800, tbl[0]);
    setStageHudVisible(0);
}

DisplayScene *displayScene;

void initStageCamera(void)
{
    StageScene *p = stageScene;
    StageEnvironment *env = p->terrain.environment;
    SVECTOR *arg = (SVECTOR *)((char *)displayScene->secondary.effects + 4);

    initCamera(p->activeCamera, 0x128, env->depthCueNear, env->depthCueFar, arg);
}

void setMovieCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x1000, *sceneObjectSlots);
    setStageHudVisible(0);
}

void setMissionTransitionCameraMode(void) {
    setCameraMode(stageScene->activeCamera, 0x2000, *sceneObjectSlots);
    setStageHudVisible(0);
}

void predictReplaySubjectPosition(Unk8007A260_A *a0, s32 a1, s32 *a2)
{
    s32 *p = a0->subjectDelta;
    s32 *b;
    s32 x, y, z;
    s32 ox, oy, oz;

    b = (s32 *)a0->subjectPose;
    x = p[0] >> 5;
    y = p[1] >> 5;
    z = p[2] >> 5;
    gte_lddp(a1);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    gte_gpf0();
    x = b[0];
    y = b[1];
    z = b[2];
    gte_stMAC123(ox, oy, oz);
    a2[0] = ox + x;
    a2[1] = oy + y;
    a2[2] = oz + z;
}

void offsetAlongReplaySubjectZ(Unk8007A260_A *a0, s32 a1, s32 a2, s32 *a3)
{
    VECTOR v;
    MATRIX m;
    SVECTOR sv;
    MATRIX *pm;
    Unk8007A260_A0 *obj;
    s32 x, y, z;
    s32 ox, oy, oz;

    obj = a0->subjectPose;
    pm = &m;
    buildYxzRotationQ12((SVECTOR *)&obj->pitch, pm);
    gte_SetRotMatrix(pm);
    a1 >>= 5;
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = a1;
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    /* Four statements, not gte_ldIR0123: with one statement the three loads fold into its operands. */
    gte_lddp(a2);
    gte_mtc2(x, 9);
    gte_mtc2(y, 10);
    gte_mtc2(z, 11);
    gte_gpf0();
    x = obj->position[0];
    y = obj->position[1];
    z = obj->position[2];
    gte_stMAC123(ox, oy, oz);
    a3[0] = ox + x;
    a3[1] = oy + y;
    a3[2] = oz + z;
}

int getScaledReplayDeltaLength(void *arg)
{
    int *p = ((Unk8007A260_A *)arg)->subjectDelta;
    return gteVectorLength(p[0], p[1], p[2]) * 8;
}

s32 probeCameraGroundHeight(s32 *a0, s16 *a1, s32 *a2) {
    s32 x;
    s32 a;
    s32 b;
    s32 r;
    s32 v0[4];
    s32 v1[4];
    s32 out[4];
    u16 *p;
    u16 *t;

    x = a0[0];
    a = (x >> 23) + 0x80;
    b = a0[2] >> 23;
    t = stageScene->terrain.tileMap;
    b = b + 0x80;
    if (a < 0) {
        a &= 7;
    }
    if (b < 0) {
        b &= 7;
    }
    if (a >= 256) {
        a = (a & 7) + 0xF8;
    }
    if (b >= 256) {
        b = (b & 7) + 0xF8;
    }
    if ((t[a + (b << 8)] & 0x1FF) == 0) {
        if (a1 != 0) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        return 0;
    }
    v0[0] = x;
    v0[1] = 0xFF448000;
    v0[2] = a0[2];
    v1[0] = a0[0];
    v1[1] = 0;
    v1[2] = a0[2];
    r = castTerrainAtStart(v0, v1, out, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1 != 0) {
            p = hitNormal;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2 != 0) {
            *a2 = hitSurface;
        }
        return out[1];
    }
    if (a1 != 0) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2 != 0) {
        *a2 = 0;
    }
    return 0;
}

s32 terrainHeightCorrection(s32 *pos)
{
    s16 normal[4];
    s32 surface;
    s32 t;
    t = probeCameraGroundHeight(pos, normal, &surface);
    t -= 0x84000;
    t -= pos[1];
    if (t < 0)
        return t;
    return 0;
}

void clampCameraPosition(int *min, int *max, int *v)
{
    if (v[0] < min[0]) {
        v[0] = min[0];
    }
    if (v[1] < min[1]) {
        v[1] = min[1];
    }
    if (v[2] < min[2]) {
        v[2] = min[2];
    }
    if (v[0] > max[0]) {
        v[0] = max[0];
    }
    if (v[1] > max[1]) {
        v[1] = max[1];
    }
    if (v[2] > max[2]) {
        v[2] = max[2];
    }
}

void q12VectorToPitchYaw(int *v, short *out);

void buildReplayTargetOffsetPose(Unk8007A260_A *a, s32 *b, s32 *c)
{
    MATRIX m;
    SVECTOR s;
    VECTOR v;
    VECTOR *pv;
    SVECTOR *rot;
    s16 *sv;
    s32 *o;
    s32 tx, ty, tz;
    s32 x, y, z;

    pv = &v;
    v.vx = ((s32 *)a->otherPosition)[0] - a->subjectPose->position[0];
    v.vy = ((s32 *)a->otherPosition)[1] - a->subjectPose->position[1];
    v.vz = ((s32 *)a->otherPosition)[2] - a->subjectPose->position[2];
    rot = (SVECTOR *)(c + 4);
    q12VectorToPitchYaw((int *)pv, (short *)rot);
    buildYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    x = b[0] >> 6;
    y = b[1] >> 6;
    z = b[2] >> 6;
    sv = a->cameraOffset;
    tx = sv[0];
    ty = sv[1];
    tz = sv[2];
    s.vx = tx + x;
    s.vy = ty + y;
    s.vz = tz + z;
    gte_ldv0(&s);
    gte_rtv0();
    gte_stlvnl(pv);
    tx = v.vx << 6;
    ty = v.vy << 6;
    tz = v.vz << 6;
    o = a->subjectPose->position;
    x = o[0];
    y = o[1];
    z = o[2];
    c[0] = tx + x;
    c[1] = ty + y;
    c[2] = tz + z;
}

void buildReplaySweepPose(Unk8007A260_A *camera, s32 scale, SVECTOR *rot, s32 *pose)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR out;
    s32 len;
    s32 x, y, z;
    s32 bx, by, bz;
    s32 *base;

    len = (camera->cameraOffset[2] * scale) >> 18;
    if (len > 0x7FFF) {
        len = 0x7FFF;
    }
    if (len < -0x8000) {
        len = -0x8000;
    }
    sv.vx = 0;
    sv.vy = 0;
    sv.vz = len;
    buildYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl(&out);
    base = camera->subjectPose->position;
    bx = base[0];
    x = bx + (out.vx << 12);
    by = base[1];
    y = by + (out.vy << 12);
    bz = base[2];
    z = bz + (out.vz << 12);
    ((SVECTOR *)(pose + 4))->vx = rot->vx;
    ((SVECTOR *)(pose + 4))->vy = rot->vy;
    ((SVECTOR *)(pose + 4))->vz = rot->vz;
    pose[0] = x;
    pose[1] = y;
    pose[2] = z;
}

void aimCameraAtTarget(Unk8007A260_A *camera, s32 *position, s32 *pose)
{
    s32 delta[3];
    s32 x, y, z;
    s32 targetX, targetY, targetZ;
    s32 *target;

    target = camera->subjectPose->position;
    targetX = target[0];
    targetY = target[1];
    x = position[0];
    y = position[1];
    z = position[2];
    targetZ = target[2];
    delta[0] = targetX - x;
    delta[1] = targetY - y;
    delta[2] = targetZ - z;
    q12VectorToPitchYaw(delta, (short *)(pose + 4));
    pose[0] = position[0];
    pose[1] = position[1];
    pose[2] = position[2];
}

s32 stepReplayFixedPose(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->angleX = a0->subjectPose->pitch;
        p->angleY = a0->subjectPose->yaw;
        p->angleZ = a0->subjectPose->roll;
        if (n > 0) {
            a = 0xC;
            if (n < 0xD) {
                a = n >> 1;
            }
            p->durationFrames = n - a;
        } else {
            a = gameDisplayState->presentationCount & 0xF;
            p->durationFrames = a + 0x32;
        }
        predictReplaySubjectPosition(a0, a << 5, &p->positionX);
        p->positionX += a0->cameraOffset[0] << 6;
        p->positionY += a0->cameraOffset[1] << 6;
        p->positionZ += a0->cameraOffset[2] << 6;
        p->phase = 1;
        break;
    case 1:
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0) {
                ret = 1;
            } else {
                p->phase = 0;
            }
        }
    }
    return ret;
}

s32 stepReplayFixedPositionTracking(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 a;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        if (n > 0) {
            a = 0x1E;
            if (n < 0x1F) {
                a = n >> 1;
            }
            p->durationFrames = n - a;
        } else {
            a = gameDisplayState->presentationCount & 0x1F;
            a += 0x1E;
            p->durationFrames = a + 0x5A;
        }
        predictReplaySubjectPosition(a0, a << 5, &p->positionX);
        p->positionX += a0->cameraOffset[0] << 5;
        p->positionY += a0->cameraOffset[1] << 5;
        p->positionZ += a0->cameraOffset[2] << 5;
        p->phase = 1;
    case 1:
        aimCameraAtTarget(a0, &p->positionX, &p->positionX);
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0) {
                ret = 1;
            } else {
                p->phase = 0;
            }
        }
    }
    return ret;
}

s32 stepReplayOverhead(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, y;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 150;
        p->phase = 1;
    case 1:
        t = (p->elapsedFrames << 14) / p->durationFrames;
        if (t > 0x1000)
            t = 0x1000;
        t = (angleSinTable[(t * 2 - 0x1000) & 0x3FFF] >> 3) + 0x800;
        y = ((stageScene->activeCamera->depthCueNear - 1000) >> 1) + (a0->subjectPose->position[1] >> 12);
        if (y < 0)
            y = 0;
        if (y > 0x7FFF)
            y = 0x7FFF;
        t = ((y * t) >> 12) + 200;
        p->positionX = a0->subjectPose->position[0];
        p->positionY = a0->subjectPose->position[1] - (t << 12);
        p->positionZ = a0->subjectPose->position[2];
        p->angleX = -0x1000;
        p->angleY = 0;
        p->angleZ = 0;
        p->elapsedFrames++;
        if (n > 0 && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

int stepReplayOrbit(Unk8007A260_A *a0, ReplayCameraStepState *state, int n)
{
    int r = 0;
    int v;
    s32 *p;

    switch (state->phase) {
    case 0:
        state->elapsedFrames = 0;
        state->phase = 1;
        if (n > 0) {
            state->durationFrames = n;
        } else {
            state->durationFrames = 0x1C2;
        }
        state->f28 = getScaledReplayDeltaLength(a0);
        if (state->f28 <= 0x29FFF) {
            state->f28 = 0x2A000;
        }
        /* fall through */
    case 1:
        v = state->durationFrames >> 1;
        p = &state->positionX;
        offsetAlongReplaySubjectZ(a0, state->f28, -(((state->elapsedFrames - v) * 480) / v), p);
        state->positionX = state->positionX - (a0->cameraOffset[0] << 6);
        state->positionY = state->positionY - (a0->cameraOffset[1] << 6);
        state->positionZ = state->positionZ - (a0->cameraOffset[2] << 6);
        aimCameraAtTarget(a0, p, p);
        state->elapsedFrames = state->elapsedFrames + 1;
        if (state->elapsedFrames >= state->durationFrames) {
            if (n > 0) {
                r = 1;
            } else {
                state->phase = 0;
            }
        }
    }
    return r;
}

s32 stepReplaySweep(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, scale, half, x, y;
    SVECTOR rot;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 320;
        p->variantBits = gameDisplayState->presentationCount & 255;
        /* fall through */
    case 1:
        half = p->durationFrames >> 1;
        t = (p->elapsedFrames - half) * 4096 / half;
        scale = 0x4000 - angleSinTable[(AXIS_ABS(t) + 0x1000) & 0x3FFF];
        scale = scale * ((p->variantBits & 3) + 1) + 0x1000;
        y = x = 0;
        if (p->variantBits & 0x80) {
            x = t;
            if (!(p->variantBits & 0x40))
                x = -x;
        }
        if (p->variantBits & 0x20) {
            y = t;
            if (!(p->variantBits & 0x10))
                y = -y;
        }
        rot.vx = x;
        rot.vy = y;
        rot.vz = 0;
        buildReplaySweepPose(a0, scale, &rot, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        p->elapsedFrames++;
        if (p->elapsedFrames >= p->durationFrames) {
            if (n > 0)
                ret = 1;
            else
                p->phase = 0;
        }
    }
    return ret;
}

int stepReplayFrontOrRearView(Unk8007A260_A *a0, ReplayCameraStepState *state, s32 a2)
{
    s32 *p;
    s32 t;
    s32 x;
    s32 v;
    int ret;

    v = state->phase;
    ret = 0;
    if (v != 0) {
        if (v != 1)
            return ret;
    } else {
        state->elapsedFrames = 0;
        state->phase = 1;
        if (a2 > 0) {
            state->durationFrames = a2;
        } else {
            state->durationFrames = 0xF0;
        }
        state->f28 = getScaledReplayDeltaLength(a0);
        t = gameDisplayState->presentationCount;
        state->variantBits = t & 0xF;
        if (t & 1) {
            if (state->f28 < 0x4000)
                state->f28 = 0x4000;
        } else {
            if (!(state->f28 > 0x30FFF))
                state->f28 = 0x31000;
        }
    }

    if (state->variantBits & 1)
        x = -0x80;
    else
        x = 0x80;
    p = &state->positionX;
    offsetAlongReplaySubjectZ(a0, state->f28, -x, p);
    state->positionX = state->positionX - (a0->cameraOffset[0] << 6);
    state->positionY = state->positionY - (a0->cameraOffset[1] << 6);
    state->positionZ = state->positionZ - (a0->cameraOffset[2] << 6);
    aimCameraAtTarget(a0, p, p);
    if (state->variantBits & 8) {
        if (state->variantBits & 4)
            state->angleZ = a0->subjectPose->roll;
        else
            state->angleZ = -a0->subjectPose->roll;
    }
    state->elapsedFrames = state->elapsedFrames + 1;
    if (a2 > 0) {
        if (!(state->elapsedFrames < state->durationFrames))
            ret = 1;
    }
    return ret;
}

s32 stepReplayBankOffset(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 vec[3];
    s32 x, y;

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        p->variantBits = gameDisplayState->presentationCount & 15;
        p->durationFrames = n;
        p->f28 = 0;
        /* fall through */
    case 1:
        worldDistance(a0->subjectPose, a0->otherPosition);
        if (p->f28)
            p->f28--;
        x = angleSinTable[a0->subjectPose->roll & 0x3FFF] * 10;
        y = (angleSinTable[a0->subjectPose->pitch & 0x3FFF] * 15 >> 1) - 0x14000;
        vec[2] = -0x50000;
        vec[0] = x;
        vec[1] = y;
        buildReplayTargetOffsetPose(a0, vec, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        p->elapsedFrames++;
        if (n && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

s32 stepReplayOffset(Unk8007A260_A *a0, ReplayCameraStepState *p, s32 n)
{
    s32 ret = 0;
    s32 t, x, z;
    s32 vec[3];

    switch (p->phase) {
    case 0:
        p->elapsedFrames = 0;
        p->phase = 1;
        p->variantBits = gameDisplayState->presentationCount & 15;
        if (n > 0)
            p->durationFrames = n;
        else
            p->durationFrames = 60;
    case 1:
        t = 0x1000 - (p->elapsedFrames << 12) / p->durationFrames;
        z = -0x50000;
        t = (angleSinTable[(t * 2 - 0x1000) & 0x3FFF] >> 3) + 0x800;
        x = 0;
        if (p->variantBits & 2) {
            if (p->variantBits & 1)
                x = (t * 15 << 15) >> 12;
            else
                x = -(t * 15 << 15) >> 12;
        }
        vec[0] = x;
        vec[1] = z >> 2;
        vec[2] = z;
        buildReplayTargetOffsetPose(a0, vec, &p->positionX);
        if (p->variantBits & 8) {
            if (p->variantBits & 4)
                p->angleZ = a0->subjectPose->roll;
            else
                p->angleZ = -a0->subjectPose->roll;
        }
        if (p->elapsedFrames < p->durationFrames)
            p->elapsedFrames++;
        if (n > 0 && p->elapsedFrames >= p->durationFrames)
            ret = 1;
    }
    return ret;
}

void smoothReplayPose(CamPose *target, CamPose *out)
{
    int x1 = out->rot.vx;
    int y1 = out->rot.vy;
    int y0 = target->rot.vy;
    int z1 = out->rot.vz;
    int x0 = target->rot.vx;
    int z0 = target->rot.vz;
    int xStep, yStep, zStep;

    if (y1 - y0 < -0x2000) y1 += 0x4000;
    if (y1 - y0 > 0x2000) y1 -= 0x4000;
    if (z1 - z0 < -0x2000) z1 += 0x4000;
    if (z1 - z0 > 0x2000) z1 -= 0x4000;

    xStep = (AXIS_ABS(x1 - x0) + 1) >> 4;
    yStep = (AXIS_ABS(y1 - y0) + 1) >> 3;
    zStep = (AXIS_ABS(z1 - z0) + 1) >> 4;

    if (x1 < x0) x1 += xStep;
    if (x0 < x1) x1 -= xStep;
    if (y1 < y0) y1 += yStep;
    if (y0 < y1) y1 -= yStep;
    if (z1 < z0) z1 += zStep;
    if (z0 < z1) z1 -= zStep;

    /* The final comparisons assign the step itself. */
    if (AXIS_ABS(x1 - x0) < xStep) x1 = xStep;
    if (AXIS_ABS(y1 - y0) < yStep) y1 = yStep;
    if (AXIS_ABS(z1 - z0) < zStep) z1 = zStep;

    out->rot.vx = x1;
    out->rot.vy = y1;
    out->rot.vz = z1;
    out->pos.vx = target->pos.vx;
    out->pos.vy = target->pos.vy;
    out->pos.vz = target->pos.vz;
}

/* What the replay camera reads from the pad each frame. */
typedef struct {
    s32 *p0, *p1, *p2, *p3;
    s32 pressed;
    s32 swap;
    s32 pick;
    s32 time;
} CamInput;

extern u8 replayModeOrder[32];
extern CamMode replayModes[6];
extern CamMode replayTargetModes[2];
extern CamMode replayAltModes[3];
CamMode pairedReplayMode = {stepReplayOffset, 390, 1};
static CamMode *selectedReplayMode;

static inline s32 lesser(s32 a, s32 b) { if (a < b) return a; return b; }

void updateReplayCameraPose(Unk800BCE54_28 *arg0)
{
    CamInput input;
    Unk8007A260_A args;
    CamInput *in;
    s32 done;
    s32 pressed;
    s32 x, y, z;
    s16 rx, ry, rz;
    CamMode *mode;

#ifdef REGION_INTERNATIONAL
    s32 held;

    in = &input;
    pressed = gameDisplayState->input.pressed;
    held = gameDisplayState->input.held;
    if (gameDisplayState->replayCycleMode == 3)
        pressed = held = 0;
    input.p0 = &arg0->f10C;
    input.p2 = &arg0->f124;
    input.p1 = &arg0->f134;
    input.p3 = &arg0->f14C;
    input.pressed = (pressed & 0x209B80) != 0;
    input.time = 0x2EE;
    input.pick = -1;
    if (held & 0x209B00)
        input.time = 0;
    if (held & 0x100)
        input.pick = 0;
    if (held & 0x200)
        input.pick = 3;
    if (held & 0x800)
        input.pick = 1;
    if (held & 0x1000)
        input.pick = 2;
    if (held & 0x8000)
        input.pick = 4;
    if (held & 0x200000)
        input.pick = 5;
    if (arg0->f15C != 0 && (gameDisplayState->presentationCount & 0x200))
#else
    input.p0 = &arg0->f10C;
    input.p2 = &arg0->f124;
    input.p1 = &arg0->f134;
    input.p3 = &arg0->f14C;
    pressed = gameDisplayState->input.pressed;
    input.time = 0x1C2;
    input.pick = -1;
    input.pressed = (pressed & 0x209B80) != 0;
    in = &input;
    if (gameDisplayState->input.held & 0x209B00)
        input.time = 0;
    if (gameDisplayState->input.held & 0x100)
        input.pick = 0;
    if (gameDisplayState->input.held & 0x200)
        input.pick = 3;
    if (gameDisplayState->input.held & 0x800)
        input.pick = 1;
    if (gameDisplayState->input.held & 0x1000)
        input.pick = 2;
    if (gameDisplayState->input.held & 0x8000)
        input.pick = 4;
    if (gameDisplayState->input.held & 0x200000)
        input.pick = 5;
    if (arg0->f15C != 0 && (gameDisplayState->presentationCount & 0x100))
#endif
        input.swap = 1;
    else
        input.swap = 0;
    if (arg0->f15C == 2)
        input.swap = 0;
    args.cameraOffset = &arg0->f2C;
    switch (in->swap) {
    case 0:
        args.subjectPose = (Unk8007A260_A0 *)in->p0;
        args.subjectDelta = in->p2;
        args.otherPosition = in->p1;
        break;
    case 1:
        args.subjectPose = (Unk8007A260_A0 *)in->p1;
        args.subjectDelta = in->p3;
        args.otherPosition = in->p0;
        break;
    }
    switch (arg0->fCC) {
    case 0:
        requestCameraDeltaReset(arg0);
        x = arg0->positionX;
        y = arg0->positionY;
        z = arg0->positionZ;
        rx = arg0->angleX;
        ry = arg0->angleY;
        rz = arg0->angleZ;
        arg0->f160 = 0;
        arg0->fF4.pos.vx = x;
        arg0->fF4.pos.vy = y;
        arg0->fF4.pos.vz = z;
        arg0->fF4.rot.vx = rx;
        arg0->fF4.rot.vy = ry;
        arg0->fF4.rot.vz = rz;
        if (in->pick < 0)
            arg0->fEC = replayModeOrder[arg0->fF0++ & 0x1F];
        else
            arg0->fEC = in->pick;
        if (~stageScene->flags & 0x10) {
            if (arg0->f15C == 0)
                selectedReplayMode = &replayModes[arg0->fEC % 6];
            else
                selectedReplayMode = &replayTargetModes[arg0->fEC % 2];
        } else {
            if (arg0->f15C == 0)
                selectedReplayMode = &replayAltModes[arg0->fEC % 3];
            else
                selectedReplayMode = &pairedReplayMode;
        }
        arg0->fCC = 1;
    case 1:
        mode = selectedReplayMode;
        done = mode->step(&args, (ReplayCameraStepState *)&arg0->f160, lesser(mode->limit, in->time));
        if (selectedReplayMode->kind == 1) {
            smoothReplayPose(&arg0->f164, &arg0->fF4);
            arg0->sourcePose = &arg0->fF4;
        } else {
            arg0->sourcePose = &arg0->f164;
        }
        if (done || in->pressed || arg0->f15E) {
            arg0->f15E = 0;
            in->pressed = 0;
            arg0->fCC = 0;
        }
        break;
    }
    *(CamPose *)&arg0->positionX = *(CamPose *)arg0->sourcePose;
}


/* The pad word at 0x5E of the game state, still padding in GameDisplayState. */
#define PAD_WORD() (*(u16 *)((char *)gameDisplayState + 0x5E))

void updateCameraPose(Unk800BCE54_28 *arg0)
{
    CamPose old;
    s32 mode;
    s32 i;
    s32 pressed;
    s32 n;
    CamPose *pose;
    CamPose *src;

    old.pos.vx = arg0->positionX;
    old.pos.vy = arg0->positionY;
    old.pos.vz = arg0->positionZ;
    old.rot.vx = arg0->angleX;
    old.rot.vy = arg0->angleY;
    old.rot.vz = arg0->angleZ;
    if (AXIS_ABS(arg0->fB4) >= 0x31 || AXIS_ABS(arg0->fB6) >= 0x31 || AXIS_ABS(arg0->fB8) >= 0x31)
        arg0->flagsAndSlot |= 0x200;
    else
        arg0->flagsAndSlot &= ~0x200;
    if (stageScene->flags & 0x40) {
        stageScene->flags &= ~0x40;
        gameDisplayState->input.held &= 0xFFF0FFFF;
        gameDisplayState->input.pressed &= 0xFFF0FFFF;
        gameDisplayState->input.pressedOrRepeat &= 0xFFF0FFFF;
    }
    mode = arg0->mode;
    switch (mode) {
    case 1:
        updateCameraLookRotation(arg0);
        if (gameDisplayState->input.pressed & 0x4000) {
            setCameraMode(arg0, 2, sceneObjectSlots[arg0->flagsAndSlot & 0x3F]);
            gameDisplayState->playerCameraChoice = mode;
        }
        break;
    case 2:
        updateCameraBoomAndRotation(arg0);
        if (gameDisplayState->input.pressed & 0x4000) {
            setCameraMode(arg0, 1, sceneObjectSlots[0]);
            gameDisplayState->playerCameraChoice = 0;
        }
        break;
    case 0x400:
        updateCameraLookRotation(arg0);
        break;
    case 0x800:
        updateTargetTrackingCamera(arg0, arg0->fC0);
        pressed = gameDisplayState->input.pressed & 0x60F800;
        if (~gameDisplayState->flags & 0x20000000) {
            arg0->fD0++;
            if (arg0->fD0 >= 0xB5 || pressed) {
                n = 1;
                if (gameDisplayState->playerCameraChoice != 0)
                    n = 2;
                setCameraMode(arg0, n, sceneObjectSlots[0]);
                setStageHudVisible(1);
            }
        }
        break;
    case 0x200:
        updateReplayCameraPose(arg0);
#ifdef REGION_INTERNATIONAL
        if (gameDisplayState->replayCycleMode != 3)
            applyCameraInput(arg0);
#else
        applyCameraInput(arg0);
#endif
        if (gameDisplayState->replayCycleMode == 0)
            arg0->flagsAndSlot |= 0x800;
        break;
    case 4:
        updateOscillatingCameraBoom(arg0);
        break;
    case 0x10:
        stepReverseYawCrashOrbit(arg0);
        break;
    case 0x20:
        stepRollDampedCrashOrbit(arg0);
        break;
    case 0x40:
        stepCrashPullback(arg0);
        break;
    case 0x100:
        stepSiteCameraSweep(arg0);
        break;
    case 0x80:
    case 0x1000:
    case 0x2000:
        break;
    case 0x40000000:
        moveFreeCameraFromPad((Unk800B3B94 *)&arg0->positionX, (Unk800B3B94 *)((char *)arg0 + 0x64), (VECTOR *)((char *)arg0 + 0x54), PAD_WORD());
        if (gameDisplayState->input.pressed & 0x4000) {
            for (i = (arg0->flagsAndSlot & 0x3F) + 1; i < 0x40; i++) {
                if (!(~sceneObjectSlots[i]->flags & 0x4000)) {
                    setCameraMode(arg0, 0x20000000, sceneObjectSlots[i]);
                    break;
                }
            }
        }
        break;
    case 0x20000000:
        if (PAD_WORD() & 0x8000)
            adjustCameraOrbitFromPad(arg0, PAD_WORD());
        else
            updateCameraBoomAndRotation(arg0);
        if (gameDisplayState->input.pressed & 0x4000) {
            for (mode = (arg0->flagsAndSlot & 0x3F) + 1; mode < 0x40; mode++) {
                if (!(~sceneObjectSlots[mode]->flags & 0x4000)) {
                    setCameraMode(arg0, arg0->mode, sceneObjectSlots[mode]);
                    break;
                }
            }
            if (mode == 0x40) {
                setCameraMode(arg0, 1, sceneObjectSlots[0]);
                setStageHudVisible(1);
            }
        }
        break;
    }
    if (arg0->flagsAndSlot & 0x100) {
        pose = (CamPose *)&arg0->positionX;
        src = arg0->sourcePose;
        pose->pos.vx = src->pos.vx;
        pose->pos.vy = src->pos.vy;
        pose->pos.vz = src->pos.vz;
        pose->pos.vx += arg0->positionOffsetX;
        pose->pos.vy += arg0->positionOffsetY;
        pose->pos.vz += arg0->positionOffsetZ;
        pose->rot.vx = src->rot.vx;
        pose->rot.vy = src->rot.vy;
        pose->rot.vz = src->rot.vz;
        pose->rot.vx += arg0->angleOffsetX;
        pose->rot.vy += arg0->angleOffsetY;
        pose->rot.vz += arg0->angleOffsetZ;
        if (pose->rot.vx > 0x1000) {
            pose->rot.vx = 0x2000 - pose->rot.vx;
            pose->rot.vy += 0x2000;
            pose->rot.vz += 0x2000;
        }
        if (pose->rot.vx < -0x1000) {
            pose->rot.vx = -0x2000 - pose->rot.vx;
            pose->rot.vy += 0x2000;
            pose->rot.vz += 0x2000;
        }
        if (pose->rot.vy >= 0x2000)
            pose->rot.vy -= 0x4000;
        if (pose->rot.vy < -0x2000)
            pose->rot.vy += 0x4000;
        if (pose->rot.vz >= 0x2000)
            pose->rot.vz -= 0x4000;
        if (pose->rot.vz < -0x2000)
            pose->rot.vz += 0x4000;
    }
    if ((arg0->flagsAndSlot & 0x800) && (~arg0->flagsAndSlot & 0x1000)) {
        arg0->flagsAndSlot &= ~0x800;
        if (~stageScene->flags & 0x10)
            arg0->positionY += terrainHeightCorrection(&arg0->positionX);
        else
            clampCameraPosition((int *)((char *)arg0 + 0x7C), (int *)((char *)arg0 + 0x8C), &arg0->positionX);
    }
    if (~arg0->flagsAndSlot & 0x400) {
        arg0->delta.pos.vx = arg0->positionX - old.pos.vx;
        arg0->delta.pos.vy = arg0->positionY - old.pos.vy;
        arg0->delta.pos.vz = arg0->positionZ - old.pos.vz;
        arg0->delta.rot.vx = arg0->angleX - old.rot.vx;
        arg0->delta.rot.vy = arg0->angleY - old.rot.vy;
        arg0->delta.rot.vz = arg0->angleZ - old.rot.vz;
    } else {
        arg0->flagsAndSlot &= ~0x400;
        arg0->delta.pos.vx = 0;
        arg0->delta.pos.vy = 0;
        arg0->delta.pos.vz = 0;
        arg0->delta.rot.vx = 0;
        arg0->delta.rot.vy = 0;
        arg0->delta.rot.vz = 0;
    }
    if (gameDisplayState->flags & 1)
        queueCameraDebugValues((char *)arg0);
}

int appendWideChannelMessage(int ch, WideTrailSample *m)
{
    u32 mask = messageChannels->wideChannelMask;
    Unk800BD0B0_Chan2 *c;
    WideTrailSample *e;
    s32 h;
    if (ch == -1) {
        if (mask == ~0U) return -1;
        ch = 0;
        while (mask & (1U << ch)) ch++;
        mask |= 1U << ch;
        c = &messageChannels->wideChannels[ch];
        c->oldestSample = 0;
        c->nextSample = 0;
        messageChannels->wideChannelMask = mask;
    } else {
        if (~mask & (1U << ch)) return -1;
        c = &messageChannels->wideChannels[ch];
    }
    if (c->nextSample - c->oldestSample >= 0x20) return ch;
    c->sampleAges[c->nextSample & 0x1F] = 0;
    c->sampleCountdowns[c->nextSample & 0x1F] = 0x5A;
    h = c->nextSample;
    c->nextSample = h + 1;
    e = &c->samples[h & 0x1F];
    e->centerX = m->centerX;
    e->centerY = m->centerY;
    e->centerZ = m->centerZ;
    e->edge1X = m->edge1X;
    e->edge1Y = m->edge1Y;
    e->edge1Z = m->edge1Z;
    e->edge2X = m->edge2X;
    e->edge2Y = m->edge2Y;
    e->edge2Z = m->edge2Z;
    e->edge3X = m->edge3X;
    e->edge3Y = m->edge3Y;
    e->edge3Z = m->edge3Z;
    return ch;
}

int updateLastWideChannelMessage(int ch, WideTrailSample *m)
{
    u32 mask = messageChannels->wideChannelMask;
    Unk800BD0B0_Chan2 *c;
    WideTrailSample *p;
    if (ch < 0 || (~mask & (1U << ch)))
        return -1;
    c = &messageChannels->wideChannels[ch];
    p = &c->samples[(c->nextSample - 1) & 31];
    p->centerX = m->centerX;
    p->centerY = m->centerY;
    p->centerZ = m->centerZ;
    p->edge1X = m->edge1X;
    p->edge1Y = m->edge1Y;
    p->edge1Z = m->edge1Z;
    p->edge2X = m->edge2X;
    p->edge2Y = m->edge2Y;
    p->edge2Z = m->edge2Z;
    p->edge3X = m->edge3X;
    p->edge3Y = m->edge3Y;
    p->edge3Z = m->edge3Z;
    return ch;
}

void tickWideChannels(void)
{
    int i = 0;
    u32 flags = messageChannels->wideChannelMask;
    int j;
    Unk800BD0B0_Chan2 *c = messageChannels->wideChannels;

    for (; i < 32; i++, c++) {
        if (flags & (1U << i)) {
            for (j = c->oldestSample; j < c->nextSample; j++) {
                c->sampleAges[j & 31]++;
                c->sampleCountdowns[j & 31]--;
            }
            if (c->sampleCountdowns[c->oldestSample & 31] < 0)
                c->oldestSample++;
            if (c->oldestSample >= c->nextSample)
                flags &= ~(1U << i);
        }
    }
    messageChannels->wideChannelMask = flags;
}

/* One kept point of a ribbon on the scratchpad: its message, colour, four
   screen points, depth and the shift its coordinates took. */
typedef struct {
    WideTrailSample *message;
    s32 color;
    s32 center;
    s32 edge1;
    s32 edge2;
    s32 edge3;
    s16 depth;
    s16 shift;
} WideTrailRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(WideTrailRow) == 28, "wide trail row");
#endif

#define WIDE_ROWS ((WideTrailRow *)0x1F800000)
#define WIDE_XY(x, y) (((x) & 0xFFFF) | ((u32)(y) << 16))

/* Each quad joins the centre line to one edge of the trail. */
#define WIDE_QUAD(i, edge, nextEdge) \
    { \
        prim[-27 + 9 * (i) + 1] = command; \
        prim[-27 + 9 * (i) + 2] = xy0; \
        prim[-27 + 9 * (i) + 3] = 0; \
        prim[-27 + 9 * (i) + 4] = edge; \
        prim[-27 + 9 * (i) + 5] = nrgb; \
        prim[-27 + 9 * (i) + 6] = nxy0; \
        prim[-27 + 9 * (i) + 7] = 0; \
        prim[-27 + 9 * (i) + 8] = nextEdge; \
        prim[-27 + 9 * (i)] = *link | 0x08000000; \
    }

u_long *drawWideChannelTrails(u_long *ot, u_long *prim)
{
    s32 i;
    u32 mask;
    s32 halfWidth;
    s32 halfHeight;
    s32 scaleLimit;
    s32 nearLimit;
    s32 clip;
    s32 last;
    s32 hidden;
    s32 depthOrEdge; /* FAKE(var): depth and the third edge share sp+0x28. */
    s32 near;
    Unk800BD0B0_Chan2 *c;
    Unk800BCE54_28 *view;
    VECTOR *cam;
    s32 cx;
    s32 cy;
    s32 cz;
    s32 z;
    s32 n;
    s32 visible;
    s32 k;
    WideTrailRow *row, *base;
    WideTrailSample *e;
    WideTrailSample *ne;
    WideTrailRow *nb;
    u8 *col;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d; /* FAKE(var): distance, fade and GTE flags share a0. */
    s32 sh;
    s32 bit;
    s32 a;
    s32 fx;
    s32 fy;
    s32 fz; /* FAKE(var): ring index and neighbour Z share t4. */
    s32 xy0;
    s32 xy1;
    s32 xy2;
    s32 rgb;
    s32 nxy0;
    s32 nxy1;
    s32 nxy2;
    s32 nxy3;
    s32 nz;
    s32 nrgb;
    s32 pair;
    u_long *link;
    s32 command;

    mask = messageChannels->wideChannelMask;
    c = messageChannels->wideChannels;
    if (mask == 0) {
        return prim;
    }
    view = stageScene->activeCamera;
    /* FAKE(expr): load both dimensions unsigned before sign extension. */
    halfWidth = (s16)*(u16 *)&view->screenWidth >> 1;
    halfHeight = (s16)*(u16 *)&view->screenHeight >> 1;
    halfWidth += 0x38;
    halfHeight += 0x38;
    cam = (VECTOR *)&view->positionX;
    cx = cam->vx;
    cy = cam->vy;
    cz = cam->vz;
    gte_cfc2_n(scaleLimit, 26);
    scaleLimit <<= 2;
    nearLimit = scaleLimit << 2;
    scaleLimit *= 3;
    gte_mtc2(0, 6);
    for (i = 0; i < 0x20; i++, c++) {
        col = (u8 *)stageScene->effectSettings + 4;
        gte_ldfcdir(col[0x1C] << 4, col[0x1D] << 4, col[0x1E] << 4);
        if ((mask & (1U << i)) == 0) {
            continue;
        }

        /* Project the centres and record which rows need clipping. */
        base = WIDE_ROWS;
        row = base;
        n = 0;
        clip = 0;
        near = 0;
        last = 0;
        visible = 0;
        for (k = c->oldestSample; k < c->nextSample; k++) {
            fz = k & 31;
            e = &c->samples[fz];
            dx = (e->centerX - cx) >> 10;
            dy = (e->centerY - cy) >> 10;
            dz = (e->centerZ - cz) >> 10;
            d = (abs(dx) + abs(dy) + abs(dz)) >> 2;
            if (d > 0xB000) {
                continue;
            }
            if (scaleLimit < d) {
                sh = 2;
            } else {
                sh = d > (scaleLimit >> 1) ? 1 : 0;
            }
            dx >>= sh;
            dy >>= sh;
            dz >>= sh;
            gte_mtc2(WIDE_XY(dx, dy), 0);
            gte_mtc2(dz, 1);
            gte_rtps();
            row->shift = sh;
            row->message = e;
            bit = 1U << n;
            if (d < nearLimit) {
                near |= bit;
            }
            if (k == c->nextSample - 1) {
                last = bit;
            }
            a = c->sampleAges[fz];
            d = c->sampleCountdowns[fz];
            if (a * 16 < d) {
                d = a * 4;
            }
            d = (u32)d << 5;
            gte_mfc2(dz, 11);
            gte_lddp(d);
            gte_cfc2(d, 31);
            gte_dpcs();
            if (d & 0x20000) {
                clip |= bit;
                bit = 0;
            }
            gte_mfc2_n(dy, 14);
            dx = (s16)dy;
            dz >>= 2 - sh;
            dy >>= 16;
            if (abs(dx) > halfWidth || abs(dy) > halfHeight) {
                bit = 0;
            }
            visible |= bit;
            gte_stsxy(&row->center);
            row->depth = dz;
            gte_mfc2(row->color, 22);
            n++;
            row++;
        }

        /* Include neighbours only where the original centre was hidden. */
        {
            int invisible = ~visible;
            int left;

            {
                int adjacent = near >> 1;
                left = (u32)near << 1;
                adjacent |= left;
                adjacent &= invisible;
                near |= adjacent;
            }

            {
                int adjacent = visible >> 1;
                left = (u32)visible << 1;
                adjacent |= left;
                adjacent &= invisible;
                visible |= adjacent;
            }
        }

        /* Project the three edges, clipping against the neighbouring row. */
        for (k = 0, row = base; k < n; k++, row++) {
            int dx, dy, dz, sh, t;
            WideTrailSample *e;
            int off = ~visible;
            int sel = 1U << k;
            int end;

            depthOrEdge = row->depth;
            if (off & sel) {
                continue;
            }
            off = ~near;
            if (off & sel) {
                if (depthOrEdge < 0) {
                    row->depth = 0;
                }
                continue;
            }
            e = row->message;
            sh = row->shift + 10;
            if (clip & sel) {
                dz = depthOrEdge;
                if (k < n - 1) {
                    nb = row + 1;
                } else {
                    nb = row - 1;
                }
                gte_cfc2_n(t, 26);
                t >>= 3;
                t = dz - t;
                fz = nb->depth;
                t = (u32)t << 12;
                t /= dz - fz;
                gte_lddp(t);
                ne = nb->message;
                dx = (e->centerX - cx) >> sh;
                dy = (e->centerY - cy) >> sh;
                dz = (e->centerZ - cz) >> sh;
                fx = (ne->centerX - cx) >> sh;
                fy = (ne->centerY - cy) >> sh;
                fz = (ne->centerZ - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                gte_rtps();
                gte_stsxy(&row->center);
                fx = (ne->edge1X - cx) >> sh;
                fy = (ne->edge1Y - cy) >> sh;
                fz = (ne->edge1Z - cz) >> sh;
                dx = (e->edge1X - cx) >> sh;
                dy = (e->edge1Y - cy) >> sh;
                dz = (e->edge1Z - cz) >> sh;
                gte_lddp(t);
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                fx = (ne->edge2X - cx) >> sh;
                fy = (ne->edge2Y - cy) >> sh;
                fz = (ne->edge2Z - cz) >> sh;
                dx = (e->edge2X - cx) >> sh;
                dy = (e->edge2Y - cy) >> sh;
                dz = (e->edge2Z - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                gte_mtc2(WIDE_XY(dx, dy), 2);
                gte_mtc2(dz, 3);
                fx = (ne->edge3X - cx) >> sh;
                fy = (ne->edge3Y - cy) >> sh;
                fz = (ne->edge3Z - cz) >> sh;
                dx = (e->edge3X - cx) >> sh;
                dy = (e->edge3Y - cy) >> sh;
                dz = (e->edge3Z - cz) >> sh;
                gte_mtc2(dx, 9);
                gte_mtc2(dy, 10);
                gte_mtc2(dz, 11);
                gte_ldfcdir(fx, fy, fz);
                gte_intpl();
                gte_mfc2(dx, 9);
                gte_mfc2(dy, 10);
                gte_mfc2(dz, 11);
                row->color = 0;
            } else {
                dx = (e->edge1X - cx) >> sh;
                dy = (e->edge1Y - cy) >> sh;
                dz = (e->edge1Z - cz) >> sh;
                gte_mtc2(WIDE_XY(dx, dy), 0);
                gte_mtc2(dz, 1);
                dx = (e->edge2X - cx) >> sh;
                dy = (e->edge2Y - cy) >> sh;
                dz = (e->edge2Z - cz) >> sh;
                gte_mtc2(WIDE_XY(dx, dy), 2);
                gte_mtc2(dz, 3);
                dx = (e->edge3X - cx) >> sh;
                dy = (e->edge3Y - cy) >> sh;
                dz = (e->edge3Z - cz) >> sh;
            }
            gte_mtc2(WIDE_XY(dx, dy), 4);
            gte_mtc2(dz, 5);
            gte_rtpt();
            if (depthOrEdge < 0) {
                row->depth = 0;
            }
            end = 1U << k;
            if (last & end) {
                int mac3;

                row->edge3 = row->edge2 = row->edge1 = row->center;
                /* Read MAC3 to wait for RTPT when discarding its points. */
                gte_mfc2(mac3, 27);
            } else {
                gte_stsxy3c(&row->edge1);
            }
        }

        /* Connect successive rows with one distant line or three quads. */
        row = base;
        xy0 = row->center;
        xy1 = row->edge1;
        xy2 = row->edge2;
        depthOrEdge = row->edge3;
        rgb = row->color;
        /* FAKE(expr): the initial depth also loads unsigned. */
        z = (s16)*(u16 *)&row->depth;
        for (k = 1, row++; k < n; k++, row++) {
            hidden = ~visible;
            pair = 3U << (k - 1);
            nxy0 = row->center;
            nxy1 = row->edge1;
            nxy2 = row->edge2;
            nxy3 = row->edge3;
            nz = row->depth;
            nrgb = row->color;
            if ((hidden & pair) == 0 && z < 0x5800) {
                link = ot + (z >> 3);
                if (~near & pair) {
                    u_long *p = prim;

                    prim += 5;
                    prim[-4] = rgb | 0x52000000;
                    prim[-3] = xy0;
                    prim[-2] = nrgb;
                    prim[-1] = nxy0;
                    prim[-5] = *link | 0x04000000;
                    *link = (u_long)p << 8 >> 8;
                } else {
                    u_long *p = prim;

                    prim += 27;
                    command = rgb | 0x3A000000;
                    WIDE_QUAD(0, xy1, nxy1);
                    *link = (u_long)p << 8 >> 8;
                    WIDE_QUAD(1, xy2, nxy2);
                    *link = (u_long)(p + 9) << 8 >> 8;
                    WIDE_QUAD(2, depthOrEdge, nxy3);
                    *link = (u_long)(prim - 9) << 8 >> 8;
                }
            }
            xy0 = nxy0;
            xy1 = nxy1;
            xy2 = nxy2;
            depthOrEdge = nxy3;
            z = nz;
            rgb = nrgb;
        }
    }
    return prim;
}

#undef WIDE_QUAD
#undef WIDE_XY
#undef WIDE_ROWS

/* Load just the packed x and y of each offset into GTE vector 0. */
#define ROTATE_CHANNEL_OFFSET(offset, x, y, z) \
    gte_lwc2o(tbl, 0, offset); \
    gte_rtv0(); \
    gte_mfc2(x, 25); \
    gte_mfc2(y, 26); \
    gte_mfc2(z, 27); \
    x <<= 3; \
    y <<= 3; \
    z <<= 3

void updateWideEffectTrails(void)
{
    s32 i;
    Unk800BD080_C8 *rec;
    u32 mask;
    MATRIX *m;
    SVECTOR *tbl;
    s32 x, y, z;
    s32 tx, ty, tz;

    rec = particlePools->weaponProjectiles;
    mask = particlePools->weaponProjectileMask;
    for (i = 0; i < 0x20; i++, rec++) {
        if (~mask & (1u << i)) {
            messageChannels->wideSlots[i] = -1;
            continue;
        }
        if (rec->renderFlags & 8) {
            m = (MATRIX *)0x1F800000;
            buildYxzRotationQ12((SVECTOR *)&rec->pitch, (MATRIX *)0x1F800000);
            gte_SetRotMatrix(m);
            tbl = wideChannelOffsets;
            tx = rec->positionX;
            ty = rec->positionY;
            tz = rec->positionZ;
            ROTATE_CHANNEL_OFFSET(0, x, y, z);
            ((s32 *)m)[8] = x + tx;
            ((s32 *)m)[9] = y + ty;
            ((s32 *)m)[10] = z + tz;
            ROTATE_CHANNEL_OFFSET(8, x, y, z);
            ((s32 *)m)[12] = x + tx;
            ((s32 *)m)[13] = y + ty;
            ((s32 *)m)[14] = z + tz;
            ROTATE_CHANNEL_OFFSET(16, x, y, z);
            ((s32 *)m)[16] = x + tx;
            ((s32 *)m)[17] = y + ty;
            ((s32 *)m)[18] = z + tz;
            {
                s32 dx, dy, dz;
                s32 bx, by, bz;

                ROTATE_CHANNEL_OFFSET(24, dx, dy, dz);
                /* FAKE(var): copies keep the offsets first in the final three adds. */
                bx = tx;
                tx = dx + bx;
                by = ty;
                ty = dy + by;
                bz = tz;
                tz = dz + bz;
                ((s32 *)m)[20] = tx;
                ((s32 *)m)[21] = ty;
                ((s32 *)m)[22] = tz;
            }
            if ((stageScene->sceneTicks & 3) != (i & 3) && messageChannels->wideSlots[i] >= 0) {
                updateLastWideChannelMessage(messageChannels->wideSlots[i], (WideTrailSample *)0x1F800020);
            } else {
                messageChannels->wideSlots[i] = appendWideChannelMessage(messageChannels->wideSlots[i], (WideTrailSample *)(m + 1));
            }
        } else {
            messageChannels->wideSlots[i] = -1;
        }
    }
}

#undef ROTATE_CHANNEL_OFFSET

int appendNarrowChannelMessage(int ch, Unk800BD0B0_Msg *m)
{
    u32 mask = messageChannels->narrowChannelMask;
    Unk800BD0B0_Chan *c;
    Unk800BD0B0_Msg *e;
    s32 h;
    if (ch == -1) {
        if (mask == ~0U) return -1;
        ch = 0;
        while (mask & (1U << ch)) ch++;
        mask |= 1U << ch;
        c = &messageChannels->narrowChannels[ch];
        c->oldestSample = 0;
        c->nextSample = 0;
        messageChannels->narrowChannelMask = mask;
    } else {
        if (~mask & (1U << ch)) return -1;
        c = &messageChannels->narrowChannels[ch];
    }
    if (c->nextSample - c->oldestSample >= 0x20) return ch;
    {
        c->sampleAges[c->nextSample & 0x1F] = 0;
        c->sampleCountdowns[c->nextSample & 0x1F] = 0x3F;
        h = c->nextSample;
        c->nextSample = h + 1;
        e = &c->samples[h & 0x1F];
        e->point0X = m->point0X;
        e->point0Y = m->point0Y;
        e->point0Z = m->point0Z;
        e->point1X = m->point1X;
        e->point1Y = m->point1Y;
        e->point1Z = m->point1Z;
    }
    return ch;
}

int updateLastChannelMessage(int ch, Unk800BD0B0_Msg *m)
{
    u32 mask = messageChannels->narrowChannelMask;
    Unk800BD0B0_Chan *c;
    Unk800BD0B0_Msg *p;
    if (ch < 0 || (~mask & (1U << ch)))
        return -1;
    c = &messageChannels->narrowChannels[ch];
    p = &c->samples[(c->nextSample - 1) & 31];
    p->point0X = m->point0X;
    p->point0Y = m->point0Y;
    p->point0Z = m->point0Z;
    p->point1X = m->point1X;
    p->point1Y = m->point1Y;
    p->point1Z = m->point1Z;
    return ch;
}

void tickNarrowChannels(void)
{
    int i;
    u32 flags = messageChannels->narrowChannelMask;
    int j;
    Unk800BD0B0_Chan *c = messageChannels->narrowChannels;

    for (i = 0; i < 32; i++, c++) {
        if (flags & (1U << i)) {
            for (j = c->oldestSample; j < c->nextSample; j++) {
                c->sampleAges[j & 31]++;
                c->sampleCountdowns[j & 31]--;
            }
            if (c->sampleCountdowns[c->oldestSample & 31] < 0)
                c->oldestSample++;
            if (c->oldestSample >= c->nextSample)
                flags &= ~(1U << i);
        }
    }
    messageChannels->narrowChannelMask = flags;
}

/* One cross section of a trail on the scratchpad: its message, the two
   screen points, depth, colour and the shift its coordinates took. */
typedef struct {
    Unk800BD0B0_Msg *message;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 depth;
    s32 color;
    s32 shift;
} TrailRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TrailRow) == 24, "projected trail row");
_Static_assert(sizeof(LINE_G2) == 20 && sizeof(POLY_G4) == 36, "trail packet strides");
#endif

#define TRAIL_ROWS ((TrailRow *)0x1F800000)
#define TRAIL_XY(x, y) (((x) & 0xFFFF) | ((u32)(y) << 16))
/* The cursor advances before the fields of the new packets are filled. */
#define TRAIL_LINE(i) (((LINE_G2 *)(prim - 10))[i])
#define TRAIL_QUAD(i) (((POLY_G4 *)(prim - 36))[i])
#define TRAIL_COLOR(p, n) (*(u_long *)&(p).r##n)

/* One interpolated point between the loaded pair, stored as a packet's x and y. */
#define TRAIL_EDGE(p, n, f, sx, sy) \
    { \
        int a, b; \
        gte_lddp(f); \
        gte_mtc2(sx, 9); \
        gte_mtc2(sy, 10); \
        gte_intpl(); \
        gte_mfc2(a, 9); \
        gte_mfc2(b, 10); \
        (p).x##n = a; \
        (p).y##n = b; \
    }

u_long *drawNarrowChannelTrails(u_long *ot, u_long *prim)
{
    s32 i;
    u32 mask;
    s32 cx;
    s32 cy;
    s32 halfWidth;
    s32 halfHeight;
    s32 nearLimit;
    s32 nz;
    s32 col;
    s32 nx1; /* FAKE(var): declared early to keep the second X at sp+0x30. */
    Unk800BD0B0_Chan *c;
    Unk800BCE54_28 *view;
    VECTOR *cam;
    s32 cz;
    s32 scaleLimit;
    s32 n;
    s32 nearMask;
    s32 visible;
    s32 j;
    TrailRow *row, *base;
    Unk800BD0B0_Msg *e;
    VECTOR *q;
    /* FAKE(var): reuse the midpoint deltas for the projected coordinates. */
    s32 dx;
    s32 dy;
    s32 dz;
    s32 sh;
    s32 level; /* FAKE(var): distance and shade share a0. */
    s32 depth; /* FAKE(var): the ring index and previous depth share t3. */
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 nx0;
    s32 ny0;
    s32 ny1;
    s32 ncol;
    s32 pair;
    u_long *link;
    u32 bit; /* FAKE(var): sharing the bit across passes keeps 1 in s7. */
    int hidden;

    c = messageChannels->narrowChannels;
    mask = messageChannels->narrowChannelMask;
    if (mask == 0) {
        return prim;
    }
    bit = 1;
    i = 0;
    view = stageScene->activeCamera;
    cam = (VECTOR *)&view->positionX;
    cx = cam->vx;
    cy = cam->vy;
    cz = cam->vz;
    /* FAKE(expr): both dimensions load unsigned before sign extension. */
    halfWidth = (s16)*(u16 *)&view->screenWidth >> 1;
    halfHeight = (s16)*(u16 *)&view->screenHeight >> 1;
    scaleLimit = view->projectionScale << 2;
    nearLimit = view->projectionScale << 3;
    scaleLimit += nearLimit;
    for (; i < 0x20; i++, c++) {
        if ((mask & (bit << i)) == 0) {
            continue;
        }
        /* Keep the midpoints in range and mark the ones on screen. */
        base = TRAIL_ROWS;
        row = base;
        n = 0;
        nearMask = -1;
        visible = -1;
        for (j = c->oldestSample; j < c->nextSample; j++) {
            depth = j & 31;
            e = &c->samples[depth];
            q = (VECTOR *)&e->point1X;
            dx = (e->point0X + q->vx) >> 1;
            dy = (e->point0Y + q->vy) >> 1;
            dz = (e->point0Z + q->vz) >> 1;
            dx = (dx - cx) >> 10;
            dy = (dy - cy) >> 10;
            dz = (dz - cz) >> 10;
            level = (abs(dx) + abs(dy) + abs(dz)) >> 2;
            if (level > 0xB000) {
                continue;
            }
            if (scaleLimit < level) {
                sh = 2;
            } else {
                sh = level > (scaleLimit >> 1) ? 1 : 0;
            }
            dx >>= sh;
            dy >>= sh;
            dz >>= sh;
            gte_mtc2(TRAIL_XY(dx, dy), 0);
            gte_mtc2(dz, 1);
            gte_rtps();
            row->shift = sh;
            row->message = e;
            if (nearLimit < level) {
                nearMask &= ~(bit << n);
                level = c->sampleCountdowns[depth] >> 1;
            } else {
                level = c->sampleCountdowns[depth];
            }
            if (level > 0x20) {
                level = 0x20;
            }
            gte_mfc2(dz, 19);
            gte_mfc2_n(dy, 14);
            dx = (s16)dy;
            dz >>= 2 - sh;
            dy >>= 16;
            if (dz < (scaleLimit >> 3)) {
                level >>= 1;
            }
            if (dz < (scaleLimit >> 4)) {
                level >>= 1;
            }
            if (dz < (scaleLimit >> 5)) {
                level = 0;
            }
            level |= (level << 8) | (level << 16);
            row->color = level;
            if (abs(dx) > halfWidth) {
                visible &= ~(bit << n);
            }
            if (abs(dy) > halfHeight) {
                visible &= ~(bit << n);
            }
            if (abs(dz) <= 0) {
                visible &= ~(bit << n);
            }
            row->depth = dz;
            n++;
            row++;
        }

        /* Keep both neighbours of each selected point for the connecting strip. */
        nearMask |= (nearMask >> 1) | ((u32)nearMask << 1);
        visible |= (visible >> 1) | ((u32)visible << 1);
        for (j = 0, row = base; j < n; j++, row++) {
            int vx, vy, vz;
            Unk800BD0B0_Msg *msg;
            int shift;

            if (~visible & (bit << j)) {
                continue;
            }
            msg = row->message;
            shift = row->shift + 10;
            vx = (msg->point0X - cx) >> shift;
            vy = (msg->point0Y - cy) >> shift;
            vz = (msg->point0Z - cz) >> shift;
            gte_mtc2(TRAIL_XY(vx, vy), 0);
            gte_mtc2(vz, 1);
            vx = (msg->point1X - cx) >> shift;
            vy = (msg->point1Y - cy) >> shift;
            vz = (msg->point1Z - cz) >> shift;
            gte_mtc2(TRAIL_XY(vx, vy), 2);
            gte_mtc2(vz, 3);
            gte_rtpt();
            gte_swc2o(&row->x0, 12, 0);
            gte_swc2o(&row->x0, 13, 4);
        }

        /* The first row is read even if the channel has no surviving pairs. */
        row = base;
        depth = row->depth;
        col = row->color;
        x0 = row->x0;
        y0 = row->y0;
        x1 = row->x1;
        y1 = row->y1;
        for (j = 1, row++; j < n; j++, row++) {
            hidden = ~visible;
            pair = 3U << (j - 1);
            nx0 = row->x0;
            ny0 = row->y0;
            nx1 = row->x1;
            ny1 = row->y1;
            nz = row->depth;
            ncol = row->color;
            if ((hidden & pair) == 0 && depth < 0x5800) {
                link = ot + (depth >> 3);
                if (~nearMask & pair) {
                    u_long *p = prim;
                    int command;

                    /* Two shaded lines for the distant strip. */
                    prim += 10;
                    TRAIL_LINE(0).x0 = x0;
                    TRAIL_LINE(0).y0 = y0;
                    TRAIL_LINE(0).x1 = nx0;
                    TRAIL_LINE(0).y1 = ny0;
                    TRAIL_LINE(1).x0 = x1;
                    TRAIL_LINE(1).y0 = y1;
                    TRAIL_LINE(1).x1 = nx1;
                    TRAIL_LINE(1).y1 = ny1;
                    command = col | 0x52000000;
                    TRAIL_COLOR(TRAIL_LINE(0), 0) = command;
                    TRAIL_COLOR(TRAIL_LINE(0), 1) = ncol;
                    TRAIL_COLOR(TRAIL_LINE(1), 0) = command;
                    TRAIL_COLOR(TRAIL_LINE(1), 1) = ncol;
                    TRAIL_LINE(0).tag = *link | 0x04000000;
                    *link = (u_long)p << 8 >> 8;
                    TRAIL_LINE(1).tag = *link | 0x04000000;
                    *link = (u_long)(p + 5) << 8 >> 8;
                } else {
                    u_long *p = prim;
                    int command;

                    /* Four shaded quads, with interpolated edges on each side. */
                    prim += 36;
                    gte_ctc2(x1, 21);
                    gte_ctc2(y1, 22);
                    TRAIL_EDGE(TRAIL_QUAD(0), 0, -TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_QUAD(0).x1 = x0;
                    TRAIL_QUAD(0).y1 = y0;
                    TRAIL_QUAD(1).x0 = x0;
                    TRAIL_QUAD(1).y0 = y0;
                    TRAIL_EDGE(TRAIL_QUAD(1), 1, TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_EDGE(TRAIL_QUAD(2), 0, 0x1000 - TRAIL_HALF_WIDTH, x0, y0);
                    TRAIL_QUAD(2).x1 = x1;
                    TRAIL_QUAD(2).y1 = y1;
                    TRAIL_QUAD(3).x0 = x1;
                    TRAIL_QUAD(3).y0 = y1;
                    TRAIL_EDGE(TRAIL_QUAD(3), 1, 0x1000 + TRAIL_HALF_WIDTH, x0, y0);
                    gte_ctc2(nx1, 21);
                    gte_ctc2(ny1, 22);
                    TRAIL_EDGE(TRAIL_QUAD(0), 2, -TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_QUAD(0).x3 = nx0;
                    TRAIL_QUAD(0).y3 = ny0;
                    TRAIL_QUAD(1).x2 = nx0;
                    TRAIL_QUAD(1).y2 = ny0;
                    TRAIL_EDGE(TRAIL_QUAD(1), 3, TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_EDGE(TRAIL_QUAD(2), 2, 0x1000 - TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_QUAD(2).x3 = nx1;
                    TRAIL_QUAD(2).y3 = ny1;
                    TRAIL_QUAD(3).x2 = nx1;
                    TRAIL_QUAD(3).y2 = ny1;
                    TRAIL_EDGE(TRAIL_QUAD(3), 3, 0x1000 + TRAIL_HALF_WIDTH, nx0, ny0);
                    TRAIL_COLOR(TRAIL_QUAD(0), 0) = 0x3A000000;
                    TRAIL_COLOR(TRAIL_QUAD(0), 1) = col;
                    TRAIL_COLOR(TRAIL_QUAD(0), 2) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(0), 3) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(1), 1) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(1), 2) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(1), 3) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(2), 0) = 0x3A000000;
                    command = col | 0x3A000000;
                    TRAIL_COLOR(TRAIL_QUAD(1), 0) = command;
                    TRAIL_COLOR(TRAIL_QUAD(2), 1) = col;
                    TRAIL_COLOR(TRAIL_QUAD(2), 2) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(2), 3) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(3), 0) = command;
                    TRAIL_COLOR(TRAIL_QUAD(3), 1) = 0;
                    TRAIL_COLOR(TRAIL_QUAD(3), 2) = ncol;
                    TRAIL_COLOR(TRAIL_QUAD(3), 3) = 0;
                    TRAIL_QUAD(0).tag = *link | 0x08000000;
                    *link = (u_long)p << 8 >> 8;
                    TRAIL_QUAD(1).tag = *link | 0x08000000;
                    *link = (u_long)(p + 9) << 8 >> 8;
                    TRAIL_QUAD(2).tag = *link | 0x08000000;
                    *link = (u_long)(p + 18) << 8 >> 8;
                    TRAIL_QUAD(3).tag = *link | 0x08000000;
                    *link = (u_long)(prim - 9) << 8 >> 8;
                }
            }
            /* FAKE(var): copying X first leaves the second Y in s1. */
            x1 = nx1;
            x0 = nx0;
            y0 = ny0;
            depth = nz;
            y1 = ny1;
            col = ncol;
        }
    }
    return prim;
}

#undef TRAIL_EDGE
#undef TRAIL_COLOR
#undef TRAIL_QUAD
#undef TRAIL_LINE
#undef TRAIL_XY
#undef TRAIL_ROWS

typedef struct {
    MATRIX rotation;
    Unk800BD0B0_Msg sample;
    VECTOR rotated;
} NarrowTrailScratch;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(NarrowTrailScratch, sample) == 0x20, "narrow sample");
_Static_assert(__builtin_offsetof(NarrowTrailScratch, rotated) == 0x40, "rotated offset");
#endif

void updateNarrowEffectTrails(void)
{
    int i;
    Unk800BCE4C *p;
    int s;
    SVECTOR *t;
    u32 x, y, z;
    u32 tx, ty, tz;
    /* FAKE(asm): materialize the scratch matrix directly in argument a1. */
    register MATRIX *m __asm__("$5");
    NarrowTrailScratch *b;
    SVECTOR *rot;
    u32 ax, ay, cx, cy, bx, by, bz;
    u32 mz, sum;

    for (i = 0; i < 0x20; i++) {
        p = sceneObjectSlots[i];
        if ((p->flags & 0x14000) == 0x14000 && (p->modelFlags & 8)) {
            s = p->objectTypeId;
            b = (NarrowTrailScratch *)0x1F800000;
            if (s * 2 >= TRAIL_OFFSET_COUNT)
                continue;
            rot = &p->rotation;

            if (s < 0)
                continue;
            m = &b->rotation;
            /* FAKE(asm): load a1 before calculating the offset pair address. */
            __asm__ volatile("" : : "r"(m));
            s <<= 4;
            ax = (s32)narrowChannelOffsets; /* FAKE(var): reuse the first scratch load variable to keep the table base in the loop. */
            t = (SVECTOR *)(s + ax);
            buildYxzRotationQ12(rot, m);
            gte_SetRotMatrix(&b->rotation);
            x = p->position.vx;
            y = p->position.vy;
            z = p->position.vz;
            gte_ldv0(t);
            gte_rtv0();
            gte_stlvnl(&b->rotated);
            ax = b->rotated.vx;
            tz = b->rotated.vz;
            tx = ax << 3;
            ay = b->rotated.vy;
            tz <<= 3;
            ty = ay << 3;
            sum = tx + x;
            b->sample.point0X = sum;
            b->sample.point0Y = ty + y;
            b->sample.point0Z = tz + z;
            gte_ldv0(t + 1);
            gte_rtv0();
            gte_stlvnl(&b->rotated);
            cx = b->rotated.vx;
            mz = b->rotated.vz;
            tx = cx << 3;
            mz <<= 3;
            /* FAKE(var): copies put the rotated offsets first in the adds. */
            bx = x;
            x = tx + bx;
            cy = b->rotated.vy;
            b->sample.point1X = x;
            ty = cy << 3;
            bz = z;
            z = mz + bz;
            by = y;
            y = ty + by;
            b->sample.point1Y = y;
            b->sample.point1Z = z;
            tz = i & 1; /* FAKE(var): reuse the rotated z temporary to keep it in v1. */
            if ((stageScene->sceneTicks & 1) == tz) {
                messageChannels->narrowSlots[i] = appendNarrowChannelMessage(messageChannels->narrowSlots[i], &b->sample);
            } else if (messageChannels->narrowSlots[i] >= 0) {
                updateLastChannelMessage(messageChannels->narrowSlots[i], &b->sample);
            }
        } else {
            messageChannels->narrowSlots[i] = -1;
        }
    }
}

void resetMessageChannels(void)
{
    int i;

    messageChannels->wideChannelMask = 0;
    messageChannels->narrowChannelMask = 0;
    for (i = 0; i < 32; i++)
        messageChannels->wideSlots[i] = -1;
    for (i = 0; i < 32; i++)
        messageChannels->narrowSlots[i] = -1;
}

void initMessageChannels(void)
{
    messageChannels = allocResidentBytes(0x1C248);
    resetMessageChannels();
}

void updateMessageChannels(void) {
    updateWideEffectTrails();
    tickWideChannels();
    updateNarrowEffectTrails();
    tickNarrowChannels();
}

u_long *drawMessageChannelTrails(u_long *ot, u_long *prim)
{
    return drawNarrowChannelTrails(ot, drawWideChannelTrails(ot, prim));
}

void initReplayRing(void)
{
    ReplayRing *p;
    int remaining; /* FAKE(var): byte count and descending record index share a1 */

    p = replayRing = allocResidentBytes(sizeof(ReplayRing));
    p->retainedFrameCount = 0;
    p->playbackFrame = 0;
    p->recordingTarget = -1;
    remaining = residentBytesRemaining() - 0x8000;
    replayRing->bytes = remaining;
    replayRing->bufferBase = allocResidentBytes(remaining);
    p = replayRing;
    p->wrapLimit = p->bufferBase + p->bytes / 4 - 16;
    p->writeCursor = p->oldestCursor = p->bufferBase;
    for (remaining = 63; remaining >= 0; remaining--)
        p->records[remaining][0] = 0;
}

void bindReplayRing(int **arg)
{
    ReplayRing *p = (ReplayRing *)arg[0];
    int *base = arg[1];
    u_long start;
    u_long off;

    off = (u_long)p->oldestCursor;
    p->bufferBase = base;
    p->wrapLimit = base + p->bytes / 4 - 16;
    replayRing = p;
    p->playbackFrame = 0;
    p->recordingTarget = -1;
    start = (u_long)p->bufferBase;
    if (~off & 0x80000000)
        p->oldestCursor = (int *)(start + off);

    off = (u_long)replayRing->writeCursor;
    if (~off & 0x80000000)
        replayRing->writeCursor = (int *)(start + off);
}

/* Applies one object message: bits 7-9 pick the kind, bits 10-15 the 0x20-byte record. */
void applyReplayObjectState(unsigned *a0, char *a1)
{
    int v;

    switch ((*a0 >> 7) & 7) {
    case 0:
        replayRing->frameMarkerSeen = 1;
        break;
    case 1:
        a1 += (*a0 >> 5) & 0x7E0;
        if ((*a0 >> 16) & 1) {
            *(unsigned *)a1 |= 0x14000;
        } else {
            *(unsigned *)a1 &= 0xFFFEBFFF;
        }
        break;
    case 2:
        a1 += (*a0 >> 5) & 0x7E0;
        a1[4] = ((unsigned char *)a0)[2];
        a1[5] = ((unsigned char *)a0)[3];
        break;
    case 3:
        a1 += (*a0 >> 5) & 0x7E0;
        *(unsigned short *)(a1 + 6) = (*a0 >> 16) & 0x7FFF;
        break;
    case 4:
        v = *a0 >> 10;
        v &= 0x3F;
        if (v == 0) {
            v = -1;
        }
        replayRing->requestedTarget = v;
        replayRing->targetDelta[0] = 0;
        replayRing->targetDelta[1] = 0;
        replayRing->targetDelta[2] = 0;
        break;
    }
}

void applyReplayObjectPose(int *a0, char *a1)
{
    unsigned int v = *a0;

    if ((v >> 7) & 3)
        return;

    a1 += (v >> 4) & 0x7E0;

    ((Unk800BD0B8_818 *)a1)->poseWords[0] = (a0[1] >> 12) << 12;
    ((Unk800BD0B8_818 *)a1)->poseWords[1] = (a0[2] >> 12) << 12;
    ((Unk800BD0B8_818 *)a1)->poseWords[2] = (a0[3] >> 12) << 12;

    *(short *)(a1 + 0x18) = (a0[1] << 20) >> 18;
    *(short *)(a1 + 0x1A) = (a0[2] << 20) >> 18;
    *(short *)(a1 + 0x1C) = (a0[3] << 20) >> 18;
}

int dispatchObjectMessage(int *s)
{
    char *recs = (char *)replayRing + 0x18;
    switch (((u32)*s >> 4) & 7) {
    case 0:
        applyReplayObjectState((unsigned *)s, recs);
        break;
    case 1:
        applyReplayObjectPose(s, recs);
        break;
    }
    return *s & 15;
}

void consumeObjectMessages(int count)
{
    int *p = replayRing->oldestCursor;
    int *end = replayRing->wrapLimit;
    int total = 0;
    int n;

    while (total < count) {
        if (*p == 1)
            replayRing->retainedFrameCount--;
        n = dispatchObjectMessage(p);
        p += n;
        total += n;
        if ((long)p >= (long)end)
            p = replayRing->bufferBase;
    }
    replayRing->oldestCursor = p;
}

struct BF *reserveObjectMessage(int n)
{
    ReplayRing *p = replayRing;
    int *old = p->writeCursor;
    int *next = old + n;
    int *read = p->oldestCursor;

    if ((long)next >= (long)p->wrapLimit) {
        next = p->bufferBase;
        if ((long)read >= (long)old || (long)next >= (long)read)
            consumeObjectMessages(n);
    } else if ((long)read >= (long)old && (long)next >= (long)read && p->retainedFrameCount) {
        consumeObjectMessages(n);
    }
    replayRing->writeCursor = next;
    return (struct BF *)old;
}

/* The object messages applyReplayObjectState applies: a common head, then what each kind carries. */
struct BF_8007DFC4 {
    unsigned type : 4;
    unsigned sub : 3;
    unsigned kind : 3;
    unsigned idx : 6;
    unsigned on : 1;
    unsigned rest : 15;
};
struct BF_8007DFC4_B {
    unsigned type : 4;
    unsigned sub : 3;
    unsigned kind : 3;
    unsigned idx : 6;
    unsigned char b2;
    unsigned char b3;
};
struct BF_8007DFC4_W {
    unsigned type : 4;
    unsigned sub : 3;
    unsigned kind : 3;
    unsigned idx : 6;
    unsigned val : 15;
    unsigned top : 1;
};
struct BF_8007DFC4_H {
    unsigned type : 4;
    unsigned sub : 3;
    unsigned kind : 3;
    unsigned idx : 6;
    unsigned short h2;
};

void queueReplayObjectState(s32 a, s32 b, s32 c, s32 d)
{
    void *p;
    int one = 1;

    p = reserveObjectMessage(one);
    switch (a) {
    case 0:
        *(int *)p = 1;
        break;
    case 1:
        ((struct BF_8007DFC4 *)p)->type = one;
        ((struct BF_8007DFC4 *)p)->sub = 0;
        ((struct BF_8007DFC4 *)p)->kind = a;
        ((struct BF_8007DFC4 *)p)->idx = b;
        ((struct BF_8007DFC4 *)p)->on = c;
        ((struct BF_8007DFC4 *)p)->rest = 0;
        break;
    case 2:
        ((struct BF_8007DFC4_B *)p)->type = one;
        ((struct BF_8007DFC4_B *)p)->sub = 0;
        ((struct BF_8007DFC4_B *)p)->kind = a;
        ((struct BF_8007DFC4_B *)p)->idx = b;
        ((struct BF_8007DFC4_B *)p)->b2 = c;
        ((struct BF_8007DFC4_B *)p)->b3 = d;
        break;
    case 3:
        ((struct BF_8007DFC4_W *)p)->type = one;
        ((struct BF_8007DFC4_W *)p)->sub = 0;
        ((struct BF_8007DFC4_W *)p)->kind = a;
        ((struct BF_8007DFC4_W *)p)->idx = b;
        ((struct BF_8007DFC4_W *)p)->val = c;
        ((struct BF_8007DFC4_W *)p)->top = 0;
        break;
    case 4:
        ((struct BF_8007DFC4_H *)p)->type = one;
        ((struct BF_8007DFC4_H *)p)->sub = 0;
        ((struct BF_8007DFC4_H *)p)->kind = a;
        if (b < 0)
            b = 0;
        ((struct BF_8007DFC4_H *)p)->idx = b;
        ((struct BF_8007DFC4_H *)p)->h2 = 0;
        break;
    }
}

/* A replay pose packs each signed angle and position into one word. */
struct ReplayAxis {
    signed int angle : 12;
    signed int position : 20;
};

struct ObjectPoseMessage {
    unsigned size : 4;
    unsigned group : 3;
    unsigned op : 2;
    unsigned slot : 6;
    struct ReplayAxis x, y, z;
};

void queueReplayObjectPose(s32 op, s32 slot, s32 *pose)
{
    ObjectPose *src = (ObjectPose *)pose;
    struct ObjectPoseMessage *h = (struct ObjectPoseMessage *)reserveObjectMessage(4);
    s32 ax, ay, az;
    s32 px, py, pz;

    if (op != 0)
        return;
    h->size = 4;
    h->group = 1;
    h->op = 0;
    h->slot = slot;

    ax = src->rotation.vx >> 2;
    ay = src->rotation.vy >> 2;
    az = src->rotation.vz >> 2;
    px = src->position.vx >> 12;
    py = src->position.vy >> 12;
    pz = src->position.vz >> 12;

    h->x.angle = ax;
    h->x.position = px;
    h->y.angle = ay;
    h->y.position = py;
    h->z.angle = az;
    h->z.position = pz;
}

typedef struct {
    unsigned size : 4;
    unsigned group : 3;
    unsigned opcode : 2;
    unsigned slot : 7;
    u16 param;
} ParticleHeader;

typedef struct {
    unsigned size : 4;
    unsigned group : 3;
    unsigned opcode : 2;
    unsigned slot : 7;
    u16 param;
    struct ReplayAxis x, y, z;
} ParticleUpdate;

typedef struct {
    unsigned size : 4;
    unsigned group : 3;
    unsigned opcode : 2;
    unsigned slot : 7;
    s16 vx, vy, vz;
    struct ReplayAxis x, y, z;
    s32 kind;
} ParticleLaunch;

void queueReplayParticleMessage(int op, void *slot, int first, int second, int kind)
{
    switch (op) {
    case 0: {
        ParticleLaunch *h;
        ObjectPose *src;
        s32 ax, ay, az;
        VECTOR *vel;
        s32 x, y, z;

        h = (ParticleLaunch *)reserveObjectMessage(6);
        h->kind = kind;
        h->size = 6;
        h->group = 2;
        h->opcode = 0;
        h->slot = (u32)slot;

        vel = (VECTOR *)second;
        x = vel->vx >> 6;
        y = vel->vy >> 6;
        z = vel->vz >> 6;
        h->vx = x;
        h->vy = y;
        h->vz = z;

        src = (ObjectPose *)first;
        x = src->position.vx >> 12;
        y = src->position.vy >> 12;
        z = src->position.vz >> 12;
        ax = src->rotation.vx >> 2;
        ay = src->rotation.vy >> 2;
        az = src->rotation.vz >> 2;

        h->x.angle = ax;
        h->x.position = x;
        h->y.angle = ay;
        h->y.position = y;
        h->z.angle = az;
        h->z.position = z;
        break;
    }
    case 1: {
        ParticleHeader *h;

        h = (ParticleHeader *)reserveObjectMessage(1);
        h->size = 1;
        h->group = 2;
        h->opcode = 1;
        h->slot = (u32)slot;
        break;
    }
    case 2: {
        ParticleUpdate *h;
        ObjectPose *src;
        s32 ax, ay, az;
        s32 px, py, pz;

        h = (ParticleUpdate *)reserveObjectMessage(4);
        h->size = 4;
        h->group = 2;
        h->opcode = 2;
        h->slot = (u32)slot;
        h->param = first;

        src = (ObjectPose *)second;
        ax = src->rotation.vx >> 2;
        ay = src->rotation.vy >> 2;
        az = src->rotation.vz >> 2;
        px = src->position.vx >> 12;
        py = src->position.vy >> 12;
        pz = src->position.vz >> 12;

        h->x.angle = ax;
        h->x.position = px;
        h->y.angle = ay;
        h->y.position = py;
        h->z.angle = az;
        h->z.position = pz;
        break;
    }
    case 3: {
        ParticleHeader *h;

        h = (ParticleHeader *)reserveObjectMessage(1);
        h->size = 1;
        h->group = 2;
        h->opcode = 3;
        h->slot = (u32)slot;
        break;
    }
    }
}

struct BF_8007E530 {
    unsigned int size : 4;
    unsigned int group : 3;
    unsigned int f7 : 7;
    unsigned int previousModelIndex : 9;
    unsigned int newModelIndex : 9;
    unsigned char b4;
    unsigned char b5;
};

void queueReplayTerrainCellChange(int a0, int a1, int a2, int a3)
{
    struct BF_8007E530 *p;

    p = (struct BF_8007E530 *)reserveObjectMessage(2);
    p->b4 = a0;
    p->b5 = a1;
    p->size = 2;
    p->group = 4;
    p->previousModelIndex = a3;
    p->newModelIndex = a2;
}

s32 getReplayObjectChangeMask(Unk800BCE4C *arg0, Unk800BCE4C *arg1)
{
    s32 ret;
    s32 x0, y0, z0;
    s32 x1, y1, z1;

    x0 = *(s16 *)&arg0->modelIndex;
    x1 = *(s16 *)&arg1->modelIndex;
    ret = (arg0->flags & 0x14000) != (arg1->flags & 0x14000);
    if (x0 != x1) {
        ret |= 4;
    }
    if (arg1->modelFlags & 4) {
        x0 = (s16)arg0->modelFrameQ12;
        x1 = (s16)arg1->modelFrameQ12;
        if (x0 != x1) {
            ret |= 8;
        }
    }
    x0 = arg0->position.vx;
    y0 = arg0->position.vy;
    z0 = arg0->position.vz;
    x1 = arg1->position.vx;
    y1 = arg1->position.vy;
    z1 = arg1->position.vz;
    x0 >>= 12;
    y0 >>= 12;
    z0 >>= 12;
    x1 >>= 12;
    y1 >>= 12;
    z1 >>= 12;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    x0 = arg0->rotation.vx >> 2;
    y0 = arg0->rotation.vy >> 2;
    z0 = arg0->rotation.vz >> 2;
    x1 = arg1->rotation.vx >> 2;
    y1 = arg1->rotation.vy >> 2;
    z1 = arg1->rotation.vz >> 2;
    if (x0 != x1) {
        ret |= 0x10;
    }
    if (y0 != y1) {
        ret |= 0x10;
    }
    if (z0 != z1) {
        ret |= 0x10;
    }
    return ret;
}

void updateReplayObjectBaseline(Unk800BD0B8_818 *src, Unk800BD0B8_818 *dst)
{
    u32 first = src->flags;
    u32 second;
    s32 third;

    if (~first & 0x4000) {
        dst->flags = first;
        return;
    }
    second = src->state.word;
    dst->flags = first;
    dst->state.word = second;
    first = src->poseWords[0];
    second = src->poseWords[1];
    third = src->poseWords[2];
    dst->poseWords[0] = first;
    dst->poseWords[1] = second;
    dst->poseWords[2] = third;
}

void recordReplayObjectChanges(void)
{
    Unk800BD0B8_818 *s4;
    Unk800BD0B8_818 *s1;
    u32 fl;
    s32 r;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        r = 0;
        s1 = (Unk800BD0B8_818 *)sceneObjectSlots[i];
        s4 = &replayRing->objectBaseline[i];
        if (i == (replayRing->recordingTarget & 0x3F)) {
            r = (u32)~replayRing->recordingTarget >> 31;
        }
        if ((s4->flags & 0x14000) == 0x14000 || (s1->flags & 0x14000) == 0x14000 || r) {
            r = getReplayObjectChangeMask((Unk800BCE4C *)s4, (Unk800BCE4C *)s1);
            fl = s1->flags;
            if ((~fl & 0x2000) && (~r & 1)) {
                continue;
            }
            if (r & 1) {
                queueReplayObjectState(1, i, (fl & 0x14000) == 0x14000, 0);
            }
            if (r & 4) {
                queueReplayObjectState(2, i, s1->state.fields.f4, s1->state.fields.f5);
            }
            if (r & 8) {
                queueReplayObjectState(3, i, s1->state.fields.f6, 0);
            }
            if (r & 0x10) {
                queueReplayObjectPose(0, i, s1->poseWords);
            }
        }
        updateReplayObjectBaseline(s1, s4);
    }
}

void recordReplayTarget(int arg)
{
    replayRing->recordingTarget = arg;
    queueReplayObjectState(4, arg, 0, 0);
}

void recordReplayShotLaunch(void *a, int b, int c, int d)
{
    queueReplayParticleMessage(0, a, b, c, d);
}

void recordReplayShotEnd(void *a0)
{
    queueReplayParticleMessage(1, a0, 0, 0, 0);
}

void recordReplayMissilePose(int a0, void *a1, int a2)
{
    queueReplayParticleMessage(2, (void *)a0, (int)a1, a2, 0);
}

void recordReplayMissileEnd(void *a0)
{
    queueReplayParticleMessage(3, a0, 0, 0, 0);
}

void applyReplayParticleMessage(int *message, char *records)
{
    struct ReplayAxis *axis = (struct ReplayAxis *)message;
    s16 *half = (s16 *)message;
    ObjectPose particlePose;
    VECTOR velocity;
    s16 rx, ry, rz;
    s32 mx, my, mz;
    ObjectPose pose;

    switch ((int)((u32)message[0] >> 7) & 3) {
    case 0:
        mx = half[1] * 64;
        my = half[2] * 64;
        mz = half[3] * 64;
        velocity.vx = mx;
        velocity.vy = my;
        velocity.vz = mz;
        mx = axis[2].position * 4096;
        my = axis[3].position * 4096;
        mz = axis[4].position * 4096;
        rx = axis[2].angle * 4;
        ry = axis[3].angle * 4;
        rz = axis[4].angle * 4;
        particlePose.position.vx = mx;
        particlePose.position.vy = my;
        particlePose.position.vz = mz;
        particlePose.rotation.vx = rx;
        particlePose.rotation.vy = ry;
        particlePose.rotation.vz = rz;
        launchReplayGunShot(((u32)message[0] >> 9) & 0x7F, &particlePose, &velocity, message[5]);
        break;
    case 1:
        markReplayGunShotForExpiry(((u32)message[0] >> 9) & 0x7F);
        break;
    case 2: {
        s32 px, py, pz;

        px = axis[1].position * 4096;
        py = axis[2].position * 4096;
        pz = axis[3].position * 4096;
        mx = axis[1].angle;
        my = axis[2].angle;
        mz = axis[3].angle;
        rx = mx * 4;
        ry = my * 4;
        rz = mz * 4;
        pose.position.vx = px;
        pose.position.vy = py;
        pose.position.vz = pz;
        pose.rotation.vx = rx;
        pose.rotation.vy = ry;
        pose.rotation.vz = rz;
        setPlaybackProjectilePose(((u32)message[0] >> 9) & 0x7F, (u16)half[1], &pose);
        break;
    }
    case 3:
        clearPlaybackProjectile(((u32)message[0] >> 9) & 0x7F);
        break;
    }
}

void recordReplayTerrainCellChange(int x, int y, int value, int previous)
{
    queueReplayTerrainCellChange(x, y, value, previous);
}

void applyReplayTerrainCellChange(int *arg) {
    int a2 = arg[0];
    unsigned char a0 = *(unsigned char *)((char *)arg + 4);
    unsigned char a1 = *(unsigned char *)((char *)arg + 5);
    updateTerrainCellModel(a0, a1, ((unsigned)a2) >> 23);
}

int restoreReplayTerrainCell(void *arg) {
    unsigned int a2 = *(unsigned int *)arg;
    unsigned char a0 = ((unsigned char *)arg)[4];
    unsigned char a1 = ((unsigned char *)arg)[5];
    return updateTerrainCellModel(a0, a1, (a2 >> 14) & 0x1FF);
}

int *scanReplayTerrainMessage(int *p, int *out, int flag)
{
    unsigned w;
    int *s1;

    *out = 0;
    w = *p;
    s1 = p;

    switch ((w >> 4) & 7) {
    case 0:
        if (((w >> 7) & 7) == 0) {
            *out = 1;
        }
        break;
    case 4:
        if (flag) {
            applyReplayTerrainCellChange(p);
        } else {
            restoreReplayTerrainCell(p);
        }
        break;
    default:
        break;
    }

    return p + (*s1 & 0xF);
}

void scanReplayTerrainChanges(s32 arg)
{
    int *x;
    int i;
    int local;

    x = replayRing->oldestCursor;
    for (i = 0; i < replayRing->retainedFrameCount; i++) {
        local = 0;
        do {
            if ((s32)x >= (s32)replayRing->wrapLimit) {
                x = replayRing->bufferBase;
            }
            x = scanReplayTerrainMessage(x, &local, arg);
        } while (local == 0);
    }
}

/* The selector occupies the low byte of the second word. Callers fill the remaining low bits. */
typedef struct { unsigned lo : 12; int hi : 20; } PackedPositionWord;

int *queuePositionEffect(int arg, void *pos)
{
    s32 *src = pos;
    s32 x, y, z;
    struct BF *p = reserveObjectMessage(3);
    PackedPositionWord *q = (PackedPositionWord *)p;

    p->a = 3;
    p->b = 3;
    p->c = 0;
    ((u8 *)p)[4] = arg;
    x = src[0];
    y = src[1];
    z = src[2];
    q[0].hi = x >> 12;
    q[1].hi = y >> 12;
    q[2].hi = z >> 12;
    return (int *)p;
}

typedef struct { unsigned position : 20; int velocity : 12; } PackedMotion;

static inline void *queueMotion(int words, int kind, void *pos, void *vel)
{
    s32 *src = pos;
    s32 *speed = vel;
    s32 x, y, z;
    struct BF *p = reserveObjectMessage(words);
    PackedMotion *q = (PackedMotion *)p;

    p->a = words;
    p->b = 3;
    p->c = 0;
    ((u8 *)p)[3] = kind;
    x = src[0];
    y = src[1];
    z = src[2];
    q[1].position = x >> 12;
    q[2].position = y >> 12;
    q[3].position = z >> 12;
    x = speed[0];
    y = speed[1];
    z = speed[2];
    q[1].velocity = x >> 12;
    q[2].velocity = y >> 12;
    q[3].velocity = z >> 12;
    return p;
}

void *queuePackedEffect(int kind, void *pos, void *vel)
{
    return queueMotion(4, kind, pos, vel);
}

int *queueExtendedEffect(int kind, void *pos, void *vel)
{
    return queueMotion(5, kind, pos, vel);
}


void queueReplayGunEffect(int a0, int a1)
{
    struct BF *p;

    p = reserveObjectMessage(1);
    p->a = 1;
    p->b = 3;
    p->c = 0;
    p->d = a0;
    p->e = a1;
}

void applyReplayGunEffect(short kind, short duration);

/* Dispatch a class 3 replay message by its length in words. */
void applyReplayEffectMessage(int *cursor, char *records)
{
    int header = *cursor;

    switch (header & 15) {
    case 1: {
        u32 kind = (u32)header >> 9;
        u32 duration = (u32)header >> 17;

        kind &= 0xFF;
        duration &= 0xFFF;

        applyReplayGunEffect(kind, duration);
        break;
    }
    case 3: {
        /* Read the selector from word two and pass all three words to the handler. */
        s32 *record = cursor++;

        dispatchRecordedPositionEffect(*(u8 *)cursor, record);
        break;
    }
    case 4:
        dispatchPackedEffect(((u8 *)cursor)[3], (PackedEffect *)cursor);
        break;
    case 5:
        dispatchExtendedEffect(((u8 *)cursor)[3], (ExtendedEffect *)cursor);
        break;
    }
}

void recordReplayFrame(void)
{
    int i;
    int s2;
    int s3;
    int *p;
    int *b;

    b = (int *)replayRing;
    i = 0;
    if (b[0] == 0) {
        s3 = 0x818;
        s2 = 0x18;
        b[3] = b[4] = b[1];
        for (; i < 0x40; i++) {
            p = (int *)sceneObjectSlots[i];
            copyWordsForward((int *)((char *)replayRing + s2), p, 8);
            s2 += 0x20;
            copyWordsForward((int *)((char *)replayRing + s3), p, 8);
            s3 += 0x20;
        }
    }
    recordReplayObjectChanges();
    queueReplayObjectState(0, 0, 0, 0);
    b = (int *)replayRing;
    b[0] = b[0] + 1;
}

/* Dispatches one queued message on its class and returns the next one (the low four bits are its length in words). */
int *dispatchReplayMessage(int *arg)
{
    char *recs = (char *)replayRing->playback;
    struct BF *m = (struct BF *)arg;

    switch (m->b) {
    case 0:
        applyReplayObjectState((unsigned *)arg, recs);
        break;
    case 1:
        applyReplayObjectPose(arg, recs);
        break;
    case 2:
        applyReplayParticleMessage(arg, recs);
        break;
    case 3:
        applyReplayEffectMessage(arg, recs);
        break;
    case 4:
        applyReplayTerrainCellChange(arg);
        break;
    }
    return arg + m->a;
}


void resetReplayPlayback(void)
{
    int i;
    SVECTOR sv;
    MATRIX m;
    int a, b, c;

    replayRing->playbackFrame = 0;
    replayRing->requestedTarget = -1;
    replayRing->activeTarget = -1;
    replayRing->targetDelay = 0;
    replayRing->readCursor = replayRing->oldestCursor;
    memset(&sv, 0, sizeof(sv));
    sv.vz = 0x4800;
    buildYxzRotationQ12((SVECTOR *)((char *)replayRing + 0x1038), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl((VECTOR *)((char *)replayRing + 0x1820));
    a = replayRing->playerDelta[0];
    b = replayRing->playerDelta[1];
    replayRing->targetDelta[0] = 0;
    replayRing->targetDelta[1] = 0;
    replayRing->targetDelta[2] = 0;
    replayRing->playerDelta[0] = a << 3;
    c = replayRing->playerDelta[2];
    replayRing->playerDelta[1] = b << 3;
    replayRing->playerDelta[2] = c << 3;
    resetEffectPools();
    resetMessageChannels();
    resetParticlePools();
    for (i = 0; i < 0x40; i++) {
        copyWordsForward((int *)&replayRing->playback[i], (int *)((char *)replayRing + 0x18 + i * 0x20), 8);
    }
    for (i = 0; i < 0x40; i++) {
        copyWordsForward((int *)sceneObjectSlots[i], (int *)((char *)replayRing + 0x18 + i * 0x20), 8);
    }
    setReplayPlayerPoseAndDelta((T_796B8 *)((char *)*sceneObjectSlots + 8), (T2_796B8 *)((char *)replayRing + 0x1820));
    setReplayTarget(0, 0, 0);
}

void beginReplayScene(void)
{
    Track *p;
    s32 i;
    s32 off;
    s32 k;

    clearPadEffects();
    gameDisplayState->flags |= 0x10000000;
    if (gameDisplayState->replayCycleMode != 0) {
        i = missionTrackIndex(gameDisplayState->missionSlot);
        p = missionTrackLists[i];
        if (isDiscResourceAvailable(p->id) == 0) {
#ifdef REGION_INTERNATIONAL
            k = (s16)(gameDisplayState->missionSlot % 6);
#else
            k = (s16)gameDisplayState->missionSlot % 6;
#endif
            k += 1;
            p = &replayTracks[k];
        }
#ifdef REGION_INTERNATIONAL
        if (gameDisplayState->replayCycleMode < 3)
#endif
            enqueueStreamTrackList(p, 0, 0);
    } else {
        enqueueStreamTrackList(replayTracks, 0, 0);
    }
    resetParticlePools();
    setReplayCameraMode();
    i = 0;
    off = 0x1850;
    for (; i < 0x40; i++) {
        copyWordsForward((int *)((char *)replayRing + off), (int *)sceneObjectSlots[i], 8);
        off += 0x20;
    }
    resetReplayPlayback();
    scanReplayTerrainChanges(0);
    stageScene->flags &= ~0x10000000;
    requestSceneChange(0x100, stageScene->sceneArgument);
}

int advanceReplayFrame(void)
{
    int *cursor;
    int previousTarget, i, k;
    T_796B8 *target;

    if (replayRing->playbackFrame >= replayRing->retainedFrameCount)
        return 1;
    previousTarget = replayRing->requestedTarget;
    cursor = replayRing->readCursor;
    replayRing->playbackFrame++;
    replayRing->frameMarkerSeen = 0;
    do {
        if ((int)cursor >= (int)replayRing->wrapLimit)
            cursor = replayRing->bufferBase;
        cursor = dispatchReplayMessage(cursor);
    } while (replayRing->frameMarkerSeen == 0);
    replayRing->readCursor = cursor;
    if (previousTarget != replayRing->requestedTarget) {
        replayRing->targetDelay = 0x96;
        if (previousTarget == -1)
            replayRing->activeTarget = replayRing->requestedTarget;
    }
    if (replayRing->targetDelay)
        replayRing->targetDelay--;
    else
        replayRing->activeTarget = replayRing->requestedTarget;
    {
        Unk800BCE4C **e = sceneObjectSlots;
        Unk800BD0B8_818 *q = (Unk800BD0B8_818 *)e[0];
        int x = q->poseWords[0], y = q->poseWords[1], z = q->poseWords[2];
        ReplayRing *g = replayRing;
        q = &g->playback[0];
        x = q->poseWords[0] - x;
        y = q->poseWords[1] - y;
        z = q->poseWords[2] - z;
        g->playerDelta[0] = x;
        g->playerDelta[1] = y;
        g->playerDelta[2] = z;

        if (g->activeTarget >= 0) {
            q = (Unk800BD0B8_818 *)e[g->activeTarget];
            x = q->poseWords[0];
            y = q->poseWords[1];
            z = q->poseWords[2];
            q = &g->playback[g->activeTarget];
            x = q->poseWords[0] - x;
            y = q->poseWords[1] - y;
            z = q->poseWords[2] - z;
            g->targetDelta[0] = x;
            g->targetDelta[1] = y;
            g->targetDelta[2] = z;
        }
    }
    for (i = 0; i < 0x40; i++)
        copyWordsForward((int *)sceneObjectSlots[i], (int *)&replayRing->playback[i], 8);
    target = 0;
    {
        int mode = 0;

        setReplayPlayerPoseAndDelta((T_796B8 *)&(*sceneObjectSlots)->position, (T2_796B8 *)replayRing->playerDelta);
        k = replayRing->activeTarget;
        if (k >= 0) {
            Unk800BCE4C *q = sceneObjectSlots[k];
            target = (T_796B8 *)&q->position;
            if (k < 0x20 || q->objectTypeId == PLAIN_SETUP_4_ID ||
                q->objectTypeId == PLAIN_SETUP_5_ID || q->objectTypeId == PLAIN_SETUP_3_ID)
                mode = 1;
#ifdef REGION_INTERNATIONAL
            else if (q->objectTypeId == 0x4D)
#else
            else if (q->objectTypeId == 0x3D)
#endif
                mode = 1;
            else
                mode = 2;
        }
        setReplayTarget(target, (T2_796B8 *)replayRing->targetDelta, mode);
    }
    return 0;
}

void restoreReplayObjects(void)
{
    int i;

    requestStreamFadeOut(0);
    resetReplayPlayback();
    scanReplayTerrainChanges(1);
    replayRing->retainedFrameCount = 0;
    replayRing->playbackFrame = 0;
    gameDisplayState->flags &= ~0x10000000;
    for (i = 0; i < 64; i++)
        copyWordsForward((int *)sceneObjectSlots[i], replayRing->saved[i], 8);
    resetParticlePools();
    if (gameDisplayState->replayCycleMode)
        stageScene->flags |= 0x10000000;
    else
        dispatchNextMissionScene();
}

#ifdef REGION_INTERNATIONAL
INCLUDE_ASM(RESIDENT_ASM "/game_80073928", updateReplayScene);
#else
void updateReplayScene(void)
{
    s32 r;
    s32 t;
    char *p;

    t = stageScene->sceneState;
    if (t == 0x80) {
        beginReplayScene();
    } else if (t == 0x200) {
        restoreReplayObjects();
    } else {
        r = advanceReplayFrame();
        p = (char *)gameDisplayState;
        if (((GameDisplayState *)p)->replayCycleMode != 0) {
            if ((((GameDisplayState *)p)->input.pressed & 0x10) || r == 1) {
                goto call; /* FAKE(goto): shares the 0x40 branch's call */
            }
        } else if (((GameDisplayState *)p)->input.pressed & 0x40) {
        call:
            requestSceneChange(0x200, stageScene->sceneArgument);
        } else if (r == 1) {
            setReplayCameraMode();
            resetReplayPlayback();
            scanReplayTerrainChanges(0);
        }
    }
}
#endif


void applyReplayGunEffect(short a, short b)
{
    GunEffect *p = &stageEffects->gun;
    p->tick = 1;
    p->command.parts.kind = a;
    p->command.parts.duration = b;
}
