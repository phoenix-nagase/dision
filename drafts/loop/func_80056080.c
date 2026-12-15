/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCE54;
extern void func_80054EBC(char *p);

char *func_80056080(char *p) {
    unsigned char b0, b1;
    char *end;

    b0 = *(unsigned char *)p;
    p++;
    b1 = *(unsigned char *)p;
    end = p + b1;
    if (b0 == D_800BCE54[8]) {
        p++;
    } else {
        p += *(unsigned char *)p;
    }
    func_80054EBC(p);
    return end;
}
