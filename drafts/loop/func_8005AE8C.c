/* claude-sonnet-5-5, round 2 of 5: size differs: retail 664, built 724 (181 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s32 f0;
    s32 f4;
    char pad8[8];
    u8 f10;
    u8 f11;
    u8 f12;
    char pad13;
    s32 f14;
} E48;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char padC[0x3C];
    s16 f4C;
    s16 f4E;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
} D050;
typedef struct {
    char pad[4];
    s32 f4;
} DA0;
extern E48 *D_800BCE48;
extern D050 *D_800BD050;
extern DA0 *D_800BCDA0;
extern char *D_800BCD94;
extern RECT D_800BCDAC;

void func_8005AE8C(void)
{
    RECT r;
    RECT r2;
    char *c;

    *(u32 *)D_800BCE60 |= 0x10000000;
    D_800BCE48->f14 = 0;
    func_80027538(D_800BCE54->f2B8);
    D_800BCE48->f10 = 0;
    D_800BCE48->f4 = 1;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 9;
    D_800BD050 = func_80027410(100);
    D_800BD050->f4 = (s32)func_80027410(0x2000);
    D_800BD050->f8 = (s32)func_80027410(0x2000);
    D_800BD050->f4E = 0x1E0;
    D_800BD050->f0 = 0;
    D_800BD050->f4C = 0x140;
    D_800BD050->f60 = 0x78;
    c = (char *)D_800BCE60;
    D_800BD050->f50 = *(s16 *)(D_800BCD94 + *(u8 *)(c + 0x3A8) * 8);
    D_800BD050->f54 = 0;
    r = D_800BCDAC;
    D_800BD050->f58 = (s32)func_80027410(0x2800);
    StoreImage(&r, (u_long *)D_800BD050->f58);
    r.x = 0x300;
    r.y = 0;
    r.w = 0x100;
    r.h = 0x11C;
    D_800BD050->f5C = (s32)func_80027410(0x23800);
    StoreImage(&r, (u_long *)D_800BD050->f5C);
    r2.x = 0;
    r2.y = 0;
    r2.w = 0x140;
    r2.h = 0x1F0;
    ClearImage(&r2, 0, 0, 0);
    DrawSync(0);
    c = (char *)D_800BCE60;
    if (*(u8 *)(c + 0x39C) & *(u8 *)(c + 0x3A7)) {
        D_800BCDA0->f4 = *(s16 *)(D_800BCD94 + *(u8 *)(c + 0x3A8) * 8 + 2) == 1;
    } else {
        D_800BCDA0->f4 = 0;
    }
    if (D_800BCDA0->f4 != 0) {
        func_8002CC44(10, 0, 0);
    }
    c = (char *)D_800BCE60;
    if (*(s16 *)(c + 0x3AC) != 0 && (*(u8 *)(c + 0x3A8) == 0xC || *(u8 *)(c + 0x3A8) == 0x1B)) {
        D_800BCE48->f14 = 2;
        D_800BCE48->f4 = 0;
        D_800BCE48->f0 |= 5;
        func_80032F18(0x80000, D_800BCE54->f8);
    } else {
        func_80032F18(0x40000, D_800BCE54->f8);
    }
}
