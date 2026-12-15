/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 68, built 84 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern unsigned char D_800BCEC8[];
extern unsigned short D_800BCECC[];

int func_800409D4(char a0)
{
    if (D_800BCEC8[0] != 0)
        return 0;
    D_800BCEC8[0] = 1;
    D_800BCECC[0] = 0xA0;
    D_800BCECC[1] = 0x78;
    D_800BCEC8[1] = a0;
    D_800BCEC8[2] = 2;
    return 1;
}
