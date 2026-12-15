/* claude-sonnet-5-5, round 2 of 5: size differs: retail 572, built 564 (141 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800C6610;
extern char D_800C6630[];
extern void func_8002E834();
extern void func_8002F70C();

void func_8002F770(int *a, int *b)
{
    int i, j;
    unsigned char m1 = 0, m2 = 0;
    char *r;
    int *pa, *pb;

    (void)&b;
    for (i = 0, r = D_800C6630; i < D_800C6610; i++, r += 0x5C) {
        if ((m1 >> i) & 1)
            continue;
        pa = a;
        pb = b;
        for (j = 0; j < D_800C6610; j++, pa++, pb++) {
            if ((m2 >> j) & 1)
                continue;
            if (*(int *)(r + 8) == *pa) {
                *pb = i;
                m1 |= 1 << i;
                m2 |= 1 << j;
                break;
            }
        }
    }
    for (i = 0, r = D_800C6630; i < D_800C6610; i++, r += 0x5C) {
        if ((m1 >> i) & 1)
            continue;
        pa = a;
        pb = b;
        for (j = 0; j < D_800C6610; j++, pa++, pb++) {
            if ((m2 >> j) & 1)
                continue;
            *(int *)(r + 8) = *pa;
            if (*pa == -1) {
                *(int *)r |= 2;
                func_8002E834(i * 0x5C + (int)D_800C6630 + 0x24);
                *pb = i;
            } else {
                *(int *)r |= 1;
                func_8002F70C(i, *pa);
                *pb = i;
            }
            m1 |= 1 << i;
            m2 |= 1 << j;
            break;
        }
    }
}
