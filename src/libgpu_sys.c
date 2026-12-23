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
#include "gpu_ports.h"
#include "gpu_environment.h"

extern int (*D_80192F24)(const char *, ...);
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
unsigned int func_8012710C(int x, int y);   /* get_ce */
unsigned int func_80127074(int x, int y);   /* get_cs */
unsigned int gpuDrawModeWord(int dfe, int dtd, unsigned int tpage);   /* get_mode */
unsigned int func_801271A4(short x, short y);   /* get_ofs */
unsigned int func_801271C0(RECT *tw);   /* get_tw */
extern GpuDriver *D_80192F20;   /* gpu_driver_ptr */
/* ALIAS: Unsigned reads of the GPU width and height at offsets 4 and 6. */
extern unsigned short D_80192F2C, D_80192F2E;
void func_801282D4(void);   /* set_alarm */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", ResetGraph);

/* FAKE(section): Keep the format string in the word-aligned SYS pool. */
static const char D_80122974[] __attribute__((section(".rodata"))) =
    "SetGraphDebug:level:%d,type:%d reverse:%d\n";

int SetGraphDebug(int level)
{
    unsigned char *debug = &gpuEnv.debug;
    int old = *debug;

    /* FAKE(expr): The volatile store keeps the debug byte reload for logging. */
    *(volatile unsigned char *)debug = level;
    if ((unsigned char)level)
        D_80192F24(D_80122974, *debug, gpuEnv.type, gpuEnv.reverse);
    return old;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229A0);
extern char D_801229A0[];

int SetGraphQueue(int enable)
{
    int old = gpuEnv.que;

    if (gpuEnv.debug >= 2)
        D_80192F24(D_801229A0, enable);
    if (enable != gpuEnv.que) {
        D_80192F20->reset(1);
        gpuEnv.que = enable;
        DMACallback(2, 0);
    }
    return old;
}

int GetGraphDebug(void) {
    return gpuEnv.debug;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229B4);
extern char D_801229B4[];

u_int DrawSyncCallback(void (*func)(void))
{
    u_int old;

    if (gpuEnv.debug >= 2)
        D_80192F24(D_801229B4, func);
    old = gpuEnv.drawsync_cb;
    gpuEnv.drawsync_cb = (u_int)func;
    return old;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229D0);
extern char D_801229D0[];
void func_8012892C(unsigned char *p, int c, unsigned int n);

void SetDispMask(int mask)
{
    if (gpuEnv.debug >= 2)
        D_80192F24(D_801229D0, mask);
    if (!mask)
        func_8012892C((unsigned char *)&gpuEnv.dispenv, -1, sizeof(DISPENV));
    D_80192F20->ctl(mask ? 0x03000000 : 0x03000001);
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_801229E4);
extern char D_801229E4[];

