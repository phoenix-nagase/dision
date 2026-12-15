/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 104, built 108 (23 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BCE5C[]; /* actually array of pointers to structs */
extern void func_800317F0(void *);

void func_800779C8(void *a0, int n, short *out)
{
    void *p;

    if (n <= 0) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
    } else {
        p = D_800BCE5C[n];
        if (*(int *)p & 0x4000) {
            func_800317F0((char *)p + 8);
            out[2] = 0;
        } else {
            out[0] = 0;
            out[1] = 0;
            out[2] = 0;
        }
    }
}
