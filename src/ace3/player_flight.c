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

PlayerFlightOutput *playerFlightOutput;
DisplayScene *displayScene;
extern ObjectPose rotatedPose;
static AxisState *flightAxisState;
static AxisOutput *flightAxisOutput;
AxisFilter *flightAxisFilter;
PlayerFlightState *playerFlightState;
extern ChaseView *playerChaseView;
extern u16 *hitNormal;
extern s32 hitSurface;


#define ABS(v) ((v) >= 0 ? (v) : -(v))

const SVECTOR terrainContactNormals[] = {
    {      0,       0,       0, 0},
    { 0x1000,       0,       0, 0},
    {-0x1000,       0,       0, 0},
    {      0,  0x1000,       0, 0},
    {      0, -0x1000,       0, 0},
    {      0,       0,  0x1000, 0},
    {      0,       0, -0x1000, 0},
};

void allocatePlayerFlightState(void)
{
    AxisState *state;
    AxisFilter *filter;

    state = allocResidentBytes(sizeof(AxisState));
    flightAxisState = state;
    state->x = 0;
    state->y = 0;
    state->z = 0;
    state->throttle = 0;

    filter = allocResidentBytes(sizeof(AxisFilter));
    flightAxisFilter = filter;
    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->throttle = 0;
    filter->brake = 0;
    filter->fA = 0;
    filter->fC = 0;

    flightAxisOutput = allocResidentBytes(sizeof(AxisOutput));
    playerFlightState = allocResidentBytes(0x70);
    playerFlightOutput = allocResidentBytes(0x3C);
    playerChaseView = allocResidentBytes(sizeof(ChaseView));
}

extern AircraftSpec *aircraftSpecs[24];

AircraftSpec *aircraftSpecForId(int a0)
{
    int i;
    switch (a0) {
#ifdef REGION_INTERNATIONAL
    case 3: case 22: i = 3; break;
    case 4: case 23: i = 4; break;
    case 7: case 24: i = 7; break;
    case 8: case 25: i = 8; break;
    case 30: i = 9; break;
    case 9: case 26: i = 10; break;
    case 10: case 27: i = 11; break;
    case 16: case 28: case 40: i = 19; break;
    case 17: case 29: i = 12; break;
    case 1: i = 1; break;
    case 2: i = 2; break;
    case 5: case 31: i = 5; break;
    case 6: case 32: i = 6; break;
    case 11: i = 13; break;
    case 14: case 41: i = 18; break;
    case 12: case 33: i = 15; break;
    case 13: case 34: i = 16; break;
    case 15: case 35: case 42: i = 20; break;
    case 37: i = 14; break;
    case 18: case 36: i = 17; break;
    case 19: i = 22; break;
    case 20: i = 21; break;
    case 21: i = 23; break;
#else
    case 1: case 12: i = 3; break;
    case 2: case 13: i = 4; break;
    case 3: i = 7; break;
    case 4: i = 8; break;
    case 5: i = 9; break;
    case 6: i = 10; break;
    case 7: i = 11; break;
    case 8: case 28: i = 0x13; break;
    case 9: i = 12; break;
    case 10: i = 1; break;
    case 11: i = 2; break;
    case 14: case 18: i = 5; break;
    case 15: case 19: i = 6; break;
    case 16: i = 0xD; break;
    case 17: case 29: i = 0x12; break;
    case 20: i = 0xF; break;
    case 21: i = 0x10; break;
    case 22: case 30: i = 0x14; break;
    case 23: i = 0xE; break;
    case 24: i = 0x11; break;
    case 25: i = 0x16; break;
    case 26: i = 0x15; break;
    case 27: i = 0x17; break;
#endif
    default: i = 0; break;
    }
    return aircraftSpecs[i];
}

void rotateVectorByAngles(VECTOR *m, SVECTOR *r, VECTOR *v);

void initPlayerAircraft(SceneObject *p)
{
    SceneObject *player;
    AircraftSpec *spec;
    int i;

    allocatePlayerFlightState();
    player = *sceneObjectSlots;
    spec = aircraftSpecForId(p->objectTypeId);
    player->localVelocity.vx = 0;
    player->localVelocity.vy = 0;
    player->localVelocity.vz = 0x20000;
    player->orientationDelta.vx = 0;
    player->orientationDelta.vy = 0;
    player->orientationDelta.vz = 0;
    rotateVectorByAngles(&player->localVelocity, &player->rotation, &player->velocity);
    i = 0;
    player->motionAndHitFlags = 0x80000000;

    playerFlightState->controlFlags = 0;
    playerFlightState->flightMode = 2;
    playerFlightState->modeStep = 0;
    playerFlightState->stepProgress = 0;
    playerFlightState->flightEventFlags = 0;
    playerFlightState->normal.vx = 0;
    playerFlightState->normal.vy = 0;
    playerFlightState->normal.vz = 0;
    playerFlightState->contact.vx = 0;
    playerFlightState->contact.vy = 0;
    playerFlightState->contact.vz = 0;
    playerFlightState->surface = 0;
    playerFlightState->retainedPitchRate = 0;
    playerFlightState->retainedYawRate = 0;
    playerFlightState->retainedRollRate = 0;
    playerFlightState->relativeAimPitch = 0;
    playerFlightState->relativeAimYaw = 0;
    playerFlightState->relativeAimRoll = 0;
    playerFlightState->referenceAngles.vx = 0;
    playerFlightState->referenceAngles.vy = 0;
    playerFlightState->referenceAngles.vz = 0;
    playerFlightState->speed = player->localVelocity.vz;
    playerFlightState->controlAuthority = 0x1000;
    playerFlightState->damageShakeTicks = 0;
    playerFlightState->gunCooldown = 0;
    do {
        playerFlightState->primaryWeaponTimers[i] = 0;
        i++;
    } while (i < 12);
    i = 0;
    do {
        playerFlightState->alternateWeaponTimers[i] = 0;
        i++;
    } while (i < 12);

    playerFlightOutput->aircraftSpec = spec;
    player->hitPoints = playerFlightOutput->maxHealth = spec->maxHealth;
    if (gameDisplayState->difficulty >= 2) {
        playerFlightOutput->maxHealth = 30;
        player->hitPoints = 30;
    }
    playerFlightOutput->targetHalfAngle = spec->targetHalfAngle;
    playerFlightOutput->primaryTargetRange = spec->primaryTargetRange;
    playerFlightOutput->alternateTargetRange = spec->alternateTargetRange;
    playerFlightOutput->lockedTargetSlot = -1;
    playerFlightOutput->weaponAmmo = spec->weaponAmmo;
    playerFlightOutput->weaponSlotCount = spec->primaryWeaponSlotCount;
    if (weaponCapacities[gameDisplayState->primaryWeaponId] < playerFlightOutput->weaponSlotCount)
        playerFlightOutput->weaponSlotCount = weaponCapacities[gameDisplayState->primaryWeaponId];
    playerFlightOutput->busyWeaponSlots = 0;
    playerFlightOutput->damageAndAuthorityFlags = 0;
    playerFlightOutput->groundY = 0;
    playerFlightOutput->groundClearance = 0x7FFFFFFF;
    playerFlightOutput->normal.vx = 0;
    playerFlightOutput->normal.vy = 0;
    playerFlightOutput->normal.vz = 0;
    playerFlightOutput->groundSurface = 0;
    initEngineVoiceState();
}

void restorePlayerHealthForRetry(void)
{
    SceneObject *s0 = *sceneObjectSlots;
    AircraftSpec *r;

    s0->flags |= 0x1C000;
    r = aircraftSpecForId(s0->objectTypeId);
    s0->hitPoints = r->maxHealth;
    if (gameDisplayState->difficulty >= 2)
        s0->hitPoints = 0x1E;
}

void updatePlayerFlightAxes(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    u32 buttons;
    s32 scaled;

    maxZ = 0x1000;
    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    buttons = in->held;
    if (in->analog & 1) {
        x += in->axis[0];
        maxX = AXIS_ABS(x);
    } else {
        if (buttons & 0x800000)
            x += maxX;
        if (buttons & 0x1000000)
            x -= maxX;
    }
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (in->analog & 2) {
        z += in->axis[1];
        maxZ = AXIS_ABS(z);
    } else {
        if (buttons & 0x2000000)
            z -= maxZ;
        if (buttons & 0x4000000)
            z += maxZ;
    }
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    /* Decay an axis only when the requested magnitude has dropped. */
    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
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
#ifdef REGION_INTERNATIONAL
    p->z += z >> 3;
#else
    p->z += z >> 5;
#endif
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
    out->throttle = p->throttle;
}


void updateZeroGravityAxes(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f)
{
    s32 x, y, z, throttle;
    s32 maxX, maxY, maxZ;
    u32 buttons;
    s32 scaled;
    SceneObject *player = sceneObjectSlots[0];

    if (in->held < 0 && (gameDisplayState->displayBufferIndex || AXIS_ABS(player->rotation.vz) >= 0x223)) {
        if (playerFlightState->flightMode == 0x1000000)
            updateAutoLevelAxes(player, p, out, f, 0);
        else
            updateZeroGravityPitchAssistAxes(player, p, out, f);
        return;
    }
    maxZ = 0x1000;
    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    buttons = in->held;
    if (in->analog & 1) {
        x += in->axis[0];
        maxX = AXIS_ABS(x);
    } else {
        if (buttons & 0x800000)
            x += maxX;
        if (buttons & 0x1000000)
            x -= maxX;
    }
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (in->analog & 2) {
        z += in->axis[1];
        maxZ = AXIS_ABS(z);
    } else {
        if (buttons & 0x2000000)
            z -= maxZ;
        if (buttons & 0x4000000)
            z += maxZ;
    }
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    /* Decay an axis only when the requested magnitude has dropped. */
    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 220;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 220;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
        scaled = (p->z * 128) / 220;
        p->z = scaled;
    }
    if (AXIS_ABS(throttle) < AXIS_ABS(p->throttle)) {
        scaled = (p->throttle * 128) / 140;
        p->throttle = scaled;
    }

    smooth_axes(p, f, x, y, z, throttle);

    p->x += x >> 5;
    p->y += y >> 5;
    p->z += z >> 5;
    p->throttle += throttle >> 5;
    clamp_axes(p, maxX, maxY, maxZ);

    out->throttle = p->throttle;
    out->x = p->x;
    if (gameDisplayState->input.flags & 4) {
        out->y = p->z;
        out->z = p->y + (p->z >> 5);
        if (out->z > 0x1000)
            out->z = 0x1000;
        if (out->z < -0x1000)
            out->z = -0x1000;
        player = sceneObjectSlots[0];
        if (player->rotation.vz > 12)
            player->rotation.vz -= 12;
        if (player->rotation.vz < -12)
            player->rotation.vz += 12;
    } else {
        out->y = p->y;
        out->z = p->z;
    }
}

