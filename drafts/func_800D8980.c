#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

typedef struct {
    char pad0[0x10];
    s32 f10;
    char pad14[0xC];
    u16 f20;
    u16 f22;
    u16 f24;
    char pad26[8];
    s16 f2E;
    char pad30[8];
    u8 f38;
    u8 f39;
    u8 f3A;
    u8 f3B;
    char pad3C[6];
    u8 f42;
} Unk800DDA58;
extern Unk800DDA58 *D_800DDA58;
extern void func_800D82A4(u8);

void func_800D8980(u8 *str)
{
    s32 i;
    u8 w;

    for (i = 0; i < D_800DDA58->f10; i++) {
        if (str[i] == 10) {
            D_800DDA58->f20 = D_800DDA58->f24;
            D_800DDA58->f22 += D_800DDA58->f39 * D_800DDA58->f2E;
        } else if (str[i] == 9) {
            D_800DDA58->f20 = D_800DDA58->f24;
        } else if (str[i] == 32) {
            Unk800DDA58 *t = D_800DDA58;

            if (t->f3B) {
                w = t->f42;
            } else {
                w = t->f38;
            }
            t->f20 += w;
        } else {
            func_800D82A4(str[i]);
        }
    }
}
