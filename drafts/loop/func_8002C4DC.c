/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 164, built 156 (32 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    int f0;
    int f4;
    int pad[0x50];
    int f148;
    int f14C;
} S;

extern void *D_800BCBBC;

void func_8002C4DC(void)
{
    S *s = (S *)D_800BCBBC;

    func_8002A2C0();
    if (s->f148) {
        if (func_8002C45C(&s->f14C)) {
            s->f148 = 0;
        }
    } else if (s->f0 < s->f4) {
        if (func_8002C45C((char *)s + ((s->f0 & 0xF) * 5 * 4 + 8))) {
            s->f0 = s->f0 + 1;
        }
    }
}
