/* z-ai/glm-5.3-flash, round 2 of 5: 1 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8002B504(int);
extern int *func_8002995C(int);

int func_8002CB58(int arg0)
{
    int r;

    if ((unsigned)(func_8002B504(arg0) - 1) < 3) {
        r = *func_8002995C(arg0) < 0;
    } else {
        r = 0;
    }
    return r;
}
