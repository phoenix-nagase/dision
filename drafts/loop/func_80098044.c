/* claude-sonnet-5-5, round 2 of 5: size differs: retail 712, built 732 (154 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"

extern s16 D_800B7106[];
extern void *D_800BCF90;
extern int func_8008FAA8();
extern void func_80098414();
extern void func_80098850();
extern void func_80084978();

u32 *func_80098044(u32 *a0, int a1)
{
    u32 *sp = (u32 *)0x1F800000;
    int s4 = *(int *)((char *)D_800BCE60 + 0x28);
    int a;
    int a3;
    u32 *s0;
    u32 *s1;
    u32 *p1;
    u32 *p2;
    int flag;

    a = ((s4 * 0x1E00) / 450) % 0x1E00;
    if (a > 0x800) {
        a = 0x800;
    }
    a3 = D_800B7106[(a & 0xFFF) * 2];
    if (a3 < 0) {
        a3 = -a3;
    }
    a3 = 0x12AA - a3;
    if (a3 < 0x72E) {
        a3 = 0x72E;
    }
    s0 = (u32 *)func_8008FAA8((char *)a0 - 0x3FFC, a1, 0, a3);
    s1 = s0 + 2;
    sp[0] = (u32)a0;
    sp[1] = (u32)s1;
    sp[2] = D_800BCE54->f28->f4;
    sp[3] = D_800BCE54->f28->f8;
    sp[4] = D_800BCE54->f28->fC;
    *(u16 *)((char *)sp + 0x1A) = D_800BCE54->f28->f24;
    p1 = s0 + 4;
    p2 = s0 + 8;
    s0[2] = ((u32)p1 & 0xFFFFFF) | 0x1000000;
    s1[1] = 0xE1000200;
    s0[4] = ((u32)p2 & 0xFFFFFF) | 0x4000000;
    p1[1] = 0x60000000;
    p1[2] = 0xFF88FF60;
    p1[3] = 0xF00140;
    sp[1] = (u32)p2;
    gte_SetRotMatrix(&D_800BCE54->f4C);
    gte_SetTransMatrix(&D_800BCE54->f4C);
    func_80098414(sp, s4);
    func_80098850(sp);
    flag = (*(int *)((char *)D_800BCF90 + 0x5C8) & 4) != 0;
    if (sp[1] == (u32)s1) {
        s0[0] = 0x1000000;
        s0[1] = 0xE6000000 | flag;
        *a0 = (*a0 & 0xFF000000) | ((u32)s0 & 0xFFFFFF);
        s0 = s0 + 2;
    } else {
        u32 *t;
        s0[0] = ((u32)s1 & 0xFFFFFF) | 0x1000000;
        s0[1] = 0xE6000001;
        t = (u32 *)sp[1];
        p1 = t + 2;
        t[0] = ((u32)p1 & 0xFFFFFF) | 0x1000000;
        t[1] = 0xE1000220;
        t[2] = 0x1000000;
        p1[1] = 0xE6000000 | flag;
        *a0 = (*a0 & 0xFF000000) | ((u32)s0 & 0xFFFFFF);
        s0 = p1 + 2;
    }
    *(int *)((char *)D_800BCF90 + 0x5C8) = 0;
    func_80084978((char *)a0 - 0x3FF8, 0xFFF);
    return s0;
}
