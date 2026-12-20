#include "common.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern struct S_800BD054 *D_800BD054;
extern Ovl3State *D_800BD050;

extern Unk800BCE60 *D_800BCE60;
extern Unk800BCE48 *D_800BCE48;
extern RECT D_8011EA3C;
extern RECT D_8011EA44;
extern int func_80027478(int);
extern int func_8011C05C(int, int, int, unsigned int, short, short, short, short, short, short, short, short);
extern void func_8011C260(void);
extern int func_8011C2F0(int);
extern int func_8011CB5C(int);
extern int func_8011C2B4(void);
extern int func_8011C2D8(void);
extern int func_800A8318(RECT *, u_char, u_char, u_char);

int func_8011BD94(void)
{
    int v;
    switch (D_800BD050->state) {
    case 0:
        v = func_80027478(0);
        func_8011C05C(D_800BD050->f58, D_800BD050->f5C, v, 0xD740,
                      D_800BD050->s[0], D_800BD050->s[1], D_800BD050->s[2],
                      D_800BD050->s[3], D_800BD050->s[4], D_800BD050->s[5],
                      D_800BD050->s[6], D_800BD050->s[7]);
        func_8011C260();
        D_800BD050->state = 1;
        break;
    case 1:
        if (D_800BCE60->f4 == 0) {
            D_800BCE60->f4 = 0;
            if (func_8011C2F0(1)) {
                D_800BD050->state = 2;
            } else if (D_800BD054->fA0 == 1) {
                D_800BD050->state = 3;
            }
        }
        D_800BD054->f4 = D_800BD054->f4 + 1;
        break;
    case 2:
        if (D_800BCE60->input.fC & 0x40)
            D_800BD054->fA0 = 1;
        if (func_8011CB5C(0))
            D_800BD050->state = 3;
        break;
    case 3:
        func_8011C2B4();
        func_8011C2D8();
        D_8011EA3C.x = 0;
        D_8011EA3C.w = 0x140;
        D_8011EA3C.y = 0;
        D_8011EA3C.h = 0xF0;
        func_800A8318(&D_8011EA3C, 0, 0, 0);
        if (D_800BCE60->f4 != 0)
            return 0;
        D_800BD050->state = 4;
        break;
    case 4:
        func_8011C2D8();
        D_8011EA44.x = 0;
        D_8011EA44.w = 0x140;
        D_8011EA44.y = 0;
        D_8011EA44.h = 0xF0;
        func_800A8318(&D_8011EA44, 0, 0, 0);
        D_800BD050->state = 5;
        break;
    case 5:
        D_800BCE60->f0 &= 0xEFFFFFFF;
        D_800BCE48->f4 = 0;
        D_800BCE48->f14 = 2;
        D_800BCE48->f0 |= 5;
        return 1;
    }
    return 0;
}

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

void func_8011C100(void *arg)
{
    int *a = arg;
    struct S_800BD054 *p;
    int i, j, k;

    p = D_800BD054;
    p->fCC = a[1];
    p->fD0 = a[2];
    p->fD4 = a[3];
    p->fA1 = *(unsigned char *)a;
    D_800BD054->f9E = 0;
    D_800BD054->f9F = 0;
    D_800BD054->fA0 = 0;
    D_800BD054->fA = 0;
    D_800BD054->fC = 0;
    D_800BD054->f4 = 0;
    D_800BD054->f1 = 0;
    D_800BD054->f0 = 0;
    D_800BD054->f10 = 0;
    D_800BD054->f8 = 0;
    D_800BD054->f10 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_800BD054->sub[i][j].a = 0;
            D_800BD054->sub[i][j].b = 0;
            D_800BD054->sub[i][j].c = 0;
            for (k = 0; k < 4; k++) {
                D_800BD054->sub[i][j].d[k] = -1;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            D_800BD054->arr[i][j] = 0;
        }
    }
}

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

static RECT uploadLeft = {320, 0, 160, 512};
static RECT uploadRight = {480, 256, 96, 256};

int func_8011E7FC(void)
{
    func_8002C6A8(0, 0);
    LoadImage(&uploadLeft, D_800BD050->f60);
    LoadImage(&uploadRight, D_800BD050->f64);
    return 1;
}
