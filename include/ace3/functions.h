#ifndef ACE3_FUNCTIONS_H
#define ACE3_FUNCTIONS_H

/* Prototypes of the functions of the game program (ACE3.BIN in jpn1). */

#include "structs.h"

u32 func_8002B5FC(void);
u_long *func_8002D3F4(u_long *arg0, u_long *arg1);
void func_8002DDA8(s32 arg0);
void func_80030778(SVECTOR *arg0, MATRIX *arg1);
void func_800308F0(SVECTOR *arg0, MATRIX *arg1);
void func_80032F18(s32 arg0, s32 arg1);
s32 func_800582F8(void);
void func_8005AE8C(void);
void func_8005B234(void);
void func_8005C680(s32 *arg0, u_long *arg1, void *arg2);
void func_8005CB48(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D000(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D468(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D998(s32 *arg0, u_long *arg1, void *arg2);
void func_8005DE40(s32 *arg0, u_long *arg1, void *arg2);
void func_8005E018(s32 *arg0, u_long *arg1, void *arg2);
void func_800626E0(void *arg0, Unk1F800000 *arg1);
void func_80062BD4(void *arg0, Unk1F800000 *arg1);
void func_800637B0(void *arg0, Unk1F800000 *arg1);
void func_80063F80(void);
void func_80063FCC(void);
void func_80064400(Unk80063E4C *arg0, s32 arg1);
void func_8006447C(Unk80063E4C *arg0, s32 arg1);
void func_8006477C(s32 arg0, s32 arg1);
void func_80064CB4(s32 arg0);
void func_80064D98(Unk80063E4C *arg0, s32 arg1);
void func_80065598(Unk80063E4C *arg0, s32 arg1);
void func_80065D8C(Unk80063E4C *arg0, s32 arg1);
void func_800660F8(Unk80063E4C *arg0, s32 arg1);
void func_800662B4(void);
void func_80066590(Unk80063E4C *arg0);
u_long *func_80066A9C(s32 arg0, s32 *arg1, s32 *arg2, u_long *arg3);
void func_80066C18(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_80066C80(void *arg0, Unk1F800000 *arg1);
void func_80066DCC(Unk80066DCC *arg0, Unk1F800000 *arg1);
void func_80067088(void *arg0, Unk1F800000 *arg1);
Unk80067380 *func_80067144(Unk80067380 *arg0);
extern Unk80067380 *func_80067380(Unk80067380 *arg0);
void func_80067494(s32 arg0, Unk80067380 *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6);
Unk800BD080_C8 *func_800685C0(s32 arg0, void *arg1, void *arg2, s32 arg3);
void func_8006B034(s32 arg0, Unk80071770 *arg1, void *arg2, s32 arg3);
void func_80076274(void);
void func_800765B0(void *arg0, s32 *arg1, void *arg2, s32 arg3, Unk80076924 *arg4);
void func_8007786C(Unk800BCE54_28 *arg0);
extern void func_800793C4(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2);
s32 func_80083DFC(void *arg0, void *arg1);
s32 func_800A70E8(void);
void func_800A7138(s32 arg0);
int rand(void);
int abs(int);

#endif /* ACE3_FUNCTIONS_H */
