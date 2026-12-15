/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 160, built 164 (37 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8002DB4C(void);
extern void func_8002E6DC(void *, void *, int);
extern void func_8002E84C(int, void *, int);
extern void func_8002E8DC(int, void *);
extern void func_8002EA24(int, int);
extern void func_8002F0D4(int, int);
extern char *D_800BCE54;

void func_8002F3C0(int a1, int a2, int a3)
{
    char buf[0x20];
    int h;
    void *p;

    h = func_8002DB4C();
    if (h == 0xFF)
        return;

    p = *(void **)(D_800BCE54 + 0x28);
    func_8002E6DC(buf, (char *)p + 4, a2);
    func_8002E84C(h, buf, a3 & 0xFF);
    func_8002E8DC(h, buf);
    func_8002EA24(h, *(short *)(buf + 0x1A));
    func_8002F0D4(h, (rand() & 0x3FF) - 0x200);
}
