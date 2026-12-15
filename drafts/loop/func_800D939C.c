/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

void func_800D939C(void *arg0, int arg1, int arg2)
{
    int ret;

    ret = func_800D9294(arg0, arg1, arg2);
    ((u16 *)arg0)[1]++;
    ((u16 *)arg0)[5]++;
    ((u16 *)arg0)[3]++;
    func_800D9294(arg0, ret, arg2);
}
