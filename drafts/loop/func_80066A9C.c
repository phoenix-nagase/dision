/* claude-sonnet-5-5, round 3 of 6: size differs: retail 380, built 352 (94 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

u_long *func_80066A9C(s32 arg0, s32 *arg1, s32 *arg2, u_long *arg3) {
    s32 *a;
    s32 *b;
    s16 *o;
    s32 n;
    s32 v, w;
    s32 r0, r1, r2;

    gte_mtc2(arg0, 8);
    n = arg1[0];
    arg3[0] = n;
    a = arg1 + 1;
    b = arg2 + 1;
    o = (s16 *)(arg3 + 1);
    do {
        v = a[0];
        w = b[0];
        gte_mtc2((s16)v, 9);
        gte_mtc2(v >> 16, 10);
        gte_mtc2(((s16 *)a)[6], 11);
        gte_ctc2((s16)w, 21);
        gte_ctc2(w >> 16, 22);
        gte_ctc2(((s16 *)b)[6], 23);
        gte_intpl();
        gte_mfc2(r0, 9);
        gte_mfc2(r1, 10);
        gte_mfc2(r2, 11);
        o[0] = r0;
        o[1] = r1;
        o[8] = r2;

        v = a[1];
        w = b[1];
        gte_mtc2((s16)v, 9);
        gte_mtc2(v >> 16, 10);
        gte_mtc2(a[3] >> 16, 11);
        gte_ctc2((s16)w, 21);
        gte_ctc2(w >> 16, 22);
        gte_ctc2(b[3] >> 16, 23);
        gte_intpl();
        gte_mfc2(r0, 9);
        gte_mfc2(r1, 10);
        gte_mfc2(r2, 11);
        o[2] = r0;
        o[3] = r1;
        o[9] = r2;

        v = a[2];
        w = b[2];
        gte_mtc2((s16)v, 9);
        gte_mtc2(v >> 16, 10);
        gte_mtc2(((s16 *)a)[8], 11);
        gte_ctc2((s16)w, 21);
        gte_ctc2(w >> 16, 22);
        gte_ctc2(((s16 *)b)[8], 23);
        gte_intpl();
        a += 5;
        b += 5;
        gte_mfc2(r0, 9);
        gte_mfc2(r1, 10);
        gte_mfc2(r2, 11);
        o[4] = r0;
        o[5] = r1;
        o[10] = r2;
        o += 10;
        n -= 3;
    } while (n > 0);
    return (u_long *)o;
}
