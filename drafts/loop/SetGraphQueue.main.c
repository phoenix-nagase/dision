/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 164, built 176 (44 word(s) differ word by word) */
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

extern char D_801229A0[];
extern unsigned char D_80192F29[];
extern void (*D_80192F24)();
extern GpuDriver *D_80192F20;

int SetGraphQueue(int arg)
{
    unsigned char old = D_80192F29[0];

    if (D_80192F29[1] >= 2) {
        D_80192F24(D_801229A0, arg);
    }

    if (arg != D_80192F29[0]) {
        (*(void (**)())((char *)D_80192F20 + 0x34))(1);
        D_80192F29[0] = arg;
        DMACallback(2, 0);
    }

    return old;
}
