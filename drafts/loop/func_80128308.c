/* claude-sonnet-5-5, round 2 of 5: size differs: retail 324, built 320 (71 word(s) differ word by word) */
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

extern int D_80193068;
extern int D_80193064;
extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_8019304C;
extern volatile unsigned int *D_80193034;
extern volatile unsigned int *D_80193030;
extern int D_80193050;
extern volatile int D_80193054;
extern int D_80193060;
extern char gpuTimeoutFormat[];
extern int printf(const char *fmt, ...);
extern int SetIntrMask(int mask);

int func_80128308(void)
{
    int old;

    if (VSync(-1) <= D_80193064) {
        if (D_80193068++ <= 0xF0000) {
            return 0;
        }
    }
    *D_80193030;
    printf(gpuTimeoutFormat, (D_80193050 - D_80193054) & 0x3F, *D_80193030, *D_8019303C, *D_80193034);
    old = SetIntrMask(0);
    D_80193054 = 0;
    D_80193060 = old;
    D_80193050 = D_80193054;
    *D_8019303C = 0x401;
    *D_8019304C |= 0x800;
    *D_80193030 = 0x2000000;
    *D_80193030 = 0x1000000;
    SetIntrMask(D_80193060);
    return -1;
}
