#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_80112DAC;
extern short D_80112E2C;
extern short D_80112E2E;
extern void func_800AC7F8(void *, int, int, int, int);
extern void func_80103854(void);

void func_801062B8(void)
{
    short i, j;
    int k, x, y;
    char *b, *p;
    Ovl2Sprt *q;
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
    i = 0;
    do {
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
        i = 0;
    } while (j < 2);
    x = 0x924;
    y = 0x8D4;
    for (k = 0; k < 2; k++) {
        q = (Ovl2Sprt *)(D_80112DAC + y);
        p = D_80112DAC + x;
        func_800AC7F8(p, 0, 0, 0, 0);
        p += 0xC;
        func_800AC7F8(p, 0, 0, 0x4C, 0);
        func_800AC7F8(p + 0xC, 0, 0, 0xB, 0);
        q->hd.len = 4;
        q->hd.code = 0x66;
        q->hd.r = 0x80;
        q->hd.g = 0x80;
        q->hd.b = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
        q++;
        x += 0x24;
        y += 0x28;
        q->hd.len = 4;
        q->hd.code = 0x66;
        q->hd.r = 0x80;
        q->hd.g = 0x80;
        q->hd.b = 0x80;
        q->w = 0x3C;
        q->h = 0x45;
    }
    x = 0x96C;
    for (k = 0; k < 2; k++) {
        q = (Ovl2Sprt *)(D_80112DAC + x);
        q->hd.len = 4;
        q->hd.code = 0x64;
        q->hd.r = 0x80;
        q->hd.g = 0x80;
        q->hd.b = 0x80;
        q->w = 0x38;
        q->h = 0xC;
        q++;
        q->hd.len = 4;
        q->hd.code = 0x64;
        q->hd.r = 0x80;
        q->hd.g = 0x80;
        q->hd.b = 0x80;
        q->w = 0x38;
        q->h = 0xC;
        x += 0x28;
    }
    func_80102184();
    func_80103834();
    func_80103854();
}
