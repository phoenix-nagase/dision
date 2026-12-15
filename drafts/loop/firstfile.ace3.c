/* claude-sonnet-5-5, round 1 of 4: size differs: retail 412, built 420 (89 word(s) differ word by word) */
#include "common.h"

extern char D_800CBF90[];
extern int D_800CBF88;
extern int strcmp(char *, char *);
extern int firstfile2(char *, void *);
extern void func_800AF794();

struct FEnt {
    char *name;
    int pad[12];
    int f34;
    int pad2[7];
};

int firstfile(char *name, void *dir)
{
    char *s = name;
    char *d = D_800CBF90;
    struct FEnt *p, *e;
    int found;

    while (*s >= 0x3B) {
        *d++ = *s++;
    }
    *d = 0;

    found = 0;
    p = *(struct FEnt **)0x150;
    e = p + *(unsigned *)0x154 / 80;
    for (; p < e; p++) {
        if (p->name && strcmp(p->name, D_800CBF90) == 0) {
            D_800CBF88 = p->f34;
            found = 1;
            break;
        }
    }
    if (!found)
        return 0;

    p = *(struct FEnt **)0x150;
    e = p + *(unsigned *)0x154 / 80;
    for (; p < e; p++) {
        if (p->name && strcmp(p->name, D_800CBF90) == 0) {
            p->f34 = (int)func_800AF794;
            break;
        }
    }
    return firstfile2(name, dir);
}
