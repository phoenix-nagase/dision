#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 func_8003D458(void)
{
    SharedHudState *p = &sharedHudState;
    Unk800BCFE4_C00 *q = &((Unk800BCFAC *)radarPacketBase)->f918[radarPacketLists[4]];
    Unk800BCFAC_C0C *r;
    s32 v;

    q->f4 = p->f8 >> 1;
    q->f5 = p->f9 >> 1;
    q->f6 = p->fA >> 1;
    q->f8 = 0;
    q->fA = 0x2D;
    q->fC = 5;
    q->fE = 0x2D;
    radarPacketLists[4]++;
    q++;
    q->f4 = p->f8 >> 1;
    q->f5 = p->f9 >> 1;
    q->f6 = p->fA >> 1;
    q->f8 = 0x56;
    q->fA = 0xE;
    q->fC = 0x140;
    q->fE = 0xE;
    radarPacketLists[4]++;
    r = (Unk800BCFAC_C0C *)(radarPacketBase + 0xC0C);
    r->f4 = p->fB;
    r->f5 = p->fC;
    r->f6 = p->fD;
    r = (Unk800BCFAC_C0C *)(radarPacketBase + 0xC20);
    r->f4 = p->fB >> 1;
    r->f5 = p->fC >> 1;
    r->f6 = p->fD >> 1;
    v = p->f1C;
    if (v < 0x4001)
        r->fC = 0x18;
    else if (v <= 0x8000)
        r->fC = 0xC;
    else
        r->fC = 0;
}
