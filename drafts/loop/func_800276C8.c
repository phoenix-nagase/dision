/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 296, built 280 (72 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

void func_800276C8(char *a0, int a1, int value, int flags)
{
    unsigned short width;
    unsigned short i;
    int n;
    int sign;
    char buf[10];
    char *p;
    int q;

    n = value;
    width = flags & 0xFF;
    if (width >= 10) return -1;
    flags &= 0xF00;
    p = buf + 9;
    sign = n;
    if (sign < 0) n = -sign;
    i = 0;
    *p = 0;
    buf[8] = '0';
    for (; i < width; i++) {
        p--;
        if (n != 0) {
            q = n / 10;
            *p = n - q * 10 + '0';
            n = q;
        } else {
            if (i != 0) {
                if (flags & 0x400) {
                    p++;
                    break;
                }
                if (flags & 0x100) *p = '0';
                else *p = ' ';
            }
        }
    }
    if (flags & 0x200) {
        p--;
        if (sign >= 0) *p = '+';
        else *p = '-';
    }
    func_80027608((int)a0, a1, p);
}
