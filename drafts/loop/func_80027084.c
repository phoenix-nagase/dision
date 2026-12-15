/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

extern char D_80010030[];
extern char D_80010048[];

void func_80027084(u_long *addr, int x, int y, int x2, int y2)
{
    struct {
        TIM_IMAGE tim;
        int pad2;
        RECT rect;
    } s;
    int y2v = y2;

    if (OpenTIM(addr) != 0) {
        printf(D_80010030, *addr);
    }
    if (ReadTIM(&s.tim) == 0) {
        printf(D_80010048, *addr);
    }
    if (s.tim.caddr != 0) {
        s.rect = *s.tim.crect;
        s.rect.x = x2;
        s.rect.y = y2v;
        LoadImage(s.tim.crect = &s.rect, s.tim.caddr);
    }
    if (s.tim.paddr != 0) {
        s.rect = *s.tim.prect;
        s.rect.x = x;
        s.rect.y = y;
        LoadImage(s.tim.prect = &s.rect, s.tim.paddr);
    }
}
