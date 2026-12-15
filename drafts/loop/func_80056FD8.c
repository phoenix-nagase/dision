/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 172, built 188 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BD048;

int func_80056FD8(int arg)
{
    char *p;

    p = (char *)D_800BD048;
    if (*(unsigned char *)(p + 4) != 0)
        return 1;
    if (func_800572C8() == 0)
        return 0;

    *(p + 3) = 0;

    p = (char *)D_800BD048;
    DecDCTin(*(int *)((char *)p + 8 + (*(unsigned char *)p << 2)),
             *(unsigned char *)(p + 5) | 2);

    p = (char *)D_800BD048;
    DecDCTout(*(int *)((char *)p + 0x10 + (*(unsigned char *)(p + 1) << 2)),
              *(short *)((char *)p + 0x11036));

    func_80057084(p, arg);
    return 0;
}
