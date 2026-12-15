/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 196, built 192 (46 word(s) differ word by word) */
#include "common.h"

void *func_800F6DA4(unsigned char *src, unsigned char *dst, u32 *ot)
{
    dst[3] = 3;
    dst[7] = 0x40;
    if (src[0xB] != 0)
        dst[0x17] = 0x42;
    else
        dst[0x17] = 0x40;
    dst[4] = src[8];
    dst[5] = src[9];
    dst[6] = src[0xA];
    *(short *)(dst + 8) = *(short *)(src + 0);
    *(short *)(dst + 0xA) = *(short *)(src + 2);
    *(short *)(dst + 0xC) = *(short *)(src + 4);
    *(short *)(dst + 0xE) = *(short *)(src + 6);
    *(u32 *)dst = (*(u32 *)dst & 0xFF000000) | (*(u32 *)ot & 0xFFFFFF);
    *(u32 *)ot = (*(u32 *)ot & 0xFF000000) | ((u32)dst & 0xFFFFFF);
    return dst + 0x10;
}
