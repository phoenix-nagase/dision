/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 96, built 112 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

int func_8002E67C(int id)
{
    struct { char x; unsigned char b; int w; int w2; short c; short d; } __attribute__((packed)) *q;
    int r;

    r = id;
    if (r == 0xFF)
        return r;
    q = (void *)&D_800C5830[r];
    q->b |= 0x10;
    q->w = q->w2;
    q->c = q->d;
    return r;
}
