/* z-ai/glm-5.3-flash, round 4 of 7: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800BCBB4;

int func_8002B718(unsigned char *p) {
    int n;
    int stride;
    int i;
    int c;

    n = p[2];
    stride = D_800BCBB4;
    if (n == 0) {
        return 0;
    }
    c = 2;
    i = 0;
top:
    if (p[0] == c) {
        return 1;
    }
    p[0] = 0;
    i++;
    p += stride;
    if (i < n) {
        goto top;
    }
    return 0;
}
