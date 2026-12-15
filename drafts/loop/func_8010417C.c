/* claude-opus-5-5, round 1 of 2: 2 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112DC8;

int func_8010417C(int a0, int a1, short a2)
{
    short x = a0;
    short y = a1;
    short idx;

    if (a2 == 1) {
        x = a0 + 1;
    }
    if (a2 == 2) {
        y = a1 + 1;
    }
    if (a2 == 3) {
        x++;
        y++;
    }

    idx = (x + (y + 0x80) * 258 + 0x80) / 2;
    return ((D_80112DC8[idx] >> ((x & 1) << 2)) & 0xF) << 7;
}
