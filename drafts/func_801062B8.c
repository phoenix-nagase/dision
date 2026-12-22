#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_80112DAC;
extern short D_80112E2C;
extern short D_80112E2E;
extern void func_80103854(void);

void func_801062B8(void)
{
    short i, j;
    int k, y;
    char *b;
    DR_MODE *p;
    SPRT *q, *small;
    Ovl2QuadTail *u;
    Ovl2PrimHead *w;

    D_80112E2E = 0;
    D_80112E2C = 0;
    ((Unk80112DAC *)D_80112DAC)->f9D0 = 0;
    ((Unk80112DC4_84 *)D_80112DC4)->f50 = 0;
    ((Unk80112DAC *)D_80112DAC)->f9D5 += 1;
    ((Unk80112DAC *)D_80112DAC)->f9D8 = 0;
    func_800F7524(1, *(short *)(D_800BCE60 + 0x38C));
    j = 0;
    do {
        i = 0;
        b = ((Unk80112DC4_84 *)D_80112DC4)->f38[j];
        do {
            u = (Ovl2QuadTail *)(i * 0x28 + (int)b);
            i++;
            w = (Ovl2PrimHead *)((char *)u + 0xB8C);
            w->len = 9;
            w->code = 0x2C;
            u->fBA2 = 0xF;
            w->r = 0x80;
            w->g = 0x80;
            w->b = 0x80;
        } while (i < 0x20);
        j++;
    } while (j < 2);
    for (k = 0; k < 2; k++) {
        q = (SPRT *)(D_80112DAC + (k * 0x28 + 0x8D4));
        p = (DR_MODE *)(D_80112DAC + (k * 0x24 + 0x924));
        SetDrawMode(p, 0, 0, 0, 0);
        p++;
        SetDrawMode(p, 0, 0, 0x4C, 0);
        SetDrawMode(p + 1, 0, 0, 0xB, 0);
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
        q++;
        setSprt(q);
        setSemiTrans(q, 1);
        q->r0 = 0x80;
        q->g0 = 0x80;
        q->b0 = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
    }
    for (y = 0; y < 2; y++) {
        small = (SPRT *)(D_80112DAC + (y * 0x28 + 0x96C));
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
        small++;
        setSprt(small);
        small->r0 = 0x80;
        small->g0 = 0x80;
        small->b0 = 0x80;
        small->w = 0x38;
        small->h = 0xC;
    }
    func_80102184();
    func_80103834();
    func_80103854();
}
