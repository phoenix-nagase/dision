/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 188, built 192 (47 word(s) differ word by word) */
#include "common.h"

extern char D_800BCE50[];
extern char D_800BCE60[];
extern short D_80111688[];
extern char D_80112DC4[];
extern char D_8009B904[];

extern int func_8002C63C(char *, int);
extern void func_80027410(int);
extern void func_8002C82C(char *, int, int, char *);

int func_800FB6E8(void)
{
    short idx;
    int ret;
    char *p;
    char *q;
    char *r;

    idx = *(short *)(*(int *)D_800BCE60 + 0x38C);
    ret = D_80111688[idx];
    p = D_800BCE50;
    *(short *)(p + 0x60) = ret;
    ret = func_8002C63C(p + 0x60, 1);
    r = D_80112DC4;
    q = *(char **)r;
    *(int *)(q + 0x1C8) += ret;
    func_80027410(ret);
    *(int *)(q + 0x1D0) = ret;
    *(int *)(q + 0x1CC) = 0;
    *(int *)(*(int *)D_800BCE60 + 0x44) = 1;
    func_8002C82C(p + 0x60, 1, ret, D_8009B904);
    return 1;
}
