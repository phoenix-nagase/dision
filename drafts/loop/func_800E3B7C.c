/* claude-sonnet-5-5, round 2 of 5: size differs: retail 664, built 652 (159 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DF0;
extern char D_800CCD6C[];
typedef struct { char b[0x18]; } B24;

void func_800E3B7C(void)
{
    int i, j, k, n;
    char *p, *q, *s;

    for (i = 0; i < 4; i++) {
        if (i < 3)
            p = *(char **)(D_80112DF0 + 0x2EC + i * 4);
        else
            p = *(char **)(D_80112DF0 + 0x2F8);
        q = p;
        *(int *)(p + 8) = *(int *)D_800CCD6C;
        p[0xC] = D_800CCD6C[4];
        *(short *)(p + 0x14) = 0;
        *(short *)(p + 0x16) = 0;
        for (j = 0; j < 0x3C; j++) {
            *(short *)(q + 0x18A) = 0;
            *(short *)(q + 0x112) = 0;
            *(short *)(q + 0x9A) = 0;
            *(short *)(q + 0x22) = 0;
            p[0x202 + j] = 0;
            p[0x220 + j] = 0;
            p[0x23E + j] = 0;
            p[0x25C + j] = 0;
            q += 2;
        }
        *(short *)(p + 0x2C0) = 0;
        *(short *)(p + 0x2C2) = 0;
        for (n = 0; n < 6; n++) {
            s = p + 0x2C4 + n * 0x44;
            for (k = 0; k < 0x14; k++)
                ((short *)s)[k] = *(unsigned short *)(D_800BCE60 + n * 0x5C + 0x16 + k * 2 + 0x15C);
            *(B24 *)(s + 0x28) = *(B24 *)(D_800BCE60 + n * 0x5C + 0x19C);
            *(int *)(s + 0x40) = *(int *)(D_800BCE60 + n * 0x5C + 0x1B4);
        }
        p[0x45C] = 0;
        p[0x45D] = 0xCC;
        p[0x45E] = 0xCC;
        *(short *)(p + 0x462) = 0;
        *(short *)(p + 0x460) = 0;
        *(short *)(p + 0x16) = 0;
        if (*(int *)(D_800BCE60 + 0x120) & 4)
            p[0x464] = 0;
        else
            p[0x464] = 1;
        *(int *)(p + 0x468) = 0;
        if (*(unsigned char *)(D_800BCE60 + 0x39C) & 1)
            *(int *)(p + 0x468) = 1;
        if (*(int *)(D_800BCE60 + 0x120) & 1)
            *(int *)(p + 0x468) |= 2;
        if (*(int *)(D_800BCE60 + 0x120) & 2)
            *(int *)(p + 0x468) |= 4;
        if (*(unsigned char *)(D_800BCE60 + 0x95A) == 1)
            *(int *)(p + 0x468) |= 8;
        for (k = 0x10; k >= 0; k--)
            p[0x46C + k] = 0;
    }
}
