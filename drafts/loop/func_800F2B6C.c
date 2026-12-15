/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 200, built 196 (23 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern int func_8002B46C(void);

void func_800F2B6C(void) {
    int a;
    a = func_8002B528();
    if (a == 3) {
        (*(unsigned short *)((int)*(int * volatile *)&D_80112DC4 + 0x86))++;
    }
    if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        if (a != 1) {
            a = func_8002B46C();
            if (a == 1) {
                *(char *)((int)*(int * volatile *)&D_80112DC4 + 0x7D) = a;
                *(short *)((int)*(int * volatile *)&D_80112DC4 + 0x86) = 0;
            } else {
                *(char *)((int)*(int * volatile *)&D_80112DC4 + 0x7D) = 5;
                *(short *)((int)*(int * volatile *)&D_80112DC4 + 0x86) = 3;
            }
        }
    }
}
