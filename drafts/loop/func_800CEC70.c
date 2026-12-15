/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 152, built 164 (39 word(s) differ word by word) */
#include "common.h"

extern int D_80112DDC;
extern char *D_800BCE50;
extern char *D_800BCE60;
extern char *D_80112DC4;
extern char D_8009B904[];
extern int func_80027410(int, int);
extern int func_8002C63C(char *, int, int);
extern int func_8002C82C(char *, int, int, char *);

void func_800CEC70(void)
{
    char *p;
    int v;

    D_80112DDC = func_80027410(0x144, 1);
    p = D_800BCE50;
    *(int *)(p + 0x60) = 0x7D;
    v = func_80027410(func_8002C63C(p + 0x60, 1, 0x7D), 1);
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(p + 0x60, 1, v, D_8009B904);
    (*(unsigned short *)(D_80112DC4 + 0x1C6))++;
}
