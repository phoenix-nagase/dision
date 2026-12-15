/* z-ai/glm-5.3-flash, round 2 of 5: 29 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char D_800C5A10[];
extern int func_8002DCF8(int);
extern int func_8002DD38(int);

int func_8002DBE0(int a0)
{
    int s0;

    s0 = D_800C5A10[a0 * 5];
    if (s0 == 0xFF) {
        s0 = func_8002DCF8(a0);
        if (s0 == 0xFF) {
            s0 = func_8002DD38(a0);
            if (s0 == 0xFF) {
                return 0xFF;
            }
        }
    }
    ((int (*)(int, int))func_8002E514)(a0, s0);
    return s0;
}
