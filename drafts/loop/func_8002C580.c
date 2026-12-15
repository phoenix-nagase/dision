/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 104 (24 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern volatile int *D_800BCBBC;

int func_8002C580(int arg)
{
    if (arg != 0) {
        return D_800BCBBC[1] - D_800BCBBC[0];
    }
    while (D_800BCBBC[1] != D_800BCBBC[0]) {
        func_8002C4DC();
        VSync(0);
    }
    return 0;
}
