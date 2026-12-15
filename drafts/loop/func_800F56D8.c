/* claude-opus-5-5, round 2 of 2: 4 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112E04;
extern char D_800CD14C[];
extern int func_800F4B40(char *fmt, ...);

void func_800F56D8(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if ((D_80112E04 + i * 0x2C)[0x139] == 0)
            break;
        func_800F33A8(0xB2, i * 0x16 + 0x36);
        func_800F4AE0((int)(D_80112E04 + (i * 0x2C + 0x110)));
        func_800F33A8(0x10E, i * 0x16 + 0x3B);
        func_800F4B40(D_800CD14C, (D_80112E04 + i * 0x2C)[0x139]);
    }
    for (i = 0; i < 8; i++) {
        if ((D_80112E04 + i * 0x2C)[0x299] == 0)
            break;
        func_800F33A8(0xB2, i * 0x16 + 0xD8);
        func_800F4AE0((int)(D_80112E04 + (i * 0x2C + 0x270)));
        func_800F33A8(0x10E, i * 0x16 + 0xDF);
        func_800F4B40(D_800CD14C, (D_80112E04 + i * 0x2C)[0x299]);
    }
}
