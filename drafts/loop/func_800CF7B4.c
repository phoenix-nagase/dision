/* claude-sonnet-5-5, round 1 of 4: size differs: retail 640, built 576 (123 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

typedef struct {
    char pad0[0x60];
    u16 f60;
    char pad62[6];
    s16 f68;
    char pad6A[0xBA];
    s32 f124;
    char pad128[4];
    s32 f12C;
    s32 f130;
} Unk800BCE60X;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Unk800BCE48X;

extern Unk800BCE48X *D_800BCE48;
extern int func_800A8EF0();

void func_800CF7B4(void)
{
    int s2 = 0;
    int s3;
    int s0, s1;
    int a0;

    a0 = ((Unk800BCE60X *)D_800BCE60)->f130;
    s0 = D_800BCE48->f8;
    s1 = D_800BCE48->fC;
    s3 = s2;
    if (a0 & 0xF) {
        if (a0 & 8) {
            s3 = s0 < 12;
        }
        if (a0 & 4) {
            if (s0 >= -11) {
                s3 = -1;
            }
        }
        if (a0 & 2) {
            if (s1 < 8) {
                s2 = 1;
            }
        }
        if (a0 & 1) {
            if (s1 > 0) {
                s2 = -1;
            }
        }
        if (s3 != 0 || s2 != 0) {
            func_8002DB4C(0x2E);
            D_800BCE48->f8 = s0 + s3;
            D_800BCE48->fC = s1 + s2;
        }
    }
    func_800DA9A8(6, s2 == -1 ? 1 : 0);
    func_800DA9A8(7, s3 == 1 ? 1 : 0);
    func_800DA9A8(8, s2 == 1 ? 1 : 0);
    func_800DA9A8(9, s3 == -1 ? 1 : 0);
    if (((Unk800BCE60X *)D_800BCE60)->f124 & 0x10) {
        if (((Unk800BCE60X *)D_800BCE60)->f68 > 0x80) {
            D_800BCE48->f8 = -2;
            D_800BCE48->fC = 0;
        }
    } else if (((Unk800BCE60X *)D_800BCE60)->f60 & 0x1000) {
        D_800BCE48->f8 = -2;
        D_800BCE48->fC = 0;
        func_8002DB4C(0x30);
    }
    if (func_800A8EF0() == 1) {
        D_800BCE48->f0 |= 2;
    }
    a0 = ((Unk800BCE60X *)D_800BCE60)->f12C;
    if (a0 & 0x30) {
        D_800BCE48->f0 |= 2;
        if (a0 & 0x10) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x59);
        } else if (a0 & 0x20) {
            D_800DD9D0->f4C = 6;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}
