/* z-ai/glm-5.3-flash, round 1 of 4: 12 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern struct { int _0; int field4; } *D_800BCEB4;

int func_80055CBC(void *arg) {
    unsigned char *p;
    unsigned char *end;
    int v;

    v = func_80056164(arg);
    p = (unsigned char *)arg + 4;
    end = p + p[0];
    if (D_800BCEB4->field4 < v) {
        p += 1;
        func_80054EBC(p + p[0]);
    } else {
        p += 1;
        func_80054EBC(p);
    }
    return (int)end;
}
