extern char D_80112DF0[];#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern char D_80112DE0[];
extern char D_800CCDDC[];
extern int func_800AE8F8(char *, char *, ...);
char *func_800E43B4(int idx)
{
    int t;
    int i;
    int h;
    int m;
    char *f;

    t = *(int *)(*(int *)((char *)*(int *)&D_80112DF0 + ((idx & 0xFF) << 2) + 0x2FC) + 0x114);
    if (t > 0x66FF2FF)
        t = 0x66FF2FF;
    if (t < 0)
        t = 0;
    f = D_800CCDDC;
    h = t / 108000;
    m = t / 1800;
    func_800AE8F8(D_80112DE0, f, h, m - h * 60, t / 30 - m * 60);
    for (i = 0; i < 12; i++) {
        if (D_80112DE0[i] == ' ')
            D_80112DE0[i] = '0';
    }
    return D_80112DE0;
}
