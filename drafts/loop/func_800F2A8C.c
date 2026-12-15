/* z-ai/glm-5.3-flash, round 5 of 7: 8 word(s) differ */
#include "common.h"

extern char *D_80112DC4;
extern char D_8010B400[];
extern char *D_80112DC0;

void func_8002B428(void);
void func_800DEDF0(int, int);
int func_8002CBA4(int);

void func_800F2A8C(void)
{
    char *p;
    int v;
    int idx;

    idx = *(short *)(D_80112DC4 + 0x124);
    p = D_8010B400 + (idx << 3);
    v = func_8002CBA4(*(short *)(p + 2));
    if (v == 1 || v == 3) {
        func_8002B428();
        func_800DEDF0(0, 0x200000B);
        *(char *)(*(char **)((char *)D_80112DC0 + 0x5C) + 0x3D) = 0;
        *(unsigned short *)(D_80112DC4 + 0x86) =
            *(unsigned short *)(D_80112DC4 + 0x86) + 1;
    } else if (v == 2) {
        func_8002B428();
        func_800DEDF0(0, 0x200000B);
        *(char *)(*(char **)((char *)D_80112DC0 + 0x5C) + 0x3D) = 1;
        *(unsigned short *)(D_80112DC4 + 0x86) =
            *(unsigned short *)(D_80112DC4 + 0x86) + 1;
    }
}
