/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 228, built 232 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int **D_800BCE4C;
extern char *D_800BCE5C;
extern u32 D_800C6FD0[];
extern int *D_800C6ED0[];

void func_80051498(void) {
    int i;
    int *p;
    unsigned int a0;
    unsigned int f;

    for (i = 0; i < 0x20; i++) {
        p = D_800BCE4C[i];
        a0 = *p & 0xFFFF7FFF;
        *p = a0;
        if (a0 & 0x4000) {
            f = D_800C6FD0[0x20 + i];
            if (f & 1) {
                if (f & 0x10) {
                    *p = a0 | 0x8000;
                } else if (*D_800C6ED0[0x20 + i] & 0x80) {
                    *p = a0 | 0x8000;
                } else if (*(short *)(*(int **)((char *)D_800BCE5C + 0x80 + i * 4) + 0x4E) <= 0) {
                    *p = a0 | 0x8000;
                }
            } else if (f & 2) {
                *p = a0 | 0x8000;
            }
        }
    }
}
