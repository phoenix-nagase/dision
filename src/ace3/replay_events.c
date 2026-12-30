#include "ace3/flight_replay.h"

ReplayRing *replayRing;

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

    ((ReplayObjectRecord *)a1)->poseWords[0] = (a0[1] >> 12) << 12;
    ((ReplayObjectRecord *)a1)->poseWords[1] = (a0[2] >> 12) << 12;
    ((ReplayObjectRecord *)a1)->poseWords[2] = (a0[3] >> 12) << 12;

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
    unsigned char cellX;
    unsigned char cellY;
};

void queueReplayTerrainCellChange(int a0, int a1, int a2, int a3)
{
    struct BF_8007E530 *p;

    p = (struct BF_8007E530 *)reserveObjectMessage(2);
    p->cellX = a0;
    p->cellY = a1;
    p->size = 2;
    p->group = 4;
    p->previousModelIndex = a3;
    p->newModelIndex = a2;
}

s32 getReplayObjectChangeMask(SceneObject *firstObject, SceneObject *secondObject)
{
    s32 ret;
    s32 x0, y0, z0;
    s32 x1, y1, z1;

    x0 = *(s16 *)&firstObject->modelIndex;
    x1 = *(s16 *)&secondObject->modelIndex;
    ret = (firstObject->flags & 0x14000) != (secondObject->flags & 0x14000);
    if (x0 != x1) {
        ret |= 4;
    }
    if (secondObject->modelFlags & 4) {
        x0 = (s16)firstObject->modelFrameQ12;
        x1 = (s16)secondObject->modelFrameQ12;
        if (x0 != x1) {
            ret |= 8;
        }
    }
    x0 = firstObject->position.vx;
    y0 = firstObject->position.vy;
    z0 = firstObject->position.vz;
    x1 = secondObject->position.vx;
    y1 = secondObject->position.vy;
    z1 = secondObject->position.vz;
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
    x0 = firstObject->rotation.vx >> 2;
    y0 = firstObject->rotation.vy >> 2;
    z0 = firstObject->rotation.vz >> 2;
    x1 = secondObject->rotation.vx >> 2;
    y1 = secondObject->rotation.vy >> 2;
    z1 = secondObject->rotation.vz >> 2;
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

void updateReplayObjectBaseline(ReplayObjectRecord *src, ReplayObjectRecord *dst)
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
    ReplayObjectRecord *s4;
    ReplayObjectRecord *s1;
    u32 fl;
    s32 r;
    s32 i;

    for (i = 0; i < 0x40; i++) {
        r = 0;
        s1 = (ReplayObjectRecord *)sceneObjectSlots[i];
        s4 = &replayRing->objectBaseline[i];
        if (i == (replayRing->recordingTarget & 0x3F)) {
            r = (u32)~replayRing->recordingTarget >> 31;
        }
        if ((s4->flags & 0x14000) == 0x14000 || (s1->flags & 0x14000) == 0x14000 || r) {
            r = getReplayObjectChangeMask((SceneObject *)s4, (SceneObject *)s1);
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
        SceneObject **e = sceneObjectSlots;
        ReplayObjectRecord *q = (ReplayObjectRecord *)e[0];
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
            q = (ReplayObjectRecord *)e[g->activeTarget];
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
            SceneObject *q = sceneObjectSlots[k];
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

void updateReplayScene(void)
{
    s32 r;
    s32 t;
    GameDisplayState *p;

    t = stageScene->sceneState;
    if (t == 0x80) {
        beginReplayScene();
    } else if (t == 0x200) {
        restoreReplayObjects();
    } else {
        r = advanceReplayFrame();
        p = gameDisplayState;
#ifdef REGION_INTERNATIONAL
        /* Reuse t so the mode 3 check keeps its byte mask in the branch delay slot. */
        t = p->replayCycleMode;
        if ((unsigned)(t - 1) < 2) {
#else
        if (p->replayCycleMode != 0) {
#endif
            if ((p->input.pressed & 0x10) || r == 1) {
                goto call; /* FAKE(goto): shares the 0x40 branch's call */
            }
#ifdef REGION_INTERNATIONAL
        } else if ((p->input.pressed & 0x40) && p->replayCycleMode != 3) {
#else
        } else if (p->input.pressed & 0x40) {
#endif
        call:
            requestSceneChange(0x200, stageScene->sceneArgument);
        } else if (r == 1) {
            setReplayCameraMode();
            resetReplayPlayback();
            scanReplayTerrainChanges(0);
        }
    }
}

void applyReplayGunEffect(short a, short b)
{
    GunEffect *p = &stageEffects->gun;
    p->tick = 1;
    p->command.parts.kind = a;
    p->command.parts.duration = b;
}
