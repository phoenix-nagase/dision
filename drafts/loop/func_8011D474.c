/* claude-sonnet-5-5, round 3 of 6: 22 word(s) differ */
#include "common.h"
#include "ovl3/functions.h"

extern int func_8011D59C(void *);

int func_8011D474(unsigned char *p)
{
    int r;
    unsigned char *e;

    e = p + (p[0x10] * 7 + p[0x9F] * 35) * 2;
    if (*(int *)(p + 4) == *(short *)(e + 0x16) + *(short *)(e + 0x1E)) {
        p[0xA] = 0;
        *(int *)(p + 0xC) = 0;
        p[0x10] = p[0x10] + 1;
    }
    e = p + (p[0x10] * 7 + p[0x9F] * 35) * 2;
    if (*(int *)(p + 4) == *(short *)(e + 0x14)) {
        p[0xA] = e[0x12];
        *(int *)(p + 0xC) = 0;
    }
    switch (p[0xA]) {
    case 0:
        r = func_8011D59C(p);
        break;
    case 1:
        r = func_8011D59C(p);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        r = func_8011D59C(p);
        *(int *)(p + 0xC) = *(int *)(p + 0xC) + 1;
        break;
    }
    return r;
}
