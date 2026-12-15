/* z-ai/glm-5.3-flash, round 4 of 7: 26 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD0B8;
extern int *func_80027410(int);
extern void func_80027584(int *);

void func_8007DB30(void) {
    int *p, *q, *r, i, v;

    p = func_80027410(0x2054);
    D_800BD0B8 = p;
    p[0] = 0;
    p[0x406] = 0;
    p[0x5D3] = -1;
    func_80027584(p - 0x2000);
    p = D_800BD0B8;
    q = p + 0x1F8;
    v = p[0x814];
    p[1] = (int)p;
    r = (int *)((char *)p + (v & ~3)) - 0x10;
    p[2] = (int)r;
    p[4] = *(volatile int *)&p[1];
    p[3] = *(volatile int *)&p[1];
    for (i = 0x3F; i >= 0; i--) {
        q[6] = 0;
        q -= 8;
    }
}
