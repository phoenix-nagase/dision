/* claude-sonnet-5-5, round 1 of 4: 114 word(s) differ */
#include "common.h"

extern volatile unsigned char *D_800B46E8;
extern volatile unsigned int *D_800B46E4;
extern int D_800B46C8;
extern unsigned int D_800C7E98;
extern unsigned int D_800C7E9C;
extern void setRC2wait(int);
extern int chkRC2wait(void);

int _padSioRW2(unsigned char *p, int a1)
{
    int s1;
    unsigned int s2;
    unsigned int v1;
    unsigned int a0, a1v;
    volatile unsigned int *flag;

    s1 = 0x88;
    if ((*(unsigned char **)((char *)p + 0x3C))[0] >> 4 == 8) {
        if (p[0x44] >= 9)
            s1 = 0x22;
    }
    while (!(*(volatile unsigned short *)(D_800B46E8 + 4) & 2))
        ;
    setRC2wait(0x190);
    s2 = D_800B46E8[0];
    if (p[0x44] == 0 && (s2 >> 4) == 8)
        *(volatile unsigned short *)(D_800B46E8 + 0xE) = 0x22;
    else
        *(volatile unsigned short *)(D_800B46E8 + 0xE) = s1;

    flag = D_800B46E4;
    if (!(*flag & 0x80)) {
        a0 = D_800C7E98;
        a1v = D_800C7E9C;
        do {
            v1 = *(volatile unsigned short *)0x1F801120;
            if (v1 < a0) {
                if (*(volatile unsigned short *)0x1F801128)
                    v1 = *(volatile unsigned short *)0x1F801128 + v1;
                else
                    v1 += 0x10000;
            }
            if (*(volatile unsigned short *)0x1F801124 & 0x200) {
                if (!(v1 - a0 < a1v))
                    return -2;
            } else {
                if (!((v1 - a0) >> 3 < a1v))
                    return -2;
            }
        } while (!(*flag & 0x80));
    }
    if (p[0xE8] != 8 && D_800B46C8 == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait())
            ;
    }
    D_800B46E8[0] = a1;
    if (D_800B46C8 == 3 && s2 == 0x80) {
        *D_800B46E4 = -0x81;
        *(volatile unsigned short *)(D_800B46E8 + 0xA) |= 0x10;
    }
    p[0x45]++;
    if (p[0x44] != 0xFF)
        (*(unsigned char **)(p + 0x3C))[p[0x44]] = s2;
    p[0x44]++;
    return s2;
}
