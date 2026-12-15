/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 212, built 240 (55 word(s) differ word by word) */
#include "common.h"

extern int *D_800BCE5C[];
extern char *D_800BCEC0;
extern int *D_800BCE54;
extern int func_80046928(int);
extern void func_8004BA0C(void);
extern void func_8004BE34(void);

void func_80046854(void)
{
    char *p;
    unsigned char c;
    int i;
    unsigned off;

    for (i = 2, off = 0x170; i < 0x20; i++, off += 0xB8) {
        if ((*(u32 *)D_800BCE5C[i] & 0xC000) == 0xC000) {
            p = D_800BCEC0 + off;
            c = p[0x1C];
            if (c == 0xFF && func_80046928(i) == 0) {
                p[0x3D] = c;
                p[0x3C] = c;
                p[0x63] = c;
                p[0x62] = c;
            }
        }
    }
    if (D_800BCE54[1] & 0xE) {
        func_8004BA0C();
    }
    func_8004BE34();
}
