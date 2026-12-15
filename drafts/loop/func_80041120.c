/* claude-sonnet-5-5, round 5 of 7: size differs: retail 732, built 816 (200 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCFC8;
extern unsigned char **D_800BCFC4;
void func_80041640(void);
void func_80041900(void);
void func_80042524(void);
void func_800428EC(void);

void func_80041120(void)
{
    int i, j, k;
    unsigned char *p;
    unsigned char t;

    D_800BCFC4 = func_80027410(0x10);
    for (i = 0; i < 2; i++) {
        D_800BCFC8 = func_80027410(0x278);
        D_800BCFC4[i] = D_800BCFC8;
        for (j = 0, k = 0; j < 0x10; j++, k += 0x14) {
            D_800BCFC8[k + 0x6B] = 4;
            D_800BCFC8[k + 0x6F] = 0x64;
            p = D_800BCFC8 + k + 0x68;
            p[7] |= 2;
        }
        for (j = 0, k = 0; j < 3; j++, k += 0x14) {
            p = D_800BCFC8 + k;
            t = 0x64;
            p[7] = t;
            p[7] = t | 2;
            p[3] = 4;
            p[4] = 0;
            p[5] = 0x83;
            p[6] = 0;
            *(short *)(p + 0xE) = 0x7F98;
        }
        D_800BCFC8[0xC] = 0xAA;
        D_800BCFC8[0xD] = 0;
        *(short *)(D_800BCFC8 + 0x10) = 0x31;
        *(short *)(D_800BCFC8 + 0x12) = 0xF;
        p = D_800BCFC8 + 0x14;
        p[0xC] = 0xCC;
        p[0xD] = 0x10;
        *(short *)(p + 0x10) = 0xE;
        *(short *)(p + 0x12) = 0x28;
        for (j = 0, k = 0x28; j < 3; j++, k += 0x10) {
            D_800BCFC8[k + 3] = 3;
            D_800BCFC8[k + 7] = 0x62;
        }
        D_800BCFC8[0x5B] = 1;
        D_800BCFC8[0x63] = 1;
        *(unsigned *)(D_800BCFC8 + 0x5C) = 0xE1000636;
        *(unsigned *)(D_800BCFC8 + 0x64) = 0xE1000616;
        for (j = 0, p = D_800BCFC8 + 0x1EF; j < 2; j++, p += 0x28) {
            t = 0x2C;
            p[0] = t;
            p[-4] = 9;
            p[-3] = 0x83;
            p[-2] = 0x83;
            p[-1] = 0x83;
            p[0] = t | 2;
        }
        *(short *)(D_800BCFC8 + 0x1FE) = 0x25;
        p = D_800BCFC8 + 0x210;
        *(short *)(p + 0x16) = 0x36;
        p[0xD] = 0x57;
        p[0x15] = 0x57;
        p[0xC] = 0x50;
        p[0x14] = 0x7B;
        p[0x1C] = 0x50;
        p[0x1D] = 0x80;
        p[0x24] = 0x7B;
        p[0x25] = 0x80;
        *(short *)(p + 0xE) = 0x7F98;
        for (j = 0, p = D_800BCFC8 + 0x23F; j < 3; j++, p += 0x10) {
            t = 0x60;
            p[0] = t;
            p[-4] = 3;
            p[-3] = 0;
            p[-2] = 0;
            p[-1] = 0;
            p[0] = t | 2;
        }
        D_800BCFC8[0x26B] = 1;
        D_800BCFC8[0x273] = 1;
        *(unsigned *)(D_800BCFC8 + 0x26C) = 0xE1000616;
        *(unsigned *)(D_800BCFC8 + 0x274) = 0xE1000616;
    }
    func_80041640();
    func_80041900();
    func_80042524();
    func_800428EC();
}
