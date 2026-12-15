/* claude-sonnet-5-5, round 2 of 2: size differs: retail 296, built 292 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_80077768(void *a, int b);

Unk800BCE4C *func_80038F00(short *p)
{
    Unk800BCE54_28 *s0;
    int a3, a1, a2, mode;
    unsigned w, sel;
    Unk800BCE4C *r;

    s0 = D_800BCE54->f28;
    a3 = s0->f24;
    a1 = s0->f28;
    a2 = s0->f2A;
    mode = 0;
    if (p[1] != 0 && a3 != p[1]) {
        a3 = p[1];
        mode = 1;
    }
    if (p[2] != 0 && a1 != p[2]) {
        a1 = p[2];
        mode = 2;
    }
    if (p[3] != 0 && a2 != p[3]) {
        a2 = p[3];
        mode = 2;
    }
    if (mode == 1) {
        func_80077768(s0, a3);
    } else if (mode == 2) {
        func_800777B0(s0, a1, a2, a3, *(int *)((char *)D_800BCE54 + 0x288));
    }
    a1 = 0x2000;
    w = *(unsigned *)p;
    sel = (w >> 8) & 3;
    r = D_800BCE5C[0];
    if (sel != 0) {
        r = *(Unk800BCE4C **)((char *)D_800BCE5C + ((w >> 8) & 0xFC));
        if (sel == 1)
            a1 = 1;
        else if (sel == 2)
            a1 = 2;
    }
    func_800793C4(s0, a1, r);
    return (Unk800BCE4C *)(p + 4);
}
