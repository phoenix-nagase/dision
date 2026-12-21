/* Earlier trial before updating the packet types. claude-sonnet-5-5, round 1 of 4: 48 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern const DR_MOVE stripMovePacket;

u_long *func_8005EFF0(u_long *q, u_long *p) {
    DR_MOVE buf;
    short *idx;
    u_long *a3 = p + 5;
    int i, k;

    buf = stripMovePacket;
    idx = D_800BCE54->f288;

    for (i = 0; i < 16; i++) {
        k = *idx++;
        p[0] = buf.tag;
        a3[-4] = buf.code[0];
        a3[-3] = buf.code[1];
        a3[-2] = buf.code[2];
        a3[-1] = buf.code[3];
        a3[0] = buf.code[4];
        a3 += 6;
        *p = (*p & 0xFF000000) | (q[k] & 0xFFFFFF);
        q[k] = (q[k] & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
        p += 6;
    }
    return p;
}
