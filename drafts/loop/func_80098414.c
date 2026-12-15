/* claude-sonnet-5-5, round 6 of 7: size differs: retail 768, built 760 (167 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

extern void func_8009830C(int a, int b, int c);
extern short D_800B7106[];

void func_80098414(int *arg0, int arg1)
{
    int i;
    int j;
    int base;
    int *buf;
    int *prim;
    int *p0;
    int *p1;
    int v;
    int *q0;
    int *q1;
    int a, b, c, d;

    (void)&arg0;
    buf = arg0 + 7;
    gte_ReadRotMatrix((MATRIX *)buf);
    v = D_800B7106[(arg1 << 6) & 0x1FC0];
    v = (v + 0x1000) / 64;
    gte_SetGeomScreen(v + 0x80);
    buf[18] = (v + 0x80) << 11;
    func_8005E7EC(0x2710, 0x4E20, ((short *)arg0)[0x1A / 2]);
    for (i = 0; i < 20; i++) {
        int w = *(int *)((char *)D_800B7106 - 2 + i * 0x330);
        ((short *)buf)[0x4C / 2 + i * 2] = w >> 17;
        ((short *)buf)[0x4E / 2 + i * 2] = (short)w >> 1;
    }
    buf[19 + 20] = buf[19];
    base = 0x3000 - ((arg1 << 7) & 0x3FF);
    prim = (int *)arg0[1];
    func_8009830C((int)buf, (int)(buf + 40), base);
    base -= 0x400;
    for (i = 0; i < 24; i++) {
        p1 = (int *)((char *)buf + 0xA0 + (((i + 1) & 1) * 0xFC));
        p0 = (int *)((char *)buf + 0xA0 + ((i & 1) * 0xFC));
        func_8009830C((int)buf, (int)p1, base);
        q0 = p0 + 4;
        q1 = p1 + 4;
        a = p0[0];
        c = p1[0];
        for (j = 0; j < 20; j++) {
            int x0 = a, x1 = c;
            a = q0[-1];
            c = q1[-1];
            if (x0 == -1 || x1 == -1 || a == -1 || c == -1) {
            } else if (!(x0 & x1 & a & c)) {
                int *n = prim + 13;
                prim[0] = ((unsigned)n & 0xFFFFFF) | 0x0C000000;
                prim[1] = q0[-2];
                prim[4] = q0[1];
                prim[2] = q0[-3];
                prim[5] = q0[0];
                prim[7] = q1[-2];
                prim[10] = q1[1];
                b = q1[-3];
                d = q1[0];
                *(short *)((char *)prim + 0x24) = -0x4100;
                prim[3] = 0x4ED68000;
                prim[6] = 0x19803F;
                *(short *)((char *)prim + 0x30) = -0x40C1;
                prim[8] = b;
                prim[11] = d;
                prim = n;
            }
            q0 += 3;
            q1 += 3;
        }
        base -= 0x400;
    }
    arg0[1] = (int)prim;
    gte_SetRotMatrix((MATRIX *)buf);
    gte_SetGeomScreen(((unsigned short *)arg0)[0x1A / 2]);
}
