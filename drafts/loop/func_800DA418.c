/* z-ai/glm-5.3-flash, round 3 of 6: 12 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern unsigned char * volatile D_800DDA68;

void func_800DA418(s32 arg0)
{
    unsigned char *p;
    int i;

    func_80027410(0xC);
    p = (unsigned char *)func_80027338((char *)arg0);
    D_800DDA68 = p;
    *(s32 *)(D_800DDA68 + 8) = (s32)p;
    for (i = 0; i < 8; i++)
        D_800DDA68[i] = 0;
    func_800DA484(0);
}
