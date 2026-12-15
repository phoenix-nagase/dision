#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another. */
extern void *D_800B0F10[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_80039230);

s32 func_80039380(s32 arg0)
{
    return arg0 + 4;
}

void *func_80039388(void *arg) {
    void *s0;

    s0 = arg;
    func_80093944(s0);
    return s0 + 0x20;
}

int *func_800393B0(int *p)
{
    return p + 1;
}

int func_800393B8(int a)
{
    int v;

    while ((v = *(int *)a & 0x7F) != 0) {
        a = ((int (*)())D_800B0F10[v])(a);
    }
    return a;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_80039420);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_80039430);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_800395D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_800396E8);
