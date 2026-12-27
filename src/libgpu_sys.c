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

extern int (*gpuDebugPrint)(const char *, ...);
extern void func_80125D2C(const char *name, RECT *r);

extern int func_801277A4(RECT *rect, u_long *pixels);   /* _drs */
extern int func_80128048(int mode);   /* _reset */
extern int func_80127B38(int (*func)(), unsigned long *param, int size, int cbdata);   /* _addque2 */
void gpuWriteControl(unsigned int);   /* _ctl */
void gpuStartLinkedListDma(void *p);   /* _cwc */
int gpuClearReverseOrderingTable(unsigned int *, int);   /* _otc */
int gpuQueryParameter(int value);   /* _param */
int gpuReadStatus(void);   /* _status */
int func_80128308(void);   /* get_alarm */
unsigned int gpuDrawAreaEndWord(int x, int y);   /* get_ce */
unsigned int gpuDrawAreaStartWord(int x, int y);   /* get_cs */
unsigned int gpuDrawModeWord(int dfe, int dtd, unsigned int tpage);   /* get_mode */
unsigned int gpuDrawOffsetWord(short x, short y);   /* get_ofs */
unsigned int gpuTextureWindowWord(RECT *tw);   /* get_tw */
/* ALIAS: Unsigned reads of the GPU width and height at offsets 4 and 6. */
extern unsigned short gpuFrameWidth, gpuFrameHeight;
void gpuArmTimeout(void);   /* set_alarm */

/* FAKE(section): SYS needs word alignment in .rodata. The assembler
 * pads .rdata to 16 bytes. Keep the pool before the assembly includes
 * so that a switch to .text cannot split it. */
#define GPU_SYS_STRING __attribute__((section(".rodata"), aligned(4)))
const char gpuSysRevision[] GPU_SYS_STRING =
    "$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $";
const char gpuResetTablesFormat[] GPU_SYS_STRING = "ResetGraph:jtb=%08x,env=%08x\n";
const char gpuResetGraphFormat[] GPU_SYS_STRING = "ResetGraph(%d)...\n";
static const char gpuSetGraphDebugFormat[] GPU_SYS_STRING = "SetGraphDebug:level:%d,type:%d reverse:%d\n";
static const char gpuSetGraphQueFormat[] GPU_SYS_STRING = "SetGrapQue(%d)...\n";
static const char gpuDrawSyncCallbackFormat[] GPU_SYS_STRING = "DrawSyncCallback(%08x)...\n";
static const char gpuSetDispMaskFormat[] GPU_SYS_STRING = "SetDispMask(%d)...\n";
static const char gpuDrawSyncFormat[] GPU_SYS_STRING = "DrawSync(%d)...\n";
const char gpuBadRectFormat[] GPU_SYS_STRING = "%s:bad RECT";
const char gpuRectCoordsFormat[] GPU_SYS_STRING = "(%d,%d)-(%d,%d)\n";
const char gpuLabelPrefixFormat[] GPU_SYS_STRING = "%s:";
static const char gpuClearImageName[] GPU_SYS_STRING = "ClearImage";
static const char gpuClearImage2Name[] GPU_SYS_STRING = "ClearImage2";
static const char gpuLoadImageName[] GPU_SYS_STRING = "LoadImage";
static const char gpuStoreImageName[] GPU_SYS_STRING = "StoreImage";
static const char gpuMoveImageName[] GPU_SYS_STRING = "MoveImage";
static const char gpuClearOTagFormat[] GPU_SYS_STRING = "ClearOTag(%08x,%d)...\n";
static const char gpuClearOTagRFormat[] GPU_SYS_STRING = "ClearOTagR(%08x,%d)...\n";
static const char gpuDrawOTagFormat[] GPU_SYS_STRING = "DrawOTag(%08x)...\n";
static const char gpuPutDrawEnvFormat[] GPU_SYS_STRING = "PutDrawEnv(%08x)...\n";
static const char gpuDrawOTagEnvFormat[] GPU_SYS_STRING = "DrawOTagEnv(%08x,&08x)...\n";
const char gpuDispEnvFormat[] GPU_SYS_STRING = "PutDispEnv(%08x)...\n";
const char gpuTimeoutFormat[] GPU_SYS_STRING = "GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n";
static const char gpuLoadImage2Name[] GPU_SYS_STRING = "LoadImage2";
#undef GPU_SYS_STRING

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", ResetGraph);

