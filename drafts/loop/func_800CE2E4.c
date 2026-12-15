/* claude-sonnet-5-5, round 3 of 6: size differs: retail 436, built 432 (106 word(s) differ word by word) */
#include "common.h"
#include "ovl4/functions.h"

extern signed char D_800CD690[];
extern char D_800CD694[];
extern char D_800CD6A4[];
extern char D_800CD6B4[];
extern char D_800CD6C0[];
extern char D_800CD6CC[];
extern int D_800D0FC4[];
extern unsigned char *D_800D1544;
extern void func_800ADD18(char *, int, int);
extern void func_800ADD88(char *, void *);

int func_800CE2E4(int arg)
{
    char buf[0x102];
    char *p;
    char *s;
    int c;
    unsigned char t;
    unsigned char *b;

    buf[0] = D_800CD690[0];
    buf[1] = D_800CD690[1];
    func_800ADD18(buf + 2, 0, 0xFE);
    s = buf;
    func_800ADD88(s, (void *)D_800D0FC4[arg]);
    if ((unsigned)arg < 10) {
        func_800ADD88(s, D_800CD694);
    }
    if ((unsigned)(arg - 10) < 0x49) {
        func_800ADD88(s, D_800CD6A4);
    }
    if ((unsigned)(arg - 0x53) < 0x15) {
        func_800ADD88(s, D_800CD6B4);
    }
    if (arg >= 0x68) {
        func_800ADD88(s, D_800CD6C0);
    }
    func_800ADD88(s, D_800CD6CC);
    c = (unsigned char)buf[0];
    p = buf + 1;
    if (c != 0) {
        do {
            if (c < 0x20) {
                func_800CE0C0(c);
            } else {
                b = D_800D1544;
                b[b[0x451] * 44 + b[0x450] + 4] = c;
                b = D_800D1544;
                t = b[0x450] + 1;
                b[0x450] = t;
                if (t >= 0x2C) {
                    func_800CDF88();
                }
            }
            c = (unsigned char)*p;
        } while (p++, c != 0);
    }
    return D_800D0FC4[arg + 1] == 0;
}
