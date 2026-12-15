/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 160, built 148 (39 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int *func_8007EBB4(int *p, int *out, int flag)
{
    int w;
    int *s1;

    *out = 0;
    w = *p;
    s1 = p;

    switch ((w >> 4) & 7) {
    case 0:
        if (((w >> 7) & 7) == 0) {
            *out = 1;
        }
        break;
    case 4:
        if (flag) {
            func_8007EB50(p);
        } else {
            func_8007EB80(p);
        }
        break;
    }

    return (int *)((char *)s1 + (*s1 & 0xF) * 4);
}
