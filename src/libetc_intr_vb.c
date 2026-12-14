#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_80194648[8];   /* intr_vsync_callbacks */
void func_8012D1AC(int i, unsigned int v);   /* setIntrVSync */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_vb", startIntrVSync);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_vb", func_8012D140);

/* setIntrVSync */
void func_8012D1AC(int i, unsigned int v) {
    if (v != D_80194648[i]) {
        D_80194648[i] = v;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libetc_intr_vb", func_8012D1D8);
