#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int rand(void);
extern int D_800CBF58;   /* rand_seed */
void srand(unsigned int value);

/* HASM: data in the code, not a function */

int rand(void)
{
    D_800CBF58 = D_800CBF58 * 0x41C64E6D + 0x3039;
    return ((unsigned int)D_800CBF58 >> 16) & 0x7FFF;
}

void srand(unsigned int value) {
    D_800CBF58 = value;
}
