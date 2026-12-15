/* claude-sonnet-5-5, round 1 of 4: 46 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

typedef struct {
    char pad[0x14];
    short *p;
} A_800ED398;

extern A_800ED398 *D_80112DB0;

void func_800ED398(void)
{
    A_800ED398 *a;
    short *s;
    unsigned short *q;

    a = D_80112DB0;
    s = a->p;
    a->p = s + 8;
    q = (unsigned short *)((char *)a + s[0] * 32 + 0x1450);
    q[0] = 4;
    q[1] = s[1];
    q[2] = s[2];
    q[7] = q[11];
    q[4] = q[8];
    q[5] = q[9];
    q[6] = q[10];
    q[10] = 1;
    q[11] = 2;
    q[8] = q[4] + (short)q[6] / 2;
    q[9] = q[5] + (short)q[7] / 2 - 1;
    q[3] = s[3];
}
