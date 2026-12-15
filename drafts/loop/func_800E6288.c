/* z-ai/glm-5.3-flash, round 3 of 6: 4 word(s) differ */
#include "common.h"

extern int *D_800BCE60;
extern int *D_80112DC4;
extern int * volatile D_80112DC0; /* read again in each arm */
void func_800DEDF0(int, int);
void func_800FF19C(int);
void func_80100994(void);
void func_8002DB4C(int);

void func_800E6288(void) {
    *(short *)((char *)D_800BCE60 + 0x954) = 1;
    func_800DEDF0(0, 0x1004001);
    *(short *)((char *)D_80112DC4 + 0x86) = 1;
    func_800FF19C(3);
    func_80100994();
    func_8002DB4C(0x68);
    if (*(int *)((char *)D_800BCE60 + 0x96C) & 0x10) {
        *(char *)((char *)*D_80112DC0 + 0x5C) = 0;
    } else {
        *(char *)((char *)*D_80112DC0 + 0x5C) = 1;
    }
}
