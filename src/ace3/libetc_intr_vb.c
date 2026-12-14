#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B6154[8];   /* intr_vsync_callbacks */
void func_800A2A2C(int i, unsigned int v);   /* setIntrVSync */

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr_vb", startIntrVSync);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr_vb", func_800A29C0);

/* setIntrVSync */
void func_800A2A2C(int i, unsigned int v) {
    if (v != D_800B6154[i]) {
        D_800B6154[i] = v;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libetc_intr_vb", func_800A2A58);
