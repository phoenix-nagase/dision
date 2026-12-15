/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 232, built 236 (51 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

typedef struct {
    DRAWENV *draw;
    DISPENV *disp;
    char pad[8];
    u_long ot[5];
    int f24;
    int f28;
    char pad2[0x1014 - 0x2C];
} S58;

typedef struct {
    int f0;
    int f4;
    char pad[0x20];
    int f24;
    int f28;
} S60;

extern S58 *D_800BCE58;
S60 * volatile D_800BCE60; /* pointer itself volatile: reloaded from $gp each use */

void func_800260C0(void)
{
    S58 *s;
    S60 *p;
    int f0;

    p = D_800BCE60;
    s = &D_800BCE58[p->f4];
    PutDispEnv(s->disp);
    PutDrawEnv(s->draw);
    p = D_800BCE60;
    if (!(~p->f0 & 4)) {
        DrawOTag(s->ot);
    }
    p = D_800BCE60;
    f0 = p->f0;
    if (~f0 & 0x20000000) {
        if (~f0 & 0x2000000) {
            p->f28 = p->f28 + 1;
        } else {
            p->f0 = f0 & 0xFDFFFFFF;
        }
        p = D_800BCE60;
    }
    p->f24 = p->f24 + 1;
}
