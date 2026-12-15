#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern char *D_800BCE54;
extern char *D_80112E30;
extern void func_800A8680(void *, int);

void func_801092BC(void)
{
    unsigned char t;
    unsigned int *w;
    char *q, *b, *c;

    if (func_800DEE84(2) == 0) {
        t = *(unsigned char *)(D_80112E30 + 0x4003);
        if (t == 1) {
            D_80112DDC[1] = 4;
            func_800DEDF0(2, 0x200000);
            return;
        }
        if (t == 2) {
            func_800DEBB8(0, 1);
            D_80112DDC[0] = 0;
            D_80112DDC[1] = 0;
            func_80027538(*(int *)&D_80112E30);
        }
    } else {
        func_800A8680(*(void **)(D_800BCE54 + 0x10), 0x40);
        b = D_800BCE54;
        c = (char *)D_80112DC4;
        w = *(unsigned int **)(b + 0x10);
        *w = (*(unsigned int *)(*(char **)(c + 8) + 0xC) & 0xFFFFFF) | (*w & 0xFF000000);
        q = *(char **)(c + 8);
        *(unsigned int *)(q + 0xC) = (*(unsigned int *)(q + 0xC) & 0xFF000000) | ((unsigned int)(*(char **)(b + 0x10) + 0xFC) & 0xFFFFFF);
        func_801085F8(0);
        func_80108874(1);
    }
}
