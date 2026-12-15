/* claude-sonnet-5-5, round 1 of 4: size differs: retail 336, built 328 (63 word(s) differ word by word) (retail has 8 byte(s) of paddin */
#include "common.h"

extern int D_801946F8;
extern int D_801946FC;
extern int D_801CDB44;
extern int func_8012D4BC(void);

void SsSetTickMode(int mode)
{
    int vs;

    vs = func_8012D4BC();
    if (mode & 0x1000) {
        D_801946FC = 1;
        D_801946F8 = mode & 0xFFF;
    } else {
        D_801946FC = 0;
        D_801946F8 = mode;
    }
    switch (D_801946F8) {
    case 0:
        if (vs == 0) {
            D_801CDB44 = 0x3C;
        } else if (vs == 1) {
            D_801CDB44 = 0x32;
        } else {
            D_801CDB44 = 0x3C;
        }
        break;
    case 1:
        D_801CDB44 = 0x3C;
        if (vs == 0) {
            D_801946F8 = 5;
        } else {
            D_801946F8 = 0x3C;
        }
        break;
    case 2:
        D_801CDB44 = 0xF0;
        break;
    case 3:
        D_801CDB44 = 0x78;
        break;
    case 4:
        D_801CDB44 = 0x32;
        if (vs == 1) {
            D_801946F8 = 5;
        } else {
            D_801946F8 = 0x32;
        }
        break;
    case 5:
        if (vs == 0) {
            D_801CDB44 = 0x3C;
        } else if (vs == 1) {
            D_801CDB44 = 0x32;
        } else {
            D_801CDB44 = 0x3C;
        }
        break;
    default:
        D_801CDB44 = D_801946F8;
        break;
    }
}
