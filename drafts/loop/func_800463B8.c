/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 248, built 252 (52 word(s) differ word by word) */
#include "common.h"

typedef struct { unsigned char pad, b1, b2, b3; } Ent800C6D80;
extern Ent800C6D80 D_800C6D80[];
extern char *D_800BCE60;

int func_800464B0(int);

int func_800463B8(int a0, int a1) {
    unsigned char *s0;

    if (a1 == 0xFF) {
        return a1;
    }
    if (a1 != 0 && D_800C6D80[0].b1 == a0) {
        return 0xFF;
    }
    s0 = (unsigned char *)&D_800C6D80[a1];
    if (s0[2] == 0xFF) {
        s0[2] = a0;
    } else if (s0[3] != 0xFF) {
        if (*(int *)((char *)D_800BCE60 + 0x394) == 0 && a1 == 0) {
            return 0xFF;
        }
        D_800C6D80[a1].b3 = a0;
    } else if (a0 != 0) {
        return 0xFF;
    } else {
        func_800464B0(s0[3]);
        s0[3] = 0;
    }
    D_800C6D80[a0].b1 = a1;
    return a1;
}
