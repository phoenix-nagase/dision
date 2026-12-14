/* z-ai/glm-5.3-flash, round 3 of 6: 6 word(s) differ */
#include "common.h"

extern struct { unsigned pad[10]; int f28; } D_800BCE54;
extern int D_800BCE5C;
extern void func_800793C4(int, int, int);
extern void func_80035740(int);

void func_80079924(void) {
    func_800793C4(D_800BCE54.f28, 0x2000, D_800BCE5C);
    func_80035740(0);
}
