/* claude-sonnet-5-5, round 1 of 4: size differs: retail 228, built 224 (34 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern unsigned char D_80111A54[];

int func_800FEAD4(int a0, unsigned int a1, int a2)
{
    unsigned char *p;
    unsigned char c;

    if (a1 >= 0x25) {
        a1 = 0;
    }
    p = &D_80111A54[a1 * 12];
    if (a2 == 0) {
        c = p[2];
        a0 = 0;
        do {
            if (p[4 + a0] == c) {
                return a0;
            }
            a0++;
        } while (a0 < 4);
        return 0;
    }
    if (a0 == 0xD) {
        return 0;
    }
    if (a0 == 0xE || a0 == 0x1C || a0 == 0x1D || a0 == 0x2B || a0 == 0x2C) {
        return p[1];
    }
    a0 = 0;
    c = p[3];
    do {
        if (p[8 + a0] == c) {
            return a0;
        }
        a0++;
    } while (a0 < 4);
    return 0;
}
