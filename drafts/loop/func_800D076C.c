/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 220, built 216 (22 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern int func_800D3D90(int);
extern void func_800DA1B8(void);
extern int func_800D4140(void);
extern void func_800D4158(void);
extern void func_8002DB4C(int);

void func_800D076C(void) {
    int r;
    int v;

    r = func_800D3D90(*(unsigned char *)((char *)D_800DD9D0 + 0x5A));
    if (r == 2 || r == 6) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 9;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        return;
    }
    v = *(s32 *)((char *)D_800BCE60 + 0x12C);
    if (v & 0x10) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 0x13;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_800DA1B8();
        *(s32 *)((char *)D_800BCE60 + 0x954) = 2;
        *(s32 *)((char *)D_800BCE60 + 0x968) = func_800D4140();
        func_8002DB4C(0x59);
    } else if (v & 0x20) {
        *(s16 *)((char *)D_800DD9D0 + 0x4C) = 7;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = 0;
        func_8002DB4C(0x3B);
    }
}