void updateBankAssistedFlightAxes(AxisInput *in, AxisState *p, AxisOutput *out, AxisFilter *f,
                   SceneObject *player, s32 *rates, PlayerFlightState *settings)
{
    SVECTOR *rot = &player->rotation;
    s32 x, y, throttle, maxX, maxY;
    s32 z, maxZ, dz;
    s32 rawZ, rawX, correction, amount, angleFactor, bank, limit;
    s32 dx;
    u32 buttons;
    s32 scaled;
#ifdef REGION_INTERNATIONAL
    enum { bankLimit = 0x820 };
#else
    enum { bankLimit = 0x800 };
#endif

    maxY = 0x1000;
    maxX = 0x1000;
    throttle = 0;
    z = 0;
    y = 0;
    x = 0;
    rawX = 0;
    rawZ = 0;
    buttons = in->held;
    if (in->analog & 2) {
        rawZ += in->axis[1];
    } else {
        if (buttons & 0x2000000)
            rawZ -= 0x1000;
        if (buttons & 0x4000000)
            rawZ += 0x1000;
    }
    if (in->analog & 1) {
        rawX += in->axis[0];
    } else {
        if (buttons & 0x800000)
            rawX += maxX;
        if (buttons & 0x1000000)
            rawX -= maxX;
    }

    dx = 0;
    dz = 0;
#ifdef REGION_INTERNATIONAL
    {
        s32 pitchWeight, weight, absBank, firstAmount, firstBank, firstLimit;

        /* International applies bank input and yaw twice, once before
         * leveling and once after it. Only the first contribution is damped. */
        weight = AXIS_ABS(rawZ);
        angleFactor = 0x1000;
        absBank = AXIS_ABS(rot->vz);
        pitchWeight = angleFactor - AXIS_ABS(rot->vx);
        firstBank = absBank;
        firstAmount = 0x400;

        if ((rot->vz > 0 && rawZ > 0) || (rot->vz < 0 && rawZ < 0)) {
            firstLimit = 0x1000;
            if (firstBank >= firstAmount)
                firstLimit = 0x1000 - ((firstBank - firstAmount) << 12) / (0x800 - firstAmount);
            if (firstLimit > 0x1000)
                firstLimit = 0x1000;
            if (firstLimit < 0)
                firstLimit = 0;
            firstAmount = rates[0];
        } else {
            firstLimit = 0x1000;
            firstAmount = rates[1];
        }
        dz += firstLimit * rawZ / 0x1000;
        firstLimit = angleSinTable[rot->vz & 0x3FFF] >> 2;
        if (firstLimit > 0x1000)
            firstLimit = 0x1000;
        if (firstLimit < -0x1000)
            firstLimit = -0x1000;
        /* Round the signed product toward zero before shifting. */
        firstLimit = firstLimit * firstAmount;
        if (firstLimit < 0)
            firstLimit += 0xFFF;
        firstLimit >>= 12;
        firstLimit = firstLimit * settings->controlAuthority / 0x1000;
        scaled = (u16)rot->vy + firstLimit;
        rot->vy = scaled;
        /* Level at the wider threshold and add to the first pass. */
        if (weight < 0xA00) {
            weight = 0xA00 - weight;
            dz += (-rot->vz * weight / 0xA00) * pitchWeight / 0x1000;
        }
        if (rot->vz > 0xA00)
            dz -= (absBank - 0xA00) * pitchWeight / 0x1000;
        if (rot->vz < -0xA00)
            dz += (absBank - 0xA00) * pitchWeight / 0x1000;
        dz = dz * (0x1000 - AXIS_ABS(rawX)) / 0x1000;
    }
#else
    /* Ease the bank back toward level with the stick near center. */
    amount = AXIS_ABS(rawZ);
    limit = AXIS_ABS(rot->vz);
    angleFactor = 0x1000 - AXIS_ABS(rot->vx);
    if (amount < 0x800) {
        amount = 0x800 - amount;
        dz = (-rot->vz * amount / 0x800) * angleFactor / 0x1000;
    }
    if (rot->vz > 0x800)
        dz -= (limit - 0x800) * angleFactor / 0x1000;
    if (rot->vz < -0x800)
        dz += (limit - 0x800) * angleFactor / 0x1000;
    dz = dz * (0x1000 - AXIS_ABS(rawX)) / 0x1000;
#endif

    /* The second pass in International has a slightly higher bank limit.
     * Keep the two passes separate to preserve register allocation. */
    angleFactor = AXIS_ABS(rot->vz);
    amount = 0x400;
    if ((rot->vz > 0 && rawZ > 0) || (rot->vz < 0 && rawZ < 0)) {
        limit = 0x1000;
        if (angleFactor >= amount)
            limit = 0x1000 - ((angleFactor - amount) << 12) / (bankLimit - amount);
        if (limit > 0x1000)
            limit = 0x1000;
        if (limit < 0)
            limit = 0;
        amount = rates[0];
    } else {
        limit = 0x1000;
        amount = rates[1];
    }
    dz += limit * rawZ / 0x1000;
    limit = angleSinTable[rot->vz & 0x3FFF] >> 2;
    if (limit > 0x1000)
        limit = 0x1000;
    if (limit < -0x1000)
        limit = -0x1000;
    /* Round the signed product toward zero before shifting. */
    limit = limit * amount;
    if (limit < 0)
        limit += 0xFFF;
    limit >>= 12;
    limit = limit * settings->controlAuthority / 0x1000;
    scaled = (u16)rot->vy + limit;
    rot->vy = scaled;

    /* Redistribute pitch input as the aircraft rolls. */
    scaled = rot->vz;
    bank = AXIS_ABS(scaled);
    amount = 0x1000;
    limit = 0x800;
    if (bank >= limit)
        amount = 0x1000 - ((bank - limit) << 12) / (0x1000 - limit);
    if (bank < 0x1000)
        dx += amount * rawX / 0x1000;
    else
        dx -= amount * rawX / 0x1000;
    amount = 0;
    if (bank >= limit)
        amount = ((bank - limit) << 12) / (0x1000 - limit);
    if (rot->vz < 0)
        correction = amount * AXIS_ABS(rawX) / 0x1000;
    else
        correction = -amount * AXIS_ABS(rawX) / 0x1000;
    amount = 0x1000 - AXIS_ABS(rot->vx);
    if (bank < 0x1000)
        dz += correction * amount / 0x1000;
    amount = AXIS_ABS(rot->vx) * AXIS_ABS(rawX) / 0x1000;
    limit = rates[1];
    if (bank > 0x1000)
        limit = -limit;
    limit = limit * settings->controlAuthority / 0x1000;
    limit = limit * amount / 0x1000;
    rot->vx += limit;
    x += dx;
    maxX = AXIS_ABS(x);
    z += dz;
    maxZ = AXIS_ABS(z);
    if (in->analog & 4) {
        y += in->axis[2];
        maxY = AXIS_ABS(y);
    } else {
        if (buttons & 0x20000000)
            y -= maxY;
        if (buttons & 0x40000000)
            y += maxY;
    }
    if (y > 0x1000)
        y = 0x1000;
    if (y < -0x1000)
        y = -0x1000;
    if (maxY > 0x1000)
        maxY = 0x1000;
    if (maxY < -0x1000)
        maxY = -0x1000;
    if (in->analog & 8) {
        throttle += in->axis[3];
    } else {
        if (buttons & 0x8000000)
            throttle += 0x1000;
        if (buttons & 0x10000000)
            throttle -= 0x1000;
    }

    if (AXIS_ABS(x) < AXIS_ABS(p->x)) {
        scaled = (p->x * 128) / 200;
        p->x = scaled;
    }
    if (AXIS_ABS(y) < AXIS_ABS(p->y)) {
        scaled = (p->y * 128) / 200;
        p->y = scaled;
    }
    if (AXIS_ABS(z) < AXIS_ABS(p->z)) {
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

#undef AXIS_ABS

void scaleOutputAxesBySpeed(int a0, short *a1)
{
    int m;
    int a, b, c;

    if (a0 <= 0x14FFF)
        m = a0 / 21;
    else
        m = 0x1000;

    a = a1[2];
    b = a1[3];
    c = a1[4];

    a = a * m / 4096;
    b = b * m / 4096;
    c = c * m / 4096;

    a1[2] = a;
    a1[3] = b;
    a1[4] = c;
}

void scaleFilteredAxesBySpeed(int n, s16 *p)
{
    int scale;
    int y, z, x;

    if (n <= 0x14FFF)
        scale = n / 21;
    else
        scale = 0x1000;

    y = p[1];
    z = p[2];
    x = p[0];

    y = y * scale / 4096;
    z = z * scale / 4096;
    x = x * scale / 4096;

    p[1] = y;
    p[2] = z;
    p[0] = x;
}

s32 computeWingedThrust(s32 x, s32 hi, s32 mid, s32 a3, s32 y, s32 p, s32 n)
{
    s32 u;

    if (x < 0) {
        x = 0;
    }
    if (x > hi) {
        x = hi;
    }
    if (x > mid) {
        mid = ((x - mid) << 12) / (hi - mid);
        mid = (mid >> 1) + 0x800;
    } else {
        mid = (x << 12) / mid;
        mid >>= 1;
    }
    if (mid > 0x1000) {
        mid = 0x1000;
    }
    if (mid < -0x1000) {
        mid = -0x1000;
    }
    u = ((a3 + 0x1000) >> 1) - mid;
    mid = (u > 0 ? p * u : n * u) / 4096;
    y >>= 12;
    if (y < -0xD626) {
        y = -0xD626;
    }
    return (mid * (0x1000 - y * 2867 / -54822)) / 4096;
}

s32 computeAircraftSpeedLimits(s32 y, s32 speed, s32 *lim, s32 *low, s32 *mid, s32 *high)
{
    s32 middle, product;
    s32 minY, lowAtMinY, highAtMinY, lowAtZero, highAtZero, maxAtZero, midAtZero;
    s32 height, sine, highRange, lower, slope, curve, linear;
    s32 upper, cap, quarter, offset, factor;

    minY = lim[11];
    lowAtMinY = lim[12];
    highAtMinY = lim[13];
    lowAtZero = lim[14];
    highAtZero = lim[15];
    maxAtZero = lim[16];
    midAtZero = lim[17];

    height = y >> 12;
    if (height > 0) {
        height = 0;
    }
    if (height < minY) {
        height = minY;
    }

    /* Only the lower test survives in the executable. The first height
       quotient then overwrites the speed register before any read. */
    if (speed < 0) {
        speed = 0;
    }
    if (speed > maxAtZero) {
        speed = maxAtZero;
    }

    /* Interpolate the upper limit from minY toward zero. */
    factor = (-((height - minY) << 14)) / minY;
    highRange = highAtZero - highAtMinY;
    lower = highRange * factor;
    upper = angleSinTable[((factor * 5) >> 3) & 0x3FFF] * (highRange >> 2);
    upper = ((lower >> 14) + highAtMinY) + (upper >> 13);

    /* The lower and middle limits interpolate in the opposite direction. */
    factor = (height * 0x4000) / minY;
    sine = angleSinTable[(factor >> 1) & 0x3FFF];
    slope = (lowAtMinY - lowAtZero) >> 2;
    curve = sine * slope;
    linear = slope * factor;
    slope = curve >> 14;
    lower = (linear >> 12) + lowAtZero - slope;
    cap = lower + (maxAtZero - lowAtZero);
    if (cap < upper) {
        upper = cap;
    }

    quarter = minY >> 2;
    offset = ((height - (minY - quarter)) * 0x1000) / quarter;
    middle = (lowAtMinY + highAtMinY) >> 1;
    middle -= midAtZero;
    product = (middle >> 2) * factor;
    middle = product >> 12;
    middle += midAtZero;

    *low = lower;
    *high = upper;
    *mid = middle;

    factor = 0x1000 - offset;
    if (factor > 0x1000) {
        factor = 0x1000;
    }
    if (factor < 0) {
        factor = 0;
    }
    return factor;
}

/* Fixed-coefficient counterpart of computeAircraftSpeedLimits. */
s32 computeObjectSpeedLimits(s32 y, s32 *low, s32 *mid, s32 *high)
{
    s32 minY, lowAtMinY, highAtMinY, lowAtZero, highAtZero, maxAtZero, midAtZero;
    s32 height, factor, highRange, lower, slope, curve, linear;
    s32 upper, cap, quarter, offset;

    minY = -50000;
    lowAtMinY = 0x3B000;
    highAtMinY = 0x52000;
    lowAtZero = 0xD000;
    highAtZero = 0x59000;
    maxAtZero = 0x57000;
    midAtZero = 0x1E000;

    height = y >> 12;
    if (height > 0) {
        height = 0;
    }
    if (height < minY) {
        height = minY;
    }

    factor = (-((height - minY) << 14)) / minY;
    highRange = highAtZero - highAtMinY;
    upper = highRange * factor;
    lower = angleSinTable[((factor * 5) >> 3) & 0x3FFF] * (highRange >> 2);
    lower >>= 13;
    upper = ((upper >> 14) + highAtMinY) + lower;

    factor = (height * 0x4000) / minY;
    slope = (lowAtMinY - lowAtZero) >> 2;
    curve = angleSinTable[(factor >> 1) & 0x3FFF] * slope;
    linear = slope * factor;
    lower = curve >> 14;
    lower = (linear >> 12) + lowAtZero - lower;
    cap = lower + (maxAtZero - lowAtZero);
    if (cap < upper) {
        upper = cap;
    }

    quarter = minY >> 2;
    offset = ((height - (minY - quarter)) * 0x1000) / quarter;
    *low = lower;
    *high = upper;
    *mid = (((((lowAtMinY + highAtMinY) >> 1) - midAtZero) >> 2) * factor >> 12) + midAtZero;

    factor = 0x1000 - offset;
    if (factor > 0x1000) {
        factor = 0x1000;
    }

    return factor;
}

/* The constant direction updateRelativeAimAngles rotates. Declared as an array so its
   address is formed the way retail forms it (as for a local initializer). */
extern SVECTOR targetForward[];

/* Aims a1 at where a0 faces: a0's rotation (transposed) times a1's own gives
   the matrix that turns the constant direction into a1's frame; the two
   angles of the result go to a1 + 0x38 and + 0x3A, and + 0x3C is cleared. */
void updateRelativeAimAngles(SceneObject *player, PlayerFlightState *st)
{
    MATRIX m1;
    MATRIX m2;
    VECTOR out;
    SVECTOR v;

    v = targetForward[0];
    buildTransposedYxzRotationQ12(&player->rotation, &m1);
    buildYxzRotationQ12(&st->referenceAngles, &m2);
    MulMatrix(&m1, &m2);
    gte_SetRotMatrix(&m1);
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    st->relativeAimPitch = angleAtan2(-out.vy, out.vz);
    st->relativeAimYaw = angleAtan2(out.vx, out.vz);
    st->relativeAimRoll = 0;
}

void playFlightPadEffect(int);

/* One step of winged flight for the player. The airspeed along the nose is
   capped at lim[15]; computeAircraftSpeedLimits gives the ground factor g
   and the air density terms. Lift follows speed, density and the relative aim pitch; below
   the stall figure lim[25] the controls fade (stall) and above it they gain
   authority (eff, ctl). Gravity is scaled by the lift left after pitch and
   bank, the nose is drawn toward the aim angles, the stick axes scaled by
   the rate limits feed the running turn rates (clamped, then decayed), and
   thrust from computeWingedThrust plus two drag terms change the velocity. */
void stepWingedFlight(SceneObject *player, AxisOutput *in, s32 *lim, PlayerFlightState *st)
{
    SVECTOR sv;
    VECTOR acc;
    SVECTOR v;
    MATRIX m;
    VECTOR out;
    SVECTOR sv2;
    VECTOR out2;
    MATRIX m2;
    union {
        VECTOR v;
        SVECTOR s;
    } w;
    union {
        MATRIX m;
        struct {
            SVECTOR in;
            VECTOR out;
        } r;
    } b;
    VECTOR o3;
    MATRIX m4;
    s32 low;
    s32 mid;
    s32 high;
    SVECTOR *aim;
    s32 speed;
    s32 g;
    s32 stall;
    s32 ctl;
    s32 ky;
    SVECTOR *rot;
    s32 grav;
    s32 cap;
    s32 k;
    s32 a;
    s32 q;
    s32 aoa;
    s32 l;
    s32 c;
    s32 slope;
    s32 gain;
    s32 nose;
    s32 scale;
    s32 bank;
    s32 lo;
    s32 hi;
    s32 ceil;
    s32 drag;
    s32 eff;
    s32 lift;
    s32 ang;
    s32 co;
    s32 si;
    s32 t;
    s32 top;
    s32 kx;
    s32 kz;
    s32 mx;
    s32 my;
    s32 mz;
    s32 rx;
    s32 ry;
    s32 rz;
    s32 px;
    s32 py;
    s32 pz;
    s32 rate;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 x;
    s32 y;
    s32 z;
    s32 damp;
    s32 thr;
    s32 power;
    s32 push;

    rot = &player->rotation;
    aim = (SVECTOR *)&st->relativeAimPitch;
    memset(&acc, 0, sizeof(acc));
    buildTransposedYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    v.vx = -player->velocity.vx >> 5;
    v.vy = -player->velocity.vy >> 5;
    v.vz = -player->velocity.vz >> 5;
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    speed = ABS(out.vz) << 5;
    if (lim[15] < speed) {
        scale = (lim[15] << 6) / speed;
        player->velocity.vx = player->velocity.vx * scale / 64;
        player->velocity.vy = player->velocity.vy * scale / 64;
        player->velocity.vz = player->velocity.vz * scale / 64;
        speed = lim[15];
    }
    stall = 0;
    g = computeAircraftSpeedLimits(player->position.vy, speed, lim, &low, &mid, &high);
    grav = -0x29D;
    cap = 0x1785;
    a = low;
    if (a < 0x1D000) {
        a = 0x1D000;
    }
    q = (speed << 11) / a;
    q <<= 1;
    aoa = aim->vx;
    if (aoa < 0) {
        l = lim[21];
        if (aoa < l) {
            aoa = l;
        }
        slope = lim[23] - 0x1000;
    } else {
        l = lim[22];
        if (l < aoa) {
            aoa = l;
        }
        slope = lim[24] - 0x1000;
    }
    c = slope * aoa / l + 0x1000;
    q = q * c / 4096;
    if (q + c > 0x2320 && q > 0x1800 && c > 0x1400) {
        st->flightEventFlags |= 0x1000;
    }
    if (q < lim[25]) {
        stall = 0x1000;
        eff = 0;
    } else {
        eff = (q - lim[25]) * lim[26] / 4096;
        if (eff > 0x1000) {
            eff = (eff - 0x1000) * lim[27] / 4096 + 0x1000;
        }
        if (lim[23] < eff) {
            eff = lim[23];
        }
        if (q - lim[25] < 0x100) {
            stall = 0x1000 - ((q - lim[25]) << 4);
        }
    }
    ctl = eff;
    if (ctl > 0x1000) {
        ctl = 0x1000;
    }
    lift = q;
    st->controlAuthority = ctl;
    if (lift > 0x1000) {
        lift = 0x1000;
    }
    nose = 0x1000;
    nose -= ABS(rot->vx);
    lift = nose * lift / 4096;
    ang = rot->vz & 0x3FFF;
    co = angleSinTable[ang + 0x1000];
    si = angleSinTable[ang];
    if (ABS(co) <= 0x400) {
        co = co < 0 ? -0x400 : 0x400;
    }
    bank = (si << 12) / co;
    bank = lift * ABS(bank) / 4096;
    top = q;
    if (cap < top) {
        top = cap;
    }
    if (top < bank) {
        lift = top;
    } else {
        lift = gteVectorLength(bank, lift, 0);
        if (top < lift) {
            lift = top;
        }
    }
    buildYxzRotationQ12(rot, &m2);
    gte_SetRotMatrix(&m2);
    if (g < 0x1000) {
        grav = grav * g / 4096;
    }
    grav = grav * lift / 4096;
    sv2.vx = 0;
    sv2.vy = grav;
    sv2.vz = 0;
    gte_ldv0(&sv2);
    gte_rtv0();
    gte_stlvnl(&out2);
    acc.vx += out2.vx;
    acc.vy += out2.vy;
    acc.vz += out2.vz;
    w.v.vy = (0x1000 - g) * 0x29D / 4096 + 0x29D;
    w.v.vx = 0;
    w.v.vz = 0;
    acc.vx += w.v.vx;
    acc.vy += w.v.vy;
    acc.vz += w.v.vz;
    mx = lim[5];
    my = lim[6];
    mz = lim[7];
    kx = lim[8];
    ky = lim[9];
    kz = lim[10];
    if (stall != 0) {
        kx += stall;
        kz += stall;
        if (kx > 0x1000) {
            kx = 0x1000;
        }
        if (kz > 0x1000) {
            kz = 0x1000;
        }
    }
    sv2.vx = 0;
    sv2.vy = 0;
    sv2.vz = rot->vz;
    buildYxzRotationQ12(&sv2, &m2);
    gte_SetRotMatrix(&m2);
    gte_ldv0(aim);
    gte_rtv0();
    gte_stlvnl(&out2);
    if (st->flightMode & 0xC108) {
        kx >>= 2;
    }
    rx = out2.vx * kx / 4096;
    ry = out2.vy * ky / 4096;
    rz = out2.vz * kz / 4096;
    if (rx < -mx) {
        rx = -mx;
    }
    if (mx < rx) {
        rx = mx;
    }
    if (ry < -my) {
        ry = -my;
    }
    if (my < ry) {
        ry = my;
    }
    if (rz < -mz) {
        rz = -mz;
    }
    if (mz < rz) {
        rz = mz;
    }
    if (~st->flightEventFlags & 2) {
        rot->vx += rx;
        rot->vy += ry;
        rot->vz += rz;
    }
    if (stall != 0) {
        if (~st->flightEventFlags & 1) {
            if ((~st->flightEventFlags & 0xA) == 0xA) {
                push = -(stall * 37) / 4096;
                if (-0x1000 - push < rot->vx) {
                    rot->vx += push;
                }
            }
        }
    }
    px = in->x;
    py = in->y;
    pz = in->z;
    if (px < 0) {
        rate = lim[1];
    } else {
        rate = lim[0];
    }
    {
#ifdef REGION_INTERNATIONAL
        s32 sum, dragLoss, rollWeight;
#endif
        s32 ca = 0xC78;
        s32 cb = 0x3200;
        s32 load = aim->vx * (speed >> 1);

        if (load < 0) {
            load += 0x1FFF;
        }
        load >>= 13;
        load = ABS(load);
        if (cb < load) {
            load = 0x3200;
        }
#ifdef REGION_INTERNATIONAL
        dragLoss = load * ca / cb;
        load = ABS(in->x);
        gain = (ca - dragLoss) * load / 4096;
        gain = rate * gain / 4096;
        rate += gain;

        /* Keep the roll input in gain for the PSX register allocation.
         * Only roll is normalized against the combined inputs here. */
        gain = in->z;
        gain = ABS(gain);
        sum = load + gain;
        if (sum == 0) {
            rollWeight = 0;
        } else {
            rollWeight = (gain << 12) / sum;
        }
        load *= 4;
        if (load > 4096)
            load = 4096;
        px = px * load / 4096;
        pz = pz * rollWeight / 4096;
#else
        gain = ca - load * ca / cb;
        load = in->x;
        ca = ABS(load);
        gain = gain * ca / 4096;
        gain = rate * gain / 4096;
        load = in->z;
        load = ABS(load);
        cb = ca + load;
        rate += gain;
        if (cb == 0) {
            ca = 0;
            load = ca;
        } else {
            ca = (ca << 12) / cb;
            load = (load << 12) / cb;
        }
        px = px * ca / 4096;
        pz = pz * load / 4096;
#endif
    }
    px = px * eff / 4096;
    pz = pz * eff / 4096;
    py = py * (0x1000 - stall) / 4096;
    dx = px * rate / 4096;
    dy = py * lim[2] / 4096;
    dz = pz * lim[3] / 4096;
    damp = lim[4];
    x = st->retainedPitchRate + dx * damp / 4096;
    y = st->retainedYawRate + dy * damp / 4096;
    z = st->retainedRollRate + dz * damp / 4096;
    x = x >= -rate ? (x > rate ? rate : x) : -rate;
    l = lim[2];
    y = y >= -l ? (l < y ? l : y) : -l;
    l = lim[3];
    z = z >= -l ? (l < z ? l : z) : -l;
    sv.vx = x;
    sv.vy = y;
    sv.vz = z;
    if (eff > 0x1000) {
        k = 0x1000 - lim[4];
    } else {
        k = 0x1000 - lim[4] * eff / 4096;
        if (k > 0xFFC) {
            k = 0xFFC;
        }
    }
    if (ABS(dx) < ABS(x)) {
        x = x * k / 4096;
        if (ABS(x) < ABS(dx)) {
            x = dx;
        }
    }
    if (ABS(dy) < ABS(y)) {
        y = y * k / 4096;
        if (ABS(y) < ABS(dy)) {
            y = dy;
        }
    }
    if (ABS(dz) < ABS(z)) {
        z = z * k / 4096;
        if (ABS(z) < ABS(dz)) {
            z = dz;
        }
    }
    if (g < 0x1000) {
        k = g;
        if (k < 0x80) {
            k = 0x80;
        }
        x = x * k / 4096;
        y = y * k / 4096;
        z = z * k / 4096;
    }
    st->retainedPitchRate = x;
    st->retainedYawRate = y;
    st->retainedRollRate = z;
    power = lim[18];
    if (st->flightMode & 8) {
        low = 0xA000;
        mid = 0x10000;
        high = 0x1A000;
        power >>= 1;
    } else if (st->flightMode & 0x100) {
        low = 0x8000;
        mid = 0x19A00;
        high = 0x37000;
    } else if (st->flightMode & 0xC000) {
        low = 0x1000;
        mid = 0xF000;
        high = 0x3C000;
        power >>= 1;
    }
    if (low < 0) {
        low = 0;
    }
    if (in->throttle >= 0 && ctl >= 0x1000) {
        thr = in->throttle + (ABS(aim->vx) << 2);
        if (thr < -0x1000) {
            thr = -0x1000;
        }
        if (thr > 0x1000) {
            thr = 0x1000;
        }
    } else {
        thr = in->throttle;
    }
    t = computeWingedThrust(speed, high, mid, thr, player->position.vy, power, power);
    t = t >= -0x2000 ? (t > 0x2000 ? 0x2000 : t) : -0x2000;
    lo = lim[20];
    ceil = angleSinTable[rot->vx & 0x3FFF] >> 2;
    ceil = 0x1000 - ceil;
    hi = lim[19];
    if (rot->vx > 0) {
        ceil = (hi - lo) * ceil / 4096;
        ceil += lo;
    } else {
        ceil = hi;
    }
    if (ceil < t) {
        t = ceil;
    }
    if (t < -ceil) {
        t = -ceil;
    }
    t = t * ctl / 4096;
    w.s.vx = 0;
    w.s.vy = 0;
    w.s.vz = t;
    buildYxzRotationQ12(rot, &b.m);
    gte_SetRotMatrix(&b.m);
    gte_ldv0(&w.s);
    gte_rtv0();
    gte_stlvnl(&o3);
    if (o3.vy < 0 && g < 0x1000) {
        o3.vy = o3.vy * g / 4096;
    }
    acc.vx += o3.vx;
    acc.vy += o3.vy;
    acc.vz += o3.vz;
    st->speed = speed;
    drag = lim[28];
    drag = (drag << 12) / 4096;
    w.v.vx = -player->velocity.vx * drag / 4096;
    w.v.vy = -player->velocity.vy * drag / 4096;
    w.v.vz = -player->velocity.vz * drag / 4096;
    buildYxzRotationQ12(rot, &m4);
    gte_SetRotMatrix(&m4);
    b.r.in.vz = gteVectorLength(w.v.vx >> 1, w.v.vy >> 1, w.v.vz >> 1);
    b.r.in.vx = 0;
    b.r.in.vy = 0;
    gte_ldv0(&b.r.in);
    gte_rtv0();
    gte_stlvnl(&b.r.out);
    b.r.out.vx <<= 1;
    b.r.out.vy <<= 1;
    b.r.out.vz <<= 1;
    if (g < 0x1000 && b.r.out.vy < 0) {
        b.r.out.vy = b.r.out.vy * g / 4096;
    }
    acc.vx += b.r.out.vx;
    acc.vy += b.r.out.vy;
    acc.vz += b.r.out.vz;
    if (g < 0x1000 && w.v.vy < 0) {
        w.v.vy = w.v.vy * g / 4096;
    }
    acc.vx += w.v.vx;
    acc.vy += w.v.vy;
    acc.vz += w.v.vz;
    player->velocity.vx += acc.vx;
    player->velocity.vy += acc.vy;
    player->velocity.vz += acc.vz;
    vectorToPitchYaw(&player->velocity, (SVECTOR *)((char *)st + 0x40));
    player->orientationDelta.vx = sv.vx;
    player->orientationDelta.vy = sv.vy;
    player->orientationDelta.vz = sv.vz;
    applyOrientationDelta(&player->rotation, &player->orientationDelta);
    updateRelativeAimAngles(player, st);
    playFlightPadEffect(0x1000 - ctl);
}

/* One step of flight control. The three stick axes scaled by their rate
   limits are added to the running turn rates, which are clamped, applied to
   the orientation and then decayed by 0xF7F/0x1000 (never below the input
   itself). The throttle gives a thrust along the nose, cut when it would
   push past the speed range; with a drag of 1/256 it changes the velocity,
   which is clamped per axis to 0xB4000. */
void stepZeroGravityFlight(SceneObject *body, AxisOutput *in, FlightLimits *lim, PlayerFlightState *st)
{
    SVECTOR sv;
    VECTOR acc;
    SVECTOR v;
    MATRIX m;
    VECTOR out;
    SVECTOR sv2;
    MATRIX m2;
    VECTOR out2;
    VECTOR drag;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 x;
    s32 y;
    s32 z;
    s32 l;
    s32 speed;
    s32 thrust;
    s32 fwd;
    s32 k;
    SVECTOR *rot;

    rot = &body->rotation;
    memset(&acc, 0, sizeof(acc));
    dx = in->x;
    dy = in->y;
    dz = in->z;
    k = 0xF7F;
    l = lim->pitchRate;
    dx = dx * l / 4096;
    dy = dy * lim->yawRate / 4096;
    dz = dz * lim->rollRate / 4096;
    x = st->retainedPitchRate + dx;
    y = st->retainedYawRate + dy;
    z = st->retainedRollRate + dz;
    x = x >= -l ? (l < x ? l : x) : -l;
    l = lim->yawRate;
    y = y >= -l ? (l < y ? l : y) : -l;
    l = lim->rollRate;
    if (z < -l) {
        z = -l;
    } else if (z > l) {
        z = l;
    }
    sv.vx = x;
    sv.vy = y;
    sv.vz = z;
    if (ABS(dx) < ABS(x)) {
        x = x * k / 4096;
        if (ABS(x) < ABS(dx)) {
            x = dx;
        }
    }
    if (ABS(dy) < ABS(y)) {
        y = y * k / 4096;
        if (ABS(y) < ABS(dy)) {
            y = dy;
        }
    }
    if (ABS(dz) < ABS(z)) {
        z = z * k / 4096;
        if (ABS(z) < ABS(dz)) {
            z = dz;
        }
    }
    st->retainedPitchRate = x;
    st->retainedYawRate = y;
    st->retainedRollRate = z;
    body->orientationDelta.vx = sv.vx;
    body->orientationDelta.vy = sv.vy;
    body->orientationDelta.vz = sv.vz;
    applyOrientationDelta(&body->rotation, &body->orientationDelta);
    speed = gteVectorLength(-body->velocity.vx >> 6, -body->velocity.vy >> 6, -body->velocity.vz >> 6) << 6;
    buildTransposedYxzRotationQ12(rot, &m);
    gte_SetRotMatrix(&m);
    v.vx = body->velocity.vx >> 6;
    v.vy = body->velocity.vy >> 6;
    v.vz = body->velocity.vz >> 6;
    gte_ldv0(&v);
    gte_rtv0();
    gte_stlvnl(&out);
    thrust = lim->thrust;
    thrust = in->throttle * thrust >> 12;
    fwd = out.vz << 6;
    if (fwd < 0 && thrust < 0) {
        thrust = 0;
    }
    if (fwd > lim->maxSpeed && thrust > 0) {
        thrust = 0;
    }
    sv2.vx = 0;
    sv2.vy = 0;
    sv2.vz = thrust;
    buildYxzRotationQ12(rot, &m2);
    gte_SetRotMatrix(&m2);
    gte_ldv0(&sv2);
    gte_rtv0();
    gte_stlvnl(&out2);
    acc.vx += out2.vx;
    acc.vy += out2.vy;
    acc.vz += out2.vz;
    drag.vx = -body->velocity.vx >> 8;
    drag.vy = -body->velocity.vy >> 8;
    drag.vz = -body->velocity.vz >> 8;
    acc.vx += drag.vx;
    acc.vy += drag.vy;
    acc.vz += drag.vz;
    body->velocity.vx += acc.vx;
    body->velocity.vy += acc.vy;
    body->velocity.vz += acc.vz;
    if (body->velocity.vx > 0xB4000) {
        body->velocity.vx = 0xB4000;
    }
    if (body->velocity.vx < -0xB4000) {
        body->velocity.vx = -0xB4000;
    }
    if (body->velocity.vy > 0xB4000) {
        body->velocity.vy = 0xB4000;
    }
    if (body->velocity.vy < -0xB4000) {
        body->velocity.vy = -0xB4000;
    }
    if (body->velocity.vz > 0xB4000) {
        body->velocity.vz = 0xB4000;
    }
    if (body->velocity.vz < -0xB4000) {
        body->velocity.vz = -0xB4000;
    }
    st->speed = speed;
    vectorToPitchYaw(&body->velocity, &st->referenceAngles);
    updateRelativeAimAngles(body, st);
    st->controlAuthority = 0x1000;
}

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PlayerFlightState, referenceAngles) == 0x40, "reference angles");
_Static_assert(__builtin_offsetof(SceneObject, orientationDelta) == 0x30, "turn delta");
_Static_assert(__builtin_offsetof(SceneObject, motionAndHitFlags) == 0x54, "orientation requests");
#endif

