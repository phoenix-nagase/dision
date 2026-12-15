/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_80077768(Unk800BCE54_28 *arg0, s32 arg1);

void *func_80038F00(void *arg0) {
    Unk800BCE54_28 *s0;
    Unk800BCE4C **p;
    Unk800BCE4C *a2ptr;
    int v0, a3, a1, a2, v1;
    u32 word;

    s0 = D_800BCE54->f28;
    v0 = *(s16 *)((char *)arg0 + 2);
    a3 = s0->f24;
    a1 = s0->f28;
    a2 = s0->f2A;
    v1 = 0;
    if (v0 != 0 && a3 != v0) {
        a3 = v0;
        v1 = 1;
    }
    v0 = *(s16 *)((char *)arg0 + 4);
    if (v0 != 0 && a1 != v0) {
        a1 = v0;
        v1 = 2;
    }
    v0 = *(s16 *)((char *)arg0 + 6);
    if (v0 != 0 && a2 != v0) {
        a2 = v0;
        v1 = 2;
    }
    if (v1 == 1) {
        func_80077768(s0, a3);
    } else if (v1 == 2) {
        func_800777B0(s0, a1, a2, a3, *(s32 *)((char *)D_800BCE54 + 0x288));
    }
    a1 = 0x2000;
    word = *(u32 *)arg0;
    v1 = (word >> 8) & 3;
    p = D_800BCE5C;
    a2ptr = p[0];
    if (v1 != 0) {
        a2ptr = p[(word >> 8) & 0x3F];
        if (v1 == 1) {
            a1 = 1;
        } else if (v1 == 2) {
            a1 = 2;
        }
    }
    func_800793C4(s0, a1, a2ptr);
    return (void *)((char *)arg0 + 8);
}
