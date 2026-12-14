/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 184, built 188 (34 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern unsigned char *D_800BCE48;
extern unsigned char *D_800DD9D0;
extern void func_800CC938(s32);
extern void func_800DA9A8(s32, u8);

void func_800CCC90(void)
{
    Unk800DD9D0 *p;
    unsigned char *q;
    int i;

    p = (Unk800DD9D0 *)D_800DD9D0;
    p->f48 = 0;
    *(s16 *)((char *)p + 0x10) = 0;
    *(s16 *)((char *)p + 0xE) = 1;
    func_800DA828(1);

    q = D_800BCE48;
    i = *(u32 *)q;
    q[0x10] = 0xE5;
    *(u32 *)D_800BCE48 = i | 8;
    D_800BCE48[0x11] = 0xE4;
    D_800BCE48[0x12] = 0xDE;

    func_800CC938((s32)(D_800DD9D0 + 0x94));

    for (i = 0; i < 0x34; i++) {
        func_800DA9A8(i + 1, D_800DD9D0[0x94 + i]);
    }
}
