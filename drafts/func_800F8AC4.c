#include "common.h"
#include "psyq/libgpu.h"
typedef struct {
    char pad0[0x18];
    SPRT a[2][2];
    SPRT b[2][2];
    DR_MODE dr[2];
} Unk80112E10;
extern Unk80112E10 *D_80112E10;
extern void func_800AC7F8(DR_MODE *, int, int, int, RECT *);
void func_800F8AC4(void)
{
    int i;
    int j;
    SPRT *p;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p = &D_80112E10->a[i][j];
            setlen(p, 4);
            setcode(p, 0x66);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->clut = 0xA18;
            p->w = 0x30;
            p->h = 0x58;
            p = &D_80112E10->b[i][j];
            setlen(p, 4);
            setcode(p, 0x66);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->w = 0x30;
            p->h = 0x58;
            p->clut = 0xA58;
            func_800AC7F8(&D_80112E10->dr[i], 0, 0, 0x4C, 0);
        }
    }
}
