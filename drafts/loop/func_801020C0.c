/* claude-opus-5-5, round 2 of 2: 9 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern char *D_80112DAC;

void func_801020C0(void)
{
    D_80112DAC = (char *)func_80027410(0xA7C);
    *(int *)(D_80112DAC + 0x9C4) = -1;
}
