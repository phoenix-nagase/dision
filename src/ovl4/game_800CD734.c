#include "common.h"
#include "ovl4/functions.h"

/* Used by this file alone; defined in another. */
extern int *D_800D1544;

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CD734);

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CD780);

void func_800CDEFC(void)
{
    unsigned i;
    int *p;
    char *b;

    b = (char *)D_800D1544;
    b[0x451] = 0;
    b[0x450] = 0;
    p = (int *)D_800D1544 + 1;
    for (i = 0; i < 0x113; i++) {
        *p = 0;
        p++;
    }
}

void func_800CDF38(void)
{
    int *base;
    int *src;
    int *dst;
    unsigned i;

    base = D_800D1544;
    dst = base + 1;
    src = base + 0xC;
    for (i = 0; i < 0x108; i++)
    {
        *dst = *src;
        dst++;
        src++;
    }
    for (i = 0; i < 0xB; i++)
    {
        *dst = 0;
        dst++;
    }
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CDF88);

void func_800CDFDC(void)
{
    *(unsigned char *)(D_800D1544 + 0x114) = 0;
}

void func_800CDFEC(void)
{
    unsigned char *p = (unsigned char *)D_800D1544;
    unsigned char v;

    v = p[0x450];
    if (v == 0)
    {
        p[0x450] = 0x2B;
        p = (unsigned char *)D_800D1544;
        v = p[0x451];
        if (v == 0)
        {
            p[0x450] = 0;
            return;
        }
        p[0x451] = v - 1;
        return;
    }
    p[0x450] = v - 1;
}

void func_800CE040(void)
{

    func_800CDFEC();
    func_800CE154(0x20);
    func_800CDFEC();
}

void func_800CE070(int a0, int a1)
{
    if (a0 < 0)
        a0 = 0;
    if (a0 >= 0x2C)
        a0 = 0x2B;
    if (a1 < 0)
        a1 = 0;
    if (a1 >= 0x19)
        a1 = 0x18;
    /* D_800D1544 is re-read before each store: access it through a volatile cast */
    *(char *)(*(int *)&D_800D1544 + 0x450) = a0;
    *(char *)(*(int *)&D_800D1544 + 0x451) = a1;
}
