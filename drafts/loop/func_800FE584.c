/* claude-sonnet-5-5, round 2 of 5: 9 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern unsigned char *D_80112E1C;
extern void (*D_80111758[])(void);

void func_800FE584(void)
{
    unsigned char *p;
    char *s;

    D_80111758[*D_80112E1C]();
    p = D_80112E1C;
    switch (p[1]) {
    case 1:
        s = (char *)D_80112DC4;
        *(short *)(s + 0x84) = 2;
        *(short *)(s + 0x86) = 0;
        *(short *)(D_800BCE60 + 0x38C) = p[p[4] + (p[5] << 2) + 6];
        func_80027538(*(int *)(s + 0x28));
        break;
    case 2:
        *((char *)*(int * volatile *)&D_80112DC4 + 0x7C) = 0;
        *((char *)*(int * volatile *)&D_80112DC4 + 0x7D) = 0;
        func_80027538(*(int *)((char *)*(int * volatile *)&D_80112DC4 + 0x28));
        break;
    }
}
