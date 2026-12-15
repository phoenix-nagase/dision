/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 108, built 112 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800BCE54;

void func_800324AC(void)
{
    int i;

    func_80027538();
    for (i = 0; i < 2; i++) {
        *(u32 *)((char *)D_800BCE54 + i * 4 + 0x18) = func_80027410(0x4000);
        *(u32 *)((char *)D_800BCE54 + i * 4 + 0x20) = func_80027410(0x4000);
    }
}
