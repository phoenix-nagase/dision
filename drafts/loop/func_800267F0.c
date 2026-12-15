/* z-ai/glm-5.3-flash, round 1 of 4: 7 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int func_800267A8(int, char *);
extern char D_800B01D4[];

int func_800267F0(int arg)
{
    char *p;
    int i;

    p = D_800B01D4;
    i = 0;
    for (;;)
    {
        if (func_800267A8(arg, p + 1))
            return *(unsigned char *)p;
        i++;
        if (i >= 3)
            return 0;
        p += 4;
    }
}
