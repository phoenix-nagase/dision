/* claude-sonnet-5-5, round 4 of 7: 22 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 D_800C6D80[];

void func_80038100(void) {
    int i;
    int off;
    Unk800BCEC0 *cb;
    Unk800BCE4C **ents;
    Unk800BCE4C **ep;
    u8 *t;
    s32 *fl;
    int n = 0xFF;

    t = D_800C6D80 + 8;
    off = 8;
    fl = (s32 *)((char *)D_800C6FD0 + off);
    cb = D_800BCEC0 + 2;
    ents = D_800BCE5C;
    ep = (Unk800BCE4C **)((char *)ents + off);

    for (i = 2; i < 32; i++, t += 4, off += 4, cb++, fl++, ep++) {
        Unk800BCE4C *a = *ep;
        u32 v;
        u32 f;
        *(u32 *)a &= 0xFFFF7FFF;
        if ((~*(u32 *)a & 0x4000) == 0) {
            f = *fl & 0xFFFBFFFF;
            *fl = f;
            if (a->f4E >= 10000 && (f & 0x800000) && (*(u32 *)a & 0x80)) {
                *fl = f | 0x40000;
            }
            v = *fl;
            if ((v & 0x400000) == 0) {
                if (v & 1) {
                    if ((v & 0x10)
                        || (**(u32 **)((char *)D_800C6ED0 + off) & 0x80)
                        || (*(Unk800BCE4C **)((char *)ents + off))->f4E <= 0
                        || cb->f60 == 0)
                        *(u32 *)a |= 0x8000;
                    if (t[2] != n && (*(u32 *)ents[t[2]] & 0x40))
                        *(u32 *)a |= 0x8000;
                    if (t[3] != n) {
                        if (*(u32 *)ents[t[3]] & 0x40)
                            *(u32 *)a |= 0x8000;
                    }
                } else if (v & 2) {
                    *(u32 *)a |= 0x8000;
                }
            }
        }
    }
}
