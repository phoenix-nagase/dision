/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 208, built 240 (60 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

struct CdReadStateImpl {
    int pad0;
    int pad4;
    int f8;
    int padC;
    int f10;
    volatile int f14;
    int pad18;
    int pad1C;
    int f20;
    int f24;
    int pad28;
    CdlCB f2C;
    void (*f30)();
    int f34;
};

extern CdReadState D_800B6584;
extern int D_800B61C8;
extern int (*D_800B61C4)(int, int);
extern void func_800A5598(u_char, u_char *);

void func_800A5840(void)
{
    struct CdReadStateImpl *p = (struct CdReadStateImpl *)&D_800B6584;

    p->f8 += p->f10 * 4;
    p->f14 = p->f14 - 1;
    p->f20++;
    if (p->f14 != 0)
        return;

    CdReadyCallback(p->f2C);
    if (D_800B61C8 & 1)
        CdDataCallback(p->f30);
    CdSyncCallback(func_800A5598);
    CdControlF(9, 0);
    p->f24 = 1;
    if (D_800B61C4 != 0)
        D_800B61C4(2, p->f34);
}
