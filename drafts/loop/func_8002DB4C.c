/* z-ai/glm-5.3-flash, round 6 of 7: 8 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char D_800C5A10[];
extern void func_8002DBE0(int);
extern int func_8002DD38(int);

int func_8002DB4C(int a0) {
    int c;

    if ((unsigned)(a0 - 0x2E) < 4) {
        func_8002DBE0(a0);
    }
    c = D_800C5A10[a0 * 20];
    if (c == 0xFF) {
        c = func_8002DD38(a0);
        if (c == 0xFF) return 0xFF;
    }
    ((int (*)(int, int))func_8002E514)(a0, c);
    return c;
}
