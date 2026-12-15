/* claude-sonnet-5-5, round 2 of 5: size differs: retail 516, built 536 (132 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct UnkB4 {
    char pad0[0x23];
    unsigned char f23;
    unsigned char f24;
    unsigned char f25;
    unsigned char f26;
    char pad27[2];
    unsigned char f29;
    unsigned char f2A;
    char pad2B[0x12];
    unsigned char f3D;
    unsigned char pad3E;
    unsigned char f3F;
} UnkB4;

extern UnkB4 *D_800BCEB4;
extern void func_80079924(int);
extern void func_80048A40(void);
extern void func_80038054(int, int);
extern void func_80038078(int, int);

#define BP ((char *)D_800BCE60)
#define H38C (*(short *)(BP + 0x38C))
#define H38E (*(short *)(BP + 0x38E))
#define W3A0 (*(int *)(BP + 0x3A0))
#define B3BD (*(unsigned char *)(BP + 0x3BD))
#define B3A9 (*(unsigned char *)(BP + 0x3A9))
#define B3AA (*(unsigned char *)(BP + 0x3AA))
#define B3AB (*(unsigned char *)(BP + 0x3AB))

void func_80037E50(void)
{
    int s2;
    int s1;
    int s0;
    int s3;
    UnkB4 *p;
    unsigned char fl;

    D_800BCEB4->f3F++;
    p = D_800BCEB4;
    fl = p->f2A;
    if (fl & 1) {
        s2 = 0x80;
        s1 = 0;
        p->f2A = fl & 0xFE;
    } else if (fl & 2) {
        s2 = 0x100000;
        s1 = 0;
        p->f2A = fl & 0xFD;
    } else if (fl & 4) {
        s2 = 0x200000;
        s1 = 0;
        p->f2A = fl & 0xFB;
        func_80079924(s2);
        goto call;
    } else {
        s0 = p->f29;
        s3 = 1;
        if (s0 == 0) {
            s2 = 2;
            s1 = p->f23;
            p->f3D = s1;
        } else if (s0 == s3) {
            s2 = 0x10;
            s1 = p->f24;
            func_80038054(H38C, s1);
            goto call;
        } else if (s0 == 2) {
            s2 = 0x4000;
            s1 = p->f26;
            func_80038078(H38C, s1);
            goto call;
        } else if (s0 == 3) {
            s1 = p->f25;
            s2 = 0x400;
        } else if (s0 == 4) {
            W3A0 = 3;
            s2 = 0x1000000;
            func_80038078(H38C, p->f26);
            s1 = 0;
            goto tail;
        } else if (s0 == 5) {
            s2 = 0x2000000;
            func_80048A40();
            H38C = B3BD;
            func_8003048C();
            s1 = 0;
            if (D_800BCEB4->f29 == s0 && H38C == 0x36) {
                B3A9 = s0;
                H38E = 0x19;
                B3AA = s3;
                B3AB = s3;
            }
        } else if (s0 == 9) {
            s2 = 0x800000;
            s1 = 0;
        tail:
            func_80048A40();
            func_8003048C();
        } else {
            goto call;
        }
    }
    func_80032F18(s2, s1);
    return;
call:
    func_80032F18(s2, s1);
}
