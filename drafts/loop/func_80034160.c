/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 220, built 268 (66 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void func_80033104();
extern void func_800339E0();
extern void func_8003514C();
extern s32 func_800353E8();
extern void func_8002DDE0();
extern void func_8002937C();
extern void func_8006D078();
extern void func_80033DC0();
extern s32 *D_800BCE54;
extern s32 *D_800BCE60;

void func_80034160(void)
{
    D_800BCE54[0] = D_800BCE54[0] & -4;
    func_800339E0(func_80033104, D_800BCE54);

    if (D_800BCE54[1] & 0x1000)
    {
        func_8003514C();
        D_800BCE54[5] = func_800353E8(D_800BCE60[3], D_800BCE54[5]);
        D_800BCE60[0] = D_800BCE60[0] | 0x2000000;
        if (D_800BCE54[0] & 0x20)
        {
            D_800BCE54[0] = D_800BCE54[0] & -0x21;
            func_8002DDE0();
            func_8002937C();
            func_80032F18(0x400, D_800BCE54[2]);
            func_8006D078();
        }
    }
    func_80033DC0();
}
