/* z-ai/glm-5.3-flash, round 2 of 5: 3 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800BCBBC[4];

void func_8002C8D8(void *arg0, int arg1, int arg2) {
    char *p = D_800BCBBC;
    int i = *(int *)(p + 4);
    *(int *)(p + 4) = i + 1;
    p += (i & 0xF) * 20 + 8;
    *(p + 0) = 3;
    *(short *)(p + 2) = 0;
    *(void **)(p + 4) = arg0;
    *(int *)(p + 8) = arg1;
    *(int *)(p + 0x10) = arg2;
    *(p + 1) = 0;
}
