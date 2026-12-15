/* claude-sonnet-5-5, round 2 of 5: size differs: retail 348, built 224 (85 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_80086320(void *a, void *b, void *c);
extern void func_80086A0C(void *a, void *b, void *c);

void func_8008700C(int *a0)
{
    int i;
    unsigned mask;
    char *p;
    char *base = (char *)a0;
    int *w = a0;
    char *s6 = (char *)0x1F800000;
    char *s2 = (char *)0x1F80001C;
    int off = 0x28;

    for (i = 0; i < 10; i++, w++, off += 0x380) {
        mask = *w;
        p = base + off;
        while (mask) {
            if (mask & 1) {
                if (*(short *)(p + 0x18) == 0) {
                    func_80086320(p, s6, s2);
                    p += 0x1C;
                    mask >>= 1;
                    continue;
                } else {
                    func_80086A0C(p, s6, s2);
                }
            }
            p += 0x1C;
            mask >>= 1;
        }
    }
}
