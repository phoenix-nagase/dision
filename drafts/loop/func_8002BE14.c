/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 208, built 212 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800BCBBC[];
extern int func_8002995C(int);
extern int func_8002A79C(int, int, int, void *, int);
extern void func_8002BDB0(void);

int func_8002BE14(void *arg)
{
    unsigned char *s = (unsigned char *)arg;
    char *p;
    int result;

    switch (s[1]) {
    case 0:
        p = (char *)D_800BCBBC;
        *(int *)(p + 0x174) = *(short *)(s + 2);
        *(int *)(p + 0x168) = 0;
        result = func_8002A79C(func_8002995C(*(short *)(s + 2)), *(int *)(s + 4), 0,
                               func_8002BDB0, 0);
        if (result == 1) {
            s[1] = 1;
        }
        return 0;
    case 1:
        p = (char *)D_800BCBBC;
        if (*(int *)(p + 0x168) == 0) {
            return 0;
        }
        if (*(int *)(p + 0x16C) == -2) {
            s[1] = 0;
            return 0;
        }
        *(int *)(p + 0x174) = -1;
        return 1;
    }
    return 0;
}
