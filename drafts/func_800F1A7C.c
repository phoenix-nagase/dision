#include "common.h"
#include "ovl2/structs.h"
extern short *D_80112DB0;
extern char *D_80112DC4;
typedef struct { char c[8]; } B8;
extern B8 D_800CCF70;
extern void func_800EE9E4();
extern int func_800DEE84(int);
extern void func_8002DF40(unsigned, int, int);
extern void func_800A8318(void *, int, int, int);

void func_800F1A7C(void)
{
    B8 buf;
    char *p;
    int *q;
    func_800EE9E4();
    if (func_800DEE84(1) == 2) {
        p = D_80112DC4;
        *(short *)(p + 0x86) = 9;
        q = (int *)((char *)D_80112DB0 + 0x10);
        *(int *)(p + 0x1A4) = 0;
        *q = -1;
        func_8002DF40(*(int *)(p + 0x130), 0x32, 0x1E);
        func_8002DF40(*(int *)(D_80112DC4 + 0x134), 0x32, 0x1E);
        func_8002DF40(*(int *)(D_80112DC4 + 0x138), 0x32, 0x1E);
        func_8002DF40(*(int *)(D_80112DC4 + 0x13C), 0x32, 0x1E);
        func_8002DF40(*(int *)(D_80112DC4 + 0x140), 0x32, 0x1E);
    } else {
        *(int *)(D_80112DC4 + 0x1A4) += 1;
        buf = D_800CCF70;
        func_800A8318(&buf, 0, 0, 0);
    }
}
