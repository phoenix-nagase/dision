/* claude-sonnet-5-5, round 1 of 4: size differs: retail 536, built 556 (130 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BCF90_33C0 *D_800BCF90;

void func_80088B48(s32 a0, s32 a1, s32 a2) {
    Unk800BCF90_33C0 *p;
    int i;
    int y;
    int x;
    int r;
    int r2;

    y = -100;
    x = a1;
    for (i = 0; i < 2; i++) {
        p = func_8007FDB4((s32 *)((s32)D_800BCF90 + 0x600), 3, 7);
        if (p == 0) return;
        r = rand();
        *(s16 *)((char *)p + 0x12) = y;
        y -= 0xDC;
        *(s32 *)((char *)p + 8) = x;
        x -= 0x100000;
        *(s16 *)((char *)p + 0) = -1;
        *(s16 *)((char *)p + 2) = i * 2 + ((r & 7) + 0x28);
        *(s16 *)((char *)p + 0x10) = (r & 0xFF) - 0x80;
        *(s16 *)((char *)p + 0x14) = ((r >> 7) & 0xFF) - 0x80;
        *(s16 *)((char *)p + 0x16) = 0x87;
        *(s16 *)((char *)p + 0x18) = 0x210;
        *(s32 *)((char *)p + 4) = a0;
        *(s32 *)((char *)p + 0xC) = a2;
        *(s16 *)((char *)p + 0x1A) = (i << 8) + ((r & 0xFF) + 0x1F4);
    }
    y = -100;
    for (i = 0; i < 5; i++) {
        p = func_8007FDB4((s32 *)((s32)D_800BCF90 + 0x600), 3, 7);
        if (p == 0) return;
        r = rand();
        r2 = (r >> 8) | (r << 7);
        *(s16 *)((char *)p + 0x12) = y;
        y = y - 0x6E - (r2 & 7);
        *(s16 *)((char *)p + 0) = -1;
        *(s16 *)((char *)p + 2) = i + (r & 3) + 0x18;
        *(s32 *)((char *)p + 4) = a0 + (((r & 0xFF) - 0x80) << 12);
        *(s32 *)((char *)p + 8) = a1 + (((((r >> 3) & 0xFF)) - 0x80) << 12);
        a1 -= 0x5A000;
        *(s32 *)((char *)p + 0xC) = a2 + (((((r >> 6) & 0xFF)) - 0x80) << 12);
        *(s16 *)((char *)p + 0x10) = (r2 & 0xFF) - 0x80;
        *(s16 *)((char *)p + 0x14) = (((r2 >> 7) & 0xFF)) - 0x80;
        *(s16 *)((char *)p + 0x16) = 0x85;
        *(s16 *)((char *)p + 0x18) = 0x100;
        *(s16 *)((char *)p + 0x1A) = (i << 7) + (((r2 >> 4) & 0x7F) + 0xF0);
    }
}
