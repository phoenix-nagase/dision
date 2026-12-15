/* z-ai/glm-5.3-flash, round 2 of 5: 13 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCEB4;

char *func_80055DFC(char *p) {
    unsigned char *s = (unsigned char *)p;
    int a, b;
    char *end;

    a = *s++;
    b = *s;
    end = (char *)s + b;
    s++;
    if (D_800BCEB4[0x20] < a)
        s += *s;
    else
        s += 1;
    func_80054EBC((char *)s);
    return end;
}