int SetGraphDebug(int level)
{
    unsigned char *debug = &gpuEnv.debug;
    int old = *debug;

    /* FAKE(expr): The volatile store keeps the debug byte reload for logging. */
    *(volatile unsigned char *)debug = level;
    if ((unsigned char)level)
        gpuDebugPrint(gpuSetGraphDebugFormat, *debug, gpuEnv.type, gpuEnv.reverse);
    return old;
}

int SetGraphQueue(int enable)
{
    int old = gpuEnv.que;

    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuSetGraphQueFormat, enable);
    if (enable != gpuEnv.que) {
        gpuActiveDriver->reset(1);
        gpuEnv.que = enable;
        DMACallback(2, 0);
    }
    return old;
}

int GetGraphDebug(void) {
    return gpuEnv.debug;
}

u_int DrawSyncCallback(void (*func)(void))
{
    u_int old;

    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuDrawSyncCallbackFormat, func);
    old = (u_int)gpuEnv.drawsync_cb;
    gpuEnv.drawsync_cb = func;
    return old;
}

void gpuFillBytes(unsigned char *p, int c, unsigned int n);

void SetDispMask(int mask)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuSetDispMaskFormat, mask);
    if (!mask)
        gpuFillBytes((unsigned char *)&gpuEnv.dispenv, -1, sizeof(DISPENV));
    gpuActiveDriver->ctl(mask ? 0x03000000 : 0x03000001);
}

int DrawSync(int mode)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuDrawSyncFormat, mode);
    return gpuActiveDriver->sync(mode);
}

void func_80125D2C(const char *name, RECT *r)
{
    switch (gpuEnv.debug) {
    case 1:
        if (r->w > gpuEnv.w || r->w + r->x > gpuEnv.w ||
            r->y > gpuEnv.h || r->y + r->h > gpuEnv.h ||
            r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            gpuDebugPrint(gpuBadRectFormat, name);
            /* FAKE(goto): both debug levels share the coordinate print tail. */
            goto report;
        }
        return;
    case 2:
        gpuDebugPrint(gpuLabelPrefixFormat, name);
        break;
    default:
        return;
    }
report:
    {
        /* FAKE(asm): keep the SDK coordinate loads in a1, a2, a3, v1 order. */
        register int x __asm__("$5");
        register int y __asm__("$6");
        register int w __asm__("$7");
        register int h __asm__("$3");
        x = r->x;
        y = r->y;
        w = r->w;
        h = r->h;
        gpuDebugPrint(gpuRectCoordsFormat, x, y, w, h);
    }
}

int ClearImage(RECT *rect, u_char r, u_char g, u_char b)
{
    func_80125D2C(gpuClearImageName, rect);
    return gpuActiveDriver->addque2(gpuActiveDriver->clr, rect, 8, (b << 16) | (g << 8) | r);
}

int ClearImage2(RECT *rect, u_char r, u_char g, u_char b)
{
    u32 blue, green;

    func_80125D2C(gpuClearImage2Name, rect);
    blue = b << 16;
    green = (g << 8) | 0x80000000;
    return gpuActiveDriver->addque2(gpuActiveDriver->clr, rect, 8,
                                blue | green | r);
}

int LoadImage(RECT *rect, u_long *p)
{
    func_80125D2C(gpuLoadImageName, rect);
    return gpuActiveDriver->addque2(gpuActiveDriver->dws, rect, 8, p);
}

int StoreImage(RECT *rect, u_long *p)
{
    func_80125D2C(gpuStoreImageName, rect);
    return gpuActiveDriver->addque2(gpuActiveDriver->drs, rect, 8, p);
}

