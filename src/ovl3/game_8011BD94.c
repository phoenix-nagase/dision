#include "common.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"

/* Used by this file alone; defined in another. */
extern void *D_800BD054;
extern char D_8011E98C[];
extern char D_8011E994[];
extern int *D_800BD050;

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011BD94);

int func_8011C05C(int a0, int a1, int a2, unsigned int a3, short q0, short q1, short q2, short q3, short q4, short q5, short q6, short q7)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fc;
        short s[8];
    } l;
    int n;

    D_800BD054 = (void *)a2;
    a2 += 0xD8;
    n = (a3 + 3) / 4 * 4;
    l.fc = a2;
    a2 += n;
    l.f4 = a0;
    l.f8 = n;
    l.f0 = a1;
    l.s[0] = q0;
    l.s[1] = q1;
    l.s[2] = q2;
    l.s[3] = q3;
    l.s[4] = q4;
    l.s[5] = q5;
    l.s[6] = q6;
    l.s[7] = q7;
    func_8011C100(&l);
    func_8002C6A8(0, 0);
    return a2;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C100);

void func_8011C260(void) {
    void *s = D_800BD054;

    func_8002C928(
        *(int *)((char *)s + 0xCC),
        *(int *)((char *)s + 0xD4),
        *(int *)((char *)s + 0xD0),
        0x2000,
        func_8011C2A0);
}

int func_8011C2A0(void)
{
    char *p = *(char **)&D_800BD054;
    int r = 1;
    p[0xA0] = r;
    return r;
}

int func_8011C2B4(void)
{
    func_8002C6A8(0, 0);
    return 1;
}

int func_8011C2D8(void) {
    return *(unsigned char *)((char *)D_800BD054 + 0x9E) == 0;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C2F0);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C39C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011CB5C);

int func_8011D474(Obj8011D474 *s)
{
    int r;

    if (s->x4 == s->ent[s->row][s->idx].c + s->ent[s->row][s->idx].e) {
        s->state = 0;
        s->count = 0;
        s->idx = s->idx + 1;
    }
    if (s->x4 == s->ent[s->row][s->idx].b) {
        s->state = s->ent[s->row][s->idx].a;
        s->count = 0;
    }
    switch (s->state) {
    case 0:
        r = func_8011D59C(s);
        break;
    case 1:
        r = func_8011D59C(s);
        s->count = s->count + 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        r = func_8011D59C(s);
        s->count = s->count + 1;
        break;
    }
    return r;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D59C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D8F4);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011E474);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011E744);

int func_8011E7FC(void)
{
    func_8002C6A8(0, 0);
    func_800A8440(D_8011E98C, D_800BD050[0x18]);
    func_800A8440(D_8011E994, D_800BD050[0x19]);
    return 1;
}
