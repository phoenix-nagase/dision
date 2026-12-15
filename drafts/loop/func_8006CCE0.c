/* claude-opus-5-5, round 2 of 2: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { short a, b, c, d; } S8006CCE0_A;
typedef struct { short a, b, c, d, e, f; int g; } S8006CCE0_B;

S8006CCE0_A *D_800BD088;
void *D_800BD08C;
S8006CCE0_B *D_800BD090;
Unk800BD094 *D_800BD094;
void *D_800BD098;
extern void *D_800BD0A0[];

void func_8006CCE0(void)
{
    S8006CCE0_A *p;
    S8006CCE0_B *q;

    p = func_80027410(8);
    D_800BD088 = p;
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;

    q = func_80027410(0x10);
    D_800BD090 = q;
    q->a = 0;
    q->b = 0;
    q->c = 0;
    q->d = 0;
    q->e = 0;
    q->f = 0;
    q->g = 0;

    D_800BD08C = func_80027410(0x10);
    D_800BD094 = func_80027410(0x70);
    D_800BD098 = func_80027410(0x3C);
    D_800BD0A0[0] = func_80027410(0x38);
}
