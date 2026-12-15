/* z-ai/glm-5.3-flash, round 3 of 6: 10 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char *D_80112E1C;
extern void (*D_80111758[])(void);

void func_800FE584(void)
{
    unsigned char *p;
    int *s;
    char *q;

    D_80111758[*D_80112E1C]();
    p = D_80112E1C;
    switch (p[1]) {
    case 1:
        s = *(int * volatile *)&D_80112DC4;
        q = D_800BCE60;
        *(short *)((char *)s + 0x84) = 2;
        *(short *)((char *)s + 0x86) = 0;
        *(short *)(q + 0x38C) = p[(p[5] << 2) + p[4] + 6];
        func_80027538(*(int *)((char *)s + 0x28));
        break;
    case 2:
        *(char *)((char *)*(int * volatile *)&D_80112DC4 + 0x7C) = 0;
        *(char *)((char *)*(int * volatile *)&D_80112DC4 + 0x7D) = 0;
        func_80027538(*(int *)((char *)*(int * volatile *)&D_80112DC4 + 0x28));
        break;
    }
}
