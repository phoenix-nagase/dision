/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 196, built 192 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_80010030[];
extern char D_80010048[];
extern int printf(const char *, ...);
extern int OpenTIM(u_long *);
extern int LoadImage(RECT *, u_long *);

void func_8002722C(u_long *timPtrs, int count)
{
    u_long tim[9];
    u_long *p;
    int i;

    p = timPtrs;
    for (i = 0; i < count; i++)
    {
        if (OpenTIM(p) != 0)
        {
            printf(D_80010030, *p);
        }
        if (ReadTIM((TIM_IMAGE *)tim) == 0)
        {
            printf(D_80010048, *p);
        }
        if (tim[4] != 0)
        {
            LoadImage((RECT *)tim[3], (u_long *)tim[4]);
        }
        if (tim[2] != 0)
        {
            LoadImage((RECT *)tim[1], (u_long *)tim[2]);
        }
        p++;
    }
}
