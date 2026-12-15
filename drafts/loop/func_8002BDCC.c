/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 72, built 76 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBBC;
extern int func_8002AC3C(int arg);

int func_8002BDCC(int *arg) {
    int *p;
    int r;
    p = D_800BCBBC;
    p[0x5d] = -1;
    r = func_8002AC3C(arg[1]);
    if (r != 0) {
        p = D_800BCBBC;
        p[0x5e] = 0;
    }
    return r;
}
