/* z-ai/glm-5.3-flash, round 3 of 6: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void *D_800BCE60;

unsigned char *func_80055F3C(unsigned char *a0) {
    unsigned char *p = a0;
    unsigned char b0 = *p++;
    unsigned char b1 = *p++;
    unsigned char *end = p + b1;
    unsigned char *q;

    if (*(unsigned char *)((char *)D_800BCE60 + b0 + 0xD0C) != 0) {
        q = p + 2;
    } else {
        q = p + *p;
    }
    func_80054EBC(q);
    return end;
}
