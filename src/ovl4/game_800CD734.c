#include "common.h"
#include "ovl4/functions.h"
#include "ovl4/variables.h"

/* State of the sample music player. */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
} Ovl4Player;

extern Ovl4Player *D_800D1518;
extern void *func_80027410(int);

void func_800CD734(void)
{
    D_800D1518 = func_80027410(sizeof(Ovl4Player));
    D_800D1518->fC = 0x3FFF;
    D_800D1518->f4 = 0;
    D_800D1518->f8 = 0;
    D_800D1518->f0 = 0;
    D_800D1518->f10 = 0xFF;
    D_800D1518->f14 = 0;
}

INCLUDE_ASM("asm/jpn1/ovl4/nonmatchings/game_800CD734", func_800CD780);

void func_800CDEFC(void)
{
    unsigned i;
    int *p;
    Ovl4Text *b = D_800D1544;

    b->row = 0;
    b->column = 0;
    p = D_800D1544->text.words;
    for (i = 0; i < 0x113; i++) {
        *p = 0;
        p++;
    }
}

void func_800CDF38(void)
{
    Ovl4Text *base;
    int *src;
    int *dst;
    unsigned i;

    base = D_800D1544;
    dst = base->text.words;
    src = base->text.words + 11;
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

void func_800CDF88(void)
{
    Ovl4Text *p;
    u8 row;

    D_800D1544->column = 0;
    p = D_800D1544;
    row = p->row;
    if (row >= 24) {
        func_800CDF38();
    } else {
        p->row = row + 1;
    }
}

void func_800CDFDC(void)
{
    D_800D1544->column = 0;
}

void func_800CDFEC(void)
{
    Ovl4Text *p = D_800D1544;
    unsigned char v;

    v = p->column;
    if (v == 0)
    {
        p->column = 0x2B;
        p = D_800D1544;
        v = p->row;
        if (v == 0)
        {
            p->column = 0;
            return;
        }
        p->row = v - 1;
        return;
    }
    p->column = v - 1;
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
    D_800D1544->column = a0;
    D_800D1544->row = a1;
}
