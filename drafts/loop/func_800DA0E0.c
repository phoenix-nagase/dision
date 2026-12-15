/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 216, built 208 (51 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern s32 func_800AA9CC(void *, void *, s32, s32);
extern s32 func_8002877C(char *, char *, s32);

extern char D_800CC58C[];
extern char D_800CC594[];
extern u32 D_80200000[];

typedef struct { u32 unk0; u16 unk2; u16 unk4; } func_800DA0E0_t;

void func_800DA0E0(s32 arg0)
{
    char buf[0x60];
    func_800DA0E0_t s;
    s32 handle;

    s = *(func_800DA0E0_t *)D_800CC58C;
    s.unk2 = 0;
    D_80200000[0] = 0x10;
    D_80200000[1] = 2;
    D_80200000[2] = 0x2580C;
    D_80200000[3] = 0;
    D_80200000[4] = 0x1E00140;
    func_800AA9CC(&s, (void *)0x80200014, 0x2580C, 0x1E00140);
    func_8002877C(buf, D_800CC594, arg0);
    handle = func_800AF3D8(buf, 0x202);
    func_800AF408(handle, (void *)0x80200000, 0x4B014);
    func_800AF418(handle);
}