/* Applies an object's pending orientation requests (the bits of the word at
   +0x54, cleared afterwards except the top byte) when both of bits 14 and 15
   of its first word are set: angle and vector updates from its own rotation
   or from ref's, and last the aim of updateRelativeAimAngles, here inline. */
void applyPlayerOrientationRequests(SceneObject *obj, PlayerFlightState *ref)
{
    MATRIX m1;
    MATRIX m2;
    VECTOR out;
    SVECTOR v;

    if ((~obj->flags & 0xC000) != 0) {
        return;
    }
    if (obj->motionAndHitFlags & 0x400000) {
        applyOrientationDelta(&obj->rotation, &obj->orientationDelta);
    }
    if (obj->motionAndHitFlags & 0x100000) {
        applyOrientationDelta(&ref->referenceAngles, &obj->orientationDelta);
        if (obj->motionAndHitFlags & 0x100000) {
            composeOrientationDelta(&obj->rotation, &obj->orientationDelta, &ref->referenceAngles);
        }
    }
    if (obj->motionAndHitFlags & 0x20000) {
        rotateVectorByAngles(&obj->localVelocity, &obj->rotation, &obj->velocity);
    }
    if (obj->motionAndHitFlags & 0x10000) {
        rotateVectorByAngles(&obj->localVelocity, &ref->referenceAngles, &obj->velocity);
    }
    if (obj->motionAndHitFlags & 0xF80000) {
        v = targetForward[0];
        buildTransposedYxzRotationQ12(&obj->rotation, &m1);
        buildYxzRotationQ12(&ref->referenceAngles, &m2);
        MulMatrix(&m1, &m2);
        gte_SetRotMatrix(&m1);
        gte_ldv0(&v);
        gte_rtv0();
        gte_stlvnl(&out);
        ref->relativeAimPitch = angleAtan2(-out.vy, out.vz);
        ref->relativeAimYaw = angleAtan2(out.vx, out.vz);
        ref->relativeAimRoll = 0;
    }
    obj->motionAndHitFlags &= 0xFF000000;
}

