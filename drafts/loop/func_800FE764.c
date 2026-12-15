/* z-ai/glm-5.3-flash, round 2 of 5: 7 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char D_80111784[];

int func_800FE764(int a0, int a1)
{
    int start;
    int end;
    int i;
    int count;
    char *p;

    if (*(int *)(D_800BCE60 + 0x96C) & 0x10) {
        switch (a1) {
        case 0:
            start = 1;
            end = 10;
            break;
        case 1:
            start = 10;
            end = 18;
            break;
        case 2:
            start = 18;
            end = 26;
            break;
        case 3:
            start = 26;
            end = 31;
            break;
        case 4:
            start = 31;
            end = 37;
            break;
        default:
            return 0;
        }
        count = 0;
        p = D_800BCE60;
        for (i = start; i < end; i++) {
            if (p[0x974 + i] == 1) {
                count++;
            }
        }
    } else {
        count = D_80111784[a0 * 12 + 4];
    }
    return count;
}
