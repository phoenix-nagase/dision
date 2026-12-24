#include "common.h"
#include "psyq/libapi.h"
#include "sdk_internal.h"

extern RCntRegs *rootCounters;
extern volatile u32 *counterInterruptRegs;
extern u32 counterInterruptMasks[];

int SetRCnt(int a0, unsigned short a1, int a2) {
    int a3;
    int t;
    int c;
    RCntRegs *p;

    a3 = 0x48;
    t = a0 & 0xFFFF;
    if (t >= 3) {
        return 0;
    }

    p = (RCntRegs *)((t << 4) + (int)rootCounters);
    c = (unsigned)t < 2;

    p->mode = 0;
    p->target = a1;

    if (c) {
        if (a2 & 0x10) {
            a3 = 0x49;
        }
        if (!(a2 & 0x1)) {
            a3 |= 0x100;
        }
    } else if (t == 2) {
        if (!(a2 & 0x1)) {
            a3 = 0x248;
        }
    }

    if (a2 & 0x1000) {
        a3 |= 0x10;
    }

    ((RCntRegs *)((t << 4) + (int)rootCounters))->mode = a3;
    return 1;
}

int GetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    return rootCounters[i].count;
}

int StartRCnt(int a0)
{
    int t = a0 & 0xFFFF;
    volatile u32 *p = counterInterruptRegs;
    p[1] = p[1] | counterInterruptMasks[t];
    return t < 3;
}

int StopRCnt(int idx)
{
    counterInterruptRegs[1] &= ~counterInterruptMasks[idx & 0xFFFF];
    return 1;
}

int ResetRCnt(int spec)
{
    int i = spec & 0xFFFF;

    if (i >= 3)
        return 0;
    rootCounters[i].count = 0;
    return 1;
}
