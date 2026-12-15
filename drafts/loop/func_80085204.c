/* claude-sonnet-5-5, round 7 of 7: size differs: retail 692, built 676 (158 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BCEB0;
extern char *D_800BCF90;
extern int D_800B4388[];
extern void func_8008BA8C();
extern void func_8008B310();
extern void func_8008D9F4();
extern void func_800854B8();
extern void func_8008700C();
extern void func_8008B048();
extern void func_8009044C();
extern void func_80092850();

int func_80085204(int a0, int a1)
{
    Unk800BCE54 *p = D_800BCE54;
    int v;

    *(int *)0x1F800000 = a0;
    *(int *)0x1F800004 = a1;
    *(int *)0x1F800008 = ((volatile Unk800BCE54 *)p)->f28->f4;
    *(int *)0x1F80000C = ((volatile Unk800BCE54 *)p)->f28->f8;
    *(int *)0x1F800010 = ((volatile Unk800BCE54 *)p)->f28->fC;
    *(s16 *)0x1F800014 = ((volatile Unk800BCE54 *)p)->f28->f14;
    *(s16 *)0x1F800016 = ((volatile Unk800BCE54 *)p)->f28->f16;
    *(s16 *)0x1F800018 = ((volatile Unk800BCE54 *)p)->f28->f18;
    *(s16 *)0x1F80001A = ((volatile Unk800BCE54 *)p)->f28->f24;
    if ((((volatile Unk800BCE54 *)p)->f28->f50 & 0x870) || (*(u32 *)D_800BCE60 & 0x20000000)) {
        *(int *)(D_800BCF90 + 0x5C8) |= 1;
    }
    v = *(s16 *)((char *)D_800BCE54->f244.f0 + 0x6C);
    if (v) {
        char *s0 = D_800BCF90;
        func_8008BA8C(s0 + 0x5C8, v, -D_800BCEB0[1]);
        if (*(int *)((char *)D_800BCE54->f244.f0 + 0x70)) {
            if (D_800BCE60->f38E == 0x19 && D_800BCE54->f28->f50 == 2) {
                *(int *)(s0 + 0x5C8) |= 4;
            } else {
                func_8008B310(s0 + 0x5C8);
            }
        }
    }
    if (*(u8 *)((char *)D_800BCE54->f244.f0 + 0x6E)) {
        func_8008D9F4();
    }
    v = *(u8 *)((char *)D_800BCE54->f244.f0 + 0x6F);
    if (v > 0 && v < 6) {
        ((void (*)())D_800B4388[v - 1])();
    }
    func_800854B8(D_800BCF90 + 0x600);
    func_8008700C(D_800BCF90 + 0x1098);
    func_8008B048(D_800BCF90 + 0x33C0);
    func_8009044C(D_800BCF90 + 0x3948);
    func_80092850(D_800BCF90 + 0x3964);
    if (*(u8 *)((char *)D_800BCE60 + 0x3A5) || (D_800BCE54->f28->f50 & 0x200)) {
        func_8008FFAC((int *)0x1F800004);
    }
    return *(int *)0x1F800004;
}
