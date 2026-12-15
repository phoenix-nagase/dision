/* claude-sonnet-5-5, round 3 of 6: size differs: retail 320, built 336 (57 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

char *D_800BCE50;
char *D_800BCBE0;
int *D_800BCE48;
extern short D_800B0B08[];
extern unsigned char D_800B0C64[];
extern void func_8002DAF4();
extern void func_80036130();
extern int func_8002C63C();
extern void func_8002C82C();
extern void func_800357B4();
extern void func_800357C0();

int func_800358F8(void)
{
    int s0;
    int s1;
    char *p;
    int one;
    void *v;

    func_8002C6A8(0, 0);
    func_8002DAF4();
    if (*((unsigned char *)D_800BCE60 + 0x3A5) != 0) {
        func_80036130();
    }
    *((char *)D_800BCE60 + 0x957) = 0;
    s0 = *(short *)((char *)D_800BCE60 + 0x38C);
    *(short *)((char *)D_800BCE60 + 0x958) = 0;
    *(short *)((char *)D_800BCE60 + 0x3AC) = 0;
    one = 1;
    p = D_800BCE50;
    *(int *)(p + 0x60) = *(short *)((char *)D_800B0B08 + (s0 << one));
    v = func_80027410(func_8002C63C(p + 0x60));
    s1 = 1;
    func_8002C82C(D_800BCE50 + 0x60, one, v, func_800357B4);
    *(int *)(D_800BCBE0 + 8) = s1;
    {
        int *e = D_800BCE48;
        e[1] = 0;
        e[5] = 0;
        e[0] |= 1;
    }
    *(short *)D_800BCBE0 = 0;
    *(char *)(D_800BCBE0 + 4) = D_800B0C64[s0];
    if (*((unsigned char *)D_800BCE60 + 0x3A5) != 0) {
        *(char *)(D_800BCBE0 + 4) = s1;
    }
    *(char *)(D_800BCBE0 + 6) = 0;
    *(short *)(D_800BCBE0 + 2) = 0;
    func_800357C0();
    return 0x4000000;
}
