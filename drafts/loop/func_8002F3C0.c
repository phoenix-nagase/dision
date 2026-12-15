/* claude-sonnet-5-5, round 1 of 4: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_8002EA24(s32, s32);

void func_8002F3C0(s32 a0, void *a1, s32 a2)
{
    VECTOR v;
    s32 h;

    h = func_8002DB4C(a0);
    if (h != 0xFF) {
        func_8002E6DC(&v, &D_800BCE54->f28->f4, (VECTOR *)a1);
        func_8002E84C(h, &v, a2 & 0xFF);
        func_8002E8DC(h, &v);
        func_8002EA24(h, *(s16 *)((char *)&v + 0xA));
        func_8002F0D4(h, (rand() & 0x3FF) - 0x200);
    }
}
