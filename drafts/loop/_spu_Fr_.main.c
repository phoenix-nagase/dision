/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 168, built 176 (19 word(s) differ word by word) */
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

extern volatile unsigned short *D_801948D8;
extern int *D_801948DC;
extern int *D_801948E0;
extern int *D_801948E4;
extern int D_80194928;

extern void _spu_Fw1ts(void);
extern void func_80132548(void);

void _spu_Fr_(int a0, int a1, int a2)
{
    int s0;

    D_801948D8[0xD3] = a1;
    _spu_Fw1ts();
    D_801948D8[0xD5] |= 0x30;
    _spu_Fw1ts();
    s0 = a2 << 16;
    func_80132548();
    *D_801948DC = a0;
    *D_801948E0 = s0 | 0x10;
    *D_801948E4 = 0x1000200;
    D_80194928 = 1;
}
