/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 68, built 72 (18 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BCE50;
extern void *D_800BCE54;

void func_800798A8(void)
{
    short x;
    short y;
    int arg;
    char *p = (char *)D_800BCE54;
    char *q = (char *)D_800BCE50;

    x = *(short *)(p + 0x250);
    y = *(short *)(p + 0x252);
    arg = *(int *)(q + 0xC) + 4;
    func_80077880(*(void **)(p + 0x28), 0x128, x, y, arg);
}
