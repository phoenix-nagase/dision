/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 56, built 60 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEAC;

void func_80031E64(int idx)
{
    void **table = (void **)D_800BCEAC;

    func_80054EBC(table[idx * 4 + 2]);
    func_80038C28();
}
