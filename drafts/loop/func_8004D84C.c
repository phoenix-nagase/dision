/* claude-sonnet-5-5, round 3 of 6: size differs: retail 756, built 808 (201 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern s32 D_800C67A0[];
extern u8 D_800BCEE8;

void func_8004D84C(void)
{
    s32 i;
    s32 off;
    s32 s4;
    s32 **p;
    s32 *q;
    Unk800C6ED0 **s5;
    char *s0, *s1, *s3, *v;
    s32 *s6;

    p = (s32 **)D_800BCE5C + 2;
    q = D_800C6FD0 + 2;
    i = 2;
    do {
        s32 *t = *p;
        p++;
        *t = i;
        *q = 0;
        i++;
        q++;
    } while (i < 32);
    i = 2;
    if (i < D_800BCEE8) {
        off = 0x170;
        s5 = D_800C6ED0 + 2;
        s4 = 8;
        do {
            s0 = *(char **)((char *)D_800BCE5C + s4);
            s1 = *(char **)((char *)D_800BCEF8 + i * 64 + 0xC);
            s6 = *(s32 **)((char *)D_800BCEF8 + i * 64 + 0x10);
            s3 = *(char **)((char *)D_800BCEF8 + i * 64 + 0x30);
            *(s32 *)s0 |= 0x4000;
            *(s32 *)((char *)D_800C67A0 + s4) = (s32)func_80027410(0xC);
            *s5 = func_80027410(0x28);
            func_8004D800(i);
            if (*(u8 *)s1 == 0) {
                *(s32 *)s0 |= 0x40;
            } else if (*(u8 *)s1 == 1) {
                *(s32 *)s0 |= 0x80;
            } else if (*(u8 *)s1 == 2) {
                *(s32 *)s0 |= 0x100;
            }
            *(u8 *)(s0 + 4) = *(u8 *)(s1 + 2);
            *(u16 *)(s0 + 0x4E) = *(u16 *)s6;
            *(s16 *)(s0 + 0x48) = *(u8 *)(s1 + 1);
            *(s32 *)(s0 + 8) = *(s32 *)(s1 + 4);
            *(s32 *)(s0 + 0xC) = *(s32 *)(s1 + 8);
            *(s32 *)(s0 + 0x10) = *(s32 *)(s1 + 0xC);
            *(s32 *)(s0 + 0x14) = *(s32 *)(s1 + 0x10);
            __builtin_memcpy(s0 + 0x18, s1 + 0x14, 8);
            *(s32 *)((char *)*s5 + 4) =
                func_80083DFC(s0 + 8, (char *)*D_800BCE5C + 8);
            *(s32 *)(s0 + 0x20) = 0;
            *(s32 *)(s0 + 0x24) = 0;
            *(s32 *)(s0 + 0x28) = *(s32 *)(*(char **)((char *)D_800BCEF8 + i * 64 + 0x14) + 4);
            v = (char *)D_800BCEC0 + off;
            *(s16 *)(s0 + 0x30) = 0;
            *(s16 *)(s0 + 0x32) = 0;
            *(s16 *)(s0 + 0x34) = 0;
            *(s32 *)(s0 + 0x38) = 0;
            *(s32 *)(s0 + 0x3C) = 0;
            *(s32 *)(s0 + 0x40) = 0;
            *(s32 *)(s0 + 0x54) = 0x80200000;
            *(s32 *)v = 0;
            *(u8 *)(v + 0x1D) = 0;
            *(u8 *)(v + 0x1E) = 0;
            *(s32 *)(v + 0x38) = 0;
            *(u8 *)(v + 0x1C) = *(u8 *)s3;
            *(u8 *)(v + 0x1F) = *(u8 *)(s3 + 1);
            *(s32 *)(v + 0x20) = *(s32 *)(s3 + 8);
            *(s32 *)(v + 0x24) = *(s32 *)(s3 + 0xC);
            *(s32 *)(v + 0x28) = *(s32 *)(s3 + 0x10);
            *(s32 *)(v + 0x2C) = *(s32 *)(s3 + 0x14);
            *(s32 *)(v + 0x30) = *(s32 *)(s3 + 0x18);
            *(s32 *)(v + 0x34) = *(s32 *)(s3 + 0x1C);
            *(u8 *)(v + 0x3C) = 0xFF;
            *(u8 *)(v + 0x3D) = 0xFF;
            *(u8 *)(v + 0x3E) = 0;
            *(s16 *)(v + 0x40) = 0;
            *(u8 *)(v + 0x62) = 0xFF;
            *(u8 *)(v + 0x63) = 0xFF;
            *(u8 *)(v + 0x64) = 0;
            *(u8 *)(v + 0x3F) = 0xFF;
            *(u8 *)(v + 0x60) = 0xFF;
            *(u8 *)(v + 0x61) = 0;
            *(s16 *)(v + 0x66) = 0;
            *(s16 *)(v + 0xB6) = 0;
            *(s16 *)(v + 4) = 0;
            *(s16 *)(v + 6) = 0;
            *(s16 *)(v + 8) = 0;
            *(s32 *)(v + 0xC) = 0;
            *(s32 *)(v + 0x10) = 0;
            *(s32 *)(v + 0x14) = 0;
            *(s16 *)(v + 0x80) = 0;
            *(s16 *)(v + 0x82) = 0;
            *(s16 *)(v + 0x84) = 0;
            s4 += 4;
            s5++;
            i++;
            off += 0xB8;
        } while (i < D_800BCEE8);
    }
}