int DrawSync(int mode)
{
    if (gpuEnv.debug >= 2)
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

extern char D_80122A4C[];
extern u32 gpuMovePacket[5];

int MoveImage(RECT *rect, int x, int y)
{
    func_80125D2C(D_80122A4C, rect);
    if (!rect->w || !rect->h)
        return -1;
    gpuMovePacket[2] = *(u32 *)rect;
    gpuMovePacket[3] = ((u32)y << 16) | (x & 0xFFFF);
    gpuMovePacket[4] = *((u32 *)rect + 1);
    return D_80192F20->addque2(D_80192F20->cwc, gpuMovePacket, sizeof(gpuMovePacket), 0);
}

extern u_long gpuOrderEnd[5];
extern u_long gpuOrderLink[5];

/* FAKE(section): gas pads the SDK string pool by eight bytes with .rdata. */
static const char D_80122A58[24] __attribute__((section(".rodata"), aligned(4))) = "ClearOTag(%08x,%d)...\n";

u_long *ClearOTag(u_long *ot, int n)
{
    if (gpuEnv.debug >= 2)
        D_80192F24(D_80122A58, ot, n);
    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    gpuOrderLink[0] = ((u_long)gpuOrderEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)gpuOrderLink & 0xFFFFFF;
    return ot;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122A70);
extern char D_80122A70[];

u_long *ClearOTagR(u_long *ot, int n)
{
    if (gpuEnv.debug >= 2)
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

    if (gpuEnv.debug >= 2) {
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
    if (gpuEnv.debug >= 2)
        D_80192F24(D_80122A9C, (u_long *)env);
    func_80126DE4(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    D_80192F20->addque2(D_80192F20->cwc, &env->dr_env, 0x40, 0);
    memcpy(&gpuEnv.drawenv, env, sizeof(DRAWENV));
    return env;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122AB4);
extern char D_80122AB4[];

void DrawOTagEnv(u_long *p, DRAWENV *env)
{
    if (gpuEnv.debug >= 2)
        D_80192F24(D_80122AB4, p, env);
    func_80126DE4(&env->dr_env, env);
    env->dr_env.tag = (env->dr_env.tag & 0xFF000000) | ((u_long)p & 0xFFFFFF);
    D_80192F20->addque2(D_80192F20->cwc, &env->dr_env, 0x40, 0);
    memcpy(&gpuEnv.drawenv, env, sizeof(DRAWENV));
}

DRAWENV *GetDrawEnv(DRAWENV *arg) {
    memcpy(arg, &gpuEnv.drawenv, 0x5C);
    return arg;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", PutDispEnv);

DISPENV *GetDispEnv(DISPENV *arg) {
    memcpy(arg, (const void *)&gpuEnv.dispenv, 0x14);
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
    p->code[1] = func_8012710C((short)(r->x + r->w - 1), (short)(r->y + r->h - 1));
}

/* SetDrawOffset: packet that sets the drawing offset to at. */
void SetDrawOffset(DR_OFFSET *p, u_short *at) {
    setlen(p, 2);
    p->code[0] = func_801271A4(at[0], at[1]);
    p->code[1] = 0;
}

void SetPriority(DR_PRIO *p, int test, int set)
{
    u_long cmd;
    setlen(p, 2);
    cmd = test ? 0xE6000002 : 0xE6000000;
    p->code[0] = cmd | (set ? 1 : 0);
    p->code[1] = 0;
}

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

unsigned int func_80127074(int x, int y)
{
    /* FAKE(var): Keep the unsigned clamp result separate for the signed copy before packing. */
    unsigned short clipped;
    short left;

    if ((short)x >= 0) {
        int over = (short)x > gpuEnv.w - 1;
        unsigned short width = D_80192F2C;
        clipped = over ? width - 1 : x;
    } else {
        clipped = 0;
    }
    left = clipped;

    if ((short)y >= 0) {
        int over = (short)y > gpuEnv.h - 1;
        unsigned short height = D_80192F2E;
        y = over ? height - 1 : y;
    } else {
        y = 0;
    }

    return 0xE3000000 | ((y & 1023) << 10) | (left & 1023);
}

unsigned int func_8012710C(int x, int y)
{
    /* FAKE(var): Keep the unsigned clamp result separate for the signed copy before packing. */
    unsigned short clipped;
    short right;

    if ((short)x >= 0) {
        int over = (short)x > gpuEnv.w - 1;
        unsigned short width = D_80192F2C;
        clipped = over ? width - 1 : x;
    } else {
        clipped = 0;
    }
    right = clipped;

    if ((short)y >= 0) {
        int over = (short)y > gpuEnv.h - 1;
        unsigned short height = D_80192F2E;
        y = over ? height - 1 : y;
    } else {
        y = 0;
    }

    return 0xE4000000 | ((y & 1023) << 10) | (right & 1023);
}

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
    return *gpuGp1;
}

/* _otc */
/* Clears an ordering table of n entries by DMA channel 6, linking each entry to the one below it; returns n, or -1 on timeout. */
int func_80127258(unsigned int *ot, int n) {
    unsigned int off;
    *gpuDmaPriority |= 0x08000000;
    *gpuOtcControl = 0;
    off = n * 4 - 4;
    *gpuOtcAddress = (unsigned int)ot + off;
    *gpuOtcBlock = n;
    *gpuOtcControl = 0x11000002;
    func_801282D4();
    while (*gpuOtcControl & 0x01000000) {
        if (func_80128308()) return -1;
    }
    return n;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127338);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127568);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_801277A4);

/* _ctl */
void func_80127A24(unsigned int value) {
    *gpuGp1 = value;
    gpuControlBytes[value >> 24] = (signed char) value;
}

int func_80127A48(int index)
{
    return gpuControlBytes[index];
}

int func_80127A5C(unsigned int *p, int n)
{
    int i;

    i = n - 1;
    *gpuGp1 = 0x04000000;
    if (n != 0) {
        do {
            unsigned int word = *p++;
            *gpuGp0 = word;
        } while (--i != -1);
    }
    return 0;
}

/* _cwc */
/* Writes a transfer request to the hardware registers. */
void func_80127A9C(unsigned long *p) {
    *gpuGp1 = 0x04000002;
    *gpuDmaAddress = (unsigned int)p;
    *gpuDmaBlock = 0;
    *gpuDmaControl = 0x01000401;
}

/* _param */
int func_80127AE4(int value) {
    *gpuGp1 = value | 0x10000000;
    return *gpuGp0 & 0xFFFFFF;
}

/* _addque */
void func_80127B14(int (*func)(), unsigned long *param, int cbdata) {
    func_80127B38(func, param, 0, cbdata);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127B38);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127DE8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128048);

