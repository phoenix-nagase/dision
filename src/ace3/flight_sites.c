#include "ace3/flight_replay.h"

s32 flightTargetMode;
TargetSite *selectedTargetSite;
TargetObjectOffset *selectedTargetObject;
TargetAircraftOffset *selectedTargetAircraft;
extern PlayerFlightOutput *playerFlightOutput;
ChaseView *playerChaseView;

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

void selectMissionFlightControl(s32 controlFlags)
{
    s32 kind = sceneObjectSlots[0]->objectTypeId;
    s32 idx = controlFlags & 0xFF;

    if (controlFlags & 0x100) {
        flightTargetMode = 0;
        selectedTargetSite = &targetSites[idx];
    } else if (controlFlags & 0x200) {
        flightTargetMode = 1;
        selectedTargetSite = &targetSites[idx];
    } else if (controlFlags & 0x400) {
        flightTargetMode = 2;
        selectedTargetObject = &targetObjectOffsets[idx];
        selectedTargetAircraft = &targetAircraftOffsets[kind];
    } else if (controlFlags & 0x800) {
        flightTargetMode = 3;
        selectedTargetObject = &targetObjectOffsets[idx];
        selectedTargetAircraft = &targetAircraftOffsets[kind];
    } else if (controlFlags & 0x1000) {
        flightTargetMode = 4;
    } else if (controlFlags & 0x2000) {
        flightTargetMode = 5;
        selectedTargetSite = &targetSites[idx];
    } else if (controlFlags & 0x4000) {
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

void updateAutoLevelAxes(SceneObject *player, AxisState *p, AxisOutput *out, AxisFilter *f, int climb)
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

void updateZeroGravityPitchAssistAxes(SceneObject *player, AxisState *p, AxisOutput *out, AxisFilter *f)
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

void stepPlayerCrash(SceneObject *o, PlayerFlightState *s)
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

void setSiteDecelerationCamera(s32 hideHud);

void stepSiteDeceleration(SceneObject *player, PlayerFlightState *st, s32 fast)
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

s32 stepSiteLaunch(SceneObject *player, PlayerFlightState *st, AxisFilter *filter, TargetSite *site)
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

void initObjectApproachPose(SceneObject *a0, PlayerFlightState *flight, s16 *a2, s32 *a3)
{
    VECTOR v;
    SVECTOR sv;
    MATRIX m;
    SceneObject *p;
    VECTOR *pos;
    s32 *q;
    SceneObject *p2;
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
_Static_assert(sizeof(TargetObjectOffset) == 0x14, "target record stride");
_Static_assert(sizeof(TargetAircraftOffset) == 0x10, "aircraft offset stride");
_Static_assert(sizeof(TargetView) == 0x40, "target view");
_Static_assert(sizeof(CamPose) == 0x18, "target delta");
_Static_assert(__builtin_offsetof(SceneObject, position) == 8, "object position");
_Static_assert(__builtin_offsetof(SceneObject, rotation) == 0x18, "object rotation");
_Static_assert(__builtin_offsetof(TargetView, delta) == 0x24, "relative position");
_Static_assert(__builtin_offsetof(TargetView, delta.rot) == 0x34, "relative angles");
#endif

s32 stepObjectApproachAlignment(SceneObject *player, PlayerFlightState *st, CamPose *d, VECTOR *target)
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

void updateObjectBreakawayAxes(SceneObject *player, PlayerFlightState *st, AxisState *p, AxisOutput *out, AxisFilter *f)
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

void placePlayerAtTakeoffSite(SceneObject *player, PlayerFlightState *st, const TargetSite *site)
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

s32 stepTakeoffRoll(SceneObject *player, PlayerFlightState *st, AxisOutput *outAxes,
                    AxisFilter *filter, const TargetSite *site, s32 late)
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

void initAirborneTakeoffPose(SceneObject *player, PlayerFlightState *st, AxisOutput *outAxes,
                             AxisFilter *filter, const TargetSite *site, s32 late)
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

void stepZeroGravityDescent(SceneObject *player, PlayerFlightState *st)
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

s32 classifySitePose(CamPose *pose, TargetSite *site)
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

s32 checkObjectApproachAlignment(SceneObject *player, TargetObjectOffset *target, TargetAircraftOffset *local, TargetView *approachView)
{
    s32 ret;
    s32 a;
    s32 b;

    measureOffsetPoseDelta((CamPose *)&sceneObjectSlots[target->objectIndex]->position, &target->offset,
                  (CamPose *)&player->position, &local->offset, approachView);
    a = abs(approachView->delta.rot.vx);
    b = abs(approachView->delta.rot.vy);
    ret = a < 0x16D;
    if (b >= 0x16D) {
        ret = 0;
    }
    if (abs(approachView->delta.rot.vz) >= 0x16D) {
        ret = 0;
    }
    if (abs(approachView->delta.pos.vx) > 0x32000) {
        ret = 0;
    }
    if (abs(approachView->delta.pos.vy) > 0x50000) {
        ret = 0;
    }
    if (abs(approachView->delta.pos.vz) > 0x96000) {
        ret = 0;
    }
    return ret;
}

int isOutsideTakeoffBounds(const VECTOR *p, const TargetSite *site)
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
s32 isZeroGravityDescentAligned(VECTOR *pos, TargetSite *camera)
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

void setSiteApproachControl(s32 variant, s32 pairIndex)
{
    s32 modes[] = {8, 8, 0x10, 0x10, 0x20, 0x40};
    s32 i = pairIndex * 2 + variant;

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

void setObjectApproachControl(s32 variant, s32 pairIndex)
{
    s32 modes[] = {0x100, 0x100, 0x200, 0x200, 0x400, 0x400, 0x800, 0x1000};
    s32 i = pairIndex * 2 + variant;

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

void setTakeoffControl(s32 variant, s32 pairIndex)
{
    s32 modes[] = {0x4000, 0x8000, 0x10000, 0x10000, 4, 4};
    s32 i = pairIndex * 2 + variant;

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
        SceneObject *q = *sceneObjectSlots;
        q->hitPoints = q->hitPoints - 1;
        playEnvironmentalDamagePadEffect();
        addCameraShake(2);
    }
}
