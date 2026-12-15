/* claude-sonnet-5-5, round 2 of 5: size differs: retail 448, built 424 (98 word(s) differ word by word) (retail has 4 byte(s) of paddin */
#include "common.h"

extern volatile int D_800B47B0;
extern volatile int D_800B477C;
extern volatile int D_800B4778;
extern volatile int D_800B4750;
extern char * volatile D_800B47C4;
extern volatile unsigned short D_800C7EA0[];

void SpuSetKey(int on, unsigned int voice_bit)
{
    unsigned int a1 = voice_bit & 0xFFFFFF;
    unsigned int a2 = a1 >> 16;
    volatile unsigned short *p;
    unsigned int t;
    char *c;

    if (on == 0) {
        if (D_800B47B0 & 1) {
            p = D_800C7EA0;
            p[2] = a1;
            p[3] = a2;
            D_800B477C = D_800B477C | 1;
            D_800B4778 = D_800B4778 & ~a1;
            if (p[0] & a1) {
                p[0] = p[0] & ~a1;
            }
            if (p[1] & a2) {
                p[1] = p[1] & ~a2;
            }
        } else {
            c = D_800B47C4;
            *(volatile unsigned short *)(c + 0x18C) = a1;
            *(volatile unsigned short *)(c + 0x18E) = a2;
            D_800B4750 = D_800B4750 & ~a1;
        }
    } else if (on == 1) {
        if (D_800B47B0 & 1) {
            p = D_800C7EA0;
            p[0] = a1;
            p[1] = a2;
            D_800B477C = D_800B477C | 1;
            D_800B4778 = D_800B4778 | a1;
            if (p[2] & a1) {
                p[2] = p[2] & ~a1;
            }
            if (p[3] & a2) {
                p[3] = p[3] & ~a2;
            }
        } else {
            t = D_800B4750;
            c = D_800B47C4;
            t = t | a1;
            *(volatile unsigned short *)(c + 0x188) = a1;
            *(volatile unsigned short *)(c + 0x18A) = a2;
            D_800B4750 = t;
        }
    }
}
