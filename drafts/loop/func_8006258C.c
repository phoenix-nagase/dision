/* claude-sonnet-5-5, round 5 of 7: size differs: retail 340, built 344 (86 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80061FA8(void *a, void *b, int c, int d);

int func_8006258C(u8 *a, u8 *b)
{
    u32 idx;
    u8 *tbl;
    u8 *d;
    u32 r1;
    u32 h;

    *(u16 *)(b + 0x268) = *(u16 *)(a + 0x1A);
    *(u16 *)(b + 0x26A) = *(u16 *)(a + 0x16);
    d = b + 0x270;
    gte_ldrgb(a + 0x20);
    gte_ldlv0(a + 0x24);
    idx = *(u32 *)(a + 0xC);
    tbl = *(u8 **)(b + 0x230);
    *(u32 *)(d + 0x18) = *(u32 *)(tbl + (idx & 0xFF));
    *(u16 *)(d + 0x1C) = *(u16 *)(tbl + ((idx >> 8) & 0xFF));
    r1 = *(u32 *)(tbl + ((idx >> 16) & 0xFF));
    h = *(u16 *)(tbl + (idx >> 24));
    idx = *(u32 *)(a + 8);
    gte_ldv0(&r1);
    gte_rtps();
    *(u32 *)(d + 0x24) = r1;
    *(u16 *)(d + 0x28) = h;
    *(u32 *)(b + 0x270) = *(u32 *)(tbl + (idx & 0xFF));
    *(u16 *)(d + 4) = *(u16 *)(tbl + ((idx >> 8) & 0xFF));
    gte_dpct();
    *(u32 *)(d + 0xC) = *(u32 *)(tbl + ((idx >> 16) & 0xFF));
    *(u16 *)(d + 0x10) = *(u16 *)(tbl + (idx >> 24));
    gte_dpcs();
    func_80061FA8(a, b, 4, 0);
    return *(int *)(b + 4);
}