void advancePlayerPosition(void *arg)
{
    PlayerMotionView *a = (PlayerMotionView *)arg;

    if (a->motionAndHitFlags < 0)
    {
        a->positionX += a->velocityX;
        a->positionY += a->velocityY;
        a->positionZ += a->velocityZ;
    }
}

int castSegmentAgainstObject(VECTOR *, VECTOR *, CastObjectView *, VECTOR *, u_long *);

void checkPlayerObjectContacts(SceneObject *obj, PlayerFlightState *state)
{
    s32 dx, dy, dz;
    s32 span, absX;
    s32 motion, motionSq, cx, cy, cz;
    s32 i;
    SceneObject *other;
    s32 offX, offY, offZ, radius;

    dx = obj->velocity.vx;
    dy = obj->velocity.vy;
    dz = obj->velocity.vz;
    i = (__builtin_abs(dx) + __builtin_abs(dy) + __builtin_abs(dz)) >> 12;
    motionSq = (i * i) / 9;
    motion = i;
    cx = (obj->position.vx + dx) >> 12;
    cy = (obj->position.vy + dy) >> 12;
    cz = (obj->position.vz + dz) >> 12;

    for (i = 0; i < 0x40; i++) {
        other = sceneObjectSlots[i];
        if ((other->flags & 0x4400) != 0x4400)
            continue;
        radius = other->playerContactRadius;
        span = radius * 3;
        offX = (other->position.vx >> 12) - cx;
        offY = (other->position.vy >> 12) - cy;
        offZ = (other->position.vz >> 12) - cz;
        absX = __builtin_abs(offX);
        if (span + motion < absX + __builtin_abs(offY) + __builtin_abs(offZ))
            continue;
        if (offX * offX + offY * offY + offZ * offZ > radius * radius + motionSq)
            continue;
        if ((other->flags & 0x1020) == 0x1020 && (~other->modelFlags & 2)) {
            if (castSegmentAgainstObject(&obj->position, &obj->velocity, (CastObjectView *)other,
                              &state->contact, (u_long *)0x1F800000) > 0x7FFFFFFE)
                continue;
            state->surface = hitSurface;
            state->flightEventFlags |= 0x20;
        } else {
            state->flightEventFlags |= 0x20;
            state->contact.vx = obj->position.vx;
            state->contact.vy = obj->position.vy;
            state->contact.vz = obj->position.vz;
            state->surface = 0;
        }
    }
}

