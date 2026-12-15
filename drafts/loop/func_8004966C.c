/* claude-sonnet-5-5, round 6 of 7: 9 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_80044188();
extern int func_80044034();
extern int func_80044360();

int func_8004966C(int i)
{
    int *s0;
    unsigned char *s1;
    int v[4];
    int o[4];
    short r[2];
    int t;

    s0 = (int *)D_800BCE5C[i];
    D_800C6FD0[i] |= 0x20;
    s1 = (unsigned char *)D_800BCEC0 + i * 184;
    switch (s1[0x64]) {
    case 0:
        {
            int d;
            v[0] = *(int *)(s1 + 0x68) >> 12;
            v[2] = *(int *)(s1 + 0x70) >> 12;
            d = func_80030D54(v[0], v[2]);
            d = s0[3] - d;
            if (d < 0) d = -d;
            if (d > 0x400) {
                s1[0x64] = 1;
            } else {
                s1[0x64] = 2;
            }
        }
        break;
    case 1:
        v[0] = *(int *)(s1 + 0x68);
        v[1] = s0[3];
        v[2] = *(int *)(s1 + 0x70);
        func_80044F94(s0 + 2, v, (VECTOR *)o);
        t = func_80045090(o);
        func_80044188(i, o, (short)t, r);
        t = r[0];
        if (t < 0) t = -t;
        if (t < 16) {
            t = r[1];
            if (t < 0) t = -t;
            if (t < 16) {
                s1[0x64] = 2;
            }
        }
        break;
    case 2:
        if (func_80044034(i) == 0) {
            s1[0x64] = 3;
        }
        break;
    case 3:
        {
            int d;
            int lim;
            int a;
            func_80044360(i, s1 + 0x68);
            lim = 0x7FFFF;
            a = s0[3];
            d = a - *(int *)(s1 + 0x6C);
            if (d < 0) d = -d;
            if (!(lim < d)) {
                s1[0x64] = 4;
            }
        }
        break;
    case 4:
        s1[0x63] = 0xFF;
        break;
    default:
        s1[0x64] = 0;
        break;
    }
}
