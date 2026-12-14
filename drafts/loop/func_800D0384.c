/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 220, built 216 (32 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern int func_800D3D90(unsigned char);
extern void func_800DA1B8(void);
extern void func_800D4140(void);
extern int func_800D4158(void);
extern void func_8002DB4C(int);

void func_800D0384(void)
{
    Unk800BCE60 *s0;
    int r;

    r = func_800D3D90(*(unsigned char *)((char *)D_800DD9D0 + 0x5A));
    if (r == 2 || r == 6) {
        *(short *)&D_800DD9D0->f48 = 9;
        *(short *)((char *)&D_800DD9D0->f48 + 2) = 0;
    } else {
        s0 = D_800BCE60;
        if (*(int *)((char *)s0 + 0x12C) & 0x10) {
            *(short *)&D_800DD9D0->f48 = 0x13;
            *(short *)((char *)&D_800DD9D0->f48 + 2) = 0;
            func_800DA1B8();
            *(short *)((char *)s0 + 0x954) = 2;
            func_800D4140();
            *(int *)((char *)s0 + 0x968) = func_800D4158();
            func_8002DB4C(0x59);
        } else if (*(int *)((char *)s0 + 0x12C) & 0x20) {
            *(short *)&D_800DD9D0->f48 = 7;
            *(short *)((char *)&D_800DD9D0->f48 + 2) = 0;
            func_8002DB4C(0x3B);
        }
    }
}
