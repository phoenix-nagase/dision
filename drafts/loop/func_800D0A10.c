/* z-ai/glm-5.3-flash, round 2 of 5: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

typedef struct { char pad0[0x4C]; s16 f4C; s16 f4E; u8 f5A; } UnkDD9D0;
extern UnkDD9D0 *D_800DD9D0;

typedef struct { char pad0[0x12C]; s32 f12C; char pad1[0x824]; s16 f954; s32 f968; } UnkBCE60F;

void func_800D0A10(void)
{
    int two;
    int r;

    two = 2;
    r = func_800D3D90(D_800DD9D0->f5A);
    if (r == two || r == 6) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        return;
    } else {
        if (((UnkBCE60F *)D_800BCE60)->f12C & 0x10) {
            D_800DD9D0->f4C = 0x13;
            D_800DD9D0->f4E = 0;
            func_800DA1B8();
            ((UnkBCE60F *)D_800BCE60)->f954 = two;
            ((UnkBCE60F *)D_800BCE60)->f968 = func_800D4140();
            func_800D4158();
            func_8002DB4C(0x59);
        } else if (((UnkBCE60F *)D_800BCE60)->f12C & 0x20) {
            D_800DD9D0->f4C = 7;
            D_800DD9D0->f4E = 0;
            func_8002DB4C(0x3B);
        }
    }
}
