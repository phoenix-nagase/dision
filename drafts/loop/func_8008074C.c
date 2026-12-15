/* z-ai/glm-5.3-flash, round 3 of 6: 8 word(s) differ */
#include "common.h"

extern char *func_80080534(int a, int b);
extern void func_8007ED9C(int a, int b, int c);

void func_8008074C(int a, int b, char c)
{
    func_8007ED9C(0, a, b);
    *(char *)(func_80080534(a, b) + 2) = c;
}
