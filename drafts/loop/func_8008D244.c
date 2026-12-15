/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 260, built 340 (85 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8008D244(u8 *arg0)
{
    u8 *s1;
    u8 *s0;
    u32 v1;

    s1 = arg0;
    s0 = s1 + 0x10;
    v1 = *(u32 *)((u8 *)D_800BCE60 + 0x28);

    *(u32 *)(s0 + 0x00) = CFC2(0);
    *(u32 *)(s0 + 0x04) = CFC2(1);
    *(u32 *)(s0 + 0x08) = CFC2(2);
    *(u32 *)(s0 + 0x0C) = CFC2(3);
    *(u32 *)(s0 + 0x10) = CFC2(4);
    *(u32 *)(s0 + 0x14) = CFC2(5);
    *(u32 *)(s0 + 0x18) = CFC2(6);
    *(u32 *)(s0 + 0x1C) = CFC2(7);

    *(s16 *)(s0 + 0x22) = -1;
    *(s16 *)(s0 + 0x24) = 2;
    *(s16 *)(s0 + 0x20) = 0;
    *(u32 *)(s0 + 0x28) = 0x24;
    *(u32 *)(s0 + 0x2C) = v1 * 0x201;

    if (func_8008CD80(s0, *(u32 *)(s1 + 0x0C), CFC2(26)) != 0) {
        func_8008CEFC(s1, s0, 5, 0x13E);

        CTC2(0, *(u32 *)(s0 + 0x00));
        CTC2(1, *(u32 *)(s0 + 0x04));
        CTC2(2, *(u32 *)(s0 + 0x08));
        CTC2(3, *(u32 *)(s0 + 0x0C));
        CTC2(4, *(u32 *)(s0 + 0x10));
        CTC2(5, *(u32 *)(s0 + 0x14));
        CTC2(6, *(u32 *)(s0 + 0x18));
        CTC2(7, *(u32 *)(s0 + 0x1C));
    }
}
