/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 256, built 272 (52 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBA8;
extern unsigned char D_800BCE70[];

int func_8002B094(unsigned char *p)
{
    if (*p & 0x10)
        return 1;

    if (CdSync(1, p) != 2)
        return 0;

    switch (D_800BCBA8[1]) {
    case 0:
        D_800BCE70[0] = 0;
        if (CdControlB(0xE, D_800BCE70, p))
            D_800BCBA8[1] = 1;
        break;
    case 1:
        if (CdControl(8, 0, p))
            D_800BCBA8[1] = 2;
        break;
    case 2:
        CdControlB(1, 0, p);
        break;
    }
    return 0;
}
