/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 180, built 188 (37 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char *D_800BCEC0;
extern int *D_800BCE5C;
extern void func_800451AC(int, void *, void *);
extern void func_800505DC(int, void *);

void func_8004EF80(int i)
{
    unsigned char *s;
    int *p;

    s = (unsigned char *)D_800BCEC0 + i * 0xB8;
    p = D_800BCE5C + s[0x3F];
    if (s[0x3E] == 0) {
        s[0x3E] = 1;
    }
    func_800451AC(*p + 8, s + 0x44, s + 0x68);
    func_800505DC(i, s + 0x68);
    if (*(int *)(s + 0x88) < 0x2000) {
        s[0x63] = 7;
    } else {
        s[0x63] = 4;
    }
    s[0x61] = 5;
}
