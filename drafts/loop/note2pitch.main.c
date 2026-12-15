/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 5 word(s) differ */
#include "common.h"

extern char D_801CEBDA[];
extern int SsPitchFromNote();

unsigned short note2pitch(void)
{
    return SsPitchFromNote(D_801CEBDA[0], 0, (unsigned char)D_801CEBDA[0xE], (unsigned char)D_801CEBDA[0xF]);
}
