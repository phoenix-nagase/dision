/* z-ai/glm-5.3-flash, round 4 of 7: 50 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_80024580[];
extern char D_800BCE54[];

typedef struct { int v[6]; } S6;

int *func_8005EFF0(int *q, int *p) {
    S6 buf;
    short *idx = *(short **)(D_800BCE54 + 0x288);
    int *a3 = p + 5;
    int i, k;

    buf = *(S6 *)D_80024580;

    for (i = 0; i < 16; i++) {
        k = *idx++;
        p[0] = buf.v[0];
        a3[-4] = buf.v[1];
        a3[-3] = buf.v[2];
        a3[-2] = buf.v[3];
        a3[-1] = buf.v[4];
        a3[0] = buf.v[5];
        a3 += 6;
        *p = (*p & 0xFF000000) | (q[k] & 0xFFFFFF);
        q[k] = (q[k] & 0xFF000000) | ((int)p & 0xFFFFFF);
        p += 6;
    }
    return p;
}
