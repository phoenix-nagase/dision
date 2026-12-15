/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 80, built 84 (21 word(s) differ word by word) */
#include "common.h"

typedef struct {
    int pad[0x5B];              /* 0x000..0x16C */
    unsigned short data[3];     /* 0x16C */
} S_80112DC4;

extern S_80112DC4 *D_80112DC4;

int func_800DEDA0(int idx, int a1, short *out)
{
    S_80112DC4 *p = &D_80112DC4[idx];
    unsigned short *f = &p->data[a1 * 3];

    out[0] = f[0];
    out[1] = f[1];
    return 1;
}
