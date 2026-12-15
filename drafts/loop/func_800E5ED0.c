/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 184, built 188 (43 word(s) differ word by word) */
#include "common.h"

extern char D_800CCE1C[];
extern char D_800CCE24[];

typedef struct { short a; short b; int c; } S_8;
typedef struct { int f0, f1, f2, f3, f4, f5; } S_80200000;
extern S_80200000 D_80200000;

void func_800AA9CC();
int func_800AF3D8();
void func_800AF408();
void func_800AF418();

void func_800E5ED0(void)
{
    S_8 s;
    int id;

    s = *(S_8 *)D_800CCE1C;
    s.b = 0;
    D_80200000.f0 = 0x10;
    D_80200000.f1 = 2;
    D_80200000.f2 = 0x2580C;
    D_80200000.f3 = 0;
    D_80200000.f4 = 0x1E00140;
    func_800AA9CC(&s, 0x80200014, 0x2580C, 0x1E00140);
    id = func_800AF3D8(D_800CCE24, 0x202);
    func_800AF408(id, 0x80200000, 0x4B014);
    func_800AF418(id);
}
