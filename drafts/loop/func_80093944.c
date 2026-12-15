/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 144, built 152 (27 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern void *func_80082FF0(void *);

void *func_80093944(void *arg)
{
    void *dst;
    int w8;
    int wC;
    int w10;
    unsigned char b4;
    short h6;
    int w14;
    int w18;
    int w1C;
    short h2;

    dst = func_80082FF0(arg);
    if (dst == 0)
        return (void *)3;

    h2 = *(short *)((char *)arg + 2);
    *(short *)((char *)dst + 2) = 3;
    *(short *)((char *)dst + 0) = h2;

    w8 = *(int *)((char *)arg + 8);
    wC = *(int *)((char *)arg + 0xC);
    w10 = *(int *)((char *)arg + 0x10);
    b4 = *(unsigned char *)((char *)arg + 4);
    *(int *)((char *)dst + 4) = ((w8 >> 8) << 8) | b4;

    h6 = *(short *)((char *)arg + 6);
    *(int *)((char *)dst + 0xC) = w10;
    *(int *)((char *)dst + 8) = ((wC >> 8) << 8) | (h6 & 0xFF);

    w14 = *(int *)((char *)arg + 0x14);
    w18 = *(int *)((char *)arg + 0x18);
    w1C = *(int *)((char *)arg + 0x1C);
    *(int *)((char *)dst + 0x10) = w14;
    *(int *)((char *)dst + 0x14) = w18;
    *(int *)((char *)dst + 0x18) = w1C;

    return (void *)(((wC >> 8) << 8) | (h6 & 0xFF));
}
