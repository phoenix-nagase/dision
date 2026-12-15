/* claude-sonnet-5-5, round 3 of 6: size differs: retail 444, built 428 (87 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern s16 D_800104AC[];
extern char *D_800BD078;

void func_800660F8(Unk80063E4C *arg0, s32 arg1) {
    char *base;
    int a, v, d, x, y, x2, y2;
    s16 *q;
    Unk800BCE54 *g;
    Unk800C6D60 *p = &D_800C6D60;

    if (p->f1C > 0) {
        v = func_800A70E8();
        a = *(s32 *)((char *)arg0 + 0x20) & 0x3FFF;
        v = (v * D_800104AC[a]) / D_800104AC[a + 0x1000];
        base = D_800BD078;
        y = *(s16 *)((char *)p + 0x16);
        d = (v * 3) >> 2;
        y = y - d;
        x = *(s16 *)((char *)p + 0x14) - d;
        q = (s16 *)(base + 0x954);
        q[5] = y; q[9] = y; q[4] = x + 0x13; q[8] = x; q[12] = x;
        q[13] = y + 0x14;
        x2 = *(s16 *)((char *)p + 0x14) + d;
        q = (s16 *)(base + 0x974);
        q[5] = y; q[9] = y; q[13] = y + 0x14;
        q[4] = x2 - 0x13; q[8] = x2; q[12] = x2;
        x = *(s16 *)((char *)p + 0x14) - d;
        y2 = *(s16 *)((char *)p + 0x16) + d;
        q = (s16 *)(base + 0x994);
        q[4] = x + 0x13; q[5] = y2; q[8] = x; q[9] = y2; q[12] = x;
        q[13] = y2 - 0x14;
        x2 = *(s16 *)((char *)p + 0x14) + d;
        q = (s16 *)(base + 0x9B4);
        q[5] = y2; q[9] = y2;
        q[4] = x2 - 0x13; q[8] = x2; q[12] = x2;
        q[13] = y2 - 0x14;
        g = D_800BCE54;
        *(u32 *)(base + 0x9B4) = (*(u32 *)(base + 0x9B4) & 0xFF000000) | (*(u32 *)g->f10 & 0xFFFFFF);
        *(u32 *)g->f10 = (*(u32 *)g->f10 & 0xFF000000) | ((u32)(base + 0x954) & 0xFFFFFF);
    }
}
