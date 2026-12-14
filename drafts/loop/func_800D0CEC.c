/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 220, built 224 (23 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

typedef struct { char pad0[0x4C]; s16 f4C; s16 f4E; char pad1[0xA]; u8 f5A; } Unk800DD9D0b;
extern Unk800DD9D0b *D_800DD9D0;

void func_800D0CEC(void) {
    int r;

    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == 2 || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        return;
    }
    if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x10) {
        D_800DD9D0->f4C = 0x13;
        D_800DD9D0->f4E = 0;
        func_800DA1B8();
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        func_800D4140();
        *(int *)((char *)D_800BCE60 + 0x968) = func_800D4158();
        func_8002DB4C(0x59);
    } else if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 7;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    }
}
