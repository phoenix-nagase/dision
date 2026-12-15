/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 252, built 256 (1 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

struct GpuDriverLocal {
    char pad[0x18];
    void (*DrawOTag)();
};

extern char D_80122A88[];
extern unsigned char D_80192F2A;
extern void (*D_80192F24)();
extern struct GpuDriverLocal *D_80192F20;
extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_80193030;
extern int D_80193064;
extern int D_80193068;
extern int func_80128308();
extern void func_80128904();
extern void DMACallback();

int DrawOTag2(u32 *ot)
{
    if (D_80192F2A >= 2) {
        D_80192F24(D_80122A88, ot);
    }

    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;

    while ((*D_8019303C & 0x01000000) || !(*D_80193030 & 0x04000000)) {
        if (func_80128308()) {
            return -1;
        }
    }

    DMACallback(2, func_80128904);
    D_80192F20->DrawOTag(ot);
    return 0;
}
