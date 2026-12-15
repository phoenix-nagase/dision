/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 84, built 92 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BCDA0;
extern void *D_800BD054;
extern void func_8002C928(int, int, int, int, void (*)());
extern void func_80058854();

void func_80058800()
{
    int a3;

    a3 = 0x2000;
    if (*(int *)((char *)D_800BCDA0 + 4) != 0)
        a3 = 0x3000;

    func_8002C928(*(int *)((char *)D_800BD054 + 0xCC),
                  *(int *)((char *)D_800BD054 + 0xD4),
                  *(int *)((char *)D_800BD054 + 0xD0),
                  a3, func_80058854);
}
