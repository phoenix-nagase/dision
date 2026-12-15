/* z-ai/glm-5.3-flash, round 7 of 7: size differs: retail 196, built 200 (50 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

typedef struct { char d[12]; } S12;

extern char D_80010380[];
extern char *D_800BCE60;

void func_800294C4(int arg)
{
    char *p;
    S12 buf;
    char *t;

    if ((*(int *)(D_800BCE60 + 0x120) & 3) != 3)
        return;
    p = func_8002939C(3);
    if (p == 0)
        return;
    buf = *(S12 *)D_80010380;
    arg = arg - 1;
    if ((unsigned)arg >= 6) {
        *p = 0;
        return;
    }
    t = &buf.d[arg * 2];
    p[2] = t[0];
    p[0] = t[1];
    if (arg == 2)
        return;
    p[1] = 1;
}
