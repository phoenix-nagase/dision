/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 120, built 136 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern int *D_800BCBAC;
extern int *D_800BCBA8;
extern int *D_800BCBB0;
extern int D_800BCE80;
extern void func_8002A200(void);
extern int CdIntToPos(int, void *);
extern void CdSyncCallback(void (*)(void));
extern int CdControlF(int, void *);

void func_80029DFC(void)
{
    int loc[2];
    int *p;
    int *q;
    int *r;

    p = D_800BCBAC;
    D_800BCE80 = 0;
    p[5] = 0;
    p[0] = (p[0] | 0x80000000) & 0xFCFFEFEF;
    CdIntToPos(p[4], loc);
    CdSyncCallback(func_8002A200);
    q = D_800BCBA8;
    q[10] = 0;
    q[11] = 0;
    r = D_800BCBB0;
    *r = 0;
    CdControlF(2, loc);
}
