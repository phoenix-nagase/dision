/* z-ai/glm-5.3-flash, round 2 of 5: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

void func_80091654(unsigned short *arg)
{
    int a3;
    int mask;
    int a2;
    int v1;

    a3 = arg[0];
    if (a3 != 0) {
        mask = 1;
        a2 = arg[1];
        v1 = a3;
        do {
            if (v1 & 1) {
                if (a2 & mask) {
                    a2 &= ~mask;
                } else {
                    a3 &= ~mask;
                }
            }
            v1 >>= 1;
            mask <<= 1;
        } while (v1 != 0);
        arg[0] = a3;
        arg[1] = a2;
    }
}
