/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 25 word(s) differ */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern char D_80122D48[];
extern int printf(const char *, ...);
extern int func_801294E8(void);
extern void func_80129524(void);
extern void func_8012954C(void);
extern void func_80129574(void);
extern void (*D_801931B0)(void);
extern void (*D_801931B4)(void);
extern void (*D_80193118)(void);
extern void (*D_8019311C)(void);

int CdInit(void)
{
    int i = 4;

top:
    if (func_801294E8() == 1) {
        D_801931B0 = func_80129524;
        D_801931B4 = func_8012954C;
        D_80193118 = func_80129574;
        D_8019311C = 0;
        return 1;
    }
    i--;
    if (i != -1)
        goto top;

    printf(D_80122D48);
    return 0;
}
