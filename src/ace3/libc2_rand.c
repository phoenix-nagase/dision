#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int rand(void);
extern unsigned int gameRandSeed;
void srand(unsigned int value);

int rand(void)
{
    gameRandSeed = gameRandSeed * 0x41C64E6D + 0x3039;
    return (gameRandSeed >> 16) & 0x7FFF;
}

void srand(unsigned int value) {
    gameRandSeed = value;
}
