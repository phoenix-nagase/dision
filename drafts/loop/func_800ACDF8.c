/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 148, built 144 (29 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBBD8;
extern char D_800253F0[];
extern void func_800ACEA4(char *);

int func_800ACDF8(void)
{
    volatile int timeout = 0x100000;

    if ((*D_800BBBD8 & 0x1000000) == 0)
        return 0;

    while (1) {
        timeout = timeout - 1;
        if (timeout == -1) {
            func_800ACEA4(D_800253F0);
            return -1;
        }
        if ((*D_800BBBD8 & 0x1000000) == 0)
            return 0;
    }
}
