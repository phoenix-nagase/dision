/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 192, built 200 (47 word(s) differ word by word) */
#include "common.h"

extern unsigned char D_801CEBF8[];
extern short D_801CEBC2;
extern unsigned char *D_801CEB38[];
extern unsigned char *D_801CEAF8[];
extern unsigned char *D_801CEB80[];
extern unsigned char D_801CEBD9[];
extern unsigned char *D_801CEBD0;
extern unsigned char *D_801CEBCC;
extern unsigned char *D_801CEBC4;

int _SsVmVSetUp(int a0, int a1)
{
    unsigned char *p0, *p1, *p2;

    if ((unsigned short)a0 < 0x10) {
        if (D_801CEBF8[(short)a0] == 1) {
            if ((short)a1 < D_801CEBC2) {
                p0 = D_801CEB38[(short)a0];
                p1 = D_801CEAF8[(short)a0];
                p2 = D_801CEB80[(short)a0];

                D_801CEBD9[0] = a0;
                D_801CEBD9[5] = a1;
                D_801CEBD0 = p2;
                D_801CEBCC = p0;
                D_801CEBC4 = p1;
                D_801CEBD9[6] = p1[((short)a1 << 4) + 8];

                return 0;
            }
        }
    }

    return -1;
}
