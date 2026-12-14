/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 48, built 52 (12 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern struct { char pad[0x1F8]; int field_1F8[1]; } *D_800BCEAC;

void func_80031FD8(int idx)
{
    func_80054EBC(D_800BCEAC->field_1F8[idx]);
}
