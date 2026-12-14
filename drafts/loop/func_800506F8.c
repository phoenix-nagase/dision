/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 40, built 44 (7 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"

extern char D_800BCEC0[];

void func_800506F8(int i)
{
	char *p = D_800BCEC0 + i * 184;
	p[0x3D] = 0;
	p[0x63] = 0;
}
