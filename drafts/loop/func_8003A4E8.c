/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 176, built 168 (39 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int *D_800BCE5C;
extern int D_800C6ED0[];
extern int D_800C6FD0[];

int func_8003A4E8(void)
{
    int best;
    int i;
    int *p;
    int *q;
    int *r;
    int v;
    int *s;

    best = 0xFF;
    i = 2;
    p = D_800BCE5C + 2;
    q = D_800C6FD0 + 2;
    r = D_800C6ED0 + 2;

    while (i < 0x20) {
        v = **(int **)p;
        if (!(v & 0xC000)) {
            if (*q & 0x800000) {
                s = *(int **)r;
                if (s != 0) {
                    if (s[1] < 0x1000000) {
                        best = i;
                    }
                }
            }
        }
        p++;
        q++;
        r++;
        i++;
    }
    return best;
}
