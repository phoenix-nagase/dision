/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 132, built 144 (26 word(s) differ word by word) */
#include "common.h"

extern void *D_80112DC4;
extern void *D_800BCE50;
extern void *D_800BCE60;
extern char D_8009B904[];

void func_800CE4D0(void) {
    char *s;
    char *t;
    int r;

    func_80027538(**(int **)((char *)D_80112DC4 + 0x24));
    s = (char *)D_800BCE50;
    *(int *)(s + 0x60) = 0x73;
    r = func_80027410(func_8002C63C(s + 0x60, 1, 0x73), 1);
    t = (char *)D_800BCE60;
    *(int *)(t + 0x44) = 1;
    func_8002C82C(s + 0x60, 1, r, D_8009B904);
}
