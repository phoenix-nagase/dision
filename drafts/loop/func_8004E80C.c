/* z-ai/glm-5.3-flash, round 3 of 6: 36 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char D_800B1FC4[];
extern int D_800BCEA8;
extern char *D_800BCE5C;
extern char *D_800BCEFC;
extern void func_8004E900(int);

int func_8004E80C(void) {
    int pad[2];
    char *r;
    char *p;
    int i;
    int off;
    int b;

    if ((unsigned char)(D_800B1FC4[D_800BCEA8 * 4] - 5) >= 2) return 0;
    off = 0;
    for (i = 0; i < 0x20; i++, off += 0x28) {
        r = *(char **)(D_800BCE5C + i * 4 + 0x80);
        if (~*(int *)r & 0x4000) continue;
        if (*(short *)(r + 0x4E) <= 0) continue;
        p = off + D_800BCEFC;
        b = *(unsigned char *)(*(int *)(p + 8) + 0x1D);
        if (b == 0x11) {
            func_8004E900(i);
        } else if (b == 0x10) {
            func_8004E900(i);
        }
    }
}
