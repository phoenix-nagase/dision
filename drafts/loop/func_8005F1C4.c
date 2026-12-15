/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 240, built 236 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { short x, y; } S_5F1C4;

int func_8005F1C4(int *base, int n)
{
    S_5F1C4 pts[3];
    S_5F1C4 *p = pts;
    int count = 0;
    int i;
    int *e;

    p[0].x = 0;
    p[0].y = 0;
    e = base + n * 4;
    p[2].x = e[-4] >> 1;
    p[2].y = e[-2] >> 1;
    for (i = 0; i < n; i++, base += 4)
    {
        p[1] = p[2];
        p[2].x = base[0] >> 1;
        p[2].y = base[2] >> 1;
        if (NormalClip(*(int *)&p[0], *(int *)&p[1], *(int *)&p[2]) > 0)
            count++;
    }
    if (count == 0)
        return 1;
    if (count == n)
        return 1;
    return 0;
}
