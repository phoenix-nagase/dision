/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 244, built 248 (59 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern struct S6570 { unsigned char f0; unsigned char f1; unsigned short f2; } D_800C6570[];
extern unsigned char soundQueueReadIndex;
extern unsigned char soundQueueWriteIndex;

void func_8002F2CC(void)
{
    struct S6570 *p;
    int c;
    short t;

    c = soundQueueReadIndex;
    p = &D_800C6570[c];
    if (p->f1 != 0xFF) {
        if (D_800C5830[c].b != 0)
            return;
        p->f1 = 0xFF;
        p->f0 = 0xFF;
        p->f2 = -1;
        soundQueueReadIndex = (soundQueueReadIndex + 1) & 0x1F;
    } else {
        t = p->f2;
        if (t == -1) {
            soundQueueWriteIndex = c;
        } else if ((~*(int *)gameDisplayState) & 0x20000000) {
            if (t == 0)
                p->f1 = playGameSample(p->f0);
            p->f2 = p->f2 - 1;
        }
    }
}
