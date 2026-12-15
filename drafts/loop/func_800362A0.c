/* claude-sonnet-5-5, round 2 of 2: size differs: retail 272, built 252 (67 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

u32 *func_800362A0(u32 *ot, u32 *buf, int v)
{
    u32 *p1 = buf + 3;
    u32 *p2 = buf + 5;
    u32 *p3;
    u32 mode;

    buf[0] = ((u32)p1 & 0xFFFFFF) | 0x02000000;
    buf[1] = 0xE6000001;
    buf[2] = 0;
    if (v < 0) {
        v = -v;
        mode = 0xE1000240;
    } else {
        mode = 0xE1000220;
    }
    buf[3] = ((u32)p2 & 0xFFFFFF) | 0x01000000;
    p1[1] = mode;
    p2[0] = 0x03000000;
    p2[1] = (v | (v << 8) | (v << 16)) | 0x62000000;
    *(short *)(p2 + 3) = 0x140;
    *(short *)((char *)p2 + 14) = 0xF0;
    p3 = p2 + 4;
    p2[4] = 0x02000000;
    *(short *)(p2 + 2) = 0;
    *(short *)((char *)p2 + 10) = 0;
    p3[1] = 0xE6000000;
    p3[2] = 0;
    p2[4] = (p2[4] & 0xFF000000) | (ot[0] & 0xFFFFFF);
    ot[0] = (ot[0] & 0xFF000000) | ((u32)p3 & 0xFFFFFF);
    return p2 + 7;
}
