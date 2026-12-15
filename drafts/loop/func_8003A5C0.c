/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 108 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800C6D6E;
extern void **D_800BCE5C;
extern int D_800C6FD0[];

int func_8003A5C0(void) {
    int b = D_800C6D6E;
    int idx = b * 4;
    if (b != 0xFF) return 0;
    {
        void *p = D_800BCE5C[idx >> 2];
        if (*(short *)((char *)p + 0x48) == 0x51) return 0;
        return !(D_800C6FD0[idx >> 2] & 0x400);
    }
}
