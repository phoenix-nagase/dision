/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 128, built 132 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *D_800B0390[];
extern void *D_800BCBBC;

int func_8002C45C(void *a0) {
    int r;
    void (*fn)(int);

    r = ((int (*)(void))D_800B0390[*(unsigned char *)a0])();
    if (r != 0) {
        fn = *(void (**)(int))((char *)a0 + 0x10);
        if (fn != 0) {
            fn(*(int *)((char *)D_800BCBBC + 0x16C));
        }
    }
    return r;
}
