/* claude-sonnet-5-5, round 5 of 7: 26 word(s) differ */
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
    int i, y1, soff, y2, off;

    off = 0;
    y2 = 0x3B;
    soff = 0x110;
    y1 = 0x36;
    for (i = 0; i < 8; ) {
        if (*(D_80112E04 + off + 0x139) == 0)
            break;
        func_800F33A8(0xB2, y1);
        y1 += 0x16;
        i++;
        func_800F4AE0((int)(D_80112E04 + soff));
        func_800F33A8(0x10E, y2);
        y2 += 0x16;
        soff += 0x2C;
        func_800F4B40(D_800CD14C, *(D_80112E04 + off + 0x139));
        off += 0x2C;
    }
    off = 0;
    y2 = 0xDF;
    soff = 0x270;
    y1 = 0xD8;
    for (i = 0; i < 8; ) {
        if (*(D_80112E04 + off + 0x299) == 0)
            break;
        func_800F33A8(0xB2, y1);
        y1 += 0x16;
        i++;
        func_800F4AE0((int)(D_80112E04 + soff));
        func_800F33A8(0x10E, y2);
        y2 += 0x16;
        soff += 0x2C;
        func_800F4B40(D_800CD14C, *(D_80112E04 + off + 0x299));
        off += 0x2C;
    }
}
