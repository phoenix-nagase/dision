/* claude-sonnet-5-5, round 3 of 6: size differs: retail 528, built 536 (122 word(s) differ word by word) */
#include "common.h"

extern int chkRC2wait(void);
extern volatile unsigned char *D_800B46E8;
extern volatile int *D_800B46E4;
extern int D_800C7E98;
extern int D_800C7E9C;

typedef struct {
    char pad[0x3C];
    unsigned char *buf;
    volatile unsigned char *p40;
    unsigned char idx;
    unsigned char cnt;
} PadSio;

#define SR(o) (*(volatile unsigned short *)(D_800B46E8 + (o)))

int _padSioRW(PadSio *a, int b)
{
    int s1;
    unsigned char s2;

    if (b < 0) {
        s2 = *D_800B46E8;
        a->idx = 0xFF;
        a->cnt = 1;
        *a->p40 = ~b;
        if (!(SR(4) & 1)) {
            while (!(SR(4) & 1))
                ;
        }
        while (chkRC2wait() == 0)
            ;
        *D_800B46E8 = ~b;
        return s2;
    }
    s1 = 0x88;
    if ((a->buf[0] >> 4) != 8 || a->idx >= 9)
        s1 = 0x22;
    D_800C7E98 = *(volatile unsigned short *)0x1F801120;
    D_800C7E9C = 0x1AE;
    if (!(SR(4) & 2)) {
        while (!(SR(4) & 2))
            ;
    }
    s2 = *D_800B46E8;
    SR(0xE) = s1;
    if (!(*D_800B46E4 & 0x80)) {
        while (1) {
            if (chkRC2wait())
                return -0x14;
            if (*D_800B46E4 & 0x80)
                break;
        }
    }
    *D_800B46E8 = b;
    if (s1 == 0x22) {
        *D_800B46E4 = -0x81;
        SR(0xA) |= 0x10;
    }
    a->cnt++;
    a->buf[a->idx] = s2;
    a->idx++;
    return s2;
}
