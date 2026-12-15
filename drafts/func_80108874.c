#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_800BCE54;
#define CAM ((Ovl2Cam *)D_800BCE54)
extern void func_800A70A8(void *);
extern void func_800A7078(void *);
extern int func_8010817C(int, int, int, int *);
extern void func_800A70F8(int, int, int);
extern void func_800A8F20(void *, short *);
extern void func_800AC7F8(void *, int, int, int, int);

void func_80108874(int mode)
{
    int buf[0x82];
    short r1[4];
    short r2[4];
    Ovl2Tag12 *s;
    unsigned *t;
    int a;

    func_800A7048(D_800BCE54 + 0x4C);
    func_800A70A8(D_800BCE54 + 0x4C);
    func_800A70F8(*(int *)(D_800BCE54 + 0xAC), *(int *)(D_800BCE54 + 0xB0), *(int *)(D_800BCE54 + 0xB4));
    func_800A7078(D_800BCE54 + 0x8C);
    func_800A7048(D_800BCE54 + 0x4C);
    func_800A70A8(D_800BCE54 + 0x4C);
    ((Ovl2Cam *)D_800BCE54)->f28->f20 = 0x140;
    ((Ovl2Cam *)D_800BCE54)->f28->f22 = 0x1E0;
    ((Ovl2Cam *)D_800BCE54)->f28->f24 = 0xFA;
    if (mode == 1) {
        a = 0x19 - func_800DEEA8(1);
        a = a * -(a * 0x145);
        s = CAM->f14;
        CAM->f14 = s + 1;
        r1[1] = 0x3A;
        r1[2] = 0x9B;
        r1[3] = 0x93;
        r1[0] = a / 625 + 0x17;
        func_800A8F20(s, r1);
        s->tag = (s->tag & 0xFF000000) | (CAM->f10[0x3F] & 0xFFFFFF);
        t = CAM->f10;
        t[0x3F] = (t[0x3F] & 0xFF000000) | ((unsigned)s & 0xFFFFFF);
    }
    s = CAM->f14;
    CAM->f14 = s + 1;
    func_800AC7F8(s, 0, 0, 0, 0);
    s->tag = (s->tag & 0xFF000000) | (CAM->f10[1] & 0xFFFFFF);
    t = CAM->f10;
    t[1] = (t[1] & 0xFF000000) | ((unsigned)s & 0xFFFFFF);
    s = (Ovl2Tag12 *)func_8010817C((int)(D_800BCE54 + 0x244), (int)(CAM->f10 + 1), (int)CAM->f14, buf);
    CAM->f14 = s + 1;
    func_800AC7F8(s, 0, 1, 0, 0);
    s->tag = (s->tag & 0xFF000000) | (*CAM->f10 & 0xFFFFFF);
    t = CAM->f10;
    *t = (*t & 0xFF000000) | ((unsigned)s & 0xFFFFFF);
    if (mode == 1) {
        s = CAM->f14;
        CAM->f14 = s + 1;
        r2[0] = 0;
        r2[1] = 0;
        r2[2] = 0x140;
        r2[3] = 0x1E0;
        func_800A8F20(s, r2);
        s->tag = (s->tag & 0xFF000000) | (*CAM->f10 & 0xFFFFFF);
        t = CAM->f10;
        *t = (*t & 0xFF000000) | ((unsigned)s & 0xFFFFFF);
    }
}
