/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 64, built 68 (10 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void func_8002ABE0(int arg);
extern char D_800BCBBC[];

int func_8002C41C(void *arg) {
    func_8002ABE0(*(int *)((int *)arg + 1));
    *(int *)(*(int *)D_800BCBBC + 0x178) = *(int *)((int *)arg + 1);
    return 1;
}
