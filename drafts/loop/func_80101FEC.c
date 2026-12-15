/* claude-sonnet-5-5, round 2 of 5: 35 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern int func_8010084C();
extern int func_80100B94();
extern int func_80101E4C();

int func_80101FEC(int param) {
    int a2;
    char *s0;
    int s1;
    int s2;

    a2 = param;
    s0 = D_80112DA8;
    gte_SetGeomOffset(0xA0, 0xF0);
    gte_SetGeomScreen(0xFA);
    gte_SetDQA(-0x2BB0);
    gte_SetDQB(0x1555000);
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
