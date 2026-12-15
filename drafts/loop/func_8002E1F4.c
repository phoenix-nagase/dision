/* claude-sonnet-5-5, round 2 of 5: size differs: retail 800, built 796 (125 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8002D844(int a);
extern int func_8002D80C(int a);
extern void func_8002F1E0(void);
extern void func_8002F2CC(void);
extern void func_8002E0D0(int a);
extern void func_8002DF98(int a);
extern int SpuGetAllKeysStatus(char *s);

void func_8002E1F4(void)
{
    char status[24];
    int i;
    int mask;
    int v;
    int d;
    unsigned char *c;
    unsigned char t;

    v = func_8002CAD0() & 0x7FF;
    if (v == 0x1E6 || (unsigned)(v - 0x23) < 0x24) {
        func_8002D844(*(unsigned char *)((char *)D_800BCE60 + 0x399));
    } else {
        func_8002D844(*(unsigned char *)((char *)D_800BCE60 + 0x398));
    }
    if (*(int *)D_800BCE60 & 0x20000000)
        func_8002D80C(0);
    else
        func_8002D80C(0x3FFF);
    if (~*(int *)D_800BCE60 & 0x20000000)
        func_8002F1E0();
    func_8002F2CC();
    mask = 0;
    for (i = 0, c = (unsigned char *)D_800C5830; i < 24; i++, c += 0x14) {
        if (c[1] & 1) {
            mask |= 1 << i;
            c[1] &= 0xFE;
            func_8002E0D0(i);
            if (c[1] & 0x10)
                c[1] &= 0xEF;
        }
        if (*(short *)(c + 0x12) > 0) {
            d = c[0x10] - c[0x11];
            c[0x11] = c[0x11] + d / *(short *)(c + 0x12);
            if (*(short *)(c + 0x12) > 0)
                *(short *)(c + 0x12) = *(short *)(c + 0x12) - 1;
        } else {
            c[0x11] = c[0x10];
        }
        if (c[0x11] != 0x80)
            c[1] |= 0x10;
        if (c[1] & 0x10) {
            func_8002DF98(i);
            c[1] &= 0xEF;
        }
    }
    SpuSetKey(1, mask);
    SpuGetAllKeysStatus(status);
    for (i = 0, c = (unsigned char *)D_800C5830; i < 24; i++, c += 0x14) {
        t = status[i];
        if (t == 1) {
            c[2] = 8;
        } else if (t != 2) {
            if (t == 0) {
                if (c[3]) {
                    c[1] = 4;
                }
            } else {
                if (c[2] == 0 || (c[2] -= 1, c[2] == 0))
                    func_8002DDA8(i);
            }
        }
    }
    for (i = 0, c = (unsigned char *)D_800C5830; i < 24; i++, c += 0x14) {
        if (c[1] & 4)
            func_8002E5B4(i);
    }
    mask = 0;
    for (i = 0, c = (unsigned char *)D_800C5830; i < 24; i++, c += 0x14) {
        if (c[1] & 2)
            mask |= 1 << i;
    }
    SpuSetKey(0, mask);
}
