/* claude-sonnet-5-5, round 1 of 4: size differs: retail 72, built 80 (20 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    unsigned char *f10;
} S6D0;

extern S6D0 *D_800BCBB4;

void func_8002B6D0(void)
{
    unsigned char *dst;
    int step;
    int i;
    S6D0 *p;

    p = D_800BCBB4;
    dst = p->f10;
    step = p->fC;
    i = p->f0;
    if (step > 0) {
        step = i * 4;
        i = 0;
        do {
            *dst = 0;
            i++;
            dst += step;
        } while (i < D_800BCBB4->fC);
    }
}
