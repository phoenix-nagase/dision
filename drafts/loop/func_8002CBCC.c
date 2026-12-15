/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 120, built 128 (30 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C57E0[];
extern void *D_800BCE88;
extern u8 D_800BCE8E, D_800BCE8F, D_800BCE94, D_800BCE95, D_800BCE96;

int func_8002CBCC(void)
{
    char *p;
    int i;

    D_800BCE96 = 0;
    D_800BCE95 = 0;
    D_800BCE94 = 0;
    D_800BCE8F = 0;
    D_800BCE8E = 0;
    D_800BCE88 = D_800C57E0;
    for (i = 0; i < 3; i++) {
        p = D_800BCE88;
        p[i + 4] = 0;
        p[i + 7] = 0;
        *(short *)(p + i * 2 + 0xA) = 0;
    }
    *(short *)(p + 0x1E) = 0x4A16;
    *(short *)(p + 0x1C) = 0x3A;
    return 0;
}
