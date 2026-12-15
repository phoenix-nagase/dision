/* z-ai/glm-5.3-flash, round 1 of 4: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

int func_80055C4C(int a0, int a1)
{
    unsigned char *p;
    int c;
    int ret;

    ret = func_80056164();
    p = (unsigned char *)(a0 + 4);
    c = *(volatile unsigned char *)p;
    if (ret < a1) {
        func_80054EBC((int)(p + *(volatile unsigned char *)p));
    } else {
        func_80054EBC((int)(p + 1));
    }
    return (int)(p + c);
}
