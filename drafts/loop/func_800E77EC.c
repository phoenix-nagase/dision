/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 180, built 176 (33 word(s) differ word by word) */
#include "common.h"

extern int func_800DEE84(int);
extern int func_800E267C(int);
extern void func_800DEE08(int, int, int, int);
extern char *D_80112DC0;
extern char *volatile D_80112DF8;

void func_800E77EC(void) {
    int r;
    int t;
    char *p;

    r = func_800DEE84(5);
    t = func_800E267C(0);
    if (t == 0 || func_800E267C(1) == 0) {
        p = D_80112DC0;
        *(char *)(*(int *)(p + 0x5C) + 1) = 0x2F;
    } else if (r == 0) {
        func_800DEE08(5, 0, 0, 0);
        *(char *)D_80112DF8 = 2;
        ((char *)D_80112DF8)[1] = 0;
    } else if (r != 3) {
        func_800DEE08(5, 3, -1, -1);
    }
}
