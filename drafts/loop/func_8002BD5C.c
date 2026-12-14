/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 44, built 48 (12 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BCBBC;
extern void func_800299D8(int, int);

void func_8002BD5C(void) {
    int pad[2];
    func_800299D8(*(int *)(D_800BCBBC + 0x164), *(int *)(D_800BCBBC + 0x160));
}
