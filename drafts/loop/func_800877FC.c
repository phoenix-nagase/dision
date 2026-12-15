/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"

extern char D_800BCF90[];
extern void func_8008775C(void);
extern void func_8008762C(char *, char *, char *);
extern char *func_8007FDB4(char *, int, int);

void func_800877FC(char *a0, char *a1, char *a2)
{
    char *p;
    int r;
    int t;

    func_8008775C();
    func_8008762C(a0, a1, a2);
    p = func_8007FDB4(D_800BCF90 + 0x33C0, 1, 6);
    if (p != 0) {
        r = rand();
        *(short *)(p + 2) = (r & 3) + 10;
        *(short *)(p + 0x14) = 1;
        t = (r & 0x7F) + 0x258;
        *(short *)(p + 0) = 0;
        *(int *)(p + 4) = (int)a0;
        *(int *)(p + 8) = (int)a1;
        *(int *)(p + 0xC) = (int)a2;
        *(short *)(p + 0x16) = t;
        *(short *)(p + 0x10) = r;
        *(short *)(p + 0x12) = rand();
    }
}
