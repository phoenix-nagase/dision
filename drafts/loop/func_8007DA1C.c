/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 124, built 112 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BD0B0[];

void func_8007DA1C(void)
{
    char *p;
    int i;

    p = D_800BD0B0;
    *(int *)p = 0;
    *(int *)(p + 0x2124) = 0;
    for (i = 0; i < 0x20; i++) {
        p[0x12104 + i] = -1;
    }
    for (i = 0; i < 0x20; i++) {
        p[0x1C228 + i] = -1;
    }
}
