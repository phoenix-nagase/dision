/* claude-sonnet-5-5, round 2 of 2: size differs: retail 212, built 236 (51 word(s) differ word by word) */
#include "common.h"
#include "ace3/functions.h"

extern u32 **D_800BCE5C;
extern char *D_800BCEC0;
extern int *D_800BCE54;
extern int func_80046928(int);
extern void func_8004BA0C(void);
extern void func_8004BE34(void);

void func_80046854(void)
{
    unsigned char *p;
    unsigned char c;
    int i;
    int off;

    for (i = 2, off = 0x170; i < 0x20; i++, off += 0xB8) {
        u32 v = *D_800BCE5C[i];
        p = (unsigned char *)D_800BCEC0 + off;
        if ((~v & 0xC000) == 0) {
            c = p[0x1C];
            if (c == 0xFF) {
                if (func_80046928(i) == 0) {
                    p[0x3D] = c;
                    p[0x3C] = c;
                    p[0x63] = c;
                    p[0x62] = c;
                }
            }
        }
    }
    if (D_800BCE54[1] & 0xE) {
        func_8004BA0C();
    }
    func_8004BE34();
}
