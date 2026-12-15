/* claude-sonnet-5-5, round 2 of 5: 26 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBBC;
extern int func_8002A79C();
extern void func_8002BDB0();

int func_8002BE14(unsigned char *s)
{
    int *p;
    int r;

    if (s[1] == 0) {
        p = D_800BCBBC;
        p[0x174 / 4] = *(short *)(s + 2);
        p[0x168 / 4] = 0;
        r = func_8002A79C(func_8002995C(*(short *)(s + 2)), *(int *)(s + 4), 0,
                          func_8002BDB0, 0);
        if (r == 1) {
            s[1] = r;
        }
        return 0;
    }
    if (s[1] == 1) {
        p = D_800BCBBC;
        if (p[0x168 / 4] != 0) {
            if (p[0x16C / 4] != -2) {
                p[0x174 / 4] = -1;
                return 1;
            }
            s[1] = 0;
        }
        return 0;
    }
    return 0;
}
