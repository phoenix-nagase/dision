/* claude-sonnet-5-5, round 1 of 4: size differs: retail 372, built 384 (94 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern char D_800252AC[];
extern char D_800252C0[];
extern char D_800252E8[];
extern char D_80025300[];
extern char D_80025318[];

int func_800AB1BC(int *tmd, int obj, int *prim, int *vert, int *norm)
{
    int *base = tmd + 3;

    if (GetGraphDebug() == 2) printf(D_800252AC);
    if (GetGraphDebug() == 2) printf(D_800252C0, tmd[0], tmd[1], tmd[2], obj);
    if (GetGraphDebug() == 2) printf(D_800252E8, (base + obj * 7)[0], (base + obj * 7)[1]);
    if (GetGraphDebug() == 2) printf(D_80025300, (base + obj * 7)[2], (base + obj * 7)[3]);
    if (GetGraphDebug() == 2) printf(D_80025318, (base + obj * 7)[4], (base + obj * 7)[5]);
    {
        int *o = base + obj * 7;
        *(int *)vert = (int)base + o[0];
        *(int *)norm = (int)base + o[2];
        *(int *)prim = (int)base + o[4];
        return o[5];
    }
}
