/* z-ai/glm-5.3-flash, round 3 of 6: 3 word(s) differ */
#include "common.h"

extern int *D_800BCE60;
extern void *D_80112DC4;
extern char *D_80112DF8;

void func_800E8EF0(void) {
    int *base;

    func_800DEDF0(1, 0xC01);
    base = *(int * volatile *)&D_800BCE60;
    if (*(int *)(base + 0x4B) & 0x10) {
        if (!(*(int *)(base + 0x4A) & 0x2F)) {
            (*(char * volatile *)&D_80112DF8)[0] = func_800E69A8(*(int *)((char *)D_80112DC4 + 0xE0));
            (*(char * volatile *)&D_80112DF8)[1] = 0;
            func_8002DB4C(0x3C);
        }
    }
    base = *(int * volatile *)&D_800BCE60;
    if (*(int *)(base + 0x4B) & 0x20) {
        if (!(*(int *)(base + 0x4A) & 0x5F)) {
            (*(char * volatile *)&D_80112DF8)[0] = 0;
            func_8002DB4C(0x3B);
        }
    }
}
