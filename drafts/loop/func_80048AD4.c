/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 124 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern u8 *D_800BCF1C;

struct ace3rec {
    short count;
    u8 b0;
    u8 b1;
    short h0;
    short h1;
};

extern struct ace3rec D_800BCEE0[];

extern void func_8005E460(u8, u8, short);

int func_80048AD4(int idx)
{
    struct ace3rec *p = &D_800BCEE0[D_800BCF1C[idx]];

    while (p->count != 0) {
        func_8005E460(p->b0, p->b1, p->h0);
        p++;
    }
    return 0;
}
