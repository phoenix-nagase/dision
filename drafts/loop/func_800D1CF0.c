/* z-ai/glm-5.3-flash, round 2 of 5: 18 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern int func_800D3D90(int);
extern int func_800DA77C(int, char *);
extern void func_800DA828(int);
extern void func_800DA838(int, int, int, int);
extern void func_800DA9A8(int, int);
extern void func_800DA49C(int);
extern char *D_800DD9D0;

void func_800D1CF0(void)
{
    char *p;
    int a;
    int b;

    func_800D3D90(0);
    a = func_800D3D90(1);
    p = *(char * volatile *)&D_800DD9D0;
    *(unsigned short *)(p + 0x4E) = *(unsigned short *)(p + 0x4E) + 1;
    b = func_800DA77C(8, p);
    func_800DA828(0x13E);
    func_800DA838(4, 1, 0, 0x3C);
    func_800DA9A8(1, 3);
    func_800DA9A8(4, 2);
    func_800DA49C(4);
    *( *(char * volatile *)&D_800DD9D0 + 0xD1) = 0;
    if (a == 5)
    {
        if (b != 5)
        {
            p = *(char * volatile *)&D_800DD9D0;
            *(p + 0x5A) = 0;
        }
    }
    else
    {
        if (b == 5)
        {
            p = *(char * volatile *)&D_800DD9D0;
            *(p + 0x5A) = 1;
        }
    }
}
