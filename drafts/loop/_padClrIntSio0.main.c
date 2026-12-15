/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 144, built 148 (35 word(s) differ word by word) */
#include "common.h"

extern int chkRC2wait(void);
extern int *D_80194F08;
extern unsigned char *D_80194F0C;

int _padClrIntSio0(void)
{
    *D_80194F08 = -0x81;

    while (*(unsigned short *)(D_80194F0C + 4) & 0x80) {
        if (chkRC2wait())
            return 0;
    }

    *(unsigned short *)(D_80194F0C + 0xA) |= 0x10;
    return 1;
}
