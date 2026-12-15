/* z-ai/glm-5.3-flash, round 5 of 7: 28 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD0B8;

int func_8007DF28(int idx)
{
    int *p = D_800BD0B8;
    int old = p[3];
    int sum = old + idx * 4;
    int lim = p[4];
    int s0;

    if (sum < p[2]) {
        if (sum < lim)
            goto exit;
        if (p[0] == 0)
            goto exit;
    } else {
        s0 = p[1];
        if (lim >= old)
            goto call;
        if (s0 >= lim)
            goto call;
        goto exit;
    }
call:
    func_8007DE64();
exit:
    s0 = sum;
    D_800BD0B8[3] = s0;
    return old;
}
