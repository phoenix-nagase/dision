/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 160, built 156 (33 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8002DBE0(int);
extern void func_8002E6DC(void *, void *, int);
extern void func_8002E84C(int, void *, int);
extern void func_8002E8DC(int, void *);
extern void func_8002EA24(int, short);
extern void func_8002F0D4(int, int);
extern int D_800BCE54;

void func_8002F460(int a0, int a1, int a2)
{
    int handle;
    struct { int f0; int f1; short f2; short f3; } s;

    handle = func_8002DBE0(a0);
    if (handle != 0xFF) {
        func_8002E6DC(&s, (void *)(*(int *)((char *)&D_800BCE54 + 0x28) + 4), a1);
        func_8002E84C(handle, &s, a2 & 0xFF);
        func_8002E8DC(handle, &s);
        func_8002EA24(handle, s.f3);
        func_8002F0D4(handle, (rand() & 0x3FF) - 0x200);
    }
}
