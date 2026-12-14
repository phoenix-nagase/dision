#ifndef ACE3_FUNCTIONS_H
#define ACE3_FUNCTIONS_H

/* Prototypes of the functions of the game program (ACE3.BIN in jpn1). */

#include "structs.h"

u32 func_8002B5FC(void);
u_long *func_8002D3F4(u_long *arg0, u_long *arg1);
void func_80030778(SVECTOR *arg0, MATRIX *arg1);
void func_800308F0(SVECTOR *arg0, MATRIX *arg1);
void func_80032F18(s32 arg0, s32 arg1);
s32 func_800582F8(void);
void func_8005AE8C(void);
void func_8005B234(void);
void func_8006477C(s32 arg0, s32 arg1);
Unk800BD080_C8 *func_800685C0(s32 arg0, void *arg1, void *arg2, s32 arg3);
void func_800765B0(void *arg0, s32 *arg1, void *arg2, s32 arg3, Unk80076924 *arg4);
void func_8007786C(Unk800BCE54_28 *arg0);
s32 func_80083DFC(void *arg0, void *arg1);
s32 func_800A70E8(void);
int rand(void);
int abs(int);

#endif /* ACE3_FUNCTIONS_H */
