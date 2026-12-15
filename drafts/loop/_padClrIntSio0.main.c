/* claude-sonnet-5-5, round 2 of 5: 23 word(s) differ */
#include "common.h"

extern int chkRC2wait(void);
extern int *D_80194F08;
extern unsigned short *D_80194F0C;

int _padClrIntSio0(void)
{
    int *a = D_80194F08;
    unsigned short *p = D_80194F0C;

    *a = -0x81;

    if (p[2] & 0x80) {
        do {
            if (chkRC2wait())
                return 0;
        } while (D_80194F0C[2] & 0x80);
    }

    D_80194F0C[5] |= 0x10;
    return 1;
}
