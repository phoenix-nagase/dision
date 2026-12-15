/* claude-sonnet-5-5, round 2 of 5: size differs: retail 668, built 684 (162 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 *D_800BCEEC;
extern u8 *D_800BCEF4;
extern s32 *D_800BD080[];
extern void func_8004BDA8(int);
extern void func_8004BD18(int, int, void *);

int func_8004BA7C(int arg0)
{
    u8 list[8];
    u8 *t0;
    u8 *s1;
    u8 *a2;
    int a3 = 0;
    int i = 0;
    s32 *p;
    u8 *s0;

    t0 = D_800BCEEC + arg0 * 12;
    s1 = D_800BCEF4 + arg0 * 12;
    if (*(u16 *)(t0 + 2) != 0) {
        a2 = t0;
        do {
            if (D_800C6FD0[a2[4]] & 1) {
                if (a3 == 0) {
                    s1[6] = a2[4];
                    D_800C6FD0[a2[4]] &= 0xFFEFFFFF;
                } else {
                    D_800C6FD0[a2[4]] |= 0x100000;
                }
                list[a3] = a2[4];
                a3++;
                if (s1[7] != 1) {
                    if (*D_800BD080[0] & (1 << a2[4])) {
                        s1[7] = 1;
                        *(s32 *)(s1 + 8) = 0;
                    }
                }
            }
            i++;
            a2++;
        } while (i < *(u16 *)(t0 + 2));
    }
    *(u16 *)(s1 + 4) = a3;
    if ((a3 & 0xFFFF) < 2)
        func_8004BDA8(arg0);
    p = (s32 *)D_800C6ED0[s1[6]];
    if (p == 0)
        return 1;
    if (s1[7] != 1 && (*p & 0x20)) {
        s1[7] = 1;
        *(s32 *)(s1 + 8) = 0;
    }
    i = 1;
    if (i < *(u16 *)(s1 + 4)) {
        do {
            s0 = (u8 *)D_800BCEC0 + list[i] * 184;
            if (s1[7] == 1) {
                if (*(s32 *)(s1 + 8) == 0) {
                    s0[0x63] = 12;
                    s0[0x3D] = 0x17;
                    s0[0x61] = 0;
                    *(s16 *)(s0 + 0x78) = 0x1000;
                    *(s16 *)(s0 + 0x7A) = 0;
                    *(s16 *)(s0 + 0x7C) = *(s32 *)(s0 + 0x44) >> 7;
                }
                if (*(s32 *)s0 & 0x400000) {
                    func_8004BDA8(arg0);
                    s0[0x3D] = 0xFF;
                    s0[0x63] = 0xFF;
                }
            } else {
                s0[0x3D] = 3;
                s0[0x3F] = s1[6];
                func_8004BD18(*(u16 *)(s1 + 4), i, s0 + 0x44);
            }
            i++;
        } while (i < *(u16 *)(s1 + 4));
    }
    *(s32 *)(s1 + 8) = *(s32 *)(s1 + 8) + 1;
}
