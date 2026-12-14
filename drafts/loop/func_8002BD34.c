/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 40, built 36 (4 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern struct { unsigned char pad[0x164]; int f164; } D_800BCBBC;

void func_8002BD34(int a0)
{
    if (a0 < 0) {
        a0 = 0;
    }
    if (a0 > 0xFF) {
        a0 = 0xFF;
    }
    D_800BCBBC.f164 = a0;
}
