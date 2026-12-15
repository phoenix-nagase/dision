/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 152, built 156 (33 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800BCEC0[];
extern void func_800505DC(int a0, void *a1);

typedef struct { int w[4]; } S4;

void func_8004F4D8(int a0)
{
    unsigned char *s = (unsigned char *)&D_800BCEC0[(((a0 * 3) << 3) - a0) << 3];

    if (s[0x3E] == 0)
    {
        s[0x3E] = 1;
        *(S4 *)(s + 0x68) = *(S4 *)(s + 0x44);
        func_800505DC(a0, (char *)s + 0x68);
        s[0x61] = 0;
    }

    if (*(int *)s & 0x02000000)
        s[0x63] = 5;
    else
        s[0x63] = 0;
}
