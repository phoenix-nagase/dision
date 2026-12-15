/* z-ai/glm-5.3-flash, round 1 of 4: 7 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C5A10[];

typedef struct { int w0, w1, w2, w3, w4; } St20;

void func_8002D96C(unsigned char *arg)
{
    St20 *src;
    unsigned char *base = arg;
    int i;
    int off, x, y;

    src = (St20 *)(arg + 0xC);
    for (i = 0; i < arg[1]; i++) {
        *(St20 *)(D_800C5A10 + (arg[0] + i) * 20) = src[i];
    }
    off = *(short *)(arg + 2) << 2;
    x = *(int *)(arg + 4);
    y = *(int *)(arg + 8);
    func_8002D910(x, (int)base + off, y);
}
