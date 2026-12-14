/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 164, built 160 (39 word(s) differ word by word) */
#include "common.h"

extern int D_800BD054;
extern int func_8011C100(void *);
extern int func_8002C6A8(int, int);

int func_8011C05C(int a0, int a1, int a2, unsigned int a3, short q0, short q1, short q2, short q3, short q4, short q5, short q6, short q7)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fc;
        short s[8];
    } l;
    int s;
    int n;

    D_800BD054 = a2;
    s = a2 + 0xD8;
    n = (a3 + 3) / 4 * 4;
    l.fc = s;
    s = s + n;
    l.f4 = a0;
    l.f8 = n;
    l.f0 = a1;
    l.s[0] = q0;
    l.s[1] = q1;
    l.s[2] = q2;
    l.s[3] = q3;
    l.s[4] = q4;
    l.s[5] = q5;
    l.s[6] = q6;
    l.s[7] = q7;
    func_8002C6A8(0, func_8011C100(&l));
    return s;
}
