/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 60, built 52 (10 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern struct { int pad0; short f4; short f6; short f8; } D_800C5A10[];

short *func_8002DE8C(int idx, short *a1, short *a2)
{
    void *p = &D_800C5A10[idx];
    *a1 = *(short *)((char *)p + 4);
    *a2 = *(short *)((char *)p + 6);
    return (short *)((char *)p + 8);
}