void resolvePlayerTerrainContact(SceneObject *obj, PlayerFlightState *p)
{
    VECTOR next, other;
    s32 side = 0;
    s32 surface = 0;
    s32 x, y, z;
    WorldBounds *bounds;
    s32 limit, paddedY;
    s32 px, py, pz;
    s32 x0, z0, x1, z1;
    s32 start, end, index, height, hit;
    StageTerrain *map;
    u16 *tiles;
    TerrainCell *cell;
    const SVECTOR *normal;

    px = obj->position.vx;
    py = obj->position.vy;
    pz = obj->position.vz;
    x = obj->velocity.vx + px;
    y = obj->velocity.vy + py;
    z = obj->velocity.vz + pz;
    bounds = &stageScene->bounds;
    if (x < bounds->minX + 0x84) {
        surface = 4;
        side = 1;
        x = bounds->minX + 0x84;
    }
    if (x > bounds->maxX - 0x84) {
        surface = 4;
        side = 2;
        x = bounds->maxX - 0x84;
    }
    if (y < bounds->minY + 0x84) {
        surface = 3;
        side = 3;
        y = bounds->minY + 0x84;
    }
    if (y > bounds->maxY - 0x84) {
        surface = 1;
        side = 4;
        y = bounds->maxY - 0x84;
    }
    if (z < bounds->minZ + 0x84) {
        surface = 4;
        side = 5;
        z = bounds->minZ + 0x84;
    }
    if (z > bounds->maxZ - 0x84) {
        surface = 4;
        side = 6;
        z = bounds->maxZ - 0x84;
    }
    if (side) {
        normal = terrainContactNormals;
        obj->position.vx = x;
        obj->position.vy = y;
        obj->position.vz = z;
        p->normal.vx = normal[side].vx;
        p->normal.vy = normal[side].vy;
        p->normal.vz = normal[side].vz;
        hitSurface = surface;
        p->surface = surface;
        p->flightEventFlags |= 2;
    }

    if (obj->position.vy < -0xBB8000)
        return;
    map = &stageScene->terrain;
    tiles = map->tileMap;
    next.vx = obj->position.vx + obj->velocity.vx;
    next.vy = obj->position.vy + obj->velocity.vy;
    next.vz = obj->position.vz + obj->velocity.vz;
    x1 = (next.vx >> 23) + 0x80;
    z1 = (next.vz >> 23) + 0x80;
    x0 = (obj->position.vx >> 23) + 0x80;
    z0 = (obj->position.vz >> 23) + 0x80;
    /* Out-of-range coordinates wrap within the eight tiles at each edge. */
    if (x0 < 0) x0 &= 7;
    if (z0 < 0) z0 &= 7;
    if (x1 < 0) x1 &= 7;
    if (z1 < 0) z1 &= 7;
    if (x0 >= 0x100) x0 = (x0 & 7) + 0xF8;
    if (z0 >= 0x100) z0 = (z0 & 7) + 0xF8;
    if (x1 >= 0x100) x1 = (x1 & 7) + 0xF8;
    if (z1 >= 0x100) z1 = (z1 & 7) + 0xF8;
    start = x0 + (z0 << 8);
    end = x1 + (z1 << 8);
    index = tiles[start] & 0x1FF;
    if (!index)
        return;
    cell = map->cellModels[index];
    paddedY = (obj->position.vy >> 12) + 0x84;
    limit = cell->collisionThresholdY;
    height = next.vy >> 12;
    if (paddedY < limit && height + 0x84 < limit && start == end)
        return;

    if (start == end)
        hit = castTerrainAtStart((s32 *)&obj->position, (s32 *)&next, (s32 *)&p->contact, 0x1F800000);
    else
        hit = castTerrainAcrossCells(&obj->position, &next, &p->contact, 0x1F800000);
    if (hit <= 0x7FFFFFFE) {
        p->normal.vx = hitNormal[0];
        p->normal.vy = hitNormal[1];
        p->normal.vz = hitNormal[2];
        p->surface = hitSurface;
        p->flightEventFlags |= 1;
    }

    /* Probe vertically in the direction of motion. */
    if (cell->collisionThresholdY < height + 0x63) {
        next.vx = obj->position.vx;
        next.vy = obj->position.vy + obj->velocity.vy + 0x44000;
        next.vz = obj->position.vz;
        other.vx = obj->position.vx;
        other.vy = obj->position.vy + obj->velocity.vy - 0x44000;
        other.vz = obj->position.vz;
        if (obj->velocity.vy > 0)
            hit = castTerrainAtStart((s32 *)&other, (s32 *)&next, (s32 *)&p->contact, 0x1F800000);
        else
            hit = castTerrainAtStart((s32 *)&next, (s32 *)&other, (s32 *)&p->contact, 0x1F800000);
        if (hit <= 0x7FFFFFFE) {
            p->normal.vx = hitNormal[0];
            p->normal.vy = hitNormal[1];
            p->normal.vz = hitNormal[2];
            p->surface = hitSurface;
            p->flightEventFlags |= 2;
            if (obj->velocity.vy > 0)
                obj->position.vy = p->contact.vy - 0x42000;
            else
                obj->position.vy = p->contact.vy + 0x42000;
        }
    }
    if (cell->fallbackLimitY < height - 60) {
        obj->position.vy = (cell->fallbackLimitY - 60) << 12;
        p->normal.vx = 0;
        p->normal.vy = -0x1000;
        p->normal.vz = 0;
        p->flightEventFlags |= 4;
        p->contact.vx = obj->position.vx;
        p->contact.vy = obj->position.vy;
        p->contact.vz = obj->position.vz;
        p->surface = 0;
    }
}

s32 probeGroundHeight(V3_800711FC *a0, s16 *a1, s32 *a2) {
    s32 x, z;
    u16 *tab;
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 r;
    s32 lim;
    u16 *p;

    x = (a0->x >> 23) + 0x80;
    z = (a0->z >> 23) + 0x80;
    tab = stageScene->terrain.tileMap;
    if (x < 0) x &= 7;
    if (z < 0) z &= 7;
    if (x >= 0x100) x = (x & 7) + 0xF8;
    if (z >= 0x100) z = (z & 7) + 0xF8;
    if ((tab[x + (z << 8)] & 0x1FF) == 0) {
        if (a1) {
            a1[0] = 0;
            a1[1] = -0x1000;
            a1[2] = 0;
        }
        if (a2) {
            *a2 = 1;
        }
        return 0;
    }
    lim = 0xFF448000;
    if (lim < a0->y) lim = a0->y;
    buf0[0] = a0->x;
    buf0[1] = lim;
    buf0[2] = a0->z;
    buf1[0] = a0->x;
    buf1[1] = 0;
    buf1[2] = a0->z;
    r = castTerrainAtStart(buf0, buf1, buf2, 0x1F800000);
    if (r <= 0x7FFFFFFE) {
        if (a1) {
            p = hitNormal;
            a1[0] = p[0];
            a1[1] = p[1];
            a1[2] = p[2];
        }
        if (a2) {
            *a2 = hitSurface;
        }
        return buf2[1];
    }
    if (a1) {
        a1[0] = 0;
        a1[1] = -0x1000;
        a1[2] = 0;
    }
    if (a2) {
        *a2 = 0;
    }
    return 0;
}

