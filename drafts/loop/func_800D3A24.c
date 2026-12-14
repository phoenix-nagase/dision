/* z-ai/glm-5.3-flash, round 2 of 5: 3 word(s) differ */
#include "common.h"
#include "ovl1/structs.h"

extern char *volatile D_800DD9D0;
extern void *func_800DA828(int);
extern void func_800DA9A8(int, void *);
extern char *func_8002B528(void);

void func_800D3A24(void)
{
    char *q;

    func_800DA9A8(4, func_800DA828(0x400036));
    q = D_800DD9D0;
    q[0xD3] = 0;
    q = func_8002B528();
    if (q == (char *)3)
    {
        q = D_800DD9D0;
        *(unsigned short *)(q + 0x4E) = *(unsigned short *)(q + 0x4E) + 1;
    }
}
