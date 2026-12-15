/* z-ai/glm-5.3-flash, round 6 of 7: 3 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_800300E0(unsigned char a0, short *p1, short *p2, int a3)
{
    int dx, dy;
    int m = -a3;

    dx = p1[0] - p2[0];
    if (dx < m)
        dx = m;
    if (a3 < dx)
        dx = a3;
    dy = p1[1] - p2[1];
    if (dy < m)
        dy = m;
    dx += p2[0];
    if (a3 < dy)
        dy = a3;
    dy += p2[1];
    return func_8002DEC8(a0, (short)dx, (short)dy);
}
