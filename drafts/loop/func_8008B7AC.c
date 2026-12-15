/* claude-sonnet-5-5, round 3 of 6: size differs: retail 736, built 764 (181 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern unsigned char D_800B440C[];

void func_8008B7AC(char *P, int *b)
{
    unsigned char *t = D_800B440C;
    unsigned char *t4 = t + 4;
    char *p = (char *)b[1];
    int n = 0;
    int d, i, type, w, k, a3, col;
    char *q;
    short x, y;

    do {
        d = *(int *)(P + 0x10) - t4[-3];
        if (d > 0) {
            col = d | (d << 16) | (d << 8);
            w = *(short *)(t4 + 2);
            *(short *)(P + 0x1C) = (*(short *)(P + 8) * w) / 4096;
            *(short *)(P + 0x1E) = (*(short *)(P + 0xA) * w) / 4096;
            type = t[0];
            if (type < 2) {
                a3 = type * 32 + 0xC0;
                *(short *)(P + 0x2C) = a3 | 0x3F00;
                *(int *)(P + 0x28) = (type * 32 + 0xDF) | 0x382000;
                *(short *)(P + 0x2E) = (type * 32 + 0xDF) | 0x3F00;
                *(int *)(P + 0x24) = (*(unsigned short *)(t4 - 2) << 16) | (a3 | 0x2000);
                w = *(short *)t4;
                for (i = 0; i < 4; i++) {
                    q = p + 0x28;
                    *(int *)p = (((unsigned)q << 8) >> 8) | 0x09000000;
                    *(int *)(p + 4) = col | 0x2E000000;
                    *(int *)(p + 0xC) = *(int *)(P + 0x24);
                    *(int *)(p + 0x14) = *(int *)(P + 0x28);
                    *(short *)(p + 0x1C) = *(short *)(P + 0x2C);
                    *(short *)(p + 0x24) = *(short *)(P + 0x2E);
                    *(int *)(p + 0x20) = *(int *)(P + 0x1C);
                    x = *(short *)(P + 0x1C);
                    if (i & 1)
                        *(short *)(p + 0x18) = x + w;
                    else
                        *(short *)(p + 0x18) = x - w;
                    *(short *)(p + 8) = *(short *)(p + 0x18);
                    *(short *)(p + 0x10) = *(short *)(P + 0x1C);
                    y = *(short *)(P + 0x1E);
                    if (i >> 1)
                        *(short *)(p + 0x12) = y + w;
                    else
                        *(short *)(p + 0x12) = y - w;
                    *(short *)(p + 0xA) = *(short *)(p + 0x12);
                    *(short *)(p + 0x1A) = *(short *)(P + 0x1E);
                    p = q;
                }
            } else {
                k = (type & 1) << 4;
                a3 = k + 0xE0;
                q = p + 0x28;
                *(int *)p = (((unsigned)q << 8) >> 8) | 0x09000000;
                *(int *)(p + 4) = col | 0x2E000000;
                *(int *)(p + 0x14) = (k + 0xEF) | 0x380000;
                *(short *)(p + 0x1C) = a3 | 0xF00;
                *(short *)(p + 0x24) = (k + 0xEF) | 0xF00;
                *(int *)(p + 0xC) = (*(unsigned short *)(t4 - 2) << 16) | a3;
                w = *(short *)t4;
                *(short *)(p + 8) = *(unsigned short *)(P + 0x1C) - w;
                *(short *)(p + 0xA) = *(unsigned short *)(P + 0x1E) - w;
                *(short *)(p + 0x10) = *(unsigned short *)(P + 0x1C) + w;
                *(short *)(p + 0x12) = *(unsigned short *)(P + 0x1E) - w;
                *(short *)(p + 0x18) = *(unsigned short *)(P + 0x1C) - w;
                *(short *)(p + 0x1A) = *(unsigned short *)(P + 0x1E) + w;
                *(short *)(p + 0x20) = *(unsigned short *)(P + 0x1C) + w;
                *(short *)(p + 0x22) = *(unsigned short *)(P + 0x1E) + w;
                p = q;
            }
        }
        n++;
        t += 8;
        t4 += 8;
    } while (n < 10);

    {
        char *last = p - 0x28;
        char *o = (char *)b[0];
        *(unsigned *)(last) = (*(unsigned *)last & 0xFF000000) | (*(unsigned *)o & 0xFFFFFF);
        *(unsigned *)o = (*(unsigned *)o & 0xFF000000) | ((unsigned)b[1] & 0xFFFFFF);
        b[1] = (int)p;
    }
}
