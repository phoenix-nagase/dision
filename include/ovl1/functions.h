#ifndef OVL1_FUNCTIONS_H
#define OVL1_FUNCTIONS_H

/* Prototypes of the functions of overlay 1 (ACE.BPB entry 1). */

#include "structs.h"
#include "psyq/kernel.h"

extern TILE *drawMenuBox(MenuBox *q, TILE *p, u_long *ot);
extern void uploadTimAt(u_long *, short, short, short, short);
extern void uploadTim(void *tim);
/* The list uploader passes the count again. The resident routine reads it from the list. */
extern s32 **relocateOffsetList(void *, ...);
extern void *func_80027410(s32);
extern void func_80027538(s32);
extern int func_8002877C(char *buf, char *fmt, void *ap);
extern void func_8002B428(void);
extern s32 func_8002B504(void);
extern int func_8002B528(void);
extern s32 func_8002C580(s32);
extern s32 func_8002C63C(s32 *, s32);
extern void func_8002C6A8(s32, s32);
extern void func_8002C82C(s32 *, s32, s32, void (*)(s32));
extern void func_8002C8D8(Unk800DD9D0_7C *, s32, void (*)(s32));
extern void func_8002D96C(char *);
extern void func_8002DA94(void);
extern void func_8002DB4C(s32);
/* The game program's func_8009B904; the overlay's split has it as data. */
extern void D_8009B904(s32 result);
extern void func_800A2098(int);
extern s32 func_800AA8E0(RECT *rect, u_long *p);
/* The game program's SetDrawMode. */
extern void func_800AC7F8(DR_MODE *, int, int, int, RECT *);
extern int func_800AD808(int);
/* The game program's strcmp, strcpy, printf, sprintf, nextfile and firstfile. */
extern s32 func_800ADE38(char *, char *);
extern char *func_800ADEA8(char *, char *);
extern s32 func_800ADEF8(char *);
extern s32 func_800ADFB8(char *, ...);
extern s32 func_800AE8F8(char *, char *, ...);
extern void func_800AF338(int);
extern s32 func_800AF358(void *);
extern s32 func_800AF3E8(s32, s32, s32);
extern s32 func_800AF3F8(s32, s32, s32);
extern struct DIRENTRY *func_800AF428(struct DIRENTRY *);
extern int func_800AF438(int);
extern struct DIRENTRY *func_800AF5F8(char *, struct DIRENTRY *);
/* The game program's OpenEvent, EnableEvent, EnterCriticalSection and
   ExitCriticalSection. */
extern s32 func_800AF328(u32, s32, s32, void *);
extern s32 func_800AF368(s32);
extern void func_800AF3B8(void);
extern void func_800AF3C8(void);
/* The game program's open, write and close. */
extern s32 func_800AF3D8(char *, s32);
extern s32 func_800AF408(s32, void *, s32);
extern s32 func_800AF418(s32);
extern void func_800AFD08(void *, int);
extern u8 *sortMissionRanks(u8 *);
void func_800D181C(void);
s32 func_800D713C(s32, s32, u32, s32);
extern s32 func_800CCFA4(void);
extern void func_800CD1A0(void);
extern void func_800CE3F4(void);
extern s32 func_800D2BA0(void);
extern int resetCardPorts(void);
extern s32 func_800D3D60(void);
extern s32 func_800D3D90(s32 i);
extern s32 func_800D3EA8(s32, s32);
extern s32 func_800D4140(void);
extern void func_800D4158(void);
extern void func_800D41C8(void);
extern void func_800D47B8(s32);
extern void func_800D4808(u8 *);
extern void allocateCardBuffers(void);
extern int func_800CCE38(int **, int **);
extern void buildCardHeader(s32 **, s32 *);
extern void initializeCardIndex(void);
extern void initializeCardSlots(void);
extern void func_800D5548(void);
extern int func_800D59C0(int, int);
extern char *saveDifficultyName(u8);
extern char *formatSaveTime(u8);
extern char *saveMissionName(u8);
extern char *saveUnitName(u8);
extern int occupiedAccountMask(void);
extern char *saveControlName(int);
extern int func_800D5E74(int a0);
extern s32 func_800D6604(s32, s32);
extern s32 func_800D6AB4(s32, s32, s32);
extern void func_800D5550(void);
extern void func_800D56E0(void);
extern void func_800D58B0(void);
extern char *func_800D5970(s32 arg0);
extern s32 func_800D5EC4(s32);
extern void func_800D5F6C(void);
extern s32 func_800D64C4(s32 arg0);
extern s32 func_800D6814(s32, s32);
extern s32 func_800D6D78(s32 arg0, s32 arg1);
extern s32 func_800D6F04(s32, s32, s32);
extern void func_800D7C40(s32, s32);
extern void func_800D7C60(s32, s32, s32);
extern void func_800D7C88(s32);
extern void func_800D7CD4(s32);
extern void func_800D7CE4(s32, s32, s32);
extern s32 func_800D7D08(s32);
extern void func_800D8094(short *a0, short *a1);
extern void func_800D80C0(void);
extern void beginMenuText(u_long *);
extern s32 func_800D82A4(u8);
extern void func_800D8980(u8 *str);
extern void func_800D8AA0(char *);
extern void func_800D8BA8(s32);
extern void func_800D8CEC(s32);
extern void *func_800D9024(LineQ *q, void *p, u_long *ot);
extern void *func_800D90E8(LineQ *q, void *p, u_long *ot);
extern POLY_G4 *func_800D94C4(GQuad *q, POLY_G4 *p, u_long *ot);
extern POLY_FT4 *func_800D9A08(s16, s16, s32, POLY_FT4 *);
extern void func_800DA1B8(void);
extern void initMenuAudio(void);
extern short *menuChannelSamples(int);
extern void func_800DA418(s32);
extern void func_800DA484(int);
extern void func_800DA49C(s32);
extern s32 func_800DA4DC(void);
extern void func_800DA4F4(s32 arg0);
extern u_long *func_800DA6FC(void);
extern void setMenuSlot(int, s16, s16, s16, s16);
extern void func_800DA77C(s32);
extern void func_800DA828(s32);
extern void func_800DA838(s32, s32, s32, s32);
extern int func_800DA8BC(int i);
extern void func_800DA8E0(void);
extern void func_800DA9A8(s32, s32);
extern void func_800DBB30(void);
extern void func_800DBD20(s16, s16, s32);
extern void func_800DBF6C(s32, s32, s32, s32);
extern void func_800DBFE4(void);
extern void func_800DC028(s32);
extern void func_800DC098(s32, s32);
extern void func_800DC7AC(void);
extern void func_800DC810(void);
extern s32 (*D_800DD914[])(void);
extern void func_800DC9EC(u_long *);
extern void func_800DCAA4(void);
extern int abs(int);

#endif /* OVL1_FUNCTIONS_H */
