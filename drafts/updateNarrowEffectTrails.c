/* Research draft. The retail producer still uses its original assembly. */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

MessageChannels *messageChannels;
extern SVECTOR narrowChannelOffsets[31][2];
int appendNarrowChannelMessage(int, Unk800BD0B0_Msg *);
int updateLastChannelMessage(int, Unk800BD0B0_Msg *);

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
    int type;
    SVECTOR (*offsets)[2];
    SVECTOR *pair;
    u32 x, y, z;
    u32 tx, ty;
    NarrowTrailScratch *scratch;
    SVECTOR *rot;
    u32 x0, y0, z0;
    u32 x1, y1, z1;
    u32 sum;

    for (i = 0; i < 0x20; i++) {
        p = sceneObjectSlots[i];
        if ((p->flags & 0x14000) == 0x14000 && (p->modelFlags & 8)) {
            type = p->objectTypeId;
            scratch = (NarrowTrailScratch *)0x1F800000;
            if (type * 2 >= 0x3E)
                continue;
            offsets = narrowChannelOffsets;
            rot = &p->rotation;

            if (type < 0)
                continue;
            pair = offsets[type];
            buildYxzRotationQ12(rot, &scratch->rotation);
            gte_SetRotMatrix(&scratch->rotation);
            x = p->position.vx;
            y = p->position.vy;
            z = p->position.vz;

            gte_ldv0(pair);
            gte_rtv0();
            gte_stlvnl(&scratch->rotated);
            x0 = scratch->rotated.vx;
            z0 = scratch->rotated.vz;
            tx = x0 << 3;
            y0 = scratch->rotated.vy;
            z0 <<= 3;
            ty = y0 << 3;
            sum = tx + x;
            scratch->sample.point0X = (s32)sum;
            scratch->sample.point0Y = (s32)(ty + y);
            scratch->sample.point0Z = (s32)(z0 + z);

            gte_ldv0(pair + 1);
            gte_rtv0();
            gte_stlvnl(&scratch->rotated);
            x1 = scratch->rotated.vx;
            z1 = scratch->rotated.vz;
            tx = x1 << 3;
            z1 <<= 3;
            x = tx + x;
            y1 = scratch->rotated.vy;
            scratch->sample.point1X = (s32)x;
            ty = y1 << 3;
            z = z1 + z;
            y = ty + y;
            scratch->sample.point1Y = (s32)y;
            scratch->sample.point1Z = (s32)z;

            if ((stageScene->sceneTicks & 1) == (i & 1)) {
                messageChannels->narrowSlots[i] =
                    appendNarrowChannelMessage(messageChannels->narrowSlots[i], &scratch->sample);
            } else if (messageChannels->narrowSlots[i] >= 0) {
                updateLastChannelMessage(messageChannels->narrowSlots[i], &scratch->sample);
            }
        } else {
            messageChannels->narrowSlots[i] = -1;
        }
    }
}
