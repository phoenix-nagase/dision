/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 152, built 136 (33 word(s) differ word by word) */
#include "common.h"

extern char *D_80112E0C;
extern int func_800A0E88(char *arg, int n);
extern int func_800A1308(int n);

int func_800F770C(int arg)
{
    char *v1;
    char *a0;
    int s0;
    int s2;

    s2 = arg;
    func_800A0E88(D_80112E0C + 0x18, 5);
    s0 = func_800A1308(1);
    if (s0 == 0) {
        v1 = D_80112E0C + 0xE0;
        a0 = D_80112E0C + 0x4E0;
    } else {
        v1 = D_80112E0C + 0x18;
        a0 = D_80112E0C + 0x418;
    }
    if (s2 == 0) {
        return (int)v1;
    }
    if (s2 == 1) {
        return (int)a0;
    }
    return 1;
}
