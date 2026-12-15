/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 60, built 64 (11 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCEAC;
extern void func_800798A8(int);
extern void func_80054EBC(int);

void func_80031F64(int arg)
{
    func_800798A8(arg);
    func_80054EBC(*(int *)(D_800BCEAC + arg * 4 + 0x218));
}
