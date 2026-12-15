/* claude-sonnet-5-5, round 1 of 4: size differs: retail 56, built 60 (14 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCEAC;
void func_8005B654();

void func_80031F24(int idx)
{
    func_80054EBC(*(u8 **)(D_800BCEAC + idx * 4 + 0x238));
    func_8005B654();
}
