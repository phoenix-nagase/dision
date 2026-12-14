/* z-ai/glm-5.3-flash, round 1 of 4: 13 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int func_800D7D08(int);
extern int func_800D7C88(int);
extern int func_800D7CE4(int, int, int);
extern int func_800DA8BC(int);
extern int func_800D7C60(int, int, int);
extern int func_800D7C40(int, int);
extern int func_800D8AA0(void *);

extern int *D_800DD9D0;

void func_800DC5EC(void)
{
    int *p;
    int i;

    p = *(int **)((char *)D_800DD9D0 + 0x64 + (*(unsigned char *)((char *)D_800DD9D0 + 0x5C) << 2));
    func_800D7D08(3);
    func_800D7C88(2);
    func_800D7CE4(1, 0x1E, 0x28);
    func_800D7C60(func_800DA8BC(0xF), 0x80, 0x80);
    for (i = 0; i < 0x32; i++)
    {
        func_800D7C40(p[0], p[1]);
        func_800D8AA0(p + 2);
        p += 2;
    }
}
