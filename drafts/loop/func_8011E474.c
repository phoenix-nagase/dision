/* claude-sonnet-5-5, round 1 of 4: size differs: retail 720, built 656 (177 word(s) differ word by word) */
#include "common.h"
#include "ovl3/functions.h"

extern int D_8011EAC4;

unsigned char *func_8011E474(char *g, unsigned int *ot, unsigned int *p)
{
    short *s1532 = (short *)(g + 0x1532);
    short *s1534 = (short *)(g + 0x1534);
    int *d = (int *)(g + 0x54C);
    int i;
    int two = 2;
    int v;
    unsigned int *q;
    unsigned int *r;

    D_8011EAC4 = 0x202;
    v = *(unsigned char *)&D_8011EAC4;
    for (i = *s1532; i < 0x152; i++) {
        if ((*(int *)(g + 0x1538) % two) == 0)
            d[i] -= v;
    }
    for (i = *s1532; i < 0x152; i++) {
        if (d[i] >= 0x1F5)
            break;
        *s1534 = i;
    }
    for (i = 0; i < *s1534; i++) {
        if (d[i] >= -0x31)
            break;
        *s1532 = i + 1;
    }
    i = *s1532;
    if (i <= *s1534) {
        do {
            q = p + 1;
            q[-1] = 0x66808080;
            q[0] = ((unsigned)*(unsigned short *)(g + 0x54C + i * 4) << 16) | (unsigned short)*(unsigned short *)(g + i * 4 + 0x54C - 0x54C);
            q[1] = ((unsigned)*(unsigned short *)(g + 0x1530) << 16) | ((unsigned)*(unsigned char *)(g + 0x1137 + i) << 8) | *(unsigned char *)(g + 0xFE4 + i);
            q[2] = ((unsigned)*(unsigned short *)(g + 0xD3E + i * 2) << 16) | (unsigned short)*(unsigned short *)(g + 0xA98 + i * 2);
            i++;
            *p = *ot | 0x4000000;
            *ot = (unsigned)p & 0xFFFFFF;
            ((unsigned char *)p)[0x13] = 1;
            r = p + 5;
            r[0] = (*(unsigned short *)(g + 0x128A + (i - 1) * 2) & 0x9FF) | 0xE1000200;
            p += 5;
            *p = (*p & 0xFF000000) | (*ot & 0xFFFFFF);
            *ot = (*ot & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
            p += 2;
        } while (i <= *s1534);
    }
    ((unsigned char *)p)[3] = 1;
    p[1] = 0xE1000220;
    p[0] = (p[0] & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
    return (unsigned char *)(p + 2);
}
