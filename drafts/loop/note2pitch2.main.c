/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 104, built 108 (25 word(s) differ word by word) */
#include "common.h"

extern struct {
    signed char f0;
    unsigned char pad[4];
    unsigned char f5;
} D_801CEBDF;

extern unsigned char *D_801CEBD0;
extern int SsPitchFromNote(int, int, int, int);

int note2pitch2(short note, short pitch)
{
    unsigned char *p;
    p = D_801CEBD0 + ((short)((signed char)D_801CEBDF.f5 + ((signed char)D_801CEBDF.f0 << 4)) << 5);
    return SsPitchFromNote(note, pitch, p[4], p[5]) & 0xFFFF;
}
