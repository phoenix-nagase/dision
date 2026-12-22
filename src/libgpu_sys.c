#include "common.h"
#include "psyq/string.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern void (*D_80192F24)(char *, ...);
extern char D_80122A88[];
extern char D_80122A40[];
extern void func_80125D2C(char *name, RECT *r);

extern int func_80127B38(int (*func)(), unsigned long *param, int size, int cbdata);   /* _addque2 */
void func_80127A24(unsigned int);   /* _ctl */
void func_80127A9C(unsigned long *p);   /* _cwc */
int func_80127258(unsigned int *, int);   /* _otc */
int func_80127AE4(int value);   /* _param */
int func_80127240(void);   /* _status */
int func_80128308(void);   /* get_alarm */
unsigned int func_8012710C(short x, short y);   /* get_ce */
unsigned int func_80127074(short x, short y);   /* get_cs */
unsigned int gpuDrawModeWord(int dfe, int dtd, unsigned int tpage);   /* get_mode */
unsigned int func_801271A4(short x, short y);   /* get_ofs */
unsigned int func_801271C0(RECT *tw);   /* get_tw */
extern int D_80193068;   /* gpu_alarm_count */
extern int D_80193064;   /* gpu_alarm_vsync */
extern unsigned char D_801C9D48[0x100];   /* gpu_ctlbuf */
extern volatile unsigned int *D_80193038;   /* gpu_dma_bcr_reg */
extern volatile unsigned int *D_8019303C;   /* gpu_dma_chcr_reg */
extern volatile unsigned int *D_8019304C;   /* gpu_dma_dpcr_reg */
extern volatile unsigned int *D_80193034;   /* gpu_dma_madr_reg */
extern GpuDriver *D_80192F20;   /* gpu_driver_ptr */
extern GpuEnv D_80192F28;   /* gpu_env */
extern volatile unsigned int *D_8019302C;   /* gpu_gp0_reg */
extern volatile unsigned int *D_80193030;   /* gpu_gp1_reg */
extern volatile unsigned int *D_80193044;   /* gpu_otc_bcr_reg */
extern volatile unsigned int *D_80193048;   /* gpu_otc_chcr_reg */
extern volatile unsigned int *D_80193040;   /* gpu_otc_madr_reg */
void func_801282D4(void);   /* set_alarm */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", ResetGraph);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", SetGraphDebug);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229A0);
extern char D_801229A0[];

int SetGraphQueue(int enable)
{
    int old = D_80192F28.que;

    if (D_80192F28.debug >= 2)
        D_80192F24(D_801229A0, enable);
    if (enable != D_80192F28.que) {
        D_80192F20->reset(1);
        D_80192F28.que = enable;
        DMACallback(2, 0);
    }
    return old;
}

int GetGraphDebug(void) {
    return D_80192F28.debug;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229B4);
extern char D_801229B4[];

u_int DrawSyncCallback(void (*func)(void))
{
    u_int old;

    if (D_80192F28.debug >= 2)
        D_80192F24(D_801229B4, func);
    old = D_80192F28.drawsync_cb;
    D_80192F28.drawsync_cb = (u_int)func;
    return old;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", SetDispMask);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229E4);
extern char D_801229E4[];

int DrawSync(int mode)
{
    if (D_80192F28.debug >= 2)
        D_80192F24(D_801229E4, mode);
    return D_80192F20->sync(mode);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80125D2C);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A1C);

extern char D_80122A1C[];

int ClearImage(RECT *rect, u_char r, u_char g, u_char b)
{
    func_80125D2C(D_80122A1C, rect);
    return D_80192F20->addque2(D_80192F20->clr, rect, 8, (b << 16) | (g << 8) | r);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A28);
extern char D_80122A28[];

int ClearImage2(RECT *rect, u_char r, u_char g, u_char b)
{
    u32 blue, green;

    func_80125D2C(D_80122A28, rect);
    blue = b << 16;
    green = (g << 8) | 0x80000000;
    return D_80192F20->addque2(D_80192F20->clr, rect, 8,
                                blue | green | r);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A34);

extern char D_80122A34[];

int LoadImage(RECT *rect, u_long *p)
{
    func_80125D2C(D_80122A34, rect);
    return D_80192F20->addque2(D_80192F20->dws, rect, 8, p);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A40);

