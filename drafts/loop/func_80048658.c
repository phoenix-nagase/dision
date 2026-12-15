/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 256, built 244 (64 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern void *D_800BCE54;
extern void *D_800BCE5C;

void func_80048658(void)
{
    int a = *(int *)((char *)D_800BCE54 + 0xC);
    int *q = (int *)D_800BCE5C;
    char *p = (char *)D_800BCE60 + 0x3B8;
    int t;

    if (a / 120 * 120 == a) {
        int idx = *(short *)(p + 8);
        if (idx < 0x1C2) {
            t = ((q[2] >> 12) + 0x40000) >> 11;
            if (t < 0) t = 0;
            if (t > 0xFF) t = 0xFF;
            *(unsigned char *)(p + idx * 2 + 0xC) = t;
            t = ((q[4] >> 12) + 0x40000) >> 11;
            if (t < 0) t = 0;
            if (t > 0xFF) t = 0xFF;
            *(unsigned char *)(p + idx * 2 + 0xD) = t;
            *(unsigned short *)(p + 8) += 1;
        }
    }
    *(unsigned short *)(p + 2) += 1;
}
