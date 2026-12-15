/* claude-opus-5-5, round 1 of 2: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

extern int *D_800BCBA8;

int func_8002B528(void)
{
    int *p = D_800BCBA8;
    int v = p[0];
    int ret;

    if (v == 2) {
        ret = 2;
        if (p[1] != v)
            return 1;
    } else if (v == 3) {
        ret = 3;
        if (p[1] != 0)
            ret = 1;
    } else {
        return v == 4;
    }
    return ret;
}
