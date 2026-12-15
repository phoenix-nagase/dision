/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 92, built 96 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_800C7170[];
void func_8004197C(int);

void func_80041920(int a0, short a1, short a2) {
    if (a0 == 0) {
        func_8004197C(1);
    } else {
        a0 = a0 - 1;
        if (*(unsigned char *)(D_800C7170 + 3) == a0) {
            return;
        }
        *(unsigned char *)(D_800C7170 + 2) = 1;
        *(short *)D_800C7170 = 0;
        *(short *)(D_800C7170 + 8) = a1;
        *(short *)(D_800C7170 + 0xA) = a2;
        *(unsigned char *)(D_800C7170 + 3) = a0;
    }
}
