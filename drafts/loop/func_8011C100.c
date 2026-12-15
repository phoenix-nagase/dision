/* claude-sonnet-5-5, round 3 of 6: 39 word(s) differ */
#include "common.h"
#include "ovl3/functions.h"

extern char *D_800BD054;

void func_8011C100(int *a)
{
    int i, j, k;
    int o1, o2, o3;
    char *q;

    ((int *)(D_800BD054 + 0xCC))[0] = a[1];
    *(int *)(D_800BD054 + 0xD0) = a[2];
    *(int *)(D_800BD054 + 0xD4) = a[3];
    *(unsigned char *)(D_800BD054 + 0xA1) = *(unsigned char *)a;
    D_800BD054[0x9E] = 0;
    D_800BD054[0x9F] = 0;
    D_800BD054[0xA0] = 0;
    D_800BD054[0xA] = 0;
    D_800BD054[1] = 0;
    *(int *)(D_800BD054 + 0xC) = 0;
    *(int *)(D_800BD054 + 4) = 0;
    D_800BD054[0] = 0;
    D_800BD054[0x10] = 0;
    *(short *)(D_800BD054 + 8) = 0;
    D_800BD054[0x10] = 0;
    o1 = 0;
    for (i = 0; i < 2; i++) {
        o2 = 0;
        for (j = 0; j < 5; j++) {
            D_800BD054[0x12 + o1 + j * 14] = 0;
            q = D_800BD054;
            *(short *)(q + 0x14 + o1 + j * 14) = 0;
            *(short *)(q + 0x16 + o1 + j * 14) = 0;
            o3 = o2;
            for (k = 0; k < 4; k++) {
                *(short *)(q + 0x18 + o1 + o3) = -1;
                o3 += 2;
            }
            o2 += 14;
        }
        o1 += 70;
    }
    o1 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            D_800BD054[0xA2 + o1 + j] = 0;
        }
        o1 += 20;
    }
}
