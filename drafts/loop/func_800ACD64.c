/* claude-opus-5-5, round 1 of 2: size differs: retail 148, built 160 (3 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_800BBBF8;
extern char D_800253E0[];
extern int func_800ACEA4(char *);

int func_800ACD64(void)
{
    volatile int cnt = 0x100000;

    while (*D_800BBBF8 & 0x20000000) {
        if (--cnt == -1) {
            func_800ACEA4(D_800253E0);
            return -1;
        }
    }
    return 0;
}
