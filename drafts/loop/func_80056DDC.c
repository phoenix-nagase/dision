/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 176, built 180 (40 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BD048;
extern char D_80024370[];

int func_80056DDC(int arg)
{
    volatile int n;
    char *p;
    int flag;

    if (arg)
    {
        if (func_800572C8(D_800BD048))
            return 1;
        return 0;
    }

    p = D_80024370;
    flag = 1;
    n = 0x78;
    do
    {
        if (func_800572C8(D_800BD048))
            return 1;
        func_8002C4DC();
        VSync(0);
        n = n - 1;
    } while (n >= 0);

    printf(p);
    *(char *)(D_800BD048 + 4) = flag;
    return 1;
}
