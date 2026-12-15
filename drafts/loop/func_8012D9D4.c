/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 8 word(s) differ */
#include "common.h"

extern volatile int D_8019470C;
extern void (*D_80194700)(void);

void func_8012D9D4(void)
{
    if (D_8019470C == 0) {
        D_8019470C = 1;
    } else {
        D_8019470C = 0;
        D_80194700();
    }
}
