#ifndef ACE3_FUNCTIONS_H
#define ACE3_FUNCTIONS_H

/* Prototypes of the functions of the game program (ACE3.BIN in jpn1). */

#include "structs.h"

extern char *func_8002939C(int arg);
u32 func_8002B5FC(void);
extern int func_8002C6A8(int, int);
extern void func_8002C71C(int);
void func_8002C8B8(int, int, void (*)(void));
extern void func_8002C8D8(void *, int, int);
u_long *func_8002D3F4(u_long *arg0, u_long *arg1);
void func_8002DDA8(s32 arg0);
extern int func_8002E514(int);
extern void func_8002F178(int);
extern int func_8002F500(int);
void func_80030778(SVECTOR *arg0, MATRIX *arg1);
void func_800308F0(SVECTOR *arg0, MATRIX *arg1);
void func_80032F18(s32 arg0, s32 arg1);
int func_800363B0(int, int, int, int, int, int, int, int);
extern void func_8004C998(void);
extern void func_8004E3A8(void);
s32 func_800582F8(void);
void func_8005AE8C(void);
extern void func_8005B124(void);
void func_8005B234(void);
void func_8005C680(s32 *arg0, u_long *arg1, void *arg2);
void func_8005CB48(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D000(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D468(s32 *arg0, u_long *arg1, void *arg2);
void func_8005D998(s32 *arg0, u_long *arg1, void *arg2);
void func_8005DE40(s32 *arg0, u_long *arg1, void *arg2);
void func_8005E018(s32 *arg0, u_long *arg1, void *arg2);
extern int func_8005E460(int, int, int);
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
extern void func_800684D4(void);
Unk800BD080_C8 *func_800685C0(s32 arg0, void *arg1, void *arg2, s32 arg3);
extern void func_8006AF20(void);
void func_8006B034(s32 arg0, Unk80071770 *arg1, void *arg2, s32 arg3);
extern void func_8006B110(void);
extern void func_8006B504(void);
void func_80076274(void);
void func_800765B0(void *arg0, s32 *arg1, void *arg2, s32 arg3, Unk80076924 *arg4);
void func_8007786C(Unk800BCE54_28 *arg0);
extern void func_800793C4(Unk800BCE54_28 *arg0, s32 arg1, Unk800BCE4C *arg2);
extern void func_8007BF30(void);
extern int func_8007C00C(int);
extern void func_8007C9E8(void);
extern void func_8007CEB0(void);
extern int func_8007CFA4(int, int);
extern void func_8007D7E0(void);
extern void func_8007E2B0(int, void *, int, int, int);
extern int func_8007E530(void);
Unk800BCF90_33C0 *func_8007FDB4(s32 *, int, int);
Unk800BCF90_3968 *func_80082FF0(void);
s32 func_80083DFC(void *arg0, void *arg1);
extern int func_80083F40(int, int, int);
void func_8009236C(void *, void *, void *);
extern Unk800BCF90_60C *func_80092B04(void);
extern void func_80093944(void *);
extern u_long *func_80093B2C(u_long *ot, u_long *prim, u_long *a2, int a3);
extern void func_8009423C(int);
extern void func_800962B8(int, int);
extern int func_80096A48(int);
extern void func_8009B6AC(void);
extern void SsUtReverbOff(void);
extern void SpuWrite0(int data);
extern void SpuSetTransferStartAddr(int addr);
extern long SpuSetCommonAttr(void *attr);
s32 func_800A70E8(void);
void func_800A7138(s32 arg0);
int rand(void);
int abs(int);

#endif /* ACE3_FUNCTIONS_H */
