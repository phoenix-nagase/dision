/* claude-sonnet-5-5, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112E04;

void func_800F5FF8(void)
{
    int i;
    int off;

    i = 0;
    off = i;
    do {
        (D_80112E04 + off)[0x139] = 0;
        (D_80112E04 + off)[0x138] = 0;
        (D_80112E04 + off)[0x110] = 0;
        i++;
        off += 0x2C;
    } while (i < 8);
    i = 0;
    off = i;
    do {
        (D_80112E04 + off)[0x299] = 0;
        (D_80112E04 + off)[0x298] = 0;
        (D_80112E04 + off)[0x270] = 0;
        i++;
        off += 0x2C;
    } while (i < 8);
    D_80112E04[0x3D0] = 0;
    D_80112E04[0x3D1] = 0;
}
