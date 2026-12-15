/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 140, built 160 (33 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *func_80027410(int size);
extern void *D_800BD088;
extern void *D_800BD090;
extern void *D_800BD08C;
extern Unk800BD094 *D_800BD094;
extern void *D_800BD098;
extern void *D_800BD0A0;

void func_8006CCE0(void)
{
    short *p;

    p = func_80027410(8);
    D_800BD088 = p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;

    p = func_80027410(0x10);
    D_800BD090 = p;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;

    D_800BD08C = func_80027410(0x10);
    D_800BD094 = func_80027410(0x70);
    D_800BD098 = func_80027410(0x3C);
    D_800BD0A0 = func_80027410(0x38);
}
