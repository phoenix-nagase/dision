/* z-ai/glm-5.3-flash, round 1 of 4: 25 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_8005EAB8(int a0, int a1, short *a2) {
    int d;
    int i;
    int v;

    d = a1 - a0;
    for (i = 1; i < 0x10; i++) {
        v = ((i * d) / 16 + a0) >> 3;
        if (v >= 0xFFE) {
            v = 0xFFD;
        }
        if (v < 0) {
            v = 0;
        }
        *a2++ = (short)v;
    }
    *a2 = 0xFFE;
    return 0xFFE;
}
