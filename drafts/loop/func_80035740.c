/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 144 (34 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern Unk800BCE60 *D_800BCE60;
extern void *D_800BCE54;

void func_80035740(void *arg)
{
    if (arg == 0) {
        *(int *)D_800BCE54 |= 1;
        return;
    }
    if (*(u8 *)((char *)D_800BCE60 + 0x39E) != 0) {
        *(int *)D_800BCE54 |= 1;
        return;
    }
    {
        void *p = *(void **)D_800BCE54;
        if (*(int *)((char *)*(void **)((char *)p + 0x28) + 0x50) & 0x800) {
            *(int *)D_800BCE54 |= 1;
            return;
        }
        *(int *)arg &= -2;
    }
}
