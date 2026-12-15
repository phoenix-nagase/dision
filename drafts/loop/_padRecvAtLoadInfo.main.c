/* claude-sonnet-5-5, round 1 of 4: 45 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"

extern int _padGetActSize(void *p);
extern void _padLoadActInfo(void *p, void *q);

int _padRecvAtLoadInfo(unsigned char *p)
{
    unsigned char *buf;
    unsigned char c;
    int a;

    switch (p[0x46]) {
    case 2:
        *(p + 0xE3) = (*(unsigned char **)(p + 0x3C))[3];
        *(p + 0xE4) = (*(unsigned char **)(p + 0x3C))[4];
        *(unsigned short *)(p + 0xE6) = 0;
        *(p + 0xE9) = (*(unsigned char **)(p + 0x3C))[5];
        *(p + 0xEA) = (*(unsigned char **)(p + 0x3C))[6];
        *(int *)(p + 0xEC) = 0;
        return 1;
    case 3:
        buf = *(unsigned char **)(p + 0x3C);
        p[0x47] = 0;
        *(unsigned short *)(p + 0xE6) = buf[5] + (buf[4] << 8);
        return 1;
    case 4:
        a = *(int *)(p + 0xEC);
        c = p[0x47] + 1;
        a = a + 8 + (((*(unsigned char **)(p + 0x3C))[4] + 3) & 0x1FC);
        p[0x47] = c;
        *(int *)(p + 0xEC) = a;
        if (c < p[0xEA])
            return 0;
        if (_padGetActSize(p) > 0x80) {
            p[0x46] = 0xFE;
            p[0x49] = 2;
            return 0;
        }
        p[0x46] = 0xFF;
        _padLoadActInfo(p, p + 0x63);
        p[0x46] = 2;
        return 0;
    }
    return 1;
}
