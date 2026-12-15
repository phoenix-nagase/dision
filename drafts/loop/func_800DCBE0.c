/* z-ai/glm-5.3-flash, round 3 of 6: 9 word(s) differ */
#include "common.h"

typedef struct { u8 pad[0x84]; short f84; short f86; } St_80112DC4;
typedef struct { u8 pad[1]; u8 b1; } St_80112DDC;

extern St_80112DC4 *D_80112DC4;
extern void (*D_8010B358[])();
extern St_80112DDC *D_80112DDC;

extern void func_800DEDF0(int, int);
extern void func_800DEE08(int, int, int, int);
extern void func_80100FC4(void);

void func_800DCBE0(void) {
    St_80112DDC *p;
    St_80112DC4 *q;
    D_8010B358[D_80112DC4->f86]();
    if (D_80112DC4->f84 == 7) {
        func_800DEDF0(1, 0);
        p = D_80112DDC;
        q = *(St_80112DC4 * volatile *)&D_80112DC4; /* reloaded after the call */
        q->f84 = 0;
        p->b1 = p->b1 + 1;
        func_800DEE08(1, 1, 0, 0x1E);
        func_80100FC4();
    }
}
