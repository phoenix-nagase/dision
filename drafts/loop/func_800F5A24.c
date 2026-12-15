/* claude-sonnet-5-5, round 1 of 4: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112E04;

int func_800F5A24(void)
{
    unsigned char *p;
    unsigned short q;

    p = D_80112E04;
    if (*p != 0) {
        q = *(unsigned short *)(D_800BCE60 + 0x3BA) / 30;
        if (*(short *)(p + 2) < (int)q) {
            *(unsigned short *)(p + 2) = *(unsigned short *)(p + 2) + 1;
            return;
        }
    }
    return 0;
}
