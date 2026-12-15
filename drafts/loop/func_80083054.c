/* z-ai/glm-5.3-flash, round 2 of 5: 20 word(s) differ */
#include "common.h"

extern void *func_80082FF0(int);

typedef struct { int v[3]; } S_80083054;

void func_80083054(int *a, int *b, short c, short d)
{
    void *p = func_80082FF0((int)a);

    if (p != 0) {
        *(short *)p = c;
        *(short *)((char *)p + 2) = d;
        *(S_80083054 *)((char *)p + 4) = *(S_80083054 *)a;
        *(S_80083054 *)((char *)p + 16) = *(S_80083054 *)b;
    }
}
