/* z-ai/glm-5.3-flash, round 5 of 7: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800BCBA8;

void func_8002B034(int a0)
{
    int *v = (int *)D_800BCBA8;

    v[8] = a0;
    v[0] = 0;
    v[1] = 0;
    v[3] = 0;
    v[2] = 0;
    func_800299D8(0xFF, 0);
    while (!func_8002AE0C())
        VSync(0);
}
