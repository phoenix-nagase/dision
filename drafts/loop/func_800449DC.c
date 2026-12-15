/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char *D_800BCEC0;
extern char *D_800BCEF8;

short func_800449DC(int idx, int val)
{
    char *p = D_800BCEC0 + idx * 184;
    char *lim = D_800BCEF8 + idx * 64;

    if (val == 0) {
        *(short *)(p + 6) = 0;
    } else if (val > 0) {
        int s = *(short *)(lim + 0x14);
        unsigned u = *(unsigned short *)(lim + 0x14);
        if (val < s)
            *(short *)(p + 6) = val;
        else
            *(short *)(p + 6) = u;
    } else {
        int s = *(short *)(lim + 0x14);
        unsigned u = *(unsigned short *)(lim + 0x14);
        if (-s < val)
            *(short *)(p + 6) = val;
        else
            *(short *)(p + 6) = -u;
    }
    return *(short *)(p + 6);
}