int StoreImage(RECT *rect, u_long *p)
{
    func_80125D2C(D_80122A40, rect);
    return D_80192F20->addque2(D_80192F20->drs, rect, 8, p);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A4C);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", MoveImage);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", ClearOTag);

extern u_long gpuOrderEnd[5];
extern u_long gpuOrderLink[5];

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A70);
extern char D_80122A70[];

u_long *ClearOTagR(u_long *ot, int n)
{
    if (D_80192F28.debug >= 2)
        D_80192F24(D_80122A70, ot, n);
    D_80192F20->otc(ot, n);
    gpuOrderLink[0] = ((u_long)gpuOrderEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)gpuOrderLink & 0xFFFFFF;
    return ot;
}

void DrawPrim(void *p) {
    int n = ((P_TAG *)p)->len;
    D_80192F20->sync(0);
    D_80192F20->cwb((u32 *)p + 1, n);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A88);

void DrawOTag(u_long *p)
{
    char *drv;
    void *arg;
    void (*func)();

    if (D_80192F28.debug >= 2) {
        D_80192F24(D_80122A88, p);
    }

    drv = (char *)D_80192F20;
    arg = *(void **)(drv + 0x18);
    func = *(void (**)())(drv + 0x8);
    func(arg, p, 0, 0);
}

extern void func_80126DE4(DR_ENV *, DRAWENV *);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A9C);

extern char D_80122A9C[];

DRAWENV *PutDrawEnv(DRAWENV *env)
{
    if (D_80192F28.debug >= 2)
        D_80192F24(D_80122A9C, (u_long *)env);
    func_80126DE4(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    D_80192F20->addque2(D_80192F20->cwc, &env->dr_env, 0x40, 0);
    memcpy(&D_80192F28.drawenv, env, sizeof(DRAWENV));
    return env;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122AB4);
extern char D_80122AB4[];

void DrawOTagEnv(u_long *p, DRAWENV *env)
{
    if (D_80192F28.debug >= 2)
        D_80192F24(D_80122AB4, p, env);
    func_80126DE4(&env->dr_env, env);
    env->dr_env.tag = (env->dr_env.tag & 0xFF000000) | ((u_long)p & 0xFFFFFF);
    D_80192F20->addque2(D_80192F20->cwc, &env->dr_env, 0x40, 0);
    memcpy(&D_80192F28.drawenv, env, sizeof(DRAWENV));
}

DRAWENV *GetDrawEnv(DRAWENV *arg) {
    memcpy(arg, &D_80192F28.drawenv, 0x5C);
    return arg;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", PutDispEnv);

DISPENV *GetDispEnv(DISPENV *arg) {
    memcpy(arg, (const void *)&D_80192F28.dispenv, 0x14);
    return arg;
}

/* Calls entry 13 of the driver table and returns the top bit of its result. */
int GetODE(void) {
    return (unsigned int)D_80192F20->status() >> 31;
}

/* SetTexWindow: packet that sets the texture window. */
void SetTexWindow(DR_TWIN *p, RECT *tw) {
    setlen(p, 2);
    p->code[0] = func_801271C0(tw);
    p->code[1] = 0;
}

/* SetDrawArea: packet that sets the drawing area to rect. */
void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = func_80127074(r->x, r->y);
    p->code[1] = func_8012710C(r->x + r->w - 1, r->y + r->h - 1);
}

/* SetDrawOffset: packet that sets the drawing offset to at. */
void SetDrawOffset(DR_OFFSET *p, u_short *at) {
    setlen(p, 2);
    p->code[0] = func_801271A4(at[0], at[1]);
    p->code[1] = 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", SetPriority);

void SetDrawStp(DR_PRIO *p, int enabled)
{
    setlen(p, 2);
    if (enabled)
        p->code[0] = 0xE6000001;
    else
        p->code[0] = 0xE6000000;
    p->code[1] = 0;
}

/* SetDrawMode: packet that sets the drawing mode and texture window. */
void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw) {
    setlen(p, 2);
    p->code[0] = gpuDrawModeWord(dfe, dtd, tpage & 0xFFFF);
    p->code[1] = func_801271C0(tw);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", SetDrawEnv);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80126DE4);

unsigned int gpuDrawModeWord(int dfe, int dtd, unsigned int tpage)
{
    unsigned int page, mode;

    mode = dtd ? 0xE1000200 : 0xE1000000;
    page = tpage & 0x9FF;
    return (mode | (dfe ? 0x400 : 0)) | page;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127074);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_8012710C);

unsigned int func_801271A4(short x, short y)
{
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

/* get_tw */
unsigned int func_801271C0(RECT *tw)
{
    int t[4];

    if (tw != 0) {
        t[0] = (tw->x & 0xFF) >> 3;
        t[2] = (-tw->w & 0xFF) >> 3;
        t[1] = (tw->y & 0xFF) >> 3;
        t[3] = (-tw->h & 0xFF) >> 3;

        return (t[1] << 15) | 0xE2000000 | (t[0] << 10) | (t[3] << 5) | t[2];
    }

    return 0;
}

/* _status */
int func_80127240(void) {
    return *D_80193030;
}

/* _otc */
/* Clears an ordering table of n entries by DMA channel 6, linking each entry to the one below it; returns n, or -1 on timeout. */
int func_80127258(unsigned int *ot, int n) {
    unsigned int off;
    *D_8019304C |= 0x08000000;
    *D_80193048 = 0;
    off = n * 4 - 4;
    *D_80193040 = (unsigned int)ot + off;
    *D_80193044 = n;
    *D_80193048 = 0x11000002;
    func_801282D4();
    while (*D_80193048 & 0x01000000) {
        if (func_80128308()) return -1;
    }
    return n;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127338);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127568);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_801277A4);

