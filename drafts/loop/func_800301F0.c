/* claude-sonnet-5-5, round 2 of 5: size differs: retail 628, built 724 (177 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    int f0;
    u16 f4;
    u16 f6;
    short f8;
    char pad[10];
} Unk20;

typedef struct {
    int f0;
    int f4;
    u16 f8;
    short fA;
    short fC;
} Unk30;

extern u8 D_800BCEA0, D_800BCEA1, D_800BCEA2, D_800BCEA3;
extern u8 D_800BCEA4, D_800BCEA5, D_800BCEA6;
extern Unk20 D_800C5A10[];
extern int func_8002DE24(int a, int b);
extern int func_8002DEC8(int a, int b, int c);

void func_800301F0(Unk30 *p)
{
    Unk20 *t;
    int a, b, v;

    if (D_800BCEA0 == 0) {
        D_800BCEA1 = func_8002DB4C(D_800BCEA4);
        D_800BCEA2 = func_8002DB4C(D_800BCEA5);
        D_800BCEA3 = func_8002DB4C(D_800BCEA6);
        D_800BCEA0 = D_800BCEA0 + 1;
    }
    if (D_800BCEA3 != 0xFF) {
        t = D_800C5A10;
        v = func_8002E64C(t[D_800BCEA6].f8, (short)p->f8 >> 4);
        func_8002DE24(D_800BCEA3, v & 0xFFFF);
        a = (short)p->f8 >> 2;
        t = D_800C5A10 + D_800BCEA6;
        func_8002DEC8(D_800BCEA3, (short)(t->f4 + a), (short)(t->f6 + a));
    }
    if (D_800BCEA2 != 0xFF) {
        t = D_800C5A10;
        v = func_8002E64C(t[D_800BCEA5].f8, ((p->f0 - 0x24000) << 9) >> 16);
        func_8002DE24(D_800BCEA2, v & 0xFFFF);
        t = D_800C5A10 + D_800BCEA5;
        a = p->fA << 2;
        func_8002DEC8(D_800BCEA2, (short)(t->f4 - a), (short)(t->f6 + a));
    }
    if (D_800BCEA1 != 0xFF) {
        t = D_800C5A10;
        a = p->fC;
        if (a < 0)
            a = -a;
        v = func_8002E64C(t[D_800BCEA4].f8, (a << 18) >> 16);
        func_8002DE24(D_800BCEA1, v & 0xFFFF);
        a = p->fC;
        if (a < 0)
            a = -a;
        b = p->f4 - 0x200000;
        if (b < 0)
            b = 0;
        if (b > 0x400000)
            b = 0x400000;
        a = (a << 3) + 0x1000 - (b >> 10);
        t = D_800C5A10 + D_800BCEA4;
        func_8002DEC8(D_800BCEA1, (short)(t->f4 + a), (short)(t->f6 + a));
    }
}
