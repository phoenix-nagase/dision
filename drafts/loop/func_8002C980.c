/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 172, built 176 (41 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBBC;

int func_8002C980(int *out1, short *out2)
{
    int *p;
    int *r;

    p = D_800BCBBC;
    if (p[0] < p[1]) {
        if (p[0x52] == 0) {
            r = (int *)func_8002B5B0();
            if (r != 0) {
                if (*(unsigned short *)r != 0) {
                    if (out1 != 0) {
                        *out1 = r[1];
                    }
                    if (out2 != 0) {
                        *out2 = *(short *)(r + 1);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}