void queuePlayerGunParticle(s32 particleKind)
{
    MATRIX m;
    SceneObject *obj = sceneObjectSlots[0];
    SVECTOR *v = &displayScene->secondary.effects->gunParticleOffset;

    buildYxzRotationQ12(&obj->rotation, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(v);
    gte_rtv0();
    gte_stlvnl(&rotatedPose.position);
    rotatedPose.position.vx <<= 4;
    rotatedPose.position.vy <<= 4;
    rotatedPose.position.vz <<= 4;
    rotatedPose.position.vx += obj->position.vx;
    rotatedPose.position.vy += obj->position.vy;
    rotatedPose.position.vz += obj->position.vz;
    rotatedPose.rotation.vx = obj->rotation.vx;
    rotatedPose.rotation.vy = obj->rotation.vy;
    rotatedPose.rotation.vz = obj->rotation.vz;
    queueParticleKind(obj->flags, &rotatedPose, &obj->velocity, particleKind);
}

void playGunFirePadEffect(int);
void recordAndStartGunEffect(s32);

void fireGun1(void)
{
    PlayerFlightState *p = playerFlightState;

    if (p->gunCooldown == 0) {
        p->flightEventFlags |= 0x2000;
        queuePlayerGunParticle(0);
        playGameSample(0x11);
        playGunFirePadEffect(1);
        recordAndStartGunEffect(0x20000);
        playerFlightState->gunCooldown = 2;
    }
}

void fireGun2(void)
{
    PlayerFlightState *p = playerFlightState;

    if (p->gunCooldown == 0) {
        p->flightEventFlags |= 0x2000;
        queuePlayerGunParticle(1);
        playGameSample(0x12);
        playGunFirePadEffect(2);
        recordAndStartGunEffect(0x30001);
        playerFlightState->gunCooldown = 3;
    }
}

void fireGun3(void)
{
    PlayerFlightState *p = playerFlightState;

    if (p->gunCooldown == 0) {
        p->flightEventFlags |= 0x2000;
        queuePlayerGunParticle(2);
        playGameSample(0x13);
        playGunFirePadEffect(3);
        recordAndStartGunEffect(0x30002);
        playerFlightState->gunCooldown = 6;
    }
}

void fireGun4(void)
{
    PlayerFlightState *p = playerFlightState;

    if (p->gunCooldown == 0) {
        p->flightEventFlags |= 0x2000;
        queuePlayerGunParticle(3);
        playGameSample(0x14);
        playGunFirePadEffect(4);
        recordAndStartGunEffect(0x40003);
        playerFlightState->gunCooldown = 2;
    }
}

void fireGun5(void)
{
    PlayerFlightState *p = playerFlightState;
    int v = p->gunCooldown;

    if (v) {
        if (v >= 17 && (~v & 1))
            queuePlayerGunParticle(4);
    } else {
        p->flightEventFlags |= 0x2000;
        recordAndStartGunEffect(0x100005);
        queuePlayerGunParticle(4);
        playerFlightState->gunCooldown = 32;
        playGameSample(0x15);
        playGunFirePadEffect(5);
    }
}

void fireGun6(void)
{
    PlayerFlightState *p = playerFlightState;

    if (p->gunCooldown == 0) {
        p->flightEventFlags |= 0x2000;
        queuePlayerGunParticle(5);
        playGameSample(0x15);
        playGunFirePadEffect(6);
        recordAndStartGunEffect(0x40004);
        playerFlightState->gunCooldown = 3;
    }
}

void buildPlayerWeaponLaunchPose(SceneObject *player, ObjectPose *launchPose)
{
    MATRIX m;
    SVECTOR *v = &displayScene->secondary.effects->weaponLaunchOffsets[playerFlightOutput->weaponAmmo & 1];

    buildYxzRotationQ12(&player->rotation, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(v);
    gte_rtv0();
    gte_stlvnl(&launchPose->position);
    launchPose->position.vx <<= 4;
    launchPose->position.vy <<= 4;
    launchPose->position.vz <<= 4;
    launchPose->position.vx += player->position.vx;
    launchPose->position.vy += player->position.vy;
    launchPose->position.vz += player->position.vz;
    launchPose->rotation.vx = player->rotation.vx;
    launchPose->rotation.vy = player->rotation.vy;
    launchPose->rotation.vz = player->rotation.vz;
}

int countFreeAndArmFirstWeaponSlot(char *p, int n, char c)
{
    int i;
    int count;

    count = 0;
    for (i = 0; i < n; i++, p++)
    {
        if (*p == 0)
        {
            *p = c;
            c = 0;
            count++;
        }
    }
    return count;
}

void tickPlayerWeaponTimers(void)
{
    int i;

    for (i = 0; i < 12; i++) {
        if (playerFlightState->primaryWeaponTimers[i]) {
            playerFlightState->primaryWeaponTimers[i]--;
        }
    }
    for (i = 0; i < 12; i++) {
        if (playerFlightState->alternateWeaponTimers[i]) {
            playerFlightState->alternateWeaponTimers[i]--;
        }
    }
}

extern void playWeaponLaunchPadEffect(int);

void fireStandardPlayerMissile(char *a0)
{
    SceneObject *r;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0)
        return;
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0x96) == 0)
        return;

    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;

    r = *sceneObjectSlots;
    playGameSample(0xE);
    playWeaponLaunchPadEffect(1);
    buildPlayerWeaponLaunchPose(r, &buf);
    spawnPresetMissile(r->flags, &buf, &r->velocity, playerFlightOutput->lockedTargetSlot, 0x10102);
}

void firePlayerMissileWithParticleTrail(char *a0)
{
    SceneObject *r;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0)
        return;
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0x96) == 0)
        return;

    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;

    r = *sceneObjectSlots;
    playGameSample(0x1A);
    playWeaponLaunchPadEffect(10);
    buildPlayerWeaponLaunchPose(r, &buf);
    spawnPresetMissile(r->flags, &buf, &r->velocity, playerFlightOutput->lockedTargetSlot, 0x7010102);
}

void firePlayerQuickLaunchMissile(char *a0)
{
    ObjectPose buf;
    SceneObject *q;

    if (playerFlightOutput->weaponAmmo != 0) {
        if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0x4B) != 0) {
            playerFlightState->flightEventFlags |= 0x4000;
            playerFlightOutput->weaponAmmo--;
            q = *sceneObjectSlots;
            playGameSample(0xE);
            playWeaponLaunchPadEffect(2);
            buildPlayerWeaponLaunchPose(q, &buf);
            spawnQuickLaunchMissile(q->flags, &buf, &q->velocity, playerFlightOutput->lockedTargetSlot);
        }
    }
}

void firePlayerTerrainGuidedMissile(char *a0)
{
    SceneObject *s0;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0)
        return;
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0x96) == 0)
        return;
    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;
    s0 = *sceneObjectSlots;
    playGameSample(0x10);
    playWeaponLaunchPadEffect(3);
    buildPlayerWeaponLaunchPose(s0, &buf);
    spawnTerrainGuidedMissile(s0->flags, &buf, &s0->velocity, playerFlightOutput->lockedTargetSlot);
}

void firePlayerSplittingMissile(char *arg)
{
    ObjectPose buf;
    SceneObject *s0;

    if (playerFlightOutput->weaponAmmo != 0) {
        if (countFreeAndArmFirstWeaponSlot(arg, playerFlightOutput->weaponSlotCount, 0xFA) != 0) {
            playerFlightState->flightEventFlags |= 0x4000;
            playerFlightOutput->weaponAmmo--;
            s0 = *sceneObjectSlots;
            playGameSample(0xE);
            playWeaponLaunchPadEffect(4);
            buildPlayerWeaponLaunchPose(s0, &buf);
            spawnSplittingMissile(s0->flags, &buf, &s0->velocity, playerFlightOutput->lockedTargetSlot);
        }
    }
}

void firePlayerBoostedAreaProjectile(char *a0)
{
    SceneObject *s;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0) {
        return;
    }
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0xB4) == 0) {
        return;
    }
    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;
    s = *sceneObjectSlots;
    playGameSample(0x10);
    playWeaponLaunchPadEffect(5);
    buildPlayerWeaponLaunchPose(s, &buf);
    spawnBoostedAreaProjectile(s->flags, &buf, &s->velocity, playerFlightOutput->lockedTargetSlot);
}

void firePlayerWideAreaProjectileWithTrail(char *a0)
{
    SceneObject *s;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0) {
        return;
    }
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0xB4) == 0) {
        return;
    }
    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;
    s = *sceneObjectSlots;
    playGameSample(0xF);
    playWeaponLaunchPadEffect(6);
    buildPlayerWeaponLaunchPose(s, &buf);
    spawnWideAreaProjectileWithTrail(s->flags, &buf, &s->velocity, playerFlightOutput->lockedTargetSlot);
}

extern void recordAndStartTerrainStrikeEffect(void *, void *);

void firePlayerDelayedTargetStrike(char *a0)
{
    PlayerFlightOutput *a1;
    SceneObject *s0;
    SceneObject *p;

    a1 = playerFlightOutput;
    if (a1->weaponAmmo != 0 && a1->lockedTargetSlot != -1) {
        if (countFreeAndArmFirstWeaponSlot(a0, a1->weaponSlotCount, 0xB4) != 0) {
            playerFlightState->flightEventFlags |= 0x4000;
            a1 = playerFlightOutput;
            a1->weaponAmmo--;
            s0 = *sceneObjectSlots;
            playGameSample(0x19);
            playWeaponLaunchPadEffect(7);
            spawnDelayedTargetStrike(s0->flags, &s0->position, &s0->velocity, playerFlightOutput->lockedTargetSlot);
            p = sceneObjectSlots[playerFlightOutput->lockedTargetSlot & 0x3F];
            recordAndStartTerrainStrikeEffect(&p->position, &p->velocity);
        }
    }
}

void firePlayerUnguidedProjectile(char *a0)
{
    SceneObject *s;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0) {
        return;
    }
    if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0x5A) == 0) {
        return;
    }
    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;
    s = *sceneObjectSlots;
    playGameSample(0xE);
    playWeaponLaunchPadEffect(8);
    buildPlayerWeaponLaunchPose(s, &buf);
    spawnUnguidedProjectile(s->flags, &buf, &s->velocity, playerFlightOutput->lockedTargetSlot);
}

void firePlayerBallisticAreaProjectile(char *weaponSlots)
{
    SceneObject *s0;
    ObjectPose buf;

    if (playerFlightOutput->weaponAmmo == 0)
        return;
    if (countFreeAndArmFirstWeaponSlot(weaponSlots, playerFlightOutput->weaponSlotCount, 0xB4) == 0)
        return;
    playerFlightState->flightEventFlags |= 0x4000;
    playerFlightOutput->weaponAmmo--;
    s0 = *sceneObjectSlots;
    playGameSample(0x10);
    playWeaponLaunchPadEffect(9);
    buildPlayerWeaponLaunchPose(s0, &buf);
    spawnBallisticAreaProjectile(s0->flags, &buf, &s0->velocity, playerFlightOutput->lockedTargetSlot);
}

void firePlayerQuickTargetStrike(char *a0)
{
    SceneObject *s0;
    if (playerFlightOutput->weaponAmmo) {
        if (countFreeAndArmFirstWeaponSlot(a0, playerFlightOutput->weaponSlotCount, 0xB4)) {
            playerFlightState->flightEventFlags |= 0x4000;
            playerFlightOutput->weaponAmmo--;
            s0 = *sceneObjectSlots;
#ifdef REGION_EUR
            playGameSample(0x5E);
#else
            playGameSample(0x58);
#endif
            spawnQuickTargetStrike(s0->flags, &s0->position, &s0->velocity, playerFlightOutput->lockedTargetSlot);
        }
    }
}

void firePlayerGun(int index)
{
    void (*f)(void) = gunHandlers[index];

    if (f != 0)
    {
        f();
    }
}

void firePlayerWeapon(int idx, char *timers)
{
    void (*fn)(char *) = weaponHandlers[idx];
    if (fn != 0) {
        fn(timers);
    }
}

void updatePlayerFlightAudio(void)
{
    PlayerFlightState *p = playerFlightState;
    AxisOutput *out = flightAxisOutput;

    flightAudio.groundClearance = playerFlightOutput->groundClearance;
    flightAudio.speed = p->speed;
    flightAudio.throttle = out->throttle;
    flightAudio.retainedPitchRate = p->retainedPitchRate;
    flightAudio.retainedRollRate = p->retainedRollRate;
    updateEngineVoices(&flightAudio);
}

void playFlightPadEffect(int);
void playGunHitPadEffect(void);
void playWeaponHitPadEffect(void);
s32 getPlayerGunOverride(void);
s32 getPlayerWeaponOverride(void);
void applyPlayerOrientationRequests(SceneObject *, PlayerFlightState *);

