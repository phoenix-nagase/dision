/* claude-opus-5-5, round 2 of 2: 11 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libcd.h"

int *D_800BCBAC;
int *D_800BCBA8;
int *D_800BCBB0;
int D_800BCE80;
extern void func_8002A200();

void func_80029DFC(void)
{
    CdlLOC loc;
    int *p;
    int *q;

    p = D_800BCBAC;
    D_800BCE80 = 0;
    p[8] = 0;
    p[0] = (p[0] | 0x80000000) & 0xFCFFEFEF;
    CdIntToPos(p[4], &loc);
    CdSyncCallback((CdlCB)func_8002A200);
    q = D_800BCBA8;
    q[10] = 0;
    q[11] = 0;
    *D_800BCBB0 = 0;
    CdControlF(2, (u_char *)&loc);
}
