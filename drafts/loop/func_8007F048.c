/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 176, built 172 (43 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void applyReplayGunEffect(int, int);
extern void dispatchRecordedPositionEffect(int);
extern void func_8007FB24(int);
extern void func_8007FCA0(int);

void func_8007F048(int *arg)
{
    int v;

    v = *arg & 0xF;
    switch (v)
    {
    case 1:
        applyReplayGunEffect((*arg >> 9) & 0xFF, (*arg >> 17) & 0xFFF);
        break;
    case 3:
        dispatchRecordedPositionEffect(*(unsigned char *)((char *)arg + 4));
        break;
    case 4:
        func_8007FB24(*(unsigned char *)((char *)arg + 3));
        break;
    case 5:
        func_8007FCA0(*(unsigned char *)((char *)arg + 3));
        break;
    }
}
