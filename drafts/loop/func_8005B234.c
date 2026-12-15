/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 212, built 216 (49 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80027538(int);
extern void func_800323F8(int);
extern void func_8002CC44(int, int, int);
extern void func_80037E50(void);
extern int *D_800BCE54;
extern int *D_800BD050;
extern int D_800BCDA0[];
extern char D_800BCDB4[];
extern char D_800BCDBC[];

void func_8005B234(void)
{
    RECT rect;
    int a0;

    a0 = 0;
    func_8002C6A8(0, 0);
    func_80027538(D_800BCE54[0x2B8 / 4]);
    func_800323F8(D_800BCE54[0x2B8 / 4]);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage((RECT *)&D_800BCDB4, *(u_long **)((char *)D_800BD050 + 0x58));
    LoadImage((RECT *)&D_800BCDBC, *(u_long **)((char *)D_800BD050 + 0x5C));
    if (D_800BCDA0[1] != 0)
    {
        func_8002CC44(0xFF, 0, 0);
    }
    func_80037E50();
}
