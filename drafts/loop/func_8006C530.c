/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 88, built 92 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BD080;

void func_8006C530(void)
{
    int *a;
    int *v;
    int i;

    a = (int *)D_800BD080;
    a[0] = 0;
    a[1] = 0;
    for (i = 0; i < 0x40; i++) {
        *((char *)a + 8 + i) = -1;
        *((char *)a + 0x48 + i) = 0;
        *((char *)a + 0x88 + i) = 0;
    }
    a[0x553] = 0; /* 0x154C */
    v = a + 3;
    for (i = 3; i >= 0; i--) {
        v[0xCF4] = 0; /* 0x33D0($v0) */
        v--;
    }
    a[0x552] = 0; /* 0x1548 */
    a[0xCF8] = 0; /* 0x33E0 */
}
