#include "common.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another. */
extern struct { u8 a, b, c, d; } D_800C6D80[];

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80044C28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80044F94);

void func_80045024(SVECTOR *a, MATRIX *m, SVECTOR *b, VECTOR *out)
{
    VECTOR v;

    v.vx = (((int *)b)[0] - ((int *)a)[0]) >> 12;
    v.vy = (((int *)b)[1] - ((int *)a)[1]) >> 12;
    v.vz = (((int *)b)[2] - ((int *)a)[2]) >> 12;
    ApplyMatrixLV(m, &v, out);
}

int func_80045090(int *p) {
    int x, y, s, shift, r;

    x = p[0];
    y = p[1];
    s = abs(x) + abs(y);
    if (s <= 0x57FFF) {
        if (s <= 0xAFFF) {
            shift = 0;
        } else {
            shift = 3;
        }
        r = SquareRoot0((x >> shift) * (x >> shift) + (y >> shift) * (y >> shift)) << shift;
    } else {
        r = 0x100000;
    }
    return abs(func_80030D54(r, p[2]));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045148);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800451AC);

void func_80045240(void)
{
    func_80045278();
    func_8004C5B8();
    func_800455B8();
    func_80045768();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045278);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800455B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045768);

void func_80045898(void)
{
    func_800458D0();
    func_80045A40();
    func_8004C3C4();
    func_80046030();
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800458D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_8004596C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80045A40);

void func_80045FF0(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        D_800C6D80[i].a = 0;
        D_800C6D80[i].d = 0xFF;
        D_800C6D80[i].c = 0xFF;
        D_800C6D80[i].b = 0xFF;
    }
    D_800C6D80[0].a = 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046030);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046124);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800463B8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_800464B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_8004651C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_8004658C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046600);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046854);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80044C28", func_80046928);
