/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 92, built 96 (17 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern int *D_800BCE48;
extern void SetGeomOffset(int, int);
extern int func_800A7138(int);
extern int func_80025BC8(int);
extern int SetRCnt(unsigned long, short, short);
extern int StartRCnt(unsigned long);

void func_80025DDC(void)
{
    SetGeomOffset(0, 0);
    func_800A7138(0x115);
    *D_800BCE48 = func_80025BC8(11);
    SetRCnt(0xF2000001, 0x1E00, 0x2000);
    StartRCnt(0xF2000001);
}