void updatePlayerDamageContactAndWeapons(s32 flags)
{
    SceneObject *obj = sceneObjectSlots[0];
    AircraftSpec *spec = playerFlightOutput->aircraftSpec;
    s32 damage, ground, capacity, selection;
    s32 gun, weapon, alt;
    u8 *timers;

    if (flags & 1) {
        damage = 0;
        if (obj->motionAndHitFlags & 0x3F) {
            obj->motionAndHitFlags &= ~0x3F;
            damage = 1;
            obj->hitPoints -= spec->lowMaskHitDamage;
        }
        if (obj->motionAndHitFlags & 0x7FC0) {
            obj->motionAndHitFlags &= ~0x7FC0;
            damage |= 2;
            obj->hitPoints -= spec->highMaskHitDamage;
        }
        if (playerFlightState->controlAuthority < 8)
            damage |= 0x10;
        else if (playerFlightState->controlAuthority < 0x600)
            damage |= 8;
        playerFlightOutput->damageAndAuthorityFlags = damage;
    }
    if (flags & 4)
        applyPlayerOrientationRequests(obj, playerFlightState);
    if (playerFlightState->flightEventFlags & 0x1000) {
        playerFlightState->flightEventFlags &= ~0x1000;
        obj->modelFlags |= 8;
    } else {
        obj->modelFlags &= ~8;
    }
    playerFlightState->flightEventFlags &= ~0x20;
    checkPlayerObjectContacts(obj, playerFlightState);
    playerFlightState->flightEventFlags &= ~0xF;
    if (flags & 2)
        resolvePlayerTerrainContact(obj, playerFlightState);
    if (flags & 4)
        advancePlayerPosition(obj);
    if (flags & 2) {
        ground = probeGroundHeight((V3_800711FC *)&obj->position, &playerFlightOutput->normal.vx, &playerFlightOutput->groundSurface);
        if (((ground - obj->position.vy) >> 12) < 66)
            playerFlightState->flightEventFlags |= 8;
        playerFlightOutput->groundY = ground;
        playerFlightOutput->groundClearance = ground - obj->position.vy;
    }
    if (playerFlightState->flightEventFlags & 0x20) {
        obj->hitPoints = -1;
        obj->velocity.vx = 0;
        obj->velocity.vy = 0;
        obj->velocity.vz = 0;
        obj->position.vx = playerFlightState->contact.vx;
        obj->position.vy = playerFlightState->contact.vy;
        obj->position.vz = playerFlightState->contact.vz;
    }
    if ((flags & 2) && (playerFlightState->flightEventFlags & 0xF)) {
        if ((playerFlightState->flightEventFlags & 1) && (flags & 0x40))
            obj->hitPoints = -1;
        if (flags & 0x10) {
            s32 factor = 0xF00;
            obj->rotation.vx = obj->rotation.vx * factor / 0x1000;
            obj->rotation.vz = obj->rotation.vz * factor / 0x1000;
            if (obj->velocity.vy > 0)
                obj->velocity.vy = 0;
            if (flags & 0x20) {
                damage = 5;
                if (gameDisplayState->difficulty <= 0)
                    damage = 3;
                if (gameDisplayState->difficulty >= 2)
                    damage = 100;
                obj->hitPoints -= damage;
                playerFlightOutput->damageAndAuthorityFlags |= 4;
                if (!(gameDisplayState->frameCounter & 7))
                    restartGameSample(0x27);
                emitScrapeSparkTowardContact((int *)&obj->position, (int *)&obj->velocity, (int *)&playerFlightState->contact, 0);
            }
        }
    }

    if (!(playerFlightState->controlFlags & 0x7000)) {
        if (playerFlightOutput->damageAndAuthorityFlags & 1) {
            playGunHitPadEffect();
            playerFlightState->damageShakeTicks = 1;
        }
        if (playerFlightOutput->damageAndAuthorityFlags & 2) {
            playWeaponHitPadEffect();
            playerFlightState->damageShakeTicks = 12;
        }
        if (playerFlightOutput->damageAndAuthorityFlags & 4) {
            playEnvironmentalDamagePadEffect();
            playerFlightState->damageShakeTicks = 1;
        }
        if (playerFlightState->controlAuthority < 0x400)
            addCameraShake(0);
        updatePlayerFlightAudio();
    }
    if (playerFlightState->damageShakeTicks) {
        playerFlightState->damageShakeTicks--;
        addCameraShake(1);
    }
    if (playerFlightState->speed > 0x8C000) {
        addCameraShake(2);
        playFlightPadEffect(0x800);
    }

    alt = shouldUseAlternateWeapon();
    gun = gameDisplayState->gunId;
    if (!alt) {
        weapon = gameDisplayState->primaryWeaponId;
        capacity = spec->primaryWeaponSlotCount;
        timers = playerFlightState->primaryWeaponTimers;
    } else {
        weapon = gameDisplayState->alternateWeaponId;
        capacity = spec->alternateWeaponSlotCount;
        timers = playerFlightState->alternateWeaponTimers;
    }
    selection = getPlayerGunOverride();
    if (selection >= 0)
        gun = selection;
    selection = getPlayerWeaponOverride();
    if (selection >= 0)
        weapon = selection;
    if (capacity > weaponCapacities[weapon])
        capacity = weaponCapacities[weapon];
    playerFlightOutput->weaponSlotCount = capacity;
    tickPlayerWeaponTimers();
    if (flags & 8) {
        if (playerFlightState->gunCooldown)
            playerFlightState->gunCooldown--;
        playerFlightState->flightEventFlags &= ~0x2000;
        if (gameDisplayState->input.held & 0x800)
            firePlayerGun(gun);
        playerFlightState->flightEventFlags &= ~0x4000;
        if (gameDisplayState->input.pressed & 0x1000)
            firePlayerWeapon(weapon, (char *)timers);
    }
    playerFlightOutput->busyWeaponSlots = playerFlightOutput->weaponSlotCount - countFreeAndArmFirstWeaponSlot((char *)timers, playerFlightOutput->weaponSlotCount, 0);
}

void resetPlayerFlightAtPose(ObjectPose *pose)
{
    SVECTOR forward;
    MATRIX m;
    VECTOR velocity;
    SceneObject *player = sceneObjectSlots[0];
    PlayerFlightState *p = playerFlightState;
    AxisState *state = flightAxisState;
    AxisOutput *out = flightAxisOutput;
    AxisFilter *filter = flightAxisFilter;

    player->flags |= 0x1C000;
    p->retainedPitchRate = 0;
    p->retainedYawRate = 0;
    p->retainedRollRate = 0;
    p->relativeAimPitch = 0;
    p->relativeAimYaw = 0;
    p->relativeAimRoll = 0;
    p->controlAuthority = 0x1000;
    out->x = 0;
    out->y = 0;
    out->z = 0;
    out->fA = 0;
    out->fC = 0;
    out->throttle = 0x1000;
    filter->z = 0;
    filter->x = 0;
    filter->y = 0;
    filter->throttle = 0;
    filter->brake = 0;
    filter->fC = 0;
    state->x = 0;
    state->y = 0;
    state->z = 0;
    state->throttle = 0;
    *(ObjectPose *)&player->position = *pose;
    p->speed = 0x21000;
    forward.vx = 0;
    forward.vy = 0;
    forward.vz = 0x1080;
    buildYxzRotationQ12(&player->rotation, &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&forward);
    gte_rtv0();
    gte_stlvnl(&velocity);
    velocity.vx <<= 5;
    velocity.vy <<= 5;
    velocity.vz <<= 5;
    player->velocity.vx = velocity.vx;
    player->velocity.vy = velocity.vy;
    player->velocity.vz = velocity.vz;
    playerFlightState->flightEventFlags = 0;
    playerFlightOutput->damageAndAuthorityFlags = 0;
    updateRelativeAimAngles(player, p);
}

void selectWingedFlightControls(SceneObject *player, s32 *rates)
{
    GameDisplayState *p = gameDisplayState;

    if (p->input.held < 0) {
        updateAutoLevelAxes(player, flightAxisState, flightAxisOutput, flightAxisFilter, 0);
    } else if (p->input.flags & 4) {
        updateBankAssistedFlightAxes(&p->input, flightAxisState, flightAxisOutput, flightAxisFilter, player, rates, playerFlightState);
    } else {
        updatePlayerFlightAxes(&p->input, flightAxisState, flightAxisOutput, flightAxisFilter);
    }
}

extern s32 flightTargetMode;
extern TargetSite *selectedTargetSite;
extern TargetObjectOffset *selectedTargetObject;
extern TargetAircraftOffset *selectedTargetAircraft;

s32 isZeroGravityDescentAligned(VECTOR *, TargetSite *);
void stepSiteDeceleration(SceneObject *, PlayerFlightState *, s32);
s32 stepSiteLaunch(SceneObject *, PlayerFlightState *, AxisFilter *, TargetSite *);
void placePlayerAtTakeoffSite(SceneObject *, PlayerFlightState *, const TargetSite *);
s32 stepTakeoffRoll(SceneObject *, PlayerFlightState *, AxisOutput *, AxisFilter *, const TargetSite *, s32);
int isOutsideTakeoffBounds(const VECTOR *, const TargetSite *);
void initAirborneTakeoffPose(SceneObject *, PlayerFlightState *, AxisOutput *, AxisFilter *, const TargetSite *, s32);
void setCrashCameraPreset(s32);

/* The control block's fields this function reads that PlayerFlightState keeps as padding. */
typedef struct {
    s32 flags;
    s32 mode;
    s32 f8;
    s32 stepProgress;
    s32 f10;
    char pad14[8];
    VECTOR contact;
    char pad2C[0x14];
    s16 referencePitch, referenceYaw, referenceRoll;
    char pad46[2];
    s32 f48;
    s16 f4C;
    s16 modeCounter;
    s16 descentAlignmentTicks;
} PlayerControl;

#define CTL ((PlayerControl *)playerFlightState)

/* Runs one frame of the player's flight control for the current control
 * mode, then fills the chase view and counts the frame. */
