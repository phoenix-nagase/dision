/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 51 word(s) differ */
#include "common.h"

extern void (*D_800CBF88)();
extern char D_800CBF90[];
extern int strcmp(const char *, const char *);

void func_800AF794(int *a0, int a1, int a2)
{
    char *p;
    char *end;
    u32 n;
    void (*f)();

    if (*a0 == 0) {
        *a0 = 1;
    }
    n = *(u32 *)0x154;
    p = *(char **)0x150;
    f = D_800CBF88;
    end = p + (n / 80) * 80;
    for (; p < end; p += 0x50) {
        if (*(char **)p != 0 && strcmp(*(char **)p, D_800CBF90) == 0) {
            *(void **)(p + 0x34) = (void *)f;
            break;
        }
    }
    D_800CBF88(a0, a1, a2);
}
