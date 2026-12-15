/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 480, built 524 (123 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

extern u8 *D_800BCB84;
extern int PadChkVsync(void);
extern void func_80026BA4(u16 *p, u8 *q);

void func_80026E84(void)
{
    u16 *p;
    u16 h;
    int i;
    int s2;

    if (PadChkVsync() == 0)
        return;

    p = (u16 *)D_800BCB84;
    h = *p;
    i = 0;

    if ((~h & 0xFF) == 0xFF && (h >> 8) == 0x80) {
        p = (u16 *)(D_800BCB84 + 2);
        s2 = 0x44;
        i++;
        do {
            func_80026BA4(p, D_800BCB84 + s2);
            p += 4;
            s2 += 0x10;
        } while (i++ < 4);
        i--;
    } else {
        func_80026BA4(p, D_800BCB84 + 0x44 + i * 0x10);
        p += 4;
        i++;
        if (i < 4) {
            s2 = 0x44 + i * 0x10;
            i++;
            do {
                *p = 0xFFFF;
                func_80026BA4(p, D_800BCB84 + s2);
                p += 4;
                s2 += 0x10;
            } while (i++ < 4);
        }
        i--;
    }

    p = (u16 *)(D_800BCB84 + 0x22);
    h = *p;

    if ((~h & 0xFF) == 0xFF && (h >> 8) == 0x80) {
        if (i < 8) {
            p = (u16 *)(D_800BCB84 + 0x24);
            s2 = 0x44 + i * 0x10;
            i++;
            do {
                func_80026BA4(p, D_800BCB84 + s2);
                p += 4;
                s2 += 0x10;
            } while (i++ < 8);
        }
    } else {
        func_80026BA4(p, D_800BCB84 + 0x44 + i * 0x10);
        p += 4;
        i++;
        if (i < 8) {
            s2 = 0x44 + i * 0x10;
            i++;
            do {
                *p = 0xFFFF;
                func_80026BA4(p, D_800BCB84 + s2);
                p += 4;
                s2 += 0x10;
            } while (i++ < 8);
        }
    }
}
