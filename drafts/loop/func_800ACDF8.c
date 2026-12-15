/* claude-opus-5-5, round 1 of 2: size differs: retail 148, built 160 (3 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBBD8;   /* mdec_dma1_chcr_reg */
extern char D_800253F0[];
extern void func_800ACEA4(char *);

int func_800ACDF8(void)
{
    volatile int cnt = 0x100000;

    while (*D_800BBBD8 & 0x1000000) {
        cnt = cnt - 1;
        if (cnt == -1) {
            func_800ACEA4(D_800253F0);
            return -1;
        }
    }
    return 0;
}