void updatePlayerFlight(void)
{
    TargetView seen;
    TargetView aim;
    MATRIX m;
    SVECTOR d;
    VECTOR v;
    TargetView tv;
    SceneObject *player = sceneObjectSlots[0];
    s32 *rates = playerFlightOutput->aircraftSpec->flight.rates;

    switch (playerFlightState->flightMode) {
    case 1:
        selectWingedFlightControls(player, rates);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        if (playerFlightState->flightEventFlags & 0xF) {
            if (flightAxisOutput->z > 0x100) {
                flightAxisOutput->z = 0x100;
            }
            if (flightAxisOutput->z < -0x100) {
                flightAxisOutput->z = -0x100;
            }
        }
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(-1);
        break;
    case 0x1000000:
        updateZeroGravityAxes(&gameDisplayState->input, flightAxisState, flightAxisOutput, flightAxisFilter);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        stepZeroGravityFlight(player, flightAxisOutput, (FlightLimits *)rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(-0x53);
        break;
    case 0x2000000:
        updateZeroGravityAxes(&gameDisplayState->input, flightAxisState, flightAxisOutput, flightAxisFilter);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        stepZeroGravityFlight(player, flightAxisOutput, (FlightLimits *)rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(-0x5B);
        break;
    case 0x4000000:
        updateZeroGravityAxes(&gameDisplayState->input, flightAxisState, flightAxisOutput, flightAxisFilter);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        stepZeroGravityFlight(player, flightAxisOutput, (FlightLimits *)rates, playerFlightState);
        stepZeroGravityDescent(player, playerFlightState);
        updatePlayerDamageContactAndWeapons(-0x5B);
        {
            s32 r = isZeroGravityDescentAligned(&player->position, selectedTargetSite);

            if (playerFlightState->controlFlags == 0x10 && r != 0) {
                CTL->descentAlignmentTicks += 2;
                if (CTL->descentAlignmentTicks > 0x3C) {
                    setZeroGravityDescentControl(1);
                    playerFlightState->controlFlags |= 0x280;
                }
            }
        }
        break;
    case 0x8000000:
        player->rotation.vy = 0;
        if (player->rotation.vz < 4) {
            player->rotation.vz += 4;
        }
        if (player->rotation.vz >= -3) {
            player->rotation.vz -= 4;
        }
        if (gameDisplayState->displayBufferIndex != 0 || abs(player->rotation.vz) >= 0x223) {
            updateZeroGravityPitchAssistAxes(player, flightAxisState, flightAxisOutput, flightAxisFilter);
        } else {
            flightAxisOutput->z = 0;
            flightAxisOutput->y = 0;
            flightAxisOutput->x = 0;
            flightAxisOutput->throttle = 0;
            flightAxisOutput->fC = 0;
            flightAxisOutput->fA = 0;
            flightAxisState->x = 0;
            flightAxisState->y = 0;
            flightAxisState->z = 0;
            flightAxisState->throttle = 0;
        }
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        stepZeroGravityFlight(player, flightAxisOutput, (FlightLimits *)rates, playerFlightState);
        stepZeroGravityDescent(player, playerFlightState);
        updatePlayerDamageContactAndWeapons(-0x5B);
        break;
    case 0x10000000:
        flightAxisOutput->z = 0;
        flightAxisOutput->y = 0;
        flightAxisOutput->x = 0;
        flightAxisOutput->throttle = 0;
        flightAxisOutput->fC = 0;
        flightAxisOutput->fA = 0;
        stepZeroGravityFlight(player, flightAxisOutput, (FlightLimits *)rates, playerFlightState);
        stepZeroGravityDescent(player, playerFlightState);
        updatePlayerDamageContactAndWeapons(-0x5B);
        break;
    case 2:
        flightAxisOutput->z = 0;
        flightAxisOutput->y = 0;
        flightAxisOutput->x = 0;
        flightAxisOutput->throttle = 0;
        flightAxisOutput->fC = 0;
        flightAxisOutput->fA = 0;
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(0x47);
        break;
    case 4:
        selectWingedFlightControls(player, rates);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        if (playerFlightState->flightEventFlags & 0xF) {
            if (flightAxisOutput->z > 0x100) {
                flightAxisOutput->z = 0x100;
            }
            if (flightAxisOutput->z < -0x100) {
                flightAxisOutput->z = -0x100;
            }
        }
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(-9);
        break;
    case 0x200000:
        updateAutoLevelAxes(player, flightAxisState, flightAxisOutput, flightAxisFilter, 1);
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(0x47);
        break;
    case 0x400000:
        updateAutoLevelAxes(player, flightAxisState, flightAxisOutput, flightAxisFilter, 0);
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(0x47);
        break;
    case 0x100000:
        stepPlayerCrash(player, playerFlightState);
        updatePlayerDamageContactAndWeapons(6);
        break;
    case 8:
        {
            s32 r;

            selectWingedFlightControls(player, rates);
            r = classifySitePose((CamPose *)&player->position, selectedTargetSite);
            if (playerFlightState->flightEventFlags & 9) {
                if (r == 0) {
                    player->hitPoints = -1;
                } else if (r == 1) {
                    playerFlightState->controlFlags |= 0x80;
#ifdef REGION_EUR
                    playGameSample(0x5F);
#else
                    playGameSample(0x5A);
#endif
                    if (flightTargetMode == r) {
#ifdef REGION_EUR
                        playGameSample(0x62);
#else
                        playGameSample(0x5B);
#endif
                    }
                } else {
                    playerFlightState->controlFlags |= 0x100;
                }
                if (flightTargetMode == 0) {
                    setSiteApproachControl(0, 2);
                } else {
                    setSiteApproachControl(1, 2);
                }
                CTL->modeCounter = 0x1E;
            }
            stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
            {
                s32 flags = -9;

                if (r != 0) {
                    flags = -0x19;
                }
                updatePlayerDamageContactAndWeapons(flags);
            }
            playerChaseView->result = r;
        }
        break;
    case 0x20:
        {
            VECTOR *pos;
            s32 r;

            stepSiteDeceleration(player, playerFlightState, 0);
            updatePlayerDamageContactAndWeapons(0x46);
            pos = &player->position;
            r = classifySitePose((CamPose *)pos, selectedTargetSite);
            if ((playerFlightState->flightEventFlags & 9) && r == 0) {
                playerFlightOutput->damageAndAuthorityFlags |= 4;
                if ((gameDisplayState->frameCounter & 7) == 0) {
                    restartGameSample(0x27);
                }
                emitScrapeSparkTowardContact((int *)pos, (int *)&player->velocity, (int *)&CTL->contact, 0);
                if (--CTL->modeCounter <= 0) {
                    player->hitPoints = -1;
                }
            }
        }
        break;
    case 0x40:
        {
            s32 r;

            stepSiteDeceleration(player, playerFlightState, 1);
            r = classifySitePose((CamPose *)&player->position, selectedTargetSite);
            if ((playerFlightState->flightEventFlags & 9) && r == 0) {
                player->hitPoints = -1;
            }
            updatePlayerDamageContactAndWeapons(6);
        }
        break;
    case 0x10:
        if (stepSiteLaunch(player, playerFlightState, flightAxisFilter, selectedTargetSite)) {
            if (flightTargetMode == 0) {
                setSiteApproachControl(0, 2);
            } else {
                setSiteApproachControl(1, 2);
            }
        }
        updatePlayerDamageContactAndWeapons(6);
        playerChaseView->result = 1;
        break;
    case 0x100:
        {
            s32 r;
            s32 limit;

            selectWingedFlightControls(player, rates);
            stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
            r = checkObjectApproachAlignment(player, selectedTargetObject, selectedTargetAircraft, &seen);
            updatePlayerDamageContactAndWeapons(-9);
            if (playerFlightState->modeStep == 0) {
                playerFlightState->modeStep = 1;
                CTL->stepProgress = 0;
            }
            if (r != 0 && playerFlightState->modeStep == 1) {
                CTL->stepProgress++;
            } else {
                CTL->stepProgress = 0;
            }
            limit = 0x2D;
            if (CTL->stepProgress > limit) {
                playerFlightState->controlFlags |= 0x80;
                if (flightTargetMode == 2) {
                    setObjectApproachControl(0, 2);
                } else {
                    setObjectApproachControl(1, 2);
                }
            }
            playerChaseView->result = r;
        }
        break;
    case 0x200:
        initObjectApproachPose(player, playerFlightState, (s16 *)flightAxisFilter, (s32 *)selectedTargetObject);
        updatePlayerDamageContactAndWeapons(4);
        if (flightTargetMode == 2) {
            setObjectApproachControl(0, 2);
        } else {
            setObjectApproachControl(1, 2);
        }
        break;
    case 0x400:
        {
            SceneObject *target = sceneObjectSlots[selectedTargetObject->objectIndex];
            s32 r;

            checkObjectApproachAlignment(player, selectedTargetObject, selectedTargetAircraft, &aim);
            r = stepObjectApproachAlignment(player, playerFlightState, &aim.delta, &target->velocity);
            updatePlayerDamageContactAndWeapons(4);
            if (r != 0) {
                if (flightTargetMode == 2) {
                    setObjectApproachControl(0, 3);
                } else {
                    setObjectApproachControl(1, 3);
                }
            }
        }
        break;
    case 0x800:
        updateObjectBreakawayAxes(player, playerFlightState, flightAxisState, flightAxisOutput, flightAxisFilter);
        stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
        updatePlayerDamageContactAndWeapons(4);
        playerChaseView->result = 0;
        break;
    case 0x1000:
        updatePlayerDamageContactAndWeapons(4);
        break;
    case 0x2000:
        placePlayerAtTakeoffSite(player, playerFlightState, selectedTargetSite);
        scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
        playerFlightOutput->groundClearance = 0;
        playerFlightState->speed = 0;
        flightAxisOutput->throttle = -0x1000;
        updatePlayerFlightAudio();
        break;
    case 0x4000:
    case 0x8000:
        {
            s32 late;

            flightAxisState->throttle = 0x1000;
            late = playerFlightState->flightMode == 0x8000;
            if (stepTakeoffRoll(player, playerFlightState, flightAxisOutput, flightAxisFilter, selectedTargetSite, late)) {
                selectWingedFlightControls(player, rates);
                scaleOutputAxesBySpeed(playerFlightState->speed, (short *)flightAxisOutput);
                scaleFilteredAxesBySpeed(playerFlightState->speed, (s16 *)flightAxisFilter);
                stepWingedFlight(player, flightAxisOutput, rates, playerFlightState);
                updatePlayerDamageContactAndWeapons(-0x29);
                if (isOutsideTakeoffBounds(&player->position, selectedTargetSite)) {
                    setTakeoffControl(late, 2);
                }
            } else {
                updatePlayerFlightAudio();
            }
        }
        break;
    case 0x10000:
        initAirborneTakeoffPose(player, playerFlightState, flightAxisOutput, flightAxisFilter, selectedTargetSite, 0);
        setTakeoffControl(0, 2);
        break;
    case 0x20000000:
        updatePlayerFlightAudio();
        break;
    }
    if (playerFlightState->flightMode & 0x18) {
        TargetSite *t = selectedTargetSite;
        VECTOR *pos;
        int a, b, c;
        int ta, tb, tc;
        u16 ua;

        pos = &player->position;
        buildYxzRotationQ12(&t->rotation, &m);
        d.vx = (pos->vx - t->position.vx) >> 12;
        d.vy = (pos->vy - t->position.vy) >> 12;
        d.vz = (pos->vz - t->position.vz) >> 12;
        gte_SetRotMatrix(&m);
        gte_ldv0(&d);
        gte_rtv0();
        gte_stlvnl(&v);
        playerChaseView->delta.pos.vx = v.vx << 12;
        playerChaseView->delta.pos.vy = v.vy << 12;
        playerChaseView->delta.pos.vz = v.vz << 12;
        a = CTL->referencePitch;
        b = CTL->referenceYaw;
        c = CTL->referenceRoll;
        ta = t->rotation.vx;
        ua = t->rotation.vx;
        if (ta - a < 0x2000) {
            a -= 0x4000;
        }
        if (ta - a > 0x2000) {
            a += 0x4000;
        }
        tb = t->rotation.vy;
        if (tb - b < 0x2000) {
            b -= 0x4000;
        }
        if (tb - b > 0x2000) {
            b += 0x4000;
        }
        tc = t->rotation.vz;
        if (tc - c < 0x2000) {
            c -= 0x4000;
        }
        if (tc - c > 0x2000) {
            c += 0x4000;
        }
        playerChaseView->delta.rot.vx = a - ua;
        playerChaseView->delta.rot.vy = b - t->rotation.vy;
        playerChaseView->delta.rot.vz = c - t->rotation.vz;
        playerChaseView->distance = worldDistance(selectedTargetSite, pos);
    }
    if (playerFlightState->flightMode & 0x1F00) {
        SceneObject *target = sceneObjectSlots[selectedTargetObject->objectIndex];
        SVECTOR *rot;
        s32 r;

        r = checkObjectApproachAlignment(player, selectedTargetObject, selectedTargetAircraft, &tv);
        rot = &target->rotation;
        playerChaseView->pose.rotation.vx = rot->vx;
        playerChaseView->pose.rotation.vy = rot->vy;
        playerChaseView->pose.rotation.vz = rot->vz;
        playerChaseView->pose.position.vx = tv.pos.vx;
        playerChaseView->pose.position.vy = tv.pos.vy;
        playerChaseView->pose.position.vz = tv.pos.vz;
        playerChaseView->delta.pos.vx = tv.delta.pos.vx;
        playerChaseView->delta.pos.vy = tv.delta.pos.vy;
        playerChaseView->delta.pos.vz = tv.delta.pos.vz;
        playerChaseView->delta.rot.vx = tv.delta.rot.vx;
        playerChaseView->delta.rot.vy = tv.delta.rot.vy;
        playerChaseView->delta.rot.vz = tv.delta.rot.vz;
        playerChaseView->distance = tv.distance;
        playerChaseView->result = r;
    }
    if (player->hitPoints <= 0 && !(playerFlightState->controlFlags & 0x7000)) {
        gameDisplayState->stageCrashCount++;
        beginPlayerCrash(0);
        if (~stageScene->flags & 0x10) {
            if (playerFlightState->flightEventFlags & 0x2F) {
                setCrashCameraPreset(1);
            } else {
                setCrashCameraPreset(0);
            }
        } else {
            setCrashCameraPreset(2);
        }
    }
}

#undef CTL
