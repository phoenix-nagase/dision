/* claude-sonnet-5-5, round 4 of 7: 69 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DB0;

void func_800ED498(void)
{
    char *src;
    char *dst;
    char *a3;
    char *p;
    int m;
    int mode;
    int i;
    int off;
    int flag;
    int s2;

    src = *(char **)(D_80112DB0 + 0x14);
    *(char **)(D_80112DB0 + 0x14) = src + 0x18;
    dst = D_80112DB0 + (*(short *)src * 160 + 0x52C);
    *(unsigned short *)(dst + 0x18) = *(unsigned short *)(src + 0x10);
    a3 = dst + 0x20;
    mode = *(unsigned char *)(src + 0x17);
    if (mode == 0) m = 4;
    if (mode == 1) m = 2;
    if (mode == 2) m = 1;
    s2 = *(short *)(src + 2);
    *(short *)(dst + 0x20) = (*(unsigned short *)(src + 4) & 0x3F) * m;
    *(short *)(a3 + 2) = *(unsigned char *)(src + 6);
    *(short *)(a3 + 4) = *(short *)(src + 8) * m;
    *(unsigned short *)(a3 + 6) = *(unsigned short *)(src + 0xA);
    i = 0;
    *(unsigned short *)(a3 + 8) =
        ((*(unsigned char *)(src + 0x17) & 3) << 7)
        | ((*(unsigned short *)(src + 2) & 3) << 5)
        | (((int)((*(unsigned short *)(src + 6) & 0x100) << 16)) >> 20)
        | ((*(unsigned short *)(src + 4) & 0x3FF) >> 6)
        | ((*(unsigned short *)(src + 6) & 0x200) << 2);
    *(unsigned short *)(a3 + 0xA) =
        (*(unsigned short *)(src + 0xE) << 6)
        | ((*(unsigned short *)(src + 0xC) >> 4) & 0x3F);
    *(unsigned char *)(a3 + 0xC) = *(unsigned char *)(src + 0x14);
    *(unsigned char *)(a3 + 0xD) = *(unsigned char *)(src + 0x15);
    *(unsigned char *)(a3 + 0xE) = *(unsigned char *)(src + 0x16);
    flag = (unsigned)i < (unsigned)~s2;
    off = 0x2C;
    do {
        p = D_80112DB0 + off + *(short *)src * 40;
        *(unsigned char *)(p + 3) = 9;
        *(unsigned char *)(p + 7) = 0x2C;
        *(unsigned char *)(p + 7) = flag ? 0x2E : 0x2C;
        *(unsigned char *)(p + 4) = *(unsigned char *)(src + 0x14);
        *(unsigned char *)(p + 5) = *(unsigned char *)(src + 0x15);
        *(unsigned char *)(p + 6) = *(unsigned char *)(src + 0x16);
        *(unsigned short *)(p + 0x16) = *(unsigned short *)(a3 + 8);
        *(unsigned short *)(p + 0xE) = *(unsigned short *)(a3 + 0xA);
        *(unsigned char *)(p + 0xC) = *(unsigned char *)(a3);
        *(unsigned char *)(p + 0xD) = *(unsigned char *)(a3 + 2);
        *(unsigned char *)(p + 0x14) = *(unsigned char *)(a3) + (*(unsigned char *)(a3 + 4) - 1);
        *(unsigned char *)(p + 0x15) = *(unsigned char *)(a3 + 2);
        *(unsigned char *)(p + 0x1C) = *(unsigned char *)(a3);
        *(unsigned char *)(p + 0x1D) = *(unsigned char *)(a3 + 2) + (*(unsigned char *)(a3 + 6) - 1);
        *(unsigned char *)(p + 0x24) = *(unsigned char *)(a3) + (*(unsigned char *)(a3 + 4) - 1);
        off += 0x280;
        i++;
        *(unsigned char *)(p + 0x25) = *(unsigned char *)(a3 + 2) + (*(unsigned char *)(a3 + 6) - 1);
    } while (i < 2);
}
