/* z-ai/glm-5.3-flash, round 2 of 5: 16 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80080F10(void *, int);

void func_80069EC0(void *arg)
{
    char *p = (char *)arg;

    if (*(int *)p & 4) {
        p += 0x1C;
        func_80080F10(p, 1);
        func_8002F3C0(0x1D, p, 0);
    } else {
        char *q = p + 0x1C;
        func_80080F10(q, 1);
        if ((*(int *)(p + 0x70) & 0x3F) < 2) {
            func_8002F3C0(0x1C, q, 0);
        }
    }
}