extern void func_80127DE8(void);

/* _sync */
int func_80128198(int mode)
{
    int n;

    if (mode == 0) {
        func_801282D4();
        while (gpuQueueIn != gpuQueueOut) {
            func_80127DE8();
            if (func_80128308()) {
                return -1;
            }
        }
        while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
            if (func_80128308()) {
                return -1;
            }
        }
        return 0;
    }
    n = (gpuQueueIn - gpuQueueOut) & 0x3F;
    if (n) {
        func_80127DE8();
    }
    if (((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) && !n)
        return 1;
    return n;
}

/* set_alarm */
void func_801282D4(void) {
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128308);

int func_8012844C(int a0) {
    *gpuGp1 = 0x10000007;
    if ((*gpuGp0 & 0xFFFFFF) != 2) {
        *gpuGp0 = (*gpuGp1 & 0x3FFF) | 0xE1001000;
        (void)*gpuGp0;
        return 0;
    }
    if (!(a0 & 8)) {
        return 1;
    }
    *gpuGp1 = 0x09000001;
    return 2;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libgpu_sys", D_80122B1C);
extern char D_80122B1C[];
extern void func_80128904(void);

int LoadImage2(RECT *rect, u_long *pixels)
{
    func_80125D2C(D_80122B1C, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    D_80192F20->dws(rect, pixels);
    return 0;
}

int StoreImage2(RECT *rect, u_long *pixels)
{
    func_80125D2C(D_80122A40, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    D_80192F20->drs(rect, pixels);
    return 0;
}

int MoveImage2(RECT *rect, int x, int y)
{
    func_80125D2C(D_80122A4C, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    if (!rect->w || !rect->h)
        return -1;
    gpuMovePacket[2] = *(u32 *)rect;
    gpuMovePacket[3] = ((u32)y << 16) | (x & 0xFFFF);
    gpuMovePacket[4] = *((u32 *)rect + 1);
    D_80192F20->cwc(gpuMovePacket);
    return 0;
}

int DrawOTag2(u_long *ot)
{
    if (gpuEnv.debug >= 2)
        D_80192F24(D_80122A88, ot);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, func_80128904);
    D_80192F20->cwc(ot);
    return 0;
}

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
