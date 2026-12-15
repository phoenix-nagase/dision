/* z-ai/glm-5.3-flash, round 4 of 7: 8 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BD0B8[];
extern void func_8007DC3C(u32 *, void *);
extern void func_8007DD58(u32 *, void *);
extern void func_8007E998(u32 *, void *);
extern void func_8007F048(u32 *, void *);
extern void func_8007EB50(u32 *, void *);

int func_8007F1D4(u32 *arg)
{
    void *p;
    u32 *s0;
    u32 *s1;
    unsigned int v;

    p = D_800BD0B8 + 0x1020;
    s0 = arg;
    v = (s0[0] >> 4) & 7;
    s1 = s0;
    if (v < 5) {
        switch (v) {
        case 0:
            func_8007DC3C(s0, p);
            break;
        case 1:
            func_8007DD58(s0, p);
            break;
        case 2:
            func_8007E998(s0, p);
            break;
        case 3:
            func_8007F048(s0, p);
            break;
        case 4:
            func_8007EB50(s0, p);
            break;
        }
    }
    return (int)((char *)s0 + ((s1[0] & 0xF) << 2));
}