extern u32 gpuMovePacket[5];

int MoveImage(RECT *rect, int x, int y)
{
    func_80125D2C(gpuMoveImageName, rect);
    if (!rect->w || !rect->h)
        return -1;
    gpuMovePacket[2] = *(u32 *)rect;
    gpuMovePacket[3] = ((u32)y << 16) | (x & 0xFFFF);
    gpuMovePacket[4] = *((u32 *)rect + 1);
    return gpuActiveDriver->addque2(gpuActiveDriver->cwc, gpuMovePacket, sizeof(gpuMovePacket), 0);
}

extern u_long gpuOrderEnd[5];
extern u_long gpuOrderLink[5];

u_long *ClearOTag(u_long *ot, int n)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuClearOTagFormat, ot, n);
    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }
    gpuOrderLink[0] = ((u_long)gpuOrderEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)gpuOrderLink & 0xFFFFFF;
    return ot;
}

u_long *ClearOTagR(u_long *ot, int n)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuClearOTagRFormat, ot, n);
    gpuActiveDriver->otc(ot, n);
    gpuOrderLink[0] = ((u_long)gpuOrderEnd & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)gpuOrderLink & 0xFFFFFF;
    return ot;
}

void DrawPrim(void *p) {
    int n = ((P_TAG *)p)->len;
    gpuActiveDriver->sync(0);
    gpuActiveDriver->cwb((u32 *)p + 1, n);
}

void DrawOTag(u_long *p)
{
    if (gpuEnv.debug >= 2) {
        gpuDebugPrint(gpuDrawOTagFormat, p);
    }
    gpuActiveDriver->addque2(gpuActiveDriver->cwc, p, 0, 0);
}

extern void gpuBuildQueuedDrawEnv(DR_ENV *, DRAWENV *);

DRAWENV *PutDrawEnv(DRAWENV *env)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuPutDrawEnvFormat, (u_long *)env);
    gpuBuildQueuedDrawEnv(&env->dr_env, env);
    env->dr_env.tag |= 0xFFFFFF;
    gpuActiveDriver->addque2(gpuActiveDriver->cwc, &env->dr_env, 0x40, 0);
    memcpy(&gpuEnv.drawenv, env, sizeof(DRAWENV));
    return env;
}

void DrawOTagEnv(u_long *p, DRAWENV *env)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuDrawOTagEnvFormat, p, env);
    gpuBuildQueuedDrawEnv(&env->dr_env, env);
    env->dr_env.tag = (env->dr_env.tag & 0xFF000000) | ((u_long)p & 0xFFFFFF);
    gpuActiveDriver->addque2(gpuActiveDriver->cwc, &env->dr_env, 0x40, 0);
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
    return (unsigned int)gpuActiveDriver->status() >> 31;
}

/* SetTexWindow: packet that sets the texture window. */
void SetTexWindow(DR_TWIN *p, RECT *tw) {
    setlen(p, 2);
    p->code[0] = gpuTextureWindowWord(tw);
    p->code[1] = 0;
}

/* SetDrawArea: packet that sets the drawing area to rect. */
void SetDrawArea(DR_AREA *p, RECT *r) {
    setlen(p, 2);
    p->code[0] = gpuDrawAreaStartWord(r->x, r->y);
    p->code[1] = gpuDrawAreaEndWord((short)(r->x + r->w - 1), (short)(r->y + r->h - 1));
}

/* SetDrawOffset: packet that sets the drawing offset to at. */
void SetDrawOffset(DR_OFFSET *p, u_short *at) {
    setlen(p, 2);
    p->code[0] = gpuDrawOffsetWord(at[0], at[1]);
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
    p->code[1] = gpuTextureWindowWord(tw);
}

