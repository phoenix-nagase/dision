/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 116, built 128 (29 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEB4;

unsigned char *func_80055E64(void *arg)
{
    unsigned char *p = (unsigned char *)arg;
    unsigned char *q;

    func_80056164(arg);
    p += 4;
    q = p + *p;
    p++;
    if (*(unsigned char *)((char *)D_800BCEB4 + 0x2F) == 1)
        func_80054EBC(p + 1);
    else
        func_80054EBC(p + *p);
    return q;
}
