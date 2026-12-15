/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 80, built 84 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern Unk800BCE60 *D_800BCE60;

void func_8003307C(void)
{
    func_800396E8();

    if (~*(u32 *)D_800BCE60 & 0x20000000)
    {
        func_8006CB10();
        func_8007DAC8();
    }
}
