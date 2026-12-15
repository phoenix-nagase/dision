/* z-ai/glm-5.3-flash, round 4 of 7: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCEB4;

char *func_80055D2C(char *p) {
    char *end;
    unsigned char b, n;

    b = *p++;
    n = *p++;
    end = p + n;
    if (*(unsigned char *)((char *)D_800BCEB4 + 0x22) < b)
        p += *p;
    else
        p += 1;
    func_80054EBC(p);
    return end;
}
