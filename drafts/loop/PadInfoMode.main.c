/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 248, built 256 (2 word(s) differ word by word) */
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

extern u8 *(*D_80194EBC)();

int PadInfoMode(int port, int mode, int param)
{
    u8 *p;

    p = D_80194EBC(port);

    switch (mode) {
    case 1:
        return p[0xE8];
    case 2:
        return *(u16 *)(p + 0xE6);
    case 3:
        return p[0xE4];
    case 4:
        if (param < 0)
            return p[0xE3];
        if (param < p[0xE3])
            return ((u16 *)*(u32 *)p)[param];
        return 0;
    case 100:
        return *(int *)(p + 0x4C);
    }
    return 0;
}
