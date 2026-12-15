/* claude-sonnet-5-5, round 2 of 5: size differs: retail 660, built 656 (139 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern char *D_800BCE54;
extern int **D_800BCE5C;
extern char *D_800BCE60;
extern s32 D_800C6FD0[];
extern unsigned char D_800C6D80[];

u8 func_80046124(s32 arg0)
{
    int *p;
    int *q;
    int fl;
    int best;
    int bestDist;
    int i;
    int d;
    int v;
    unsigned char *e;

    p = D_800BCE5C[arg0];
    if (arg0 != (*(int *)(D_800BCE54 + 0xC) & 0x3F)) {
        return 0xFF;
    }
    bestDist = 0x100000;
    fl = p[0] & 0x1C0;
    best = 0xFF;
    if (p[0] & 0x80) {
        unsigned char *t;
        int u = *(int *)(D_800BCE60 + 0x394);
        if (u == 0) {
            t = D_800C6D80;
            if (t[3] != 0xFF) goto keep;
        } else {
            t = (unsigned char *)(u + (int)D_800C6D80);
            if (t[2] != 0xFF) {
                if (t[3] != 0xFF) goto keep;
            }
        }
        if (t[1] != arg0) best = 0;
    }
keep:
    if (best == 0xFF) {
        for (i = 2; i < 0x40; i++) {
            q = D_800BCE5C[i];
            if (arg0 == i) continue;
            if ((~q[0]) & 0x4000) {} else continue;
            v = D_800C6FD0[i];
            if (!(v & 1)) continue;
            if (v & 0x800000) continue;
            d = q[0] & 0x1C0;
            if (d == fl || d == 0x100) continue;
            e = D_800C6D80 + i * 4;
            if (e[2] != 0xFF && e[3] != 0xFF) continue;
            e = D_800C6D80 + arg0 * 4;
            if (e[2] == i || e[3] == i) continue;
            if (fl == 0x40 && (v & 0x100) && *(short *)(D_800BCE60 + 0x38C) != 0x1E) continue;
            d = (p[2] - q[2]) >> 12;
            if (d < 0) d = -d;
            if (d > bestDist) continue;
            d = (p[4] - q[4]) >> 12;
            if (d < 0) d = -d;
            if (d > bestDist) continue;
            d = func_80083DFC(p + 2, q + 2);
            if (d < bestDist) {
                best = i;
                bestDist = d;
            }
        }
    }
    return func_800463B8(arg0, best);
}
