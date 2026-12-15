/* claude-sonnet-5-5, round 1 of 4: size differs: retail 668, built 680 (167 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    int f0;
    unsigned char cnt[3];
    char pad7[0x15];
    unsigned short f1C;
    short f1E;
} Unk800BCE88X;

extern Unk800BCE88X *D_800BCE88;
extern unsigned char D_800BCE8E;
extern unsigned char D_800B03AC[];
extern u_long *func_8002D560(u_long *, u_long *, int);

u_long *func_8002CE70(u_long *ot, u_long *out)
{
    unsigned char *e;
    unsigned char *p;
    int i;
    int n = 0;
    int skip = 0;
    int idx = D_800BCE88->f0;
    unsigned short *tp;

    e = D_800B03AC + idx * 20;
    if (idx == 0) {
        if (*(int *)((char *)D_800BCE60 + 0x2C) == 2 && (*(int *)D_800BCE54 & 1))
            return out;
    }
    tp = (unsigned short *)e;
    for (i = 0; i < 3; i++, tp++) {
        int c = ((unsigned char *)D_800BCE88)[4 + i];
        if (c != 0) {
            int q = (c - 1) / e[2];
            int r = (c - 1) % e[2];
            int w = r * e[1];
            unsigned char *a = (unsigned char *)out;
            n++;
            a[3] = 4;
            a[7] = 100;
            a[7] = e[6] ? 0x66 : 100;
            a[4] = e[3];
            a[5] = e[4];
            a[6] = e[5];
            *(unsigned short *)(a + 8) = e[7];
            a[0xC] = 0;
            *(unsigned short *)(a + 0xA) = tp[4];
            *(short *)(a + 0x10) = e[0];
            *(short *)(a + 0x12) = e[1];
            {
                int v = 0x4A16;
                if (D_800BCE88->f0 == 6 && i == 1) {
                    *(short *)(a + 0x12) = 0x8A;
                    v = 0x4A16;
                }
                D_800BCE88->f1E = v;
            }
            *(unsigned short *)(a + 0xE) = ((q & 7) << 6) + 0x4A16;
            a[0xD] = w;
            *(u_long *)a = (*(u_long *)a & 0xFF000000) | (*ot & 0xFFFFFF);
            *ot = (*ot & 0xFF000000) | ((u_long)a & 0xFFFFFF);
            out = (u_long *)(a + 0x14);
            ((unsigned char *)out)[3] = 1;
            out[1] = ((D_800BCE88->f1C + (q >> 1)) & 0x9FF) | 0xE1000200;
            *(u_long *)(a + 0x14) = (*(u_long *)(a + 0x14) & 0xFF000000) | (*ot & 0xFFFFFF);
            *ot = (*ot & 0xFF000000) | ((u_long)out & 0xFFFFFF);
            out = (u_long *)(a + 0x1C);
        }
    }
    if ((e[0xF] & 0x10) && n > 0) {
        if (D_800BCE8E != 0)
            out = func_8002D560(ot, out, D_800BCE8E - 1);
    }
    return out;
}
