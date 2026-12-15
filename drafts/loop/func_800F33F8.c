/* claude-sonnet-5-5, round 1 of 4: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112E00;

void func_800F33F8(int arg)
{
    if ((short)arg == -1) {
        D_80112E00[0xA908] = 0;
        D_80112E00[0xA909] = 0;
    } else {
        D_80112E00[0xA908] = 1;
        D_80112E00[0xA909] = arg;
    }
    {
        char *p = D_80112E00;
        unsigned a = *(unsigned char *)(p + 0xA909);
        unsigned h6 = *(unsigned short *)(p + 0xA8F6);
        unsigned h4 = *(unsigned short *)(p + 0xA8F4);
        int r;

        r = (a & 3) << 5;
        r |= (int)((h6 & 0x100) << 16) >> 20;
        r |= (h4 & 0x3FF) >> 6;
        r |= (h6 & 0x200) << 2;
        *(unsigned short *)(p + 0xA8EC) = r;
    }
}
