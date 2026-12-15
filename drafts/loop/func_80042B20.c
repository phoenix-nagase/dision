/* z-ai/glm-5.3-flash, round 4 of 7: 20 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_800B1FC4[];
extern int D_800BCEA8;

void func_80042B20(int arg) {
    char *p;
    int v;

    p = D_800B1FC4 + (D_800BCEA8 << 2);
    func_80042BF4(arg);
    v = func_8006CB30() & 0x240;
    if (v == 0) {
        v = *(unsigned char *)p;
        if ((unsigned char)v < 2) {
            func_80042D98(arg);
        } else if ((unsigned char)(v - 2) < 2) {
            func_8004357C(arg);
        } else if ((unsigned char)(v - 5) < 2) {
            func_80043BF0(arg);
        } else if (v - 5 == 4) {
            func_80043BF8(arg);
        }
    }
    func_80042C2C();
}
