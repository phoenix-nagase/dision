/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 236, built 240 (6 word(s) differ word by word) */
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
extern volatile unsigned int *D_80193030;
extern GpuDriver *D_80192F20;
extern char D_80122B1C[];
extern void func_80125D2C();
extern int func_80128308(void);
extern void func_80128904();
extern int DMACallback();

int LoadImage2(RECT *rect, u_long *p)
{
    func_80125D2C(D_80122B1C, rect);
    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;
    while ((*D_8019303C & 0x1000000) || !(*D_80193030 & 0x4000000)) {
        if (func_80128308() != 0)
            return -1;
    }
    DMACallback(2, func_80128904);
    ((void (*)(RECT *, u_long *))((char *)D_80192F20 + 0x20))(rect, p);
    return 0;
}
