/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 20, built 16 (5 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern struct { int pad; unsigned char x; } D_800BD048[];

int func_80056B1C(void) {
    return D_800BD048[0].x == 0;
}
