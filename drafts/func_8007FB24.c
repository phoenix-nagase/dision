#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

/* Used by this file alone; defined in another. */
extern char D_80024804[];
Unk800BCF90 *D_800BCF90;
extern char D_8002479C[];
Unk800BCEB0 *D_800BCEB0;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Unk8007FB24;
void func_80080534(VECTOR *, VECTOR *);
void func_80080F70(VECTOR *, VECTOR *, s32);
void func_80081FDC(VECTOR *, VECTOR *, s32);
void func_800827E0(VECTOR *, VECTOR *, s32);
void func_80082A3C(VECTOR *, VECTOR *);

void func_80081BC8(int, int, unsigned int);

void func_8007FB24(u32 sel, Unk8007FB24 *s)
{
    VECTOR p;
    VECTOR q;

    s32 a, b, c;

    a = s->f4;
    b = s->f8;
    c = s->fC;
    p.vx = a << 12;
    p.vy = b << 12;
    p.vz = c << 12;
    a = s->f4 >> 20;
    b = s->f8 >> 20;
    q.vx = a << 12;
    q.vy = b << 12;
    q.vz = (s->fC >> 20) << 12;
    switch (sel) {
    case 0:
        func_80080534(&p, &q);
        break;
    case 1:
        func_80080F70(&p, &q, ((u8 *)s)[2]);
        break;
    case 2:
        func_80081BC8((s32)&p, (s32)&q, ((u8 *)s)[2]);
        break;
    case 3:
        func_80081D4C(&p, &q);
        break;
    case 4:
        func_80081FDC(&p, &q, (s->f0 >> 9) & 0x7F);
        break;
    case 5:
        func_800822A4(&p, &q, (void *)((s->f0 >> 9) & 0x7F), s->f0 >> 9);
        break;
    case 6:
        func_800827E0(&p, &q, ((u8 *)s)[2]);
        break;
    case 7:
        func_80082A3C(&p, &q);
        break;
    case 8:
        func_80082C1C(&p, &q);
        break;
    case 9:
        func_800833C8((s32 *)&p, (s32 *)&q);
        break;
    }
}
