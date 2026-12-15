/* claude-opus-5-5, round 2 of 2: 12 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112E00;

#define G_BASE D_80112E00
#define F8(o)  (*(u8 *)(G_BASE + (o)))
#define F16(o) (*(s16 *)(G_BASE + (o)))
#define FU16(o) (*(u16 *)(G_BASE + (o)))

void func_800F34F4(int arg)
{
    if (arg != 0) {
        F8(0xA908) = 1;
        F16(0xA8FE) = 0x15;
        F8(0xA909) = 2;
    } else {
        F16(0xA8FE) = 0x13;
        F8(0xA908) = 0;
    }

    F16(0xA8EC) = ((F8(0xA909) & 3) << 5)
                 | ((F16(0xA8F6) & 0x100) >> 4)
                 | ((F16(0xA8F4) & 0x3FF) >> 6)
                 | ((F16(0xA8F6) & 0x200) << 2);
    F16(0xA8EE) = (FU16(0xA8FE) << 6) | ((FU16(0xA8FC) >> 4) & 0x3F);
}
