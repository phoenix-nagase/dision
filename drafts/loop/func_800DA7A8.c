/* claude-sonnet-5-5, round 2 of 5: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern Unk800DD9DC *D_800DD9DC;

void func_800DA7A8(int a0)
{
    int off;
    char *p;

    off = a0 * 12;
    p = (char *)(off + (int)D_800DD9DC->f20);
    func_800DA714(a0, 2, *(short *)(p + 4), *(short *)(p + 6), (short)-*(unsigned short *)(p + 8));
}
