/* claude-sonnet-5-5, round 1 of 4: size differs: retail 452, built 492 (119 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char D_800BCDA4[];
extern unsigned char *D_800BD054;
extern int *D_800BD050;
int func_800592E0(int, int, int);
int func_800846CC(int, int, void *, int);
int func_8005A2C4(int, int);
void func_80058938(void *);

int func_8005911C(void)
{
    unsigned char *p = D_800BD054;
    int a3;
    int v;
    int r;
    char buf[8];

    if (p[0] != 0) {
        if (p[0] == 1) {
            p[0x9F] ^= 1;
            D_800BD054[8] = D_800BD054[8] + 1;
        } else {
            p[0x9F] = 0;
            *(unsigned short *)(D_800BD054 + 8) = 0;
            D_800BD054[1] = 1;
        }
        D_800BD054[0] = 0;
        D_800BD054[0x10] = 0;
        *(int *)(D_800BD054 + 4) = 0;
        D_800BD054[0xA] = 0;
    }
    if (D_800BD054[1] == 1) {
        r = func_800592E0(0, D_800BD050[0x34 / 4], D_800BD050[0x38 / 4]);
    } else {
        *(long long *)buf = *(long long *)D_800BCDA4;
        v = *(int *)(D_800BD054 + 4) - 0x1E;
        if ((unsigned)v < 0xB5) {
            if ((unsigned)v < 0x40) {
                a3 = 0x1000 - (v << 6);
            } else if ((unsigned)(*(int *)(D_800BD054 + 4) - 0x5E) < 0x34) {
                a3 = 0;
            } else {
                v = *(int *)(D_800BD054 + 4) - 0x92;
                a3 = 0x1000;
                if ((unsigned)v < 0x40)
                    a3 = v << 6;
            }
            if (a3 < 0)
                a3 = 0;
            D_800BD050[0x34 / 4] = func_800846CC(D_800BD050[0x38 / 4] + 0xC, D_800BD050[0x34 / 4], buf, a3);
        }
        r = func_8005A2C4(D_800BD050[0x34 / 4], D_800BD050[0x38 / 4]);
    }
    D_800BD050[0x34 / 4] = r;
    func_80058938(D_800BD054);
    v = D_800BD054[0xA0] ^ 1;
    *(int *)(D_800BD054 + 4) += 1;
    return v == 0;
}
