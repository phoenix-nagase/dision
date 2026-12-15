/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 212, built 236 (58 word(s) differ word by word) */
#include "common.h"

extern void *D_80112DA8;
extern int func_8010084C();
extern int func_80100B94();
extern int func_80101E4C();

int func_80101FEC(void *param) {
    int a2;
    char *s0;
    int s1;
    int s2;

    a2 = (int)param;
    s0 = (char *)D_80112DA8;
    CTC2(0xA00000, 24);
    CTC2(0xF00000, 25);
    CTC2(0xFA, 26);
    CTC2(-0x2BB0, 27);
    CTC2(0x1555000, 28);
    s1 = *(int *)(s0 + 0x14);
    s2 = *(int *)(s0 + 0x18);
    if (s1 != 0) {
        a2 = func_8010084C(s0, 0x1F800000);
    }
    if (s2 != 0) {
        a2 = func_80100B94(s0, 0x1F800000);
    }
    if (s1 == 0 && s2 == 0 && *(int *)(s0 + 0x1C) != 0) {
        a2 = func_80101E4C(s0, 0x1F800000);
    }
    *(int *)(s0 + 0xC) = *(int *)(s0 + 0xC) + 1;
    return a2;
}
