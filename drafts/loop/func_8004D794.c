/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 108, built 96 (27 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

typedef struct { int a, b, c, d; char e[8]; } S_8004D794;
extern void *D_800BCEF8;
void func_80072780(S_8004D794 *);

void func_8004D794(void)
{
    S_8004D794 s;
    char *p = *(char **)D_800BCEF8;

    s = *(S_8004D794 *)(p + 4);
    func_80072780(&s);
}
