/* claude-sonnet-5-5, round 7 of 7: size differs: retail 520, built 524 (53 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    int w0, w4, w8, wC, w10;
    short h14, h16, h18;
    short pad1A;
    int w1C, w20, w24, pad28, w2C;
    short h30, h32, h34, pad36;
    short h38, h3A, h3C, pad3E;
    short h40, h42, h44, pad46;
    int w48;
    short h4C, pad4E, pad50, pad52;
    short h54, h56;
    char b58[12];
    char b64[12];
} BStruct;

typedef struct {
    int *p0;
    int w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C;
    short h30, h32, h34, pad36;
    int w38;
} CStruct;

BStruct *D_800BD094;
CStruct *D_800BD098;
extern short D_800B3B28[];
extern char *func_8006CD6C();
extern void func_80030EF8();

void func_8006CE70(Unk800BCE4C *p)
{
    Unk800BCE4C *s0;
    int *s1;
    int i;
    int v;

    func_8006CCE0();
    s0 = *D_800BCE5C;
    s1 = (int *)func_8006CD6C(p->f48);
    s0->f20.vx = 0;
    s0->f20.vy = 0;
    s0->f20.vz = 0x20000;
    s0->f30.vx = 0;
    s0->f30.vy = 0;
    s0->f30.vz = 0;
    func_80030EF8(&s0->f20, &s0->f18, s0->f38);
    i = 0;
    s0->f54 = 0x80000000;
    D_800BD094->w0 = 0;
    D_800BD094->w4 = 2;
    D_800BD094->w8 = 0;
    D_800BD094->wC = 0;
    D_800BD094->w10 = 0;
    D_800BD094->h14 = 0;
    D_800BD094->h16 = 0;
    D_800BD094->h18 = 0;
    D_800BD094->w1C = 0;
    D_800BD094->w20 = 0;
    D_800BD094->w24 = 0;
    D_800BD094->w2C = 0;
    D_800BD094->h30 = 0;
    D_800BD094->h32 = 0;
    D_800BD094->h34 = 0;
    D_800BD094->h38 = 0;
    D_800BD094->h3A = 0;
    D_800BD094->h3C = 0;
    D_800BD094->h40 = 0;
    D_800BD094->h42 = 0;
    D_800BD094->h44 = 0;
    D_800BD094->h4C = 0x1000;
    D_800BD094->h54 = 0;
    D_800BD094->h56 = 0;
    D_800BD094->w48 = *(int *)((char *)s0 + 0x28);
    do {
        D_800BD094->b58[i] = 0;
        i++;
    } while (i < 12);
    i = 0;
    do {
        D_800BD094->b64[i] = 0;
        i++;
    } while (i < 12);
    D_800BD098->p0 = s1;
    v = s1[0x21];
    D_800BD098->w14 = v;
    s0->f4E = v;
    if (*(int *)((char *)D_800BCE60 + 0x394) >= 2) {
        D_800BD098->w14 = 30;
        s0->f4E = 30;
    }
    D_800BD098->w8 = s1[0x1D];
    D_800BD098->wC = *(short *)((char *)s1 + 0x80);
    D_800BD098->w18 = -1;
    D_800BD098->w10 = *(short *)((char *)s1 + 0x82);
    D_800BD098->w1C = s1[0x1E];
    D_800BD098->w4 = *(short *)((char *)s1 + 0x7C);
    v = D_800B3B28[*(unsigned char *)((char *)D_800BCE60 + 0x3AA)];
    if (v < D_800BD098->w4)
        D_800BD098->w4 = v;
    D_800BD098->w20 = 0;
    D_800BD098->w24 = 0;
    D_800BD098->w28 = 0;
    D_800BD098->w2C = 0x7FFFFFFF;
    D_800BD098->h30 = 0;
    D_800BD098->h32 = 0;
    D_800BD098->h34 = 0;
    D_800BD098->w38 = 0;
    func_80030178();
}
