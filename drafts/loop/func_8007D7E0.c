/* claude-sonnet-5-5, round 5 of 7: size differs: retail 572, built 584 (142 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *messageChannels;
extern char D_800B4144[];
extern int appendNarrowChannelMessage(int a, void *b);
extern void func_8007CDF8(int a, void *b);

void func_8007D7E0(void)
{
    int i;
    Unk800BCE4C *p;
    int s;
    s16 *t;
    s32 x, y, z;
    s32 *b;

    for (i = 0; i < 0x20; i++) {
        p = sceneObjectSlots[i];
        if ((p->flags & 0x14000) != 0x14000 || !(p->modelFlags & 8)) {
            (messageChannels + i + 0x18000)[0x4228] = -1;
            continue;
        }
        s = p->objectTypeId;
        if (s * 2 >= 0x3E || s < 0)
            continue;
        b = (s32 *)0x1F800000;
        buildYxzRotationQ12(&p->rotation, (MATRIX *)0x1F800020);
        t = (s16 *)(D_800B4144 + s * 16);
        gte_SetRotMatrix((MATRIX *)b);
        x = p->position.vx;
        y = p->position.vy;
        z = p->position.vz;
        gte_ldv0(t);
        gte_rtv0();
        gte_stlvnl((VECTOR *)0x1F800040);
        b[8] = b[16] * 8 + x;
        b[9] = b[17] * 8 + y;
        b[10] = b[18] * 8 + z;
        t += 4;
        gte_ldv0(t);
        gte_rtv0();
        gte_stlvnl((VECTOR *)0x1F800040);
        b[12] = b[16] * 8 + x;
        b[14] = b[18] * 8 + z;
        b[13] = b[17] * 8 + y;
        if ((stageScene->sceneTicks & 1) != (i & 1)) {
            if ((messageChannels + i + 0x18000)[0x4228] >= 0) {
                func_8007CDF8((messageChannels + i + 0x18000)[0x4228], (void *)0x1F800020);
            }
        } else {
            (messageChannels + i + 0x18000)[0x4228] =
                appendNarrowChannelMessage((messageChannels + i + 0x18000)[0x4228], (void *)0x1F800020);
        }
    }
}
