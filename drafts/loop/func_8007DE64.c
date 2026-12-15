/* z-ai/glm-5.3-flash, round 5 of 7: 45 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_800BD0B8[8];
extern int func_8007DDF4(void *p);

void func_8007DE64(int count) {
    int *w;
    int p;
    int end;
    int total;
    int n;

    w = (int *)D_800BD0B8;
    p = w[4];
    end = w[2];
    total = 0;
    if (count > 0) {
        do {
            if (*(int *)p == 1) {
                w = (int *)D_800BD0B8;
                w[0] = w[0] - 1;
            }
            n = func_8007DDF4((void *)p);
            p += n * 4;
            total += n;
            if (p >= end) {
                w = (int *)D_800BD0B8;
                p = w[1];
            }
        } while (total < count);
    }
    w = (int *)D_800BD0B8;
    w[4] = p;
}
