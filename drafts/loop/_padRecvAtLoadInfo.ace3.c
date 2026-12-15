/* claude-sonnet-5-5, round 2 of 5: size differs: retail 624, built 620 (94 word(s) differ word by word) */
#include "common.h"

extern int _padGetActSize(unsigned char *p);
extern void _padLoadActInfo(unsigned char *p, unsigned char *q);
extern void (*D_800B4688)(unsigned char *p);

int _padRecvAtLoadInfo(unsigned char *p)
{
    unsigned char *r;
    unsigned char *b;
    unsigned a;

    switch (p[0x46]) {
    case 2:
        b = *(unsigned char **)(p + 0x3C);
        if (b[7] != 0)
            return 0;
        if (p[0xE3] == b[3] && p[0xE4] == b[4] && p[0xE9] == b[5] && p[0xEA] == b[6])
            *(unsigned short *)(p + 0xEE) = 0;
        else
            *(unsigned short *)(p + 0xEE) = 0xFFFF;
        p[0xE3] = (*(unsigned char **)(p + 0x3C))[3];
        p[0xE4] = (*(unsigned char **)(p + 0x3C))[4];
        *(unsigned short *)(p + 0xE6) = 0;
        p[0xE9] = (*(unsigned char **)(p + 0x3C))[5];
        p[0xEA] = (*(unsigned char **)(p + 0x3C))[6];
        *(unsigned short *)(p + 0xEC) = 0;
        if (*(unsigned short *)(p + 0xEE) != 0)
            goto ret0;
        p[0xEB] = 0;
        goto ret1;
    case 3:
        r = *(unsigned char **)(p + 0x3C);
        if (r[2] != 0)
            return 0;
        if (r[3] != 0)
            return 0;
        a = r[5] + (r[4] << 8);
        *(unsigned short *)(p + 0xE6) = a;
        if (*(unsigned short *)(p + 0xEE) == (a & 0xFFFF)) {
            *(unsigned short *)(p + 0xEE) = 0xFFFF;
            p[0xEB] = 0;
            p[0x47] = 0;
            goto ret1;
        }
        *(unsigned short *)(p + 0xEE) = a;
        goto ret0;
    case 4:
        r = *(unsigned char **)(p + 0x3C);
        if (r[2] != 0)
            return 0;
        if (r[3] != 0)
            return 0;
        *(unsigned short *)(p + 0xEC) = *(unsigned short *)(p + 0xEC) + 8 + ((r[4] + 3) & 0x1FC);
        p[0x47] = p[0x47] + 1;
        if (p[0x47] < p[0xEA])
            goto ret0;
        if (_padGetActSize(p) > 0x80) {
            D_800B4688(p);
            p[0x46] = 0xFE;
            p[0x49] = 2;
            goto ret0;
        }
        if (*(unsigned short *)(p + 0xEE) != *(unsigned short *)(p + 0xEC)) {
            *(unsigned short *)(p + 0xEE) = *(unsigned short *)(p + 0xEC);
            p[0x47] = 0;
            *(unsigned short *)(p + 0xEC) = 0;
            return 0;
        }
        *(unsigned short *)(p + 0xEE) = 0;
        p[0xEB] = 0;
        p[0x46] = 0xFF;
        _padLoadActInfo(p, p + 0x63);
        p[0x46] = 2;
        goto ret0;
    }
    return 1;
ret0:
    return 0;
ret1:
    return 1;
}
