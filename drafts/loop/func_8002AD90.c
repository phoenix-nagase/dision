/* z-ai/glm-5.3-flash, round 3 of 6: 12 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800BCBA8;

int func_8002AD90(int mode, char *buf, char *dest)
{
    int result[2];

    while (!CdControlB(2, buf, (char *)(D_800BCBA8 + 0x28)))
        ;
loop:
    if (!CdRead(mode, dest, 0x80))
        goto loop;
    CdReadSync(0, result);
    return 1;
}