void SetDrawEnv(DR_ENV *out, DRAWENV *src)
{
    DRAWENV *env = src;
    DR_ENV *packet = out;
    union { RECT rect; u32 words[2]; } bg;
    int n, height;
    unsigned short clipped, rawHeight;

    packet->code[0] = gpuDrawAreaStartWord(env->clip.x, env->clip.y);
    packet->code[1] = gpuDrawAreaEndWord((short)(env->clip.w + env->clip.x - 1),
                                    (short)(env->clip.y + env->clip.h - 1));
    packet->code[2] = gpuDrawOffsetWord(env->ofs[0], env->ofs[1]);
    packet->code[3] = gpuDrawModeWord(env->dfe, env->dtd, env->tpage);
    packet->code[4] = gpuTextureWindowWord(&env->tw);
    packet->code[5] = 0xE6000000;
    n = 7;   /* Packet word zero is the link and length. */
    if (env->isbg) {
        bg.rect.x = env->clip.x;
        bg.rect.y = env->clip.y;
        bg.rect.w = env->clip.w;
        bg.rect.h = env->clip.h;
        if (bg.rect.w >= 0) {
            int over = bg.rect.w > gpuEnv.w - 1;
            unsigned short limit = gpuFrameWidth;
            clipped = over ? limit - 1 : bg.rect.w;
        } else {
            clipped = 0;
        }
        bg.rect.w = clipped;
        /* The high half of the GPU size word is the signed height.
         * Keep the original halfword for the in-range packet value. */
        height = (int)bg.words[1] >> 16;
        rawHeight = bg.rect.h;
        if (height >= 0) {
            int over = height > gpuEnv.h - 1;
            unsigned short limit = gpuFrameHeight;
            clipped = over ? limit - 1 : rawHeight;
        } else {
            clipped = 0;
        }
        bg.rect.h = clipped;
        bg.rect.x = bg.rect.x - env->ofs[0];
        bg.rect.y = bg.rect.y - env->ofs[1];
        ((u_long *)packet)[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        ((u_long *)packet)[n++] = bg.words[0];
        ((u_long *)packet)[n++] = bg.words[1];
    }
    setlen(packet, n - 1);
}

void gpuBuildQueuedDrawEnv(DR_ENV *out, DRAWENV *src)
{
    DRAWENV *env = src;
    DR_ENV *packet = out;
    union { RECT rect; u32 words[2]; } bg;
    int n, height;
    unsigned short clipped, rawHeight;

    packet->code[0] = gpuDrawAreaStartWord(env->clip.x, env->clip.y);
    packet->code[1] = gpuDrawAreaEndWord((short)(env->clip.w + env->clip.x - 1),
                                    (short)(env->clip.y + env->clip.h - 1));
    packet->code[2] = gpuDrawOffsetWord(env->ofs[0], env->ofs[1]);
    packet->code[3] = gpuDrawModeWord(env->dfe, env->dtd, env->tpage);
    packet->code[4] = gpuTextureWindowWord(&env->tw);
    packet->code[5] = 0xE6000000;
    n = 7;   /* Packet word zero is the link and length. */
    if (env->isbg) {
        bg.rect.x = env->clip.x;
        bg.rect.y = env->clip.y;
        bg.rect.w = env->clip.w;
        bg.rect.h = env->clip.h;
        if (bg.rect.w >= 0) {
            int over = bg.rect.w > gpuEnv.w - 1;
            unsigned short limit = gpuFrameWidth;
            clipped = over ? limit - 1 : bg.rect.w;
        } else {
            clipped = 0;
        }
        bg.rect.w = clipped;
        /* The high half of the GPU size word is the signed height.
         * Keep the original halfword for the in-range packet value. */
        height = (int)bg.words[1] >> 16;
        rawHeight = bg.rect.h;
        if (height >= 0) {
            int over = height > gpuEnv.h - 1;
            unsigned short limit = gpuFrameHeight;
            clipped = over ? limit - 1 : rawHeight;
        } else {
            clipped = 0;
        }
        bg.rect.h = clipped;
        if ((bg.rect.x & 0x3F) || (bg.rect.w & 0x3F)) {
            bg.rect.x = bg.rect.x - env->ofs[0];
            bg.rect.y = bg.rect.y - env->ofs[1];
            ((u_long *)packet)[n++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)packet)[n++] = bg.words[0];
            ((u_long *)packet)[n++] = bg.words[1];
        } else {
            ((u_long *)packet)[n++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            ((u_long *)packet)[n++] = bg.words[0];
            ((u_long *)packet)[n++] = bg.words[1];
        }
    }
    setlen(packet, n - 1);
}

unsigned int gpuDrawModeWord(int dfe, int dtd, unsigned int tpage)
{
    unsigned int page, mode;

    mode = dtd ? 0xE1000200 : 0xE1000000;
    page = tpage & 0x9FF;
    return (mode | (dfe ? 0x400 : 0)) | page;
}

unsigned int gpuDrawAreaStartWord(int x, int y)
{
    /* FAKE(var): Keep the unsigned clamp result separate for the signed copy before packing. */
    unsigned short clipped;
    short left;

    if ((short)x >= 0) {
        int over = (short)x > gpuEnv.w - 1;
        unsigned short width = gpuFrameWidth;
        clipped = over ? width - 1 : x;
    } else {
        clipped = 0;
    }
    left = clipped;

    if ((short)y >= 0) {
        int over = (short)y > gpuEnv.h - 1;
        unsigned short height = gpuFrameHeight;
        y = over ? height - 1 : y;
    } else {
        y = 0;
    }

    return 0xE3000000 | ((y & 1023) << 10) | (left & 1023);
}

unsigned int gpuDrawAreaEndWord(int x, int y)
{
    /* FAKE(var): Keep the unsigned clamp result separate for the signed copy before packing. */
    unsigned short clipped;
    short right;

    if ((short)x >= 0) {
        int over = (short)x > gpuEnv.w - 1;
        unsigned short width = gpuFrameWidth;
        clipped = over ? width - 1 : x;
    } else {
        clipped = 0;
    }
    right = clipped;

    if ((short)y >= 0) {
        int over = (short)y > gpuEnv.h - 1;
        unsigned short height = gpuFrameHeight;
        y = over ? height - 1 : y;
    } else {
        y = 0;
    }

    return 0xE4000000 | ((y & 1023) << 10) | (right & 1023);
}

unsigned int gpuDrawOffsetWord(short x, short y)
{
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

/* get_tw */
unsigned int gpuTextureWindowWord(RECT *tw)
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
int gpuReadStatus(void) {
    return *gpuGp1;
}

/* _otc */
/* Clears an ordering table of n entries by DMA channel 6, linking each entry to the one below it; returns n, or -1 on timeout. */
int gpuClearReverseOrderingTable(unsigned int *ot, int n) {
    unsigned int off;
    *gpuDmaPriority |= 0x08000000;
    *gpuOtcControl = 0;
    off = n * 4 - 4;
    *gpuOtcAddress = (unsigned int)ot + off;
    *gpuOtcBlock = n;
    *gpuOtcControl = 0x11000002;
    gpuArmTimeout();
    while (*gpuOtcControl & 0x01000000) {
        if (func_80128308()) return -1;
    }
    return n;
}

extern u32 gpuClearPacket[9];
extern u32 gpuRestorePacket[4];

int gpuClearVramRect(RECT *r, u_long color)
{
    u_short width, height, rawWidth, rawHeight;
    int w, h;

    /* Compare the signed dimensions in the packed size word and
     * preserve each in-range halfword when writing back the RECT. */
    w = (short)((u32 *)r)[1];
    rawWidth = r->w;
    if (w >= 0) {
        int over = w > gpuEnv.w - 1;
        unsigned short limit = gpuFrameWidth;
        width = over ? limit - 1 : rawWidth;
    } else {
        width = 0;
    }
    r->w = width;
    h = (int)((u32 *)r)[1] >> 16;
    rawHeight = r->h;
    if (h >= 0) {
        int over = h > gpuEnv.h - 1;
        unsigned short limit = gpuFrameHeight;
        height = over ? limit - 1 : rawHeight;
    } else {
        height = 0;
    }
    r->h = height;

    if ((r->x & 0x3F) || (r->w & 0x3F)) {
        gpuClearPacket[0] = ((unsigned int)gpuRestorePacket & 0xFFFFFF) | 0x8000000;
        gpuClearPacket[1] = 0xE3000000;
        gpuClearPacket[2] = 0xE4FFFFFF;
        gpuClearPacket[3] = 0xE5000000;
        gpuClearPacket[4] = 0xE6000000;
        gpuClearPacket[5] = (0xE1000000 | (*gpuGp1 & 0x7FF)) | ((color >> 31) << 10);
        gpuClearPacket[6] = ((unsigned)color & 0xFFFFFF) | 0x60000000;
        gpuClearPacket[7] = ((u32 *)r)[0];
        gpuClearPacket[8] = ((u32 *)r)[1];
        gpuRestorePacket[0] = 0x3FFFFFF;
        gpuRestorePacket[1] = gpuQueryParameter(3) | 0xE3000000;
        gpuRestorePacket[2] = gpuQueryParameter(4) | 0xE4000000;
        gpuRestorePacket[3] = gpuQueryParameter(5) | 0xE5000000;
    } else {
        gpuClearPacket[0] = 0x5FFFFFF;
        gpuClearPacket[1] = 0xE6000000;
        gpuClearPacket[2] = (0xE1000000 | (*gpuGp1 & 0x7FF)) | ((color >> 31) << 10);
        gpuClearPacket[3] = ((unsigned)color & 0xFFFFFF) | 0x2000000;
        gpuClearPacket[4] = ((u32 *)r)[0];
        gpuClearPacket[5] = ((u32 *)r)[1];
    }
    gpuStartLinkedListDma(gpuClearPacket);
    return 0;
}

int gpuUploadVramRect(RECT *rect, u_long *pixels)
{
    /* This path selects the A0 upload command. The B0 case remains in SYS. */
    int mode = 0;
    int words, blocks;
    int remaining, count;
    u_short clipped, rawWidth, rawHeight;
    int w, h;

    gpuArmTimeout();

    /* Compare signed dimensions and retain the original packet halfwords. */
    w = (short)((u32 *)rect)[1];
    rawWidth = rect->w;
    if (w >= 0) {
        u_short limit = gpuFrameWidth;
        clipped = rawWidth;
        if (w > gpuEnv.w)
            clipped = limit;
    } else {
        clipped = 0;
    }
    rect->w = clipped;
    h = (int)((u32 *)rect)[1] >> 16;
    rawHeight = rect->h;
    if (h >= 0) {
        u_short limit = gpuFrameHeight;
        clipped = rawHeight;
        if (h > gpuEnv.h)
            clipped = limit;
    } else {
        clipped = 0;
    }
    rect->h = clipped;

    /* Round an odd pixel count up to a word. Apply the sign correction
     * before shifting to preserve signed division toward zero. */
    count = rect->w * rect->h + 1;
    count += (u_int)count >> 31;
    words = count >> 1;
    remaining = words >> 4;
    if (words <= 0)
        return -1;
    count = remaining;
    remaining = words - count * 16;
    blocks = count;

    while (!(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    *gpuGp1 = 0x04000000;
    *gpuGp0 = 0x01000000;
    *gpuGp0 = mode ? 0xB0000000 : 0xA0000000;
    *gpuGp0 = ((u32 *)rect)[0];
    *gpuGp0 = ((u32 *)rect)[1];

    /* Transfer the partial block through GP0 before starting DMA. */
    while (remaining--) {
        u_long word = *pixels++;
        *gpuGp0 = word;
    }
    if (blocks) {
        *gpuGp1 = 0x04000002;
        *gpuDmaAddress = (u_int)pixels;
        *gpuDmaBlock = (blocks << 16) | 0x10;
        *gpuDmaControl = 0x01000201;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_801277A4);

/* _ctl */
void gpuWriteControl(unsigned int value) {
    *gpuGp1 = value;
    gpuControlBytes[value >> 24] = (signed char) value;
}

int gpuReadCachedControlByte(int index)
{
    return gpuControlBytes[index];
}

int gpuWriteCommandWords(unsigned int *p, int n)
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
void gpuStartLinkedListDma(void *p) {
    *gpuGp1 = 0x04000002;
    *gpuDmaAddress = (unsigned int)p;
    *gpuDmaBlock = 0;
    *gpuDmaControl = 0x01000401;
}

/* _param */
int gpuQueryParameter(int value) {
    *gpuGp1 = value | 0x10000000;
    return *gpuGp0 & 0xFFFFFF;
}

/* _addque */
void gpuSubmitNoCopy(int (*func)(), unsigned long *param, int cbdata) {
    func_80127B38(func, param, 0, cbdata);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127B38);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80127DE8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128048);

extern void func_80127DE8(void);

/* _sync */
int gpuSyncQueue(int mode)
{
    int n;

    if (mode == 0) {
        gpuArmTimeout();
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
void gpuArmTimeout(void) {
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_sys", func_80128308);

int gpuProbeType(int a0) {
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

extern void gpuRestoreQueueDmaCallback(void);

int LoadImage2(RECT *rect, u_long *pixels)
{
    func_80125D2C(gpuLoadImage2Name, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, gpuRestoreQueueDmaCallback);
    gpuActiveDriver->dws(rect, pixels);
    return 0;
}

int StoreImage2(RECT *rect, u_long *pixels)
{
    func_80125D2C(gpuStoreImageName, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, gpuRestoreQueueDmaCallback);
    gpuActiveDriver->drs(rect, pixels);
    return 0;
}

int MoveImage2(RECT *rect, int x, int y)
{
    func_80125D2C(gpuMoveImageName, rect);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, gpuRestoreQueueDmaCallback);
    if (!rect->w || !rect->h)
        return -1;
    gpuMovePacket[2] = *(u32 *)rect;
    gpuMovePacket[3] = ((u32)y << 16) | (x & 0xFFFF);
    gpuMovePacket[4] = *((u32 *)rect + 1);
    gpuActiveDriver->cwc(gpuMovePacket);
    return 0;
}

int DrawOTag2(u_long *ot)
{
    if (gpuEnv.debug >= 2)
        gpuDebugPrint(gpuDrawOTagFormat, ot);
    gpuDeadline = VSync(-1) + 0xF0;
    gpuPollCount = 0;
    while ((*gpuDmaControl & 0x01000000) || !(*gpuGp1 & 0x04000000)) {
        if (func_80128308())
            return -1;
    }
    DMACallback(2, gpuRestoreQueueDmaCallback);
    gpuActiveDriver->cwc(ot);
    return 0;
}

void gpuRestoreQueueDmaCallback(void)
{
    DMACallback(2, func_80127DE8);
}

void gpuFillBytes(unsigned char *p, int c, unsigned int n)
{
    unsigned int remaining = n - 1;

    if (n != 0) {
        do {
            *p++ = c;
        } while (remaining-- != 0);
    }
}

GpuDriver gpuDriverTable = {
    gpuSysRevision,
    gpuSubmitNoCopy,   /* addque */
    func_80127B38,   /* addque2 */
    gpuClearVramRect,   /* clr */
    gpuWriteControl,   /* ctl */
    gpuWriteCommandWords,   /* cwb */
    gpuStartLinkedListDma,   /* cwc */
    func_801277A4,   /* drs */
    gpuUploadVramRect,   /* dws */
    func_80127DE8,   /* exeque */
    gpuReadCachedControlByte,   /* getctl */
    gpuClearReverseOrderingTable,   /* otc */
    gpuQueryParameter,   /* param */
    func_80128048,   /* reset */
    gpuReadStatus,   /* status */
    gpuSyncQueue    /* sync */
};
