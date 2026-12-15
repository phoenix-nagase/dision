#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern char *D_80112DFC;
extern short *D_80112DB0;
struct S_8010B400 { short f0; short f; short pad1[2]; };
extern struct S_8010B400 D_8010B400[];
extern char *D_80112E00;
extern unsigned char *D_80112E04;
extern unsigned char D_80112750[];
extern char *D_80112DB8;
extern unsigned char D_8010B368[];

extern short D_8010B37C[];
extern int func_800EDC80(short *, int, int);
void func_800EDDF4(void)
{
    int k, i;
    SPRT *s;
    char *p;

    *(short *)((char *)D_80112DB0 + 0x16B2) = -1;
    *(char *)((char *)D_80112DB0 + 0x16B1) = 0;
    func_800DEF94(1, 0);
    func_800DEF94(2, 0);
    func_800DEE08(3, 0, 0, 0);
    func_800DEE08(4, 0, 0, 0);
    *(unsigned char *)((char *)D_80112DB0 + 0x16B0) =
        func_800EDC80(D_8010B37C, D_8010B400[**(short **)((char *)D_80112DB0 + 0x189C)].f0, 6);
    for (k = 0; k < 2; k++) {
        p = (char *)D_80112DB0;
        func_800AC7F8(p + 0x186C + k * 0x18, 0, 0, 0, 0);
        s = (SPRT *)(p + 0x16B4 + k * 0xDC);
        for (i = 0; i < 11; i++) {
            setSprt(s);
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = 0x70;
            s->y0 = 0x58 + i * 0x18;
            s->w = 0x87;
            s->h = 0x12;
            s->u0 = 0;
            s->v0 = i * 0x12;
            s++;
        }
    }
    func_8002DB4C(0x3E);
}
