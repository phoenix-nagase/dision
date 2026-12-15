/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 840, built 804 (130 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

struct PadData_8002685C {
    u8 a;
    u8 b;
    u8 table[8];
    u16 c;
};

struct PadWork_8002685C {
    u8 port;
    u8 phase;
    u8 state;
    u8 pad;
    struct PadData_8002685C *ptr;
    u8 act[6];
};

extern int PadGetState(int port);
extern int PadInfoMode(int port, int info, int param);
extern int PadInfoAct(int port, int act, int info);
extern int PadSetMainMode(int port, int mode, int param);
extern int PadSetActAlign(int port, u8 *table);
extern int func_80026694(int a0);
extern int func_80026700(int a0);
extern int func_80026754(int a0);
extern int func_800267F0(u8 *a0);
extern u8 *D_800BCB84;

int func_8002685C(struct PadWork_8002685C *w)
{
    int port;
    int ret;
    int state;
    int mode1;
    int mode2;
    int i;
    int j;
    int count;
    int r;
    short buf[8];
    u8 actbuf[3];

    port = w->port;
    ret = 0;
    state = PadGetState(port);
    mode1 = PadInfoMode(port, 1, ret);
    mode2 = PadInfoMode(port, 2, ret);
    w->state = state;
    if (state == 0) {
        w->ptr->a = 0;
        w->ptr->b = 0;
        w->ptr->c = 0;
        w->phase = 0;
        return ret;
    }
    switch (w->phase) {
    case 0:
        if (state == 2) {
            w->ptr->a = func_80026694(mode1);
            w->ptr->b = D_800BCB84[0xCC] & 1;
            ret = mode1;
            PadSetActAlign(port, (u8 *)w->ptr + 2);
            w->ptr->c = mode2;
            return ret;
        }
        if (state == 6) {
            mode2 = PadInfoMode(port, 4, -1);
            for (i = 7; i >= 0; i--) {
                buf[i] = 0;
            }
            if (mode2 > 0) {
                for (i = 0; i < mode2 && i < 7; i++) {
                    buf[i] = PadInfoMode(port, 4, i);
                }
            }
            state = func_80026628((int)buf);
            mode1 = func_80026700(state);
            r = func_80026754(state);
            w->ptr->a = state;
            PadSetMainMode(port, mode1, r);
            w->ptr->b = 0;
            w->phase = 1;
            return ret;
        }
        break;
    case 1:
        if (state == 6) {
            mode1 = 0;
            w->act[5] = 0xFF;
            w->act[4] = 0xFF;
            w->act[3] = 0xFF;
            w->act[2] = 0xFF;
            w->act[1] = 0xFF;
            w->act[0] = 0xFF;
            mode2 = PadInfoAct(port, -1, 0);
            if (ret < (mode2 & 0xFF)) {
                for (i = 0; i < (mode2 & 0xFF) && i < 6; i++) {
                    actbuf[0] = PadInfoAct(port, i, 1);
                    actbuf[1] = PadInfoAct(port, i, 2);
                    actbuf[2] = PadInfoAct(port, i, 3);
                    r = func_800267F0(actbuf);
                    if (r) {
                        w->act[mode1 & 0xFF] = i;
                        mode1++;
                    }
                    w->ptr->b |= r;
                }
            }
            PadSetActAlign(port, w->act);
            w->phase = 2;
            return ret;
        }
        break;
    case 2:
        if (state == 2) {
            count = 0;
            r = w->ptr->b;
            for (j = 0; j < 6; j++) {
                if ((r >> j) & 1) {
                    count++;
                }
            }
            ret = mode1;
            PadSetActAlign(port, (u8 *)w->ptr + 2);
            w->ptr->c = mode2;
            return ret;
        }
        break;
    default:
        w->phase = 0;
        return ret;
    }
    return ret;
}
