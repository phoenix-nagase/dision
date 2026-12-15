/* claude-sonnet-5-5, round 2 of 5: 86 word(s) differ */
#include "common.h"
#include "ace3/functions.h"

extern char **D_800BCE5C;
extern char *D_800BCEC0;
extern s32 D_800C6FD0[];

void func_800455B8(void)
{
    int i;
    int off = 0x170;
    int *fl = D_800C6FD0 + 2;
    char *s1;
    char *s3;
    char *s2;
    char *s0;

    for (i = 2; i < 0x20; i++, fl++, off += 0xB8) {
        s3 = D_800BCE5C[i];
        s1 = D_800BCEC0 + off;
        if ((~*(int *)s3 & 0xC000) != 0)
            continue;
        if (*fl & 0x20) {
            s2 = s1 + 0x68;
            s0 = s3 + 8;
            *(int *)(s1 + 0x88) = func_80083DFC(s0, s2);
            s0 = s1 + 0x8C;
            func_80044F94(s3 + 8, s2, (VECTOR *)s0);
            *(short *)(s1 + 0x9C) = func_80045090((int *)s0);
            *fl &= ~0x20;
        }
        if (*(unsigned char *)(s1 + 0x60) == 0xFF) {
            *(int *)(s1 + 0xA0) = *(int *)(s1 + 0x88);
            *(int *)(s1 + 0xA4) = *(int *)(s1 + 0x8C);
            *(int *)(s1 + 0xA8) = *(int *)(s1 + 0x90);
            *(int *)(s1 + 0xAC) = *(int *)(s1 + 0x94);
            *(int *)(s1 + 0xB0) = *(int *)(s1 + 0x98);
            *(unsigned short *)(s1 + 0xB4) = *(unsigned short *)(s1 + 0x9C);
            *(unsigned short *)(s1 + 0xB6) = 0;
        } else {
            s0 = s3 + 8;
            s2 = D_800BCE5C[*(unsigned char *)(s1 + 0x60)] + 8;
            *(int *)(s1 + 0xA0) = func_80083DFC(s0, s2);
            s0 = s3 + 8;
            func_80044F94(s0, s2, (VECTOR *)(s1 + 0xA4));
            *(short *)(s1 + 0xB4) = func_80045090((int *)(s1 + 0xA4));
            if (*(int *)(s1 + 0xA0) < 0x2000)
                *(unsigned short *)(s1 + 0xB6) += 0x10;
        }
    }
}
