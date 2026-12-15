/* claude-sonnet-5-5, round 1 of 4: 57 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char D_800C6610[];
extern char D_800C6630[];
extern void func_8002E834(void *);

int func_8002F500(int n)
{
    int i;
    char *p;

    *(int *)D_800C6610 = n;
    i = 0;
    p = D_800C6630;
    if (n > 0) {
        do {
            D_800C6610[i + 4] = i * 3 + 6;
            D_800C6610[i + 8] = i * 3 + 7;
            D_800C6610[i + 12] = i * 3 + 8;
            *(int *)p = 0;
            *(int *)(p + 8) = -1;
            func_8002E834(p + 0x24);
            *(char *)(p + 0x30) = 0;
            *(short *)(p + 0x5A) = 0;
            *(short *)(p + 0x58) = 0;
            *(short *)(p + 0x56) = 0;
            *(short *)(p + 0x54) = 0;
            *(short *)(p + 0x52) = 0;
            *(short *)(p + 0x50) = 0;
            p += 0x5C;
            i++;
        } while (i < n);
    }
    while (i < 4) {
        D_800C6610[i + 4] = 0xFF;
        D_800C6610[i + 8] = 0xFF;
        D_800C6610[i + 12] = 0xFF;
        i++;
    }
}
