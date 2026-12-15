/* claude-opus-5-5, round 2 of 2: 1 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

void func_800ECD4C(int a0, int a1)
{
    int *base = *(int **)a0;
    int **out = (int **)a1;
    int n = base[0];
    int i;

    for (i = 0; i < n; i++) {
        out[i] = base + base[i + 1] / 4;
    }
}
