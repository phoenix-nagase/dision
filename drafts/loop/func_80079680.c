/* z-ai/glm-5.3-flash, round 2 of 5: 6 word(s) differ */
#include "common.h"

extern int D_800BCE54;
extern int D_800BCE5C;
extern void func_800793C4(int, int, int);
extern void func_80035740(int);

void func_80079680(void) {
    func_800793C4(*(int *)((char *)&D_800BCE54 + 0x28), 0x200, *(int *)&D_800BCE5C);
    func_80035740(0);
}
