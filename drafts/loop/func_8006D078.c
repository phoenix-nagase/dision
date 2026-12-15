/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 100, built 112 (28 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void **D_800BCE5C;
extern int *func_8006CD6C(short arg);

void func_8006D078(void)
{
    int *s0 = *(int **)D_800BCE5C;
    int tag;
    int *r;
    unsigned short t;
    Unk800BCE60 *p;

    tag = *(u32 *)s0 | 0x1C000;
    r = func_8006CD6C(*(short *)((char *)s0 + 0x48));
    *(u32 *)s0 = tag;
    t = *(unsigned short *)((char *)r + 0x84);
    p = D_800BCE60;
    *(short *)((char *)s0 + 0x4E) = t;
    if (*(int *)((char *)p + 0x394) >= 2)
        *(short *)((char *)s0 + 0x4E) = 0x1E;
}
