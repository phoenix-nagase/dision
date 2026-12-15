/* z-ai/glm-5.3-flash, round 4 of 7: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80069F48(void *p) {
    int *a = (int *)p;
    int t;

    t = *(short *)(a + 2);
    if (t == 0) {
        *(unsigned short *)(a + 2) = t + 1;
    } else if (t != 1) {
        *(unsigned short *)(a + 2) = 1;
    }

    if (*(int *)(a + 0x14) < *(int *)(a + 0x20)) {
        *(int *)(a + 0x18) = *(int *)(a + 0x18) + *(int *)(a + 0x21);
    }

    *(int *)(a + 0x14) = *(int *)(a + 0x18) + *(int *)(a + 0x19);
    *(int *)a = *(int *)a | 0x4000;
}
