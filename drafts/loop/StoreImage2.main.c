/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 236, built 240 (1 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern char D_80122A40[];
extern int D_80193064;
extern int D_80193068;
extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_80193030;
extern char *D_80192F20;
extern void func_80125D2C(char *, void *);
extern int func_80128308(void);
extern void DMACallback(int, void (*)(void));
extern void func_80128904(void);

int StoreImage2(void *a0, void *a1)
{
    func_80125D2C(D_80122A40, a0);
    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;

    while ((*D_8019303C & 0x01000000) || !(*D_80193030 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }

    DMACallback(2, func_80128904);
    ((void (*)(void *, void *))*(void **)(D_80192F20 + 0x1C))(a0, a1);
    return 0;
}
