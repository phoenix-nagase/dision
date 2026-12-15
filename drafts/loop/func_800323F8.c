/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 180, built 176 (38 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_80027410(int);
extern void func_8007DB30(void);
extern int * volatile D_800BCE54;
extern int **D_800BCE5C;

void func_800323F8(void)
{
    int **p;
    int *q;
    int v;
    int i;

    for (i = 0; i < 2; i++) {
        v = func_80027410(0x4000);
        p = (int **)D_800BCE54;
        p[i][6] = v;
        p = (int **)D_800BCE54;
        p[i][8] = v;
    }

    p = D_800BCE5C;
    for (i = 0; i < 0x40; i++, p++) {
        q = *p;
        v = *q;
        if (!(~v & 0x4000))
            *q = v | 0x2000;
    }

    func_8007DB30();
}
