#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern short *D_80112DB0;
extern int func_800F7244(int, int, int);
void func_800EDF84(void)
{
    union { short s[16]; unsigned char b[32]; } p;
    char *g;
    int c;
    short *s = p.s;
    unsigned char *b = p.b;
    p.s[0] = c = 0x6B;
    s[1] = 0x97;
    s[2] = 0x6D;
    s[3] = 0x97;
    s[4] = c;
    b[0x13] = 0;
    g = (char *)D_80112DB0;
    s[5] = *(int *)(g + 0xF40) * 106 / *(int *)(g + 0xF3C) + 0x97;
    s[6] = 0x6D;
    s[7] = *(int *)(g + 0xF40) * 106 / *(int *)(g + 0xF3C) + 0x97;
    c = 0xD5;
    b[0x12] = c;
    b[0x16] = c;
    b[0x1A] = c;
    b[0x1E] = c;
    b[0x10] = 0xE5;
    b[0x11] = 0xE5;
    b[0x14] = 0xE5;
    b[0x15] = 0xE5;
    b[0x18] = 0xE5;
    b[0x19] = 0xE5;
    b[0x1C] = 0xE5;
    b[0x1D] = 0xE5;
    *(int *)((char *)D_80112DC4 + 0x274) = func_800F7244((int)p.s, *(int *)((char *)D_80112DC4 + 0x274), *(int *)((char *)D_80112DC4 + 8));
}
