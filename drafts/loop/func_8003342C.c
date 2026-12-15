/* z-ai/glm-5.3-flash, round 3 of 6: 13 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int D_800BCE54;

void func_8003342C(void)
{
    int pad[130];
    int r;

    r = func_80068334((char *)&D_800BCE54 + 0x244,
                      *(int *)((char *)&D_800BCE54 + 0x10) + 4,
                      *(int *)((char *)&D_800BCE54 + 0x14),
                      pad);
    *(int *)((char *)&D_800BCE54 + 0x14) = r;
}
