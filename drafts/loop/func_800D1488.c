/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 204, built 208 (19 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;

int func_800D3D90(int);
void func_800DA9A8(int, int);
void func_800DA1B8();

void func_800D1488(void) {
    int x = 2;
    int r;
    s32 f;

    r = func_800D3D90(*(unsigned char *)((char *)D_800DD9D0 + 0x5A));
    if (r == x || r == 6) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 9;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        return;
    }
    func_800DA9A8(1, 0x28);
    f = *(s32 *)((char *)D_800BCE60 + 0x12C);
    if (f & 0x10) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0x13;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_800DA1B8();
        *(s16 *)((char *)D_800BCE60 + 0x954) = x;
        *(s16 *)((char *)D_800DD9D0 + 0x10) = 0;
        return;
    }
    if (f & 0x20) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0xB;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
    }
}
