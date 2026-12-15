/* claude-sonnet-5-5, round 3 of 6: 88 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"

extern struct { char pad[0xA]; unsigned short a; unsigned short b; unsigned short c; unsigned short d; } *D_800B46E8;
extern volatile int D_800B46D4;
extern volatile int D_800B46D8;
extern int D_800B46EC;
extern int D_800C7C08;
extern int D_800C7C0C;
extern int D_800B46BC;
extern char *D_800B46B8;
extern int D_800B46C8;
extern volatile int D_800B46C4;
extern int D_800B46CC;
extern void (*D_800B4684)(int);
extern int _padInitSioMode(char *);
extern void func_8009C0A4(char *);

int func_8009BABC(void)
{
    if (D_800B46E8->a & 2) {
        D_800B46E8->a = 0;
        return 0;
    }
    D_800B46EC = 1;
    if (D_800B46D4 != 0) {
        if (D_800C7C08 < 150) {
            D_800C7C08 = D_800C7C08 + 1;
        }
    }
    if (D_800B46D8 == 0) {
        if (D_800C7C0C < 150) {
            D_800C7C0C = D_800C7C0C + 1;
        }
    }
    if (D_800B46BC != 0) {
        if (!(D_800B46D8 < D_800B46D4)) {
            int t = D_800B46D4;
            D_800B46C8 = 0;
            D_800B46C4 = t;
            if (_padInitSioMode(D_800B46B8 + t * 240) == 0) {
                D_800B4684(0xFFFF);
            }
            D_800B46CC = 0;
            while (!(D_800B46D8 < D_800B46C4)) {
                func_8009C0A4(D_800B46B8 + D_800B46C4 * 240);
            }
            D_800B46E8->d = 0x88;
        }
    }
    return 0;
}
