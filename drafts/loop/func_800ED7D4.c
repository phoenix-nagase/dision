/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 172, built 176 (38 word(s) differ word by word) */
#include "common.h"

typedef struct { short x; u16 w[7]; } S1;   /* size 0x10 */
typedef struct { u16 w[12]; } S2;

extern void *D_80112DB0;

void func_800ED7D4(void)
{
    char *base;
    S1 *s;
    S2 *r;
    u16 a3, a0, a2;

    base = (char *)D_80112DB0;
    s = *(S1 **)(base + 0x14);
    *(S1 **)(base + 0x14) = s + 1;
    r = (S2 *)(base + s->x * 0xA0 + 0x52C);
    a3 = r->w[8];
    a0 = r->w[10];
    a2 = r->w[11];
    r->w[0] = 3;
    r->w[1] = s->w[0];
    r->w[2] = s->w[1];
    r->w[4] = a3;
    r->w[6] = a0;
    r->w[7] = a2;
    r->w[5] = r->w[9];
    r->w[3] = s->w[2];
    r->w[8] = s->w[3];
    r->w[9] = s->w[4];
    r->w[10] = s->w[5];
    r->w[11] = s->w[6];
}
