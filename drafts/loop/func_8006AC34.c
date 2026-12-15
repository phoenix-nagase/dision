/* claude-sonnet-5-5, round 1 of 4: size differs: retail 748, built 788 (193 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD080;

void func_8006AC34(void) {
    char *b = D_800BD080;
    unsigned fp = *(unsigned *)(b + 0x1548);
    int i;
    char *s2, *s1, *s5, *s4, *s6;
    unsigned s7;
    unsigned s0;
    int a1;

    if (fp == 0) return;
    i = 0;
    s2 = b + 0xC8;
    s1 = b + 0x134;
    s5 = b + 0xE4;
    s4 = b + 0x100;
    s6 = b + 0xF4;
    do {
        s7 = 1 << i;
        if (((~fp) & s7) == 0) {
            s0 = *(unsigned *)s2;
            if (s0 & 0x2000) {
                s0 &= ~0x2000;
                *(unsigned short *)(s1 - 0x3C) += *(unsigned short *)(s1 - 0x10);
            }
            if (s0 & 0x1000) {
                func_80030F64(s6, s2 + 0x58);
                s0 &= ~0x1000;
            }
            if (s0 & 0x4000) {
                func_80030EF8(s2 + 0x48, s6, s4);
                s0 &= ~0x4000;
            }
            if (s0 & 0x40) func_800829BC(s5, s4, 0);
            if (s0 & 0x80) func_800829BC(s5, s4, 1);
            *(unsigned *)s2 = s0;
            *(unsigned short *)(s1 - 0x54) -= 1;
            if (*(short *)(s1 - 0x54) >= 0) {
                if (*(unsigned *)s1 & 0x2000) {
                    func_8007E930(i, *(short *)(s1 - 0x38), s5);
                    i++;
                    goto next;
                }
            } else {
                if (*(unsigned *)s2 & 0x10) func_8006A978(s2, *(int *)(s1 + 0x30));
                if (*(unsigned *)s2 & 0x20) func_8006AAFC(s2);
                if (*(unsigned *)s1 & 0x2000) func_8007E968(i);
                {
                    char *c = D_800BD080 + (*(unsigned *)s1 & 0x3F);
                    c[0x48]--;
                }
                a1 = *(int *)(s1 + 4);
                fp &= ~s7;
                if (a1 != -1) {
                    char *d = D_800BD080 + (a1 & 0x3F);
                    d[0x88]--;
                    if (d[0x88] == 0) {
                        if (a1 & 0x20) {
                            *(unsigned *)(D_800BD080 + 4) &= ~(1 << (a1 & 0x1F));
                        } else {
                            *(unsigned *)D_800BD080 &= ~(1 << (a1 & 0x1F));
                        }
                        if (((~*(unsigned *)s2) & 2) != 0) {
                            Unk800BCE4C *e = D_800BCE5C[a1 & 0x3F];
                            unsigned v = e->f54;
                            if ((v & 0x7FC0) == 0) {
                                e->f54 = v | 0x8000;
                                e->f50 = *(int *)s1;
                            }
                        }
                    }
                }
            }
        }
        i++;
    next:
        s1 += 0xA4;
        s5 += 0xA4;
        s4 += 0xA4;
        s6 += 0xA4;
        s2 += 0xA4;
    } while (i < 0x20);
    *(unsigned *)(D_800BD080 + 0x1548) = fp;
}
