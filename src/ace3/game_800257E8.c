#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

/* Used by this file alone; defined in another. */
extern char D_80010000[];
extern int D_800B01C4[];

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800257E8", D_80010000);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_800257E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025B00);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025BC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025DDC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025E38);

void func_80025EA0(void)
{
    int *a;
    int b;

    b = func_80027478(func_8002C5E0(0));
    func_8002C7AC(0, (s32 **)b, 0);
    func_8002C580(0);
    a = (int *)func_80027338((void *)b);
    func_8002D96C(a[4]);
    func_8002722C(func_80027338((void *)a[0]), *(s32 *)a[0]);
    func_800271A0(a[1]);
    func_800271A0(a[2]);
    func_8002722C(func_80027338((void *)a[3]), *(s32 *)a[3]);
    DrawSync(0);
    func_800275C8();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80025F68);

void func_80025FE8(void)
{
    DrawSync(0);
    VSyncCallback(0);
    CdFlush();
    func_80027064();
    StopCARD();
    ResetGraph(3);
    StopCallback();
    printf(D_80010000);
}

s32 func_80026044(void)
{
    return 0x60000004;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026050);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_800260C0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", main);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_80026350);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_800257E8", func_8002654C);

int func_800265F0(short *a0, short *a1)
{
    while (*a0 == *a1)
    {
        if (*(unsigned short *)a0 == 0)
            return 0;
        a0++;
        a1++;
    }
    return *a0 - *a1;
}

int func_80026628(int a0)
{
    unsigned i;
    int *p;

    i = 0;
    p = D_800B01C4;
    for (;;)
    {
        if (func_800265F0((short *)a0, (short *)p[1]) == 0)
            return p[0];
        i = i + 1;
        if (i < 2)
        {
            p += 2;
            continue;
        }
        return -2;
    }
}
