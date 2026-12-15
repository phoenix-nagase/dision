/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 169 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

struct S0_80026BA4 {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u16 f8;
    u16 fA;
    u8 fC;
    u8 fD;
    u16 fE;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
};

struct S3_80026BA4 {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    struct S0_80026BA4 *f4;
    u8 pad8[6];
    u8 fE;
};

void func_80026BA4(u16 *p, struct S3_80026BA4 *q)
{
    struct S0_80026BA4 *s;
    u16 v;
    int x;
    u16 nv;
    u16 old;
    int a1;
    int a0;
    u8 buf[2];

    s = q->f4;
    v = *p;
    p++;
    s->fD = 0;
    if (s->fC == 0 && (~v & 0xFF) == 0xFF) {
        if (func_8002685C(q)) {
            x = v;
            goto L3C;
        }
        v = 0;
    } else {
        if (q->fE == 0) {
            x = v;
            goto L3C;
        }
        if (func_8002685C(q)) {
            q->fE = 0;
            goto L38;
        }
    }
    s->fD = 2;
L38:
    x = v;
L3C:
    if ((~x & 0xFF) == 0xFF) {
        v = x >> 8;
        if (s->fC != 0) {
            if (s->fA != 0) {
                PadGetState(q->f0);
                if (PadInfoMode(q->f0, 2, 0) != s->fA) {
                    v = 0;
                    s->fD = 4;
                    q->f1 = 1;
                    q->fE = 1;
                }
            }
        }
        s->fC = v;
        nv = *p;
        old = s->fE;
        nv = ~nv;
        s->fE = nv;
        s->f10 = nv & ~old;
        p++;
        switch (v) {
        case 0x23:
        case 0x53:
        case 0x73:
            a1 = p[0];
            a0 = p[1];
            s->f12 = a1 >> 8;
            s->f14 = a1 & 0xFF;
            s->f16 = (u16)a0 >> 8;
            s->f18 = a0 & 0xFF;
            return;
        case 0x12:
            a1 = p[0];
            buf[0] = a1 >> 8;
            buf[1] = a1;
            s->f12 = (signed char)buf[0];
            s->f14 = (signed char)buf[1];
            s->f16 = s->f16 + s->f12;
            s->f18 = s->f18 + s->f14;
            return;
        case 0x63:
            a1 = p[0];
            a0 = p[1];
            s->f18 = 0;
            s->f16 = 0;
            s->f12 = a1;
            s->f14 = a0;
            return;
        case 0xE3:
            a1 = p[0];
            a0 = p[1];
            old = s->f12;
            s->f18 = 0;
            s->f16 = a1 - old;
            s->f12 = a1;
            s->f14 = a0;
            return;
        case 0x43:
            break;
        default:
            break;
        }
    } else {
        if (s->fC == 0)
            s->fD = 1;
        else
            s->fD = 8;
        q->f1 = 0;
        s->f0 = 0;
        s->f1 = 0;
        s->f7 = 0;
        s->f6 = 0;
        s->f5 = 0;
        s->f4 = 0;
        s->f3 = 0;
        s->f2 = 0;
        s->f8 = 0;
        s->fA = 0;
        s->fC = 0;
        s->f10 = 0;
        s->fE = 0;
    }
    s->f18 = 0;
    s->f16 = 0;
    s->f14 = 0;
    s->f12 = 0;
}
