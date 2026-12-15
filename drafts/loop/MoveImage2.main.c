/* claude-sonnet-5-5, round 1 of 4: size differs: retail 324, built 336 (28 word(s) differ word by word) */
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

extern char D_80122A4C[];
extern int D_80193068;
extern int D_80193064;
extern volatile unsigned int *D_8019303C;
extern volatile unsigned int *D_80193030;
typedef struct { int pad[6]; void (*f)(int *); } MI_Drv;
extern MI_Drv *D_80192F20;
extern int D_80192FC8[];
extern void func_80125D2C(char *, void *);
extern int func_80128308(void);
extern void func_80128904(void);
extern int DMACallback(int, void (*)(void));

int MoveImage2(RECT *rect, int x, int y)
{
    func_80125D2C(D_80122A4C, rect);
    D_80193064 = VSync(-1) + 240;
    D_80193068 = 0;
    while ((*D_8019303C & 0x01000000) || !(*D_80193030 & 0x04000000)) {
        if (func_80128308() != 0) return -1;
    }
    DMACallback(2, func_80128904);
    if (rect->w == 0) return -1;
    if (rect->h == 0) return -1;
    D_80192FC8[1] = (y << 16) | (x & 0xFFFF);
    D_80192FC8[0] = *(int *)rect;
    D_80192FC8[2] = *((int *)rect + 1);
    D_80192F20->f(D_80192FC8 - 2);
    return 0;
}
