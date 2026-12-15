/* claude-sonnet-5-5, round 1 of 4: size differs: retail 428, built 424 (39 word(s) differ word by word) */
#include "common.h"
#include "ovl4/functions.h"

extern int D_800D1520;
extern char D_800D14F8[];
extern char *D_800D1544;
extern int func_800CE218();
extern int func_800CE498();
extern int func_800CE2E4();
extern void func_8002C6A8();
extern void func_8002C8D8();

int func_800CE808(unsigned char *s, int *a)
{
    unsigned char *p = s;
    int op;

    if (*(short *)(D_800D1544 + 0x460) != 0) {
        *(short *)(D_800D1544 + 0x460) = *(short *)(D_800D1544 + 0x460) - 1;
        if (*(short *)(D_800D1544 + 0x460) != 0)
            return 0;
    }
    p = s + *(short *)(D_800D1544 + 0x462) * 4;
    op = p[0];
    switch (op) {
    case 0:
        return 1;
    case 1:
        func_800CE154(p[2]);
        op = p[0];
        break;
    case 2:
        func_800CE218(a[p[3]]);
        op = p[0];
        break;
    case 3:
        func_800CE498(p);
        op = p[0];
        break;
    case 4:
        if (!func_800CE2E4(D_800D1520)) {
            D_800D1520 = D_800D1520 + 1;
            if (!func_800CE2E4(D_800D1520)) {
                D_800D1520 = D_800D1520 + 1;
                goto tail;
            }
        }
        *(short *)(D_800D1544 + 0x462) = *(short *)(D_800D1544 + 0x462) + 1;
        p += 4;
        op = p[0];
        break;
    case 5:
        func_8002C6A8(0, 0);
        func_8002C8D8(D_800D14F8, 0, 0);
        op = p[0];
        break;
    }
    if (op != 4) {
        *(short *)(D_800D1544 + 0x462) = *(short *)(D_800D1544 + 0x462) + 1;
        p += 4;
    }
tail:
    *(short *)(D_800D1544 + 0x460) = p[1];
    return 0;
}
