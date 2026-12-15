/* claude-sonnet-5-5, round 2 of 5: 132 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

#define QUAD(p, x0, y0, x1, y1, x2, y2, x3, y3) \
    do { \
        ((u8 *)(p))[3] = 8; \
        ((u8 *)(p))[7] = 0x38; \
        *(u32 *)((u8 *)(p) + 4) = 0x38000000 | c0; \
        *(u32 *)((u8 *)(p) + 0xC) = c0; \
        *(u32 *)((u8 *)(p) + 0x14) = c2; \
        *(u32 *)((u8 *)(p) + 0x1C) = c2; \
        *(s16 *)((u8 *)(p) + 0x8) = (x0); \
        *(s16 *)((u8 *)(p) + 0xA) = (y0); \
        *(s16 *)((u8 *)(p) + 0x10) = (x1); \
        *(s16 *)((u8 *)(p) + 0x12) = (y1); \
        *(s16 *)((u8 *)(p) + 0x18) = (x2); \
        *(s16 *)((u8 *)(p) + 0x1A) = (y2); \
        *(s16 *)((u8 *)(p) + 0x20) = (x3); \
        *(s16 *)((u8 *)(p) + 0x22) = (y3); \
        *(u32 *)(p) = (*(u32 *)(p) & 0xFF000000) | (*(u32 *)ot & 0xFFFFFF); \
        *(u32 *)ot = (*(u32 *)ot & 0xFF000000) | ((u32)(p) & 0xFFFFFF); \
    } while (0)

u8 *func_800365FC(u32 *ot, u8 *prim, int n, u32 c0, u32 c2)
{
    int W = 320;
    int H = 240;
    int x = (n * 160) / 4096;
    int rx = W - x;
    int y = (n * 120) / 4096;
    int ry = H - y;
    u8 *p;

    QUAD(prim, 0, 0, W, 0, x, y, rx, y);
    p = prim + 0x24;
    QUAD(p, W, H, 0, H, rx, ry, x, ry);
    p = prim + 0x48;
    QUAD(p, 0, H, 0, 0, x, ry, x, y);
    p = prim + 0x6C;
    QUAD(p, W, 0, W, H, rx, y, rx, ry);
    return prim + 0x90;
}
