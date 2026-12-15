/* claude-opus-5-5, round 1 of 2: size differs: retail 132, built 128 (1 word(s) differ word by word) (retail has 8 byte(s) of padding */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBBF8;
extern volatile unsigned int *D_800BBBCC;
extern volatile unsigned int *D_800BBBD8;
extern char D_80025400[];

int func_800ACEA4(char *s)
{
    printf(D_80025400, s);
    *D_800BBBF8 = 0x80000000;
    *D_800BBBCC = 0;
    *D_800BBBD8 = 0;
    *D_800BBBD8;
    *D_800BBBF8 = 0x60000000;
    return 0;
}