/* _ctl */
void func_80127A24(unsigned int value) {
    *D_80193030 = value;
    D_801C9D48[value >> 24] = (signed char) value;
}

int func_80127A48(int index)
{
    return D_801C9D48[index];
}

int func_80127A5C(unsigned int *p, int n)
{
    int i;

    i = n - 1;
    *D_80193030 = 0x04000000;
    if (n != 0) {
        do {
            unsigned int word = *p++;
            *D_8019302C = word;
        } while (--i != -1);
    }
    return 0;
}

/* _cwc */
/* Writes a transfer request to the hardware registers. */
void func_80127A9C(unsigned long *p) {
    *D_80193030 = 0x04000002;
    *D_80193034 = (unsigned int)p;
    *D_80193038 = 0;
    *D_8019303C = 0x01000401;
}

/* _param */
int func_80127AE4(int value) {
    *D_80193030 = value | 0x10000000;
    return *D_8019302C & 0xFFFFFF;
}

/* _addque */
void func_80127B14(int (*func)(), unsigned long *param, int cbdata) {
    func_80127B38(func, param, 0, cbdata);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127B38);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127DE8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128048);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128198);

/* set_alarm */
void func_801282D4(void) {
    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128308);

int func_8012844C(int a0) {
    *D_80193030 = 0x10000007;
    if ((*D_8019302C & 0xFFFFFF) != 2) {
        *D_8019302C = (*D_80193030 & 0x3FFF) | 0xE1001000;
        (void)*D_8019302C;
        return 0;
    }
    if (!(a0 & 8)) {
        return 1;
    }
    *D_80193030 = 0x09000001;
    return 2;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", LoadImage2);

extern void func_80128904(void);

int StoreImage2(RECT *rect, u_long *pixels)
{
    func_80125D2C(D_80122A40, rect);
    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;
    while ((*D_8019303C & 0x01000000) || !(*D_80193030 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    D_80192F20->drs(rect, pixels);
    return 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", MoveImage2);

int DrawOTag2(u_long *ot)
{
    if (D_80192F28.debug >= 2)
        D_80192F24(D_80122A88, ot);
    D_80193064 = VSync(-1) + 0xF0;
    D_80193068 = 0;
    while ((*D_8019303C & 0x01000000) || !(*D_80193030 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    D_80192F20->cwc(ot);
    return 0;
}

extern void func_80127DE8(void);

void func_80128904(void)
{
    DMACallback(2, func_80127DE8);
}

void func_8012892C(unsigned char *p, int c, unsigned int n)
{
    unsigned int remaining = n - 1;

    if (n != 0) {
        do {
            *p++ = c;
        } while (remaining-- != 0);
    }
}
