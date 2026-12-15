/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 188, built 192 (22 word(s) differ word by word) */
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

extern int D_80194928;
extern volatile unsigned short *D_801948D8;
extern void (*volatile D_80194910)();
extern void _spu_Fw1ts(void);

void _spu_FiDMA(void)
{
    unsigned int i;

    if (D_80194928 == 0)
        _spu_Fw1ts();

    D_801948D8[0xD5] &= 0xFFCF;

    i = 0;
    while (D_801948D8[0xD5] & 0x30) {
        i++;
        if (i >= 0xF01)
            break;
    }

    if (D_80194910)
        D_80194910(0xF0000000);
    else
        DeliverEvent(0xF0000009, 0x20);
}
