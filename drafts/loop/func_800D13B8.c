/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 208, built 204 (42 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9D0 *D_800DD9D0;
extern s32 func_800D713C(int, int, int, int);
extern void func_800DA9A8(int, int);
extern void func_800DA49C(int);
extern void func_800DC028(int);
extern void func_800DA1B8(void *);

void func_800D13B8(void) {
    int r;
    int t;

    r = func_800D713C(*(u8 *)((char *)D_800DD9D0 + 0x5A),
                      *(u8 *)((char *)D_800DD9D0 + 0x5D), 6, 1);
    if (r == -1) {
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = *(u16 *)((char *)D_800DD9D0 + 0x4E) + 1;
        func_800DA9A8(1, 0x28);
        func_800DA828(0x20056);
        func_800DA49C(0x23);
        func_800DC028(0);
        r = 1;
    }
    if (r == 1) {
        t = *(u16 *)((char *)D_800DD9D0 + 0x4E);
        *(s32 *)((char *)D_800DD9D0 + 0x88) = 0x78;
        *(s16 *)((char *)D_800DD9D0 + 0x4E) = t + 2;
        func_800DA1B8(D_800DD9D0);
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        *(s16 *)((char *)D_800DD9D0 + 0x10) = 0;
        func_800DA49C(0x24);
    }
}
