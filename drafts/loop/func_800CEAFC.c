/* z-ai/glm-5.3-flash, round 4 of 7: 9 word(s) differ */
#include "common.h"

extern int func_80027410();
extern int func_8002C63C();
extern void func_8002C82C();
extern int *D_80112DDC;
extern char *D_800BCE50;
extern char *D_800BCE60;
extern char *D_80112DC4;
extern char D_8009B904[];

void func_800CEAFC(void) {
    int t;

    D_80112DDC = (int *)func_80027410(0x144);
    *(int *)(D_800BCE50 + 0x60) = 0x73;
    t = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, t, D_8009B904);
    (*(unsigned short *)(D_80112DC4 + 0x1C6))++;
}
