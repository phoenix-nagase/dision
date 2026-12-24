/* claude-sonnet-5-5, round 3 of 6: size differs: retail 636, built 632 (129 word(s) differ word by word) */
#include "common.h"

extern int padPortBudgetUsed;
extern void bzero(void *, int);

void func_8009E158(unsigned char *p)
{
    int n, i, j, found, mask, v, off, one;
    unsigned char *data, *rec, *a, *b;

    bzero(p + 0x57, 6);
    if (*(unsigned short *)(p + 0xE6) != 0 && *(unsigned char **)(p + 0x28) != 0) {
        n = 6;
        if (p[0x34] < 7)
            n = p[0x34];
        i = 0;
        if (p[0xE9] != 0) {
            one = 1;
            off = 0;
            do {
                rec = *(unsigned char **)(p + 4) + off;
                found = 0;
                mask = 1;
                if (rec[2])
                    mask = 0xFF;
                a = p + 0x5D;
                data = *(unsigned char **)(p + 0x28);
                for (j = 0; j < n; j++, a++, data++) {
                    if (*a == i && (*data & mask)) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    rec = *(unsigned char **)(p + 4) + off;
                    v = padPortBudgetUsed + rec[3];
                    if (v < 0x3D)
                        padPortBudgetUsed = v;
                    else
                        found = 0;
                    if (found) {
                        a = p + 0x5D;
                        b = p + 0x57;
                        for (j = 0; j < n; j++, b++) {
                            if (*a++ == i)
                                *b = one;
                        }
                    }
                }
                i++;
                off += 5;
            } while (i < p[0xE9]);
        }
    } else {
        if ((p[0xE8] == 4 || p[0xE8] == 5 || p[0xE8] == 7)
            && *(unsigned short *)(p + 0xE6) == 0 && p[0x34] >= 2) {
            data = *(unsigned char **)(p + 0x28);
            if ((data[0] & 0xC0) == 0x40 && (data[1] & 1)) {
                if (padPortBudgetUsed + 10 < 0x3D) {
                    p[0x58] = 1;
                    p[0x57] = 1;
                    padPortBudgetUsed = padPortBudgetUsed + 10;
                }
            }
        } else if (p[0xE8] == 3) {
            p[0x57] = 1;
        } else if (*(unsigned short *)(p + 0xE6) == 0) {
            a = p + 5;
            for (j = 5; j >= 0; j--, a--)
                a[0x57] = 1;
        }
    }
}
