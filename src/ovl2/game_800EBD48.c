#include "common.h"
#include "ovl2/picture_catalog.h"
#include "psyq/libapi.h"
#include "psyq/string.h"
#include "ovl2/structs.h"
#include "ovl2/menu_banks.h"
#include "ovl2/debrief.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"
#include "ace3/packets.h"

/* PROTO: uploadMenuTimsIndividually reloads the header into a1. The resident
 * routine reads the count from the list and overwrites a1. */
extern s32 **relocateOffsetList(void *list, ...);

/* Used by this file alone; defined in another. */
extern char *textureViewer;
extern PictureViewer *pictureViewer;
extern char *menuText;
struct S12 {
    char pad[0x14];
    short *p;
    char pad2[0xF34 - 0x18];
    int v;
};
extern char *menuReplay;

extern unsigned char *saveMenuState;
extern void updateMenuCardPortPolling(void);
extern POLY_FT4 *queueCounterRotatingMenuQuads(short x, short y, u_long *ot, int a, POLY_FT4 *prim);
#define SAVE_MENU ((SaveMenuState *)saveMenuState)

void runMenuPageFrame(void)
{
    switch (OVL2_GS->fE0) {
    case 0:
    case 2:
    case 3:
        SAVE_MENU->packetCursor = OVL2_GS->packetCursor;
        break;
    case 1:
    case 4:
        SAVE_MENU->packetCursor = *(int *)(panelMenuState + 8);
        break;
    }
    updateMenuCardPortPolling();
    if (OVL2_CX->deviceKind & 0x10)
        setDrawSelectionByte(0x28, 1);
    else
        setDrawSelectionByte(0x28, 0);
    if (SAVE_MENU->hidePortSelection == 0)
        setDrawSelectionByte(0x10, SAVE_MENU->port);
    else
        *(u8 *)(menuGridState[0x17] + 0x10) = 2;
    setDrawSelectionByte(0x11, 0);
    selectOverlayFont(4);
    setOverlayTextBlend(2);
    configureOverlayTextTween(1, 0xA, 0x14);
    setOverlayTextTweenTime(getMenuRampValue(0xF));
    setOverlayTextColor(0x80, 0x80, 0x80);
    setOverlayTextPosition(0x32, 0x49);
    printOverlayQuadText((((GameDisplayState *)gameDisplayState)->playerName));
    /* The page selects the bank. The PSX call discards any result. */
    ((MenuAction const *)menuPageBanks[SAVE_MENU->page])[SAVE_MENU->step]();
    if (SAVE_MENU->hideRotatingQuads != 1)
        SAVE_MENU->packetCursor = (int)queueCounterRotatingMenuQuads(0xE3, 0x157, (u_long *)OVL2_GS->activeOrderingTable, (*(int *)(gameDisplayState + 0x20) % 64) << 6, (POLY_FT4 *)SAVE_MENU->packetCursor);
    switch (OVL2_GS->fE0) {
    case 0:
    case 2:
    case 3:
        OVL2_GS->packetCursor = SAVE_MENU->packetCursor;
        break;
    case 1:
    case 4:
        *(int *)(panelMenuState + 8) = SAVE_MENU->packetCursor;
        break;
    }
    if (SAVE_MENU->exitRequest == 1) {
        closeMenuCardEventHandles();
        setDrawScriptBank((s32 **)menuGraphics[0x57], 0x1B, 0);
        OVL2_GS->viewerBank = 7;
        OVL2_GS->menuStep = 0;
        setResidentArenaCursor((int)saveMenuState);
        if (OVL2_GS->fE0 == 0) {
            switch (OVL2_CX->missionSlot) {
            case 0x14:
            case 0x23:
            case 0x28:
            case 0x2D:
                OVL2_CX->f954 = 2;
                OVL2_CX->menuModeFlags |= 1;
                OVL2_GS->f94 = 0x60000003;
                break;
            default:
                OVL2_CX->menuModeFlags &= ~1;
                break;
            }
        }
        OVL2_CX->menuModeFlags &= ~8;
    } else if (SAVE_MENU->exitRequest == 2) {
        closeMenuCardEventHandles();
        OVL2_GS->f94 = 0x60000004;
    }
}

typedef struct {
    int tag;
    u16 colors[256];
    u8 *pixels[0];
} TextureSet;

/* One 4 by 4 image upload and cache flush. Two uploads form a glyph. */
typedef struct {
    u32 tag, command;
    s16 x, y;
    u32 size, pixels[8], flush;
} GlyphLoad;

typedef struct {
    int count, frame;
    s16 *pairs; /* Glyph index, then cell index. */
} GlyphStep;

typedef struct {
    int page;
    char pad4[4];
    s16 divisor, step;
    POLY_FT4 quads[2][4];
    POLY_FT4 *next;
    RECT palette, area;
    RECT uv[4];
    RECT destinations[4];
    int count;
    int *script;
    GlyphStep *current;
    TextureSet *textures;
    s16 columns, rows, f1B4, f1B6;
    int ticks;
    char pad1BC[4];
    u8 uploads[2][0x6600];
    GlyphLoad *cursor;
    int *elapsed;
    int updates;
} TextureViewer;

#define VIEWER ((TextureViewer *)textureViewer)

typedef struct {
    int length;
    RECT rect;
    void *data;
} TimBlock;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(TextureViewer, uv) == 0x160, "viewer UV rectangles");
_Static_assert(__builtin_offsetof(TextureViewer, destinations) == 0x180, "viewer destinations");
_Static_assert(__builtin_offsetof(TextureViewer, updates) == 0xCDC8, "viewer update count");
_Static_assert(sizeof(GlyphLoad) == 52, "image upload packet");
_Static_assert(sizeof(GlyphStep) == 12, "glyph script step");
_Static_assert(__builtin_offsetof(TextureViewer, next) == 0x14C, "quad cursor");
_Static_assert(__builtin_offsetof(TextureViewer, uploads) == 0x1C0, "glyph buffers");
_Static_assert(__builtin_offsetof(TextureViewer, cursor) == 0xCDC0, "upload cursor");
_Static_assert(__builtin_offsetof(TextureViewer, updates) == 0xCDC8, "update count");
_Static_assert(__builtin_offsetof(TextureViewer, textures) == 0x1AC, "viewer textures");
_Static_assert(__builtin_offsetof(TextureSet, pixels) == 0x204, "texture pointers");
#endif

extern const char timExtension[];

/* Write an 8-bit TIM. Only the length and rectangle of each block go to disk. */
void exportViewerGlyphTim(int index)
{
    int header[2];
    TimBlock image, palette;
    char path[80];
    int fd;
    int n;

    header[0] = 0x10;
    header[1] = 9;
    palette.length = 0x20C;
    palette.rect.x = 0x300;
    palette.rect.y = 5;
    palette.rect.w = 0x100;
    palette.rect.h = 1;
    image.length = 0x4C;
    image.rect.x = 0x380;
    image.rect.y = 0x100;
    image.rect.w = 4;
    image.rect.h = 8;
    strcpy(path, "sim:\\usr\\makepack\\pta\\tim\\");
    n = strlen(path);
    path[n] = index / 1000 + '0';
    path[n + 1] = index / 100 % 10 + '0';
    path[n + 2] = index / 10 % 10 + '0';
    path[n + 3] = index % 10 + '0';
    path[n + 4] = 0;
    strcat(path, timExtension);
    fd = open(path, 0x202);
    write(fd, header, 8);
    write(fd, &palette, 0xC);
    write(fd, VIEWER->textures->colors, 0x200);
    write(fd, &image, 0xC);
    write(fd, VIEWER->textures->pixels[index], 0x40);
    close(fd);
}

/* The three bytes after the extension's terminator are present on disc. */
const char timExtension[8] = {'.', 't', 'i', 'm', 0, 1, (char)0xFD, (char)0xDD};

void initViewerQuads(void)
{
    int k, j;
    char *d;
    POLY_FT4 *p;
    unsigned short *r;
    unsigned char *c;

    for (k = 0; k < 2; k++) {
        p = (POLY_FT4 *)(textureViewer + 0xC + k * 0xA0);
        for (j = 0; j < VIEWER->count; j++) {
            d = textureViewer;
            c = (unsigned char *)(d + 0x160 + j * 8);
            r = (unsigned short *)(d + 0x180 + j * 8);
            setPolyFT4(p);
            setXYWH(p, r[0], r[1], r[2], r[3]);
            setUVWH(p, c[0], c[2], c[4], c[6]);
            p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80;
            p->tpage = 0x9E;
            p->clut = (*(unsigned short *)(textureViewer + 0x152) << 6) | ((*(unsigned short *)(textureViewer + 0x150) >> 4) & 0x3F);
            p++;
        }
    }
}

void configureViewerText(RECT *area, RECT *uv, RECT *palette, RECT *destinations, int count)
{
    int i;

    VIEWER->palette = *palette;
    VIEWER->area = *area;
    VIEWER->count = count;
    for (i = 0; i < count; i++) {
        VIEWER->uv[i] = uv[i];
        VIEWER->destinations[i] = destinations[i];
    }
    VIEWER->page = ((Ovl2Ctx *)gameDisplayState)->displayBufferIndex;
    VIEWER->current = (GlyphStep *)(VIEWER->script + 1);
    ClearImage(area, 0, 0, 0);
    for (i = 0xFF; i >= 0; i--) {
    }
    LoadImage(palette, (u_long *)VIEWER->textures->colors);
    VIEWER->columns = area->w / 8;
    VIEWER->rows = area->h / 8;
    VIEWER->f1B4 = 4;
    VIEWER->f1B6 = 4;
    VIEWER->ticks = 0;
    VIEWER->divisor = 4;
    VIEWER->step = 0;
    initViewerQuads();
    VIEWER->elapsed = 0;
    VIEWER->updates = 0;
}

int initViewerTextResource(short *area, short *uv, short *palette, short *destinations, int resource, ...)
{
    typedef struct {
        int count;
        GlyphStep steps[0];
    } GlyphScript;
    int *parts;
    int i, count;
    u32 offset;

    textureViewer = (char *)allocResidentBytes(sizeof(TextureViewer));
    parts = (int *)relocateOffsetList((void *)resource);
    VIEWER->script = (int *)parts[0];
    VIEWER->textures = (TextureSet *)parts[2];
    for (i = 0; i < *VIEWER->script; i++) {
        offset = (u32)((GlyphScript *)VIEWER->script)->steps[i].pairs;
        offset += parts[1];
        ((GlyphScript *)VIEWER->script)->steps[i].pairs = (s16 *)offset;
    }
    for (i = 0; i < VIEWER->textures->tag; i++) {
        offset = (u32)VIEWER->textures->pixels[i];
        offset += parts[3];
        VIEWER->textures->pixels[i] = (u8 *)offset;
    }

    /* Retail always reads the rectangle count, even for picture opcode 12,
       whose handler leaves this argument unset. See docs/runtime.md. */
#if __GNUC__ == 2 && !defined(__clang__)
    count = *(int *)__builtin_next_arg(resource);
#else
    {
        __builtin_va_list args;
        __builtin_va_start(args, resource);
        count = __builtin_va_arg(args, int);
        __builtin_va_end(args);
    }
#endif
    configureViewerText((RECT *)area, (RECT *)uv, (RECT *)palette, (RECT *)destinations, count);
    return *VIEWER->script;
}

void selectViewerBuffers(void)
{
    TextureViewer *base = VIEWER;

    base->next = base->quads[((Ovl2Ctx *)gameDisplayState)->displayBufferIndex];
    base->cursor = (GlyphLoad *)base->uploads[((Ovl2Ctx *)gameDisplayState)->displayBufferIndex];
}

/* Both partial stores keep the high length byte of the existing tag. */
static inline void linkGlyphs(TextureViewer *viewer, int ot, GlyphLoad *end)
{
    GlyphLoad *first = viewer->cursor;

    if (end != first) {
        GlyphLoad *last = end - 1;
        u_long old;

        linkPacketChainBlock_l(ot, first, last, old);
        viewer->cursor = end;
    }
}

/* Each half uploads eight words after the four-word image header. */
#define WRITE_GLYPH_HALF(p, src, k) \
    { \
        u32 *dst; \
        (p)->tag = ((u32)((p) + 1) << 8) >> 8 | 0x0C000000; \
        (p)->command = 0xA0000000; \
        (p)->size = 0x00040004; \
        (p)->flush = 0x01000000; \
        k = 0; \
        dst = (u32 *)(p); \
        do { \
            k++; \
            dst[4] = *(src)++; \
            dst++; \
        } while (k < 8); \
        (p)++; \
    }

int uploadViewerGlyphs(int ot)
{
    TextureViewer *b;
    GlyphLoad *p;
    int frame;
    int i, k; /* FAKE(var): Both half-glyph copies use the same counter. */
    int n;
    short *q;
    u32 *src;
    int x0, y0;
    int cell; /* FAKE(var): Reuse the cell index for the row coordinate. */
    int x;

    b = VIEWER;
    if (*b->script == 0 && *b->elapsed >= 0x1F)
        return 1;
    if (b->step >= *b->script)
        return 1;

    frame = b->ticks / b->divisor;
    b->current = (GlyphStep *)(b->script + 1) + b->step;
    p = b->cursor;

    while (frame >= b->current->frame) {
        x0 = b->area.x;
        y0 = b->area.y;
        n = b->current->count;
        q = b->current->pairs;
        for (i = 0; i < n; i++) {
            cell = q[1];
            x = x0 + (cell % b->columns) * 4;
            p[1].x = x;
            p[0].x = x;
            cell = y0 + (cell / b->columns) * 8;
            p[0].y = cell;
            p[1].y = cell + 4;
            src = (u32 *)VIEWER->textures->pixels[q[0]];
            WRITE_GLYPH_HALF(p, src, k);
            WRITE_GLYPH_HALF(p, src, k);
            q += 2;
        }

        b->step++;
        b->current = (GlyphStep *)(b->script + 1) + b->step;
        b->page = 1 - b->page;
        if (b->step >= *b->script) {
            linkGlyphs(b, ot, p);
            return 1;
        }
    }

    linkGlyphs(b, ot, p);
    return 0;
}

#undef WRITE_GLYPH_HALF

void queueViewerQuads(u_long *ot)
{
    int i;

    for (i = 0; i < VIEWER->count; i++) {
        addPrim(ot, VIEWER->next);
        VIEWER->next++;
    }
}

int stepViewerText(int a0, int *a1)
{
    int r;

    VIEWER->next = VIEWER->quads[((Ovl2Ctx *)gameDisplayState)->displayBufferIndex];
    selectViewerBuffers();
    r = uploadViewerGlyphs(a0);
    queueViewerQuads((u_long *)a0);
    VIEWER->ticks++;
    *a1 = VIEWER->step;
    VIEWER->updates++;
    return r;
}

void restorePictureArenaCursor(void) {
    setResidentArenaCursor(displayScene->streamReadSlot);
}

int copyOffsetListPointers(int **source, int **out)
{
    int *base = *source;
    int count = base[0];
    int i;

    for (i = 0; i < count; i++) {
        out[i] = base + base[i + 1] / 4;
    }
    return count;
}

int uploadMenuTimBundle(int arg)
{
    int *p;
    int val;
    s32 **q;

    p = (int *)allocResidentBytes(0x30000);
    if (*(int *)arg == 0x1A7A6C55) {
        func_800AFD08(arg, (int)p);
        q = relocateOffsetList(p);
        val = *p;
        uploadTimList(q, val);
    } else {
        q = relocateOffsetList((void *)arg);
        val = *(int *)arg;
        uploadTimList(q, val);
    }
    DrawSync(0);
    setResidentArenaCursor((int)p);
    return 1;
}

int uploadMenuTimBundleWithScratchSize(int arg, int a1)
{
    int r;
    s32 **images;

    r = (int)allocResidentBytes(a1);
    if (*(int *)arg == 0x1A7A6C55)
    {
        func_800AFD08(arg, r);
        images = relocateOffsetList((void *)r);
        a1 = *(int *)r;
    }
    else
    {
        images = relocateOffsetList((void *)arg);
        a1 = *(int *)arg;
    }
    uploadTimList(images, a1);
    DrawSync(0);
    setResidentArenaCursor(r);
    return 1;
}

int uploadMenuTimsIndividually(int *p)
{
    int n;
    int s;
    int *list;
    int i;
    int a;

    n = *p;
    s = (int)allocResidentBytes(0x9000);
    list = (int *)relocateOffsetList(p, *p);
    for (i = 0; i < n; i++) {
        a = list[i];
        if (*(int *)a == 0x1A7A6C55) {
            func_800AFD08(a, s);
            a = s;
        }
        uploadTim((void *)a);
        DrawSync(0);
    }
    setResidentArenaCursor(s);
    return 1;
}

void uploadMenuTim(int arg)
{
    int s0;

    s0 = (int)allocResidentBytes(0x9000);
    if (*(int *)arg == 0x1A7A6C55)
    {
        func_800AFD08(arg, s0);
        uploadTim((void *)s0);
    }
    else
    {
        uploadTim((void *)arg);
    }
    DrawSync(0);
    setResidentArenaCursor(s0);
}

void uploadMenuTimAt(int a0, int a1, int a2, int a3, short arg4)
{
    int s1;

    s1 = (int)allocResidentBytes(0x9000);
    if (*(int *)a0 == 0x1A7A6C55) {
        func_800AFD08(a0, s1);
        uploadTimAt((u_long *)s1, (short)a1, (short)a2, (short)a3, arg4);
    } else {
        uploadTimAt((u_long *)a0, (short)a1, (short)a2, (short)a3, arg4);
    }
    DrawSync(0);
    setResidentArenaCursor(s1);
}

void uploadMenuTimsAndPreparePaletteFade(int arg) {
    Ovl2Gs *p;
    int i;
    int c;

    uploadMenuTimBundleWithScratchSize(arg, 0x10000);
    p = (Ovl2Gs *)*(int * volatile *)&menuGraphics;
    StoreImage(&p->paletteRect, (u_long *)p->paletteTo);
    DrawSync(0);
    i = 0;
    c = 0xCE73CE73;
    for (; i < 0x40; i++) {
        *(int *)(i * 4 + (*(int * volatile *)&menuGraphics)[0x35]) = c;
    }
    p = (Ovl2Gs *)*(int * volatile *)&menuGraphics;
    LoadImage(&p->paletteRect, (u_long *)p->paletteFrom);
}

void endPictureScript(void)
{
    ((short *)pictureViewer)[1] = 0;
}

void enablePictureText(void)
{
    short *p = (short *)pictureViewer;
    int v = *(int *)(p + 0xA);
    *(int *)((char *)p + 0xF38) = 1;
    *(int *)(p + 0xA) = v + 4;
}

typedef struct {
    s16 slot, blend;
    u8 red, green, blue, pad;
    u16 values[4];
} PictureQuadCommand;

#if defined(__clang__)
_Static_assert(sizeof(PictureQuadCommand) == 0x10, "picture quad command");
#endif

void definePictureQuad(void)
{
    PictureViewer *g = pictureViewer;
    PictureQuadCommand *r = g->commandCursor;
    u16 *d;
    POLY_FT4 *p;
    int i, semi, mode;

    g->commandCursor = r + 1;
    d = (u16 *)((char *)g + (r->slot * 0x20 + 0x1450));
    d[12] = r->values[0];
    d[13] = r->values[1];
    d[14] = r->values[2];
    d[15] = r->values[3];

    if (r->blend == -1) {
        semi = 0;
        mode = semi;
    } else {
        semi = 1;
        mode = 0;
        if ((u16)r->blend < 4)
            mode = r->blend;
    }

    i = 0;
    do {
        p = (POLY_FT4 *)((char *)pictureViewer + (0xF4C + i * 0x280)) + r->slot;
        setPolyFT4(p);
        setSemiTrans(p, semi);
        p->r0 = r->red;
        p->g0 = r->green;
        p->b0 = r->blue;
        p->tpage = ((mode & 3) << 5) | 0x11D;
        p->clut = 0;
    } while (++i < 2);
}

void startPictureQuadExpansion(void) {
    char *base;
    unsigned short *src;
    unsigned short *dst;
    int off;
    int t;
    int h;

    base = (char *)pictureViewer;
    src = *(unsigned short **)(base + 0x14);
    *(unsigned short **)(base + 0x14) = src + 8;
    off = ((short)src[0] << 5) + 0x1450;
    dst = (unsigned short *)(base + off);
    dst[0] = 1;
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4] + (short)src[6] / 2;
    h = (short)src[7] / 2;
    t = src[5] + h - 1;
    dst[6] = 1;
    dst[7] = 2;
    dst[5] = t;
    dst[8] = src[4];
    dst[9] = src[5];
    dst[10] = src[6];
    dst[11] = src[7];
}

void startPictureQuadContraction(void)
{
    Big_800ED398 *a;
    short *s;
    short *q;

    a = (Big_800ED398 *)pictureViewer;
    s = a->cur;
    a->cur = s + 8;
    q = a->e[s[0]].f;
    q[0] = 4;
    q[1] = s[1];
    q[2] = s[2];
    q[3] = s[3];
    q[4] = q[8];
    q[5] = q[9];
    q[6] = q[10];
    q[7] = q[11];
    q[10] = 1;
    q[11] = 2;
    q[8] = q[4] + q[6] / 2;
    q[9] = q[5] + q[7] / 2 - 1;
}

void releasePictureText(void) {
    restorePictureArenaCursor();
    *(int *)((char *)pictureViewer + 0xF38) = 0;
}

/* One 0x18-byte sprite definition in the script pictureViewer's f14 walks. */
typedef struct {
    short id;
    short abr;      /* -1: opaque */
    u16 x;          /* texture position in VRAM */
    short y;
    short w;
    u16 h;
    u16 clutX;
    u16 clutY;
    u16 f10;
    char pad12[2];
    u8 r, g, b;
    u8 mode;        /* 0, 1, 2: 4-, 8-, 15-bit texture */
} Ovl2SpriteDef;

/* Where a definition's texture is, in a sprite's 0xA0-byte record. */
typedef struct {
    short u, v, w, h;
    u16 tpage, clut;
    u8 r, g, b;
} Ovl2SpriteTex;

typedef struct {
    char pad0[0x18];
    u16 f18;
    char pad1A[6];
    Ovl2SpriteTex tex;
    char pad30[0x70];
} Ovl2Sprite;

/* The part of what pictureViewer points to that the sprites use. */
typedef struct {
    char pad0[0x14];
    Ovl2SpriteDef *next;
    char pad18[0x14];
    POLY_FT4 polys[2][16];
    Ovl2Sprite sprites[1];
} Ovl2Sprites;

#define SPRITES ((Ovl2Sprites *)pictureViewer)

/* Take the next sprite definition and set up its record and both frames'
 * textured quads. */
void definePicturePanelTexture(void)
{
    Ovl2SpriteDef *def;
    Ovl2Sprite *sprite;
    Ovl2SpriteTex *tex;
    POLY_FT4 *p;
    int scale;
    int abr;
    int i;
    int semi;

    def = SPRITES->next;
    SPRITES->next = def + 1;
    sprite = &SPRITES->sprites[def->id];
    sprite->f18 = def->f10;
    tex = &sprite->tex;
    if (def->mode == 0) {
        scale = 4;
    }
    if (def->mode == 1) {
        scale = 2;
    }
    if (def->mode == 2) {
        scale = 1;
    }
    abr = def->abr;
    tex->u = (def->x & 0x3F) * scale;
    tex->v = (u8)def->y;
    tex->w = def->w * scale;
    tex->h = def->h;
    tex->tpage = getTPage(def->mode, def->abr, def->x, def->y);
    tex->clut = getClut(def->clutX, def->clutY);
    tex->r = def->r;
    tex->g = def->g;
    tex->b = def->b;
    semi = abr != -1;
    for (i = 0; i < 2; i++) {
        p = &SPRITES->polys[i][def->id];
        setPolyFT4(p);
        setSemiTrans(p, semi);
        p->r0 = def->r;
        p->g0 = def->g;
        p->b0 = def->b;
        p->tpage = tex->tpage;
        p->clut = tex->clut;
        setUVWH(p, tex->u, tex->v, tex->w - 1, tex->h - 1);
    }
}

void startPicturePanelExpansion(void)
{
    PictureViewer *p = pictureViewer;
    Unk80112DB0_14 *e = p->commandCursor;
    char *q;
    short *d;
    int off;

    p->commandCursor = e + 1;
    off = e->unk0 * 0xA0 + 0x52C;
    q = (char *)p + off;
    d = (short *)q;
    d[0] = 1;
    d[1] = e->unk2;
    d[2] = e->unk4;
    d[3] = e->unk6;
    d[4] = e->unk8 + (short)e->unkC / 2;
    d[5] = e->unkA + (short)e->unkE / 2 - 1;
    d[6] = 1;
    d[7] = 2;
    d[8] = e->unk8;
    d[9] = e->unkA;
    d[10] = e->unkC;
    d[11] = e->unkE;
}

void startPicturePanelMove(void)
{
    Ctx_ED7D4 *ctx;
    short *s;
    Obj_ED7D4 *p;

    ctx = (Ctx_ED7D4 *)pictureViewer;
    s = ctx->cmd;
    ctx->cmd = s + 8;
    p = &ctx->objs[s[0]];
    p->type = 3;
    p->a = s[1];
    p->b = s[2];
    p->c = s[3];
    p->prev.x = p->cur.x;
    p->prev.y = p->cur.y;
    p->prev.z = p->cur.z;
    p->prev.w = p->cur.w;
    p->cur.x = s[4];
    p->cur.y = s[5];
    p->cur.z = s[6];
    p->cur.w = s[7];
}

void startPicturePanelContraction(void) {
    S1_ED880 *p = (S1_ED880 *)pictureViewer;
    short *q;
    S2_ED880 *r;

    q = p->unk14;
    p->unk14 = q + 8;
    r = &p->unk52C[q[0]];
    r->unk00 = 4;
    r->unk02 = q[1];
    r->unk04 = q[2];
    r->unk06 = q[3];
    r->unk08 = r->unk10;
    r->unk0A = r->unk12;
    r->unk0C = r->unk14;
    r->unk0E = r->unk16;
    r->unk14 = 1;
    r->unk16 = 2;
    r->unk10 = r->unk08 + r->unk0C / 2;
    r->unk12 = r->unk0A + r->unk0E / 2 - 1;
}

void definePicturePanelFrame(void)
{
    PictureViewer *g = pictureViewer;
    Unk80112DB0_R18 *r = g->commandCursor;
    short *o;
    int a, b, c;
    g->commandCursor = r + 1;
    b = r->abr != -1;
    o = (short *)((char *)g + (r->panelIndex * 0xA0 + 0x52C) + (r->frameIndex * 16 + 0x20));
    o[0] = (r->textureX & 0x3F) << 2;
    o[1] = *((u8 *)r + 6);
    a = r->textureWidth;
    o[2] = a << 2;
    o[3] = r->textureHeight;
    c = r->textureY;
    o[4] = ((r->textureMode & 3) << 7) | (b << 5) | (((c & 0x100) << 16) >> 20) | ((r->textureX & 0x3FF) >> 6) | ((c & 0x200) << 2);
    o[5] = (r->clutY << 6) | ((r->clutX >> 4) & 0x3F);
    ((u8 *)o)[0xC] = r->red;
    ((u8 *)o)[0xD] = r->green;
    ((u8 *)o)[0xE] = r->blue;
}

void startPicturePanelAnimation(void)
{
    char *p;
    char *a1;
    char *r;
    int i;
    unsigned short t;
    unsigned short b0;
    unsigned short b1;
    unsigned short b2;
    unsigned short b3;

    p = (char *)pictureViewer;
    a1 = *(char **)(p + 0x14);
    *(char **)(p + 0x14) = a1 + 4;
    i = *(short *)a1;
    r = p + 0x52C + i * 0xA0;
    *(short *)r = 5;
    t = *(unsigned short *)(a1 + 2);
    b0 = *(unsigned short *)(r + 0x10);
    b1 = *(unsigned short *)(r + 0x12);
    b2 = *(unsigned short *)(r + 0x14);
    b3 = *(unsigned short *)(r + 0x16);
    *(short *)(r + 0x1C) = 0;
    *(short *)(r + 0x1E) = 0;
    *(short *)(r + 0x1A) = t;
    *(short *)(r + 0x8) = b0;
    *(short *)(r + 0xA) = b1;
    *(short *)(r + 0xC) = b2;
    *(short *)(r + 0xE) = b3;
}

void initPictureTextFromCommand(void)
{
    short a[4];
    short b[4];
    short c[4];
    short d[4];
    short *p;
    struct S12 *s;

    s = (struct S12 *)pictureViewer;
    p = s->p;
    s->p = p + 10;

    a[0] = p[0];
    a[1] = p[1];
    a[2] = p[2];
    a[3] = p[3];

    b[0] = p[0];
    b[1] = p[1];
    b[2] = p[2];
    b[3] = p[3];

    c[0] = p[6];
    c[1] = p[7];
    c[2] = 0x100;
    c[3] = 1;

    d[0] = p[8];
    d[1] = p[9];
    d[2] = p[2];
    d[3] = p[3] * 2;

    initViewerTextResource(a, b, c, d, s->v);
}


void (*pictureCommands[13])(void) = {
    endPictureScript, enablePictureText, definePictureQuad, startPictureQuadExpansion,
    startPictureQuadContraction, releasePictureText, definePicturePanelTexture, startPicturePanelExpansion,
    startPicturePanelMove, startPicturePanelContraction, definePicturePanelFrame, startPicturePanelAnimation,
    initPictureTextFromCommand
};

u8 stagePictureModes[60] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 2, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 0, 0, 1, 1, 0, 2, 0, 0, 1, 1, 1, 1, 1,
    1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1,
};

void runDuePictureCommands(void)
{
    short s;

    s = *(u16 *)pictureViewer->commandCursor;
    while (pictureViewer->frameCounter >= ((short *)pictureViewer->commandCursor)[1]) {
        pictureViewer->commandCursor = (short *)pictureViewer->commandCursor + 2;
        pictureCommands[s]();
        if (s == 0)
            break;
        s = *(u16 *)pictureViewer->commandCursor;
    }
}

int findBriefingSetOrZero(short *arr, short val, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i] == val)
            return i;
    }
    return 0;
}

void initPictureTextForLayout(unsigned a0)
{
    short a[12];
    short b[8];
    short *p = a;
    char *d;

    p[0] = 0x380;
    p[1] = 0x100;
    p[6] = 0x300;
    p[7] = 1;
    switch (a0) {
    case 0:
    case 1:
    case 6:
        p[2] = 0x50;
        p[3] = 0x50;
        break;
    case 3:
        p[2] = 0x90;
        p[3] = 0x40;
        break;
    case 4:
    case 9:
        p[2] = 0x80;
        p[3] = 0x60;
        break;
    case 5:
        p[2] = 0xA0;
        p[3] = 0x40;
        break;
    case 2:
        p[2] = 0xA0;
        p[3] = 0x50;
        break;
    }
    d = (char *)pictureViewer;
    b[0] = p[0];
    b[1] = p[1];
    b[2] = p[2];
    b[3] = p[3];
    b[4] = p[6];
    b[5] = p[7];
    b[6] = 0x100;
    b[7] = 1;
    *(int *)((char *)pictureViewer + 0xF3C) =
        initViewerTextResource(&b[0], (short *)(d + 0x1674), &b[4], (short *)(d + 0x1654),
                      *(int *)(d + 0xF34), *(int *)(d + 0x1650));
}

typedef struct {
    char pad[0x16B0];
    u8 set, arrow;
    short page;
    SPRT rows[2][11];
    DR_MODE modes[2][2];
    short *current;
} BriefingPageView;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(BriefingPageView, modes) == 0x186C, "briefing draw modes");
_Static_assert(__builtin_offsetof(BriefingPageView, current) == 0x189C, "picture cursor");
#endif

#define BRIEFING ((BriefingPageView *)pictureViewer)

void initBriefingPage(void)
{
    int k, i;
    SPRT *s;
    DR_MODE *d;

    BRIEFING->page = -1;
    BRIEFING->arrow = 0;
    setDrawSelectionByte(1, 0);
    setDrawSelectionByte(2, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    BRIEFING->set = findBriefingSetOrZero(briefingFileIds, pictureRecords[*BRIEFING->current].fileId, 6);

    for (k = 0; k < 2; k++) {
        s = BRIEFING->rows[k];
        d = BRIEFING->modes[k];
        SetDrawMode(d, 0, 0, 0, 0);
        for (i = 0; i < 11; i++) {
            setSprt(s);
            setSemiTrans(s, 0); /* FAKE(expr): Explicit opaque mode keeps the RGB value inside the buffer loop. */
            s->r0 = 0x80;
            s->g0 = 0x80;
            s->b0 = 0x80;
            s->x0 = 0x70;
            s->y0 = 0x58 + i * 0x18;
            s->w = 0x87;
            s->h = 0x12;
            s->u0 = 0;
            s->v0 = i * 0x12;
            s++;
        }
    }
    playGameSample(0x3E);
}

#undef BRIEFING

/* One frame of a panel's texture animation. */
typedef struct {
    s8 u, p1, v, p3, w, p5, h, p7;
    s16 tpage;
    s16 clut;
    u8 r, g, b, pF;
} Ovl2PanelFrame;
/* A panel: kind, three key times, the start and end rectangles and the texture animation. */
typedef struct {
    s16 kind;
    s16 t0, t1, t2;
    s16 fx, fy, fw, fh;
    s16 tx, ty, tw, th;
    s16 nframes;
    s16 delay;
    s16 frame;
    s16 tick;
    Ovl2PanelFrame frames[8];
} Ovl2Panel;
/* pictureViewer as the panel pass uses it: the clock, two buffers of sixteen quads and the sixteen panels. */
typedef struct {
    char pad0[0x10];
    int t;
    char pad14[0x18];
    POLY_FT4 polys[2][16];
    Ovl2Panel panels[16];
    char padF2C[0xC];
    int textState;
    int textStepCount;
    int textStep;
} Ovl2PanelView;
#define OVL2_PV ((Ovl2PanelView *)pictureViewer)

void drawPictureTextProgressBar(void)
{
    Ovl2PolySrcG4 p;
    Ovl2PanelView *g;
    int c;
    Ovl2PolySrcG4 *quad = &p;
    quad->abe = 0;
    p.x0 = 0x6B;
    quad->y0 = 0x97;
    quad->x1 = 0x6D;
    quad->y1 = 0x97;
    quad->x2 = 0x6B;
    g = OVL2_PV;
    c = g->textStep;
    quad->y2 = c * 106 / g->textStepCount + 0x97;
    quad->x3 = 0x6D;
    quad->y3 = g->textStep * 106 / g->textStepCount + 0x97;
    c = 0xD5;
    quad->b0 = c;
    quad->b1 = c;
    quad->b2 = c;
    quad->b3 = c;
    quad->r0 = 0xE5;
    quad->g0 = 0xE5;
    quad->r1 = 0xE5;
    quad->g1 = 0xE5;
    quad->r2 = 0xE5;
    quad->g2 = 0xE5;
    quad->r3 = 0xE5;
    quad->g3 = 0xE5;
    OVL2_GS->packetCursor = (int)emitMenuGouraudQuad(quad, (POLY_G4 *)OVL2_GS->packetCursor, (u_long *)OVL2_GS->activeOrderingTable);
}


#define VIEW ((char *)pictureViewer)
#define VIEW_SET (*(u8 *)(VIEW + 0x16B0))
#define VIEW_ARROW (*(u8 *)(VIEW + 0x16B1))
#define VIEW_PAGE (*(short *)(VIEW + 0x16B2))

void stepBriefingToPenultimatePage(void)
{
    char *g;
    SPRT *p;
    DR_MODE *d;
    u_long *ot;
    int i;
    int buf;
    char *view;

    buf = *(int *)(gameDisplayState + 4);
    g = VIEW;
    p = (SPRT *)(g + (buf * 0xDC + 0x16B4));
    d = (DR_MODE *)(g + (buf * 0x18 + 0x186C));
    ot = (u_long *)OVL2_GS->activeOrderingTable;
    addPrim(ot, d);
    d++;
    if (pictureRecords[**(short **)(g + 0x189C)].category != 8) {
        for (i = 0, view = g; i < 11; i++) {
            p->clut = ((*(short *)(view + 0x16B2) % 4 + 0x128) << 6) | 0x16;
            addPrim(ot, p);
            p++;
        }
        SetDrawMode(d, 0, 0, ((((short)((short)(VIEW_PAGE / 2) % 2) << 6) + 0x240) & 0x3FF) >> 6 | 0x10, 0);
        addPrim(ot, d);
    }
    if (getMenuRampState(5) == 0) {
        if (VIEW_PAGE < briefingPages[VIEW_SET].pages - 2) {
            VIEW_ARROW = 0;
            VIEW_PAGE++;
            setMenuRamp(5, 1, 0, 0xA);
        } else {
            *(int *)((char *)menuGraphics + 0x128) = 1;
        }
    }
    setDrawSelectionByte(1, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2] != 0 && getMenuRampState(3) == 0) {
        if (*(int *)((char *)menuGraphics + 0x128) == 0)
            setMenuRamp(3, 1, 0, 0xA);
        VIEW_ARROW = 1;
    }
    setDrawSelectionByte(2, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1] != 0 && getMenuRampState(4) == 0) {
        if (*(int *)((char *)menuGraphics + 0x128) == 0)
            setMenuRamp(4, 1, 0, 0xA);
        VIEW_ARROW = 2;
    }
    setDrawSelectionByte(3, VIEW_ARROW);
    if (*(int *)(gameDisplayState + 0x12C) & 0x10) {
        if (getMenuRampState(3) == 2)
            setMenuRamp(3, 3, -1, -1);
        if (getMenuRampState(4) == 2)
            setMenuRamp(4, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
    }
}

void stepBriefingToLastPage(void)
{
    char *g;
    SPRT *p;
    DR_MODE *d;
    u_long *ot;
    int i;
    int buf;
    char *view;

    g = VIEW;
    buf = *(int *)(gameDisplayState + 4);
    p = (SPRT *)(g + (buf * 0xDC + 0x16B4));
    d = (DR_MODE *)(g + (buf * 0x18 + 0x186C));
    ot = (u_long *)OVL2_GS->activeOrderingTable;
    addPrim(ot, d);
    d++;
    for (i = 0, view = g; i < 11; i++) {
        p->clut = ((*(short *)(view + 0x16B2) % 4 + 0x128) << 6) | 0x16;
        addPrim(ot, p);
        p++;
    }
    SetDrawMode(d, 0, 0, ((((short)((short)(VIEW_PAGE / 2) % 2) << 6) + 0x240) & 0x3FF) >> 6 | 0x10, 0);
    addPrim(ot, d);
    if (getMenuRampState(5) == 0) {
        if (VIEW_PAGE < briefingPages[VIEW_SET].pages - 1) {
            VIEW_ARROW = 0;
            VIEW_PAGE++;
            setMenuRamp(5, 1, 0, 0xA);
        } else {
            *(int *)((char *)menuGraphics + 0x128) = 1;
        }
    }
    setDrawSelectionByte(1, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2] != 0 && getMenuRampState(3) == 0) {
        if (*(int *)((char *)menuGraphics + 0x128) == 0)
            setMenuRamp(3, 1, 0, 0xA);
        VIEW_ARROW = 1;
    }
    setDrawSelectionByte(2, briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1]);
    if (briefingPages[VIEW_SET].arrows[VIEW_PAGE * 2 + 1] != 0 && getMenuRampState(4) == 0) {
        if (*(int *)((char *)menuGraphics + 0x128) == 0)
            setMenuRamp(4, 1, 0, 0xA);
        VIEW_ARROW = 2;
    }
    setDrawSelectionByte(3, VIEW_ARROW);
    if (*(int *)(gameDisplayState + 0x12C) & 0x10) {
        if (getMenuRampState(3) == 2)
            setMenuRamp(3, 3, -1, -1);
        if (getMenuRampState(4) == 2)
            setMenuRamp(4, 3, -1, -1);
        setMenuRamp(5, 3, -1, -1);
    }
}


#define VIEW_BUSY ((u16)(OVL2_GS->menuStep - 5) < 9)
#define VIEW_T (*(int *)((char *)pictureViewer + 0x10))
#define VIEW_KIND (*(int *)((char *)pictureViewer + 0x28))

/* Returns zero on early exits. No caller consumes a fallthrough result. */
int drawPictureFrame(void)
{
    int n;
    int i;
    int ang;
    short w, h;
    short xb, xa, xd, xc, ya, yb;
    short dx, dy, dy2;

    switch (OVL2_GS->menuStep) {
    case 0:
    case 1:
    case 2:
    case 15:
        return 0;
    }
    if (!VIEW_BUSY && VIEW_T < 0x17) {
        drawMenuTile(0xA0 - VIEW_T * 0xA0 / 0x17, 0xF0, VIEW_T * 0xA0 / 0x17, 2, 0);
        drawMenuTile(0xA0, 0xF0, VIEW_T * 0xA0 / 0x17, 2, 0);
        drawMenuLine(0xA0, 0xF0 - VIEW_T * 0xF0 / 0x17, 0xA0, 0xF0);
        drawMenuLine(0xA0, 0xF0, 0xA0, VIEW_T * 0xF0 / 0x17 + 0xF0);
    } else {
        drawMenuTile(0, 0xF0, 0xA0, 2, 0);
        drawMenuTile(0xA0, 0xF0, 0xA0, 2, 0);
        drawMenuLine(0xA0, 0, 0xA0, 0xF0);
        drawMenuLine(0xA0, 0xF0, 0xA0, 0x1E0);
    }
    if (VIEW_KIND == 1) {
        if (!VIEW_BUSY && VIEW_T < 0xB) {
            w = VIEW_T * 0x78 / 0xB;
            h = VIEW_T * 0xA0 / 0xB;
            drawMenuTile(0x8C - w, 0xDC, w, 2, 0);
            drawMenuTile(0xB4, 0xDC, w, 2, 0);
            drawMenuTile(0x8C - w, 0x104, w, 2, 0);
            drawMenuTile(0xB4, 0x104, w, 2, 0);
            drawMenuLine(0x8C, 0xDC - h, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0xDC - h, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, h + 0x104);
            drawMenuLine(0xB4, 0x104, 0xB4, h + 0x104);
        } else if (!VIEW_BUSY && VIEW_T < 0x17) {
            h = (VIEW_T - 0xB) * 0xA0 / 0xC;
            w = (VIEW_T - 0xB) * 0x78 / 0xC;
            drawMenuTile(0x14, 0xDC, 0x78, 2, 0);
            drawMenuTile(0xB4, 0xDC, 0x78, 2, 0);
            drawMenuTile(0x14, 0x104, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x104, 0x78, 2, 0);
            drawMenuLine(0x8C, 0x3C, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0x3C, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, 0x1A4);
            drawMenuLine(0xB4, 0x104, 0xB4, 0x1A4);
            drawMenuTile(0x8C - w, 0x3C, w, 2, 0);
            drawMenuTile(0xB4, 0x3C, w, 2, 0);
            drawMenuTile(0x8C - w, 0x1A4, w, 2, 0);
            drawMenuTile(0xB4, 0x1A4, w, 2, 0);
            drawMenuLine(0x14, 0xDC - h, 0x14, 0xDC);
            drawMenuLine(0x12C, 0xDC - h, 0x12C, 0xDC);
            drawMenuLine(0x14, 0x104, 0x14, h + 0x104);
            drawMenuLine(0x12C, 0x104, 0x12C, h + 0x104);
        } else {
            drawMenuTile(0x14, 0xDC, 0x78, 2, 0);
            drawMenuTile(0xB4, 0xDC, 0x78, 2, 0);
            drawMenuTile(0x14, 0x104, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x104, 0x78, 2, 0);
            drawMenuLine(0x8C, 0x3C, 0x8C, 0xDC);
            drawMenuLine(0xB4, 0x3C, 0xB4, 0xDC);
            drawMenuLine(0x8C, 0x104, 0x8C, 0x1A4);
            drawMenuLine(0xB4, 0x104, 0xB4, 0x1A4);
            drawMenuTile(0x14, 0x3C, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x3C, 0x78, 2, 0);
            drawMenuTile(0x14, 0x1A4, 0x78, 2, 0);
            drawMenuTile(0xB4, 0x1A4, 0x78, 2, 0);
            drawMenuLine(0x14, 0x3C, 0x14, 0xDC);
            drawMenuLine(0x12C, 0x3C, 0x12C, 0xDC);
            drawMenuLine(0x14, 0x104, 0x14, 0x1A4);
            drawMenuLine(0x12C, 0x104, 0x12C, 0x1A4);
        }
    }
    if (VIEW_KIND == 0) {
        if (!VIEW_BUSY && VIEW_T < 7) {
            drawMenuTile(0xA0 - VIEW_T * 0x50 / 7, 0x122, VIEW_T * 0x50 / 7, 2, 0);
            drawMenuTile(0xA0, 0x122, VIEW_T * 0x50 / 7, 2, 0);
        } else {
            drawMenuTile(0x50, 0x122, 0x50, 2, 0);
            drawMenuTile(0xA0, 0x122, 0x50, 2, 0);
        }
        if (!VIEW_BUSY && VIEW_T < 0x17) {
        } else if (!VIEW_BUSY && VIEW_T < 0x1E) {
            drawMenuTile(0x50, 0x49, (VIEW_T - 0x17) * 0x50 / 7, 2, 0);
            drawMenuTile(0xF0 - (VIEW_T - 0x17) * 0x50 / 7, 0x49, (VIEW_T - 0x17) * 0x50 / 7, 2, 0);
        } else {
            drawMenuTile(0x50, 0x49, 0x50, 2, 0);
            drawMenuTile(0xA0, 0x49, 0x50, 2, 0);
        }
        if (VIEW_BUSY) {
            n = 0x10;
        } else if (VIEW_T < 7) {
            n = 0;
        } else if (VIEW_T < 0x17) {
            n = VIEW_T - 7;
        } else {
            n = 0x10;
        }
        xa = 0x50;
        xb = 0xF0;
        ya = 0x122;
        xc = 0x50;
        xd = 0xF0;
        yb = 0x123;
        for (i = 1; i <= n; i++) {
            ang = 0xC00 - i * 0x80;
            dx = rcos(ang) * 54 / 4096;
            dy = rsin(ang) * 108 / 4096;
            drawMenuLine(xa, ya, dx + 0x50, -dy + 0xB6);
            drawMenuLine(xb, ya, -dx + 0xF0, -dy + 0xB6);
            xa = dx + 0x50;
            xb = -dx + 0xF0;
            ya = -dy + 0xB6;
            dy2 = rsin(ang) * 109 / 4096;
            drawMenuLine(xc, yb, dx + 0x50, -dy2 + 0xB6);
            drawMenuLine(xd, yb, -dx + 0xF0, -dy2 + 0xB6);
            xc = dx + 0x50;
            xd = -dx + 0xF0;
            yb = -dy2 + 0xB6;
        }
    }
}

#undef VIEW_BUSY
#undef VIEW_T
#undef VIEW_KIND

#define PANEL (OVL2_PV->panels[i])

int drawPicturePanelsAndStepText(void)
{
    int i;
    u_long *ot;
    POLY_FT4 *q;
    int ret;
    short x;

    ot = (u_long *)menuGraphics[2];
    for (i = 0; i < 16; i++) {
        q = &OVL2_PV->polys[*(int *)(gameDisplayState + 4)][i];
        if (PANEL.kind == 0)
            continue;
        switch (PANEL.kind) {
        case 0:
            break;
        case 1:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t1) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    short y = PANEL.fy;
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);

                    setXYWH(q, sx, y, w, 2);
                    addPrim(ot, q);
                } else if (OVL2_PV->t < PANEL.t2) {
                    short y;
                    short w;
                    short h;

                    x = PANEL.tx;
                    w = PANEL.tw;
                    y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    setXYWH(q, x, y, w, h);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 2;
                }
            }
            break;
        case 2:
            setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
            addPrim(ot, q);
            break;
        case 3:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t2) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);
                    short h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t0) / (PANEL.t2 - PANEL.t0);

                    setXYWH(q, sx, y, w, h);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 2;
                }
            }
            break;
        case 4:
            if (PANEL.t0 <= OVL2_PV->t) {
                if (OVL2_PV->t < PANEL.t1) {
                    short y;
                    short w;
                    short h;

                    x = PANEL.fx;
                    w = PANEL.fw;
                    y = PANEL.fy + (PANEL.ty - PANEL.fy) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    h = PANEL.fh + (PANEL.th - PANEL.fh) * (OVL2_PV->t - PANEL.t0) / (PANEL.t1 - PANEL.t0);
                    setXYWH(q, x, y, w, h);
                    addPrim(ot, q);
                } else if (OVL2_PV->t < PANEL.t2) {
                    short sx = PANEL.fx + (PANEL.tx - PANEL.fx) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);
                    short y = PANEL.ty;
                    short w = PANEL.fw + (PANEL.tw - PANEL.fw) * (OVL2_PV->t - PANEL.t1) / (PANEL.t2 - PANEL.t1);

                    setXYWH(q, sx, y, w, 2);
                    addPrim(ot, q);
                } else {
                    setXYWH(q, PANEL.tx, PANEL.ty, PANEL.tw, PANEL.th);
                    addPrim(ot, q);
                    PANEL.kind = 0;
                }
            }
            break;
        case 5: {
            Ovl2PanelFrame *f;

            if (PANEL.tick >= PANEL.delay) {
                PANEL.frame++;
                PANEL.tick = 0;
                if (PANEL.frame >= PANEL.nframes)
                    PANEL.frame = 0;
            } else {
                PANEL.tick++;
            }
            f = &PANEL.frames[PANEL.frame];
            q->tpage = f->tpage;
            q->clut = f->clut;
            setXYWH(q, PANEL.fx, PANEL.fy, PANEL.fw, PANEL.fh);
            setUVWH(q, f->u, f->v, f->w - 1, f->h - 1);
            q->r0 = f->r;
            q->g0 = f->g;
            q->b0 = f->b;
            addPrim(ot, q);
            break;
        }
        }
    }
    if (OVL2_PV->textState == 1) {
        ret = stepViewerText((int)((u_long *)menuGraphics[2] + 2), &OVL2_PV->textStep);
        if (pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].category == 0)
            drawPictureTextProgressBar();
    } else if (OVL2_PV->textState == 2) {
        ret = 2;
    }
    return ret;
}

int pictureDrawSlotForCategory(short arg)
{
    if (arg == 0) return 0x12;
    if (arg == 1) return 0x12;
    if (arg == 2) return 0x13;
    if (arg == 3) return 0x10;
    if (arg == 4) return 0x10;
    if (arg == 5) return 0x10;
    if (arg == 6) return 0x10;
    if (arg == 7) return 0x10;
    if (arg == 8) return 0x11;
    if (arg == 0xB) return 0x11;
    if (arg == 9) return 0x16;
    if (arg == 0xA) return 0x12;
}

/* All three callers pass the unsigned category byte. Negative inputs
 * bypass the return register in the original. */
int usesRectangularPictureFrame(int category)
{
    int result;

    if (category >= 0) {
        if (category < 3) {
            result = 0;
        } else {
            result = category < 11;
            if (result) /* FAKE(expr): keep the separate return for categories 3 through 10 */
                return 1;
        }
        return result;
    }
}

int resetAndSelectPictureRamp(int arg0) {
    setMenuRamp(1, 0, 0, 0);
    setMenuRamp(2, 0, 0, 0);
    setMenuRamp(3, 0, 0, 0);
    setMenuRamp(4, 0, 0, 0);
    setMenuRamp(5, 0, 0, 0);

    switch (arg0) {
    case 0:
    case 1:
    case 2:
    case 7:
    case 8:
    case 9:
    case 10:
        return 0;
    case 3:
        return 2;
    case 4:
        return 3;
    case 5:
        return 4;
    case 6:
        return 5;
    }
}

typedef struct {
    short x, y, w, h;
} Ovl2Box;
typedef struct {
    u16 id;
    u16 fadeEnabled, fadeTicks, sectorSkip;
    int nextTrack;
} PictureRequest;

/* pictureViewer as the picture setup uses it: text flag, picture count, screen and texture boxes. */
typedef struct {
    char pad0[0xF38];
    int textState;
    char padF3C[0x714];
    int count;
    Ovl2Box rects[4];
    Ovl2Box uvs[4];
    char pad1694[4];
    int streamEnabled;
    PictureRequest request;
} Ovl2PictView;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(Ovl2PictView, request) == 0x169C, "picture request");
_Static_assert(sizeof(PictureRequest) == 12, "picture request size");
#endif
#define OVL2_PIC ((Ovl2PictView *)pictureViewer)

void configurePictureLayout(short kind)
{
    menuGraphics[0x45] = 0;
    OVL2_PIC->textState = 0;
    menuGraphics[0x45] = 0;
    OVL2_PIC->streamEnabled = 0;
    unlockDetailsForPicture(**(short **)((char *)pictureViewer + 0x189C));
    switch (kind) {
    case 0:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x6A);
        break;
    case 1:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x67);
        break;
    case 2:
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        OVL2_PIC->count = 2;
        OVL2_PIC->rects[0].x = 0x46;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        OVL2_PIC->rects[1].x = 0xAA;
        OVL2_PIC->rects[1].y = 0x5D;
        OVL2_PIC->rects[1].w = 0x50;
        OVL2_PIC->rects[1].h = 0xA0;
        OVL2_PIC->uvs[1].x = 0x50;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x50;
        OVL2_PIC->uvs[1].h = 0x50;
        initPictureTextForLayout(kind);
        playGameSample(0x67);
        break;
    case 3:
        OVL2_PIC->count = 2;
        OVL2_PIC->rects[0].x = 0x4A;
        OVL2_PIC->rects[0].y = 0x63;
        OVL2_PIC->rects[0].w = 0x30;
        OVL2_PIC->rects[0].h = 0x60;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x30;
        OVL2_PIC->uvs[0].h = 0x30;
        OVL2_PIC->rects[1].x = 0x96;
        OVL2_PIC->rects[1].y = 0x63;
        OVL2_PIC->rects[1].w = 0x60;
        OVL2_PIC->rects[1].h = 0x80;
        OVL2_PIC->uvs[1].x = 0x30;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x60;
        OVL2_PIC->uvs[1].h = 0x40;
        if (pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].layoutVariant == 2) {
            OVL2_PIC->textState = 1;
            OVL2_PIC->streamEnabled = 1;
            initPictureTextForLayout(kind);
        } else if (pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].layoutVariant == 1) {
            menuGraphics[0x45] = 0x4000;
        }
        setInputSpriteLayout(5, menuGraphics[0x2C], menuGraphics[0x2D]);
        break;
    case 4:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x60;
        OVL2_PIC->rects[0].y = 0x46;
        OVL2_PIC->rects[0].w = 0x80;
        OVL2_PIC->rects[0].h = 0xC0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x80;
        OVL2_PIC->uvs[0].h = 0x60;
        if (pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].layoutVariant == 2) {
            OVL2_PIC->textState = 1;
            OVL2_PIC->streamEnabled = 1;
            initPictureTextForLayout(kind);
        } else {
            menuGraphics[0x45] = 0x4000;
        }
        break;
    case 5:
        OVL2_PIC->count = 3;
        OVL2_PIC->rects[0].x = 0x34;
        OVL2_PIC->rects[0].y = 0x5D;
        OVL2_PIC->rects[0].w = 0x30;
        OVL2_PIC->rects[0].h = 0x60;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x30;
        OVL2_PIC->uvs[0].h = 0x30;
        OVL2_PIC->rects[1].x = 0xDD;
        OVL2_PIC->rects[1].y = 0x5D;
        OVL2_PIC->rects[1].w = 0x30;
        OVL2_PIC->rects[1].h = 0x60;
        OVL2_PIC->uvs[1].x = 0x70;
        OVL2_PIC->uvs[1].y = 0;
        OVL2_PIC->uvs[1].w = 0x30;
        OVL2_PIC->uvs[1].h = 0x30;
        OVL2_PIC->rects[2].x = 0x80;
        OVL2_PIC->rects[2].y = 0x73;
        OVL2_PIC->rects[2].w = 0x40;
        OVL2_PIC->rects[2].h = 0x80;
        OVL2_PIC->uvs[2].x = 0x30;
        OVL2_PIC->uvs[2].y = 0;
        OVL2_PIC->uvs[2].w = 0x40;
        OVL2_PIC->uvs[2].h = 0x40;
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        initPictureTextForLayout(kind);
        break;
    case 6:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x78;
        OVL2_PIC->rects[0].y = 0x57;
        OVL2_PIC->rects[0].w = 0x50;
        OVL2_PIC->rects[0].h = 0xA0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x50;
        OVL2_PIC->uvs[0].h = 0x50;
        OVL2_PIC->textState = 1;
        OVL2_PIC->streamEnabled = 1;
        initPictureTextForLayout(kind);
        break;
    case 7:
    case 11:
        OVL2_PIC->streamEnabled = 1;
        break;
    case 9:
        OVL2_PIC->count = 1;
        OVL2_PIC->rects[0].x = 0x60;
        OVL2_PIC->rects[0].y = 0x64;
        OVL2_PIC->rects[0].w = 0x80;
        OVL2_PIC->rects[0].h = 0xC0;
        OVL2_PIC->uvs[0].x = 0;
        OVL2_PIC->uvs[0].y = 0;
        OVL2_PIC->uvs[0].w = 0x80;
        OVL2_PIC->uvs[0].h = 0x60;
        menuGraphics[0x45] = 0x4000;
        break;
    case 10:
        menuGraphics[0x47] = 1;
        gameDisplayState[0x95E]++;
        *(short *)(gameDisplayState + 0x954) = 2;
        break;
    }
}

int queuePictureRequest(void)
{
    Ovl2PictView *p = OVL2_PIC;
    PictureRequest *q;

    if (p->streamEnabled == 0)
        return 0;
    q = &p->request;
    if (OVL2_GS->f12C == 0)
        q->id = 0x912;
    else
        q->id = OVL2_GS->f12C;
    q->fadeEnabled = 0;
    q->fadeTicks = 0;
    q->sectorSkip = 0;
    q->nextTrack = 0;
    enqueueStreamTrackList(q, 1, 0);
    return 1;
}

int cancelPictureRequest(void)
{
    if (OVL2_PIC->streamEnabled == 0)
    {
        return 0;
    }
    requestStreamReset(0, 0);
    return 1;
}


int queueCurrentPictureRead(void)
{
    char *p = (char *)pictureViewer;
    int r, one;

    if (*(int *)(p + 0xC) == 0) {
        return 0;
    }
    displayScene->streamReadSlot = pictureRecords[**(short **)(p + 0x189C)].fileId;
    r = (int)allocResidentBytes(streamReadListSize(&displayScene->streamReadSlot, 1));
    one = 1;
    OVL2_CX->assetReadPending = one;
    enqueueStreamReadList(&displayScene->streamReadSlot, 1, r, clearAssetReadPending);
    return 1;
}

#define PICTURE_BASE ((char *)pictureViewer)
void initPictureList(void)
{
    Ovl2Ctx *c;
    char *q, *p;
    int *e;
    int v;
    int i;
    char *n;

    q = (char *)allocResidentBytes(0x18A0);
    n = gameDisplayState;
    *(short *)q = 0;
    *(short *)(q + 2) = 1;
    *(int *)(q + 0x10) = 0;
    pictureViewer = (PictureViewer *)q;
    c = (Ovl2Ctx *)n;
    c->menuModeFlags = (c->menuModeFlags | 0x40) & ~0x80;
    initInputSprites();
    c = (Ovl2Ctx *)gameDisplayState;
    e = (*(int ***)((char *)menuGraphics + 0x120))[c->debriefMediaVariant + 1];
    *(int **)(PICTURE_BASE + 8) = e;
    v = *e;
    *(int **)(PICTURE_BASE + 0x18) = e + 1;
    *(int *)(PICTURE_BASE + 0xC) = v;
    *(int **)(PICTURE_BASE + 0x189C) = *(int **)(PICTURE_BASE + 8) + (c->pictureListIndex + 1);
    *(int *)(PICTURE_BASE + 0xC) -= c->pictureListIndex;
    queueCurrentPictureRead();
    *(char *)(PICTURE_BASE + 0xF2E) = 0;
    *(int *)(PICTURE_BASE + 0xF38) = 0;
    p = PICTURE_BASE;
    for (i = 15; i >= 0; i--)
        *(short *)(p + 0x52C + i * 0xA0) = 0;
    p = PICTURE_BASE;
    for (i = 15; i >= 0; i--)
        *(short *)(p + 0x1450 + i * 0x20) = 0;
    if (*(int *)(PICTURE_BASE + 0xC) != 0) {
        *(short *)((char *)menuGraphics + 0x86) = 1;
        setActiveDrawSlotMask(0, 0);
    } else {
        *(short *)((char *)menuGraphics + 0x86) = 3;
        initDrawSlotMotion(0, 0xF);
        setActiveDrawSlotMask(0, 0x8000);
    }
    *(int *)(PICTURE_BASE + 0xF30) = 0x8000;
    *(int *)(PICTURE_BASE + 0x28) = usesRectangularPictureFrame(pictureRecords[**(short **)(PICTURE_BASE + 0x189C)].category);
    *(int *)(PICTURE_BASE + 0x1C) = pictureDrawSlotForCategory(pictureRecords[**(short **)(PICTURE_BASE + 0x189C)].category);
    playGameSample(0x5A);
}

/* Single-picture entry uses the same allocation as the list viewer. */
typedef struct {
    s16 picturesAdvanced, scriptActive;
    char pad4[8];
    int remaining, frameCounter;
    void *f14;
    short *first;
    int action;
    char pad20[0xF2E - 0x20];
    u8 fF2E, fF2F;
    int baseDrawSlotMask;
    int fF34, textState;
    char padF3C[12];
    u8 fF48, fF49;
    char padF4A[0x189C - 0xF4A];
    short *current;
} PictureState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PictureState) == 0x18A0, "picture allocation");
_Static_assert(__builtin_offsetof(PictureState, first) == 0x18, "picture list");
_Static_assert(__builtin_offsetof(PictureState, action) == 0x1C, "picture action");
_Static_assert(__builtin_offsetof(PictureState, textState) == 0xF38, "picture text flag");
_Static_assert(__builtin_offsetof(PictureState, current) == 0x189C, "picture cursor");
#endif
#define SINGLE_PIC ((PictureState *)pictureViewer)

void initStagePictureList(void)
{
    unsigned long p;
    int *e;
    int i;

    OVL2_CX->menuModeFlags = (OVL2_CX->menuModeFlags | 0x80) & ~0x40;
    switch (stagePictureModes[OVL2_CX->missionSlot]) {
    case 0:
        OVL2_GS->f94 = 0x60000002;
        OVL2_CX->f954 = 1;
        break;
    case 1:
        break;
    case 2:
        if (OVL2_CX->missionSlot == 16)
            OVL2_CX->menuStreamIndex = 8;
        if (OVL2_CX->missionSlot == 37) {
            OVL2_CX->menuStreamIndex = 26;
            OVL2_CX->missionSlot = 57;
        }
        OVL2_CX->f3A0 = 2;
        OVL2_CX->f954 = 1;
        OVL2_GS->f94 = 0x60000005;
        break;
    }
    pictureViewer = (PictureViewer *)allocResidentBytes(0x18A0);
    initInputSprites();
    SINGLE_PIC->picturesAdvanced = 0;
    SINGLE_PIC->scriptActive = 1;
    SINGLE_PIC->frameCounter = 0;
    e = (*(int ***)((char *)menuGraphics + 0x120))[0];
    *(int **)(PICTURE_BASE + 8) = e;
    SINGLE_PIC->remaining = *e;
    SINGLE_PIC->first = (short *)(*(int **)(PICTURE_BASE + 8) + 1);
    SINGLE_PIC->current = (short *)(*(int **)(PICTURE_BASE + 8) + (OVL2_CX->pictureListIndex + 1));
    SINGLE_PIC->remaining -= OVL2_CX->pictureListIndex;
    queueCurrentPictureRead();
    SINGLE_PIC->fF2E = 0;
    SINGLE_PIC->textState = 0;
    setActiveDrawSlotMask(1, 0);
    SINGLE_PIC->baseDrawSlotMask = 0x8000;
    setDrawScriptBank((s32 **)menuGraphics[0x57], 0x1B, 0);
    SINGLE_PIC->fF48 = 0;
    SINGLE_PIC->fF49 = 0;
    p = (unsigned long)pictureViewer + 0x960;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x52C) = 0;
        p -= 0xA0;
    }
    p = (unsigned long)pictureViewer + 0x1E0;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x1450) = 0;
        p -= 0x20;
    }
    OVL2_GS->menuStep = 1;
    *(int *)(PICTURE_BASE + 0x28) = usesRectangularPictureFrame(pictureRecords[*SINGLE_PIC->current].category);
    SINGLE_PIC->action = pictureDrawSlotForCategory(pictureRecords[*SINGLE_PIC->current].category);
    if (pictureRecords[*SINGLE_PIC->current].category == 10 && SINGLE_PIC->remaining) {
        OVL2_GS->f94 = 0x60000005;
        OVL2_CX->f3A0 = 3;
        OVL2_CX->pictureListIndex++;
        OVL2_CX->f954 = 2;
        OVL2_CX->menuStreamIndex = pictureSelectionIds[*SINGLE_PIC->current - 8];
        unlockDetailsForPicture(*SINGLE_PIC->current);
    }
}
#undef PICTURE_BASE

void initSinglePicture(void)
{
    unsigned long p;
    PictureState *q;
    Ovl2Gs *n;
    int i;

    pictureViewer = (PictureViewer *)allocResidentBytes(0x18A0);
    initInputSprites();
    q = SINGLE_PIC;
    q->scriptActive = 1;
    q->picturesAdvanced = 0;
    q->frameCounter = 0;
    n = (Ovl2Gs *)menuGraphics;
    q->remaining = 1;
    q->first = &n->f124;
    q->current = &n->f124;
    queueCurrentPictureRead();
    SINGLE_PIC->fF2E = 0;
    SINGLE_PIC->textState = 0;
    resetDrawSlotOffset(0, 0x15);
    resetDrawSlotOffset(0, 0xE);
    setMenuRamp(0xB, 1, 0, 0x19);
    SINGLE_PIC->baseDrawSlotMask = 0x204001;
    setActiveDrawSlotMask(0, 0x204001);
    SINGLE_PIC->fF48 = 0;
    SINGLE_PIC->fF49 = 0;
    p = (unsigned long)pictureViewer + 0x960;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x52C) = 0;
        p -= 0xA0;
    }
    p = (unsigned long)pictureViewer + 0x1E0;
    for (i = 15; i >= 0; i--) {
        *(short *)(p + 0x1450) = 0;
        p -= 0x20;
    }
    /* Both lookups write the same field in this path. */
    SINGLE_PIC->action = usesRectangularPictureFrame(pictureRecords[*SINGLE_PIC->current].category);
    SINGLE_PIC->action = pictureDrawSlotForCategory(pictureRecords[*SINGLE_PIC->current].category);
    OVL2_GS->menuStep = 4;
    playGameSample(0x5A);
}
#undef SINGLE_PIC

void stepPictureListFadeIn(void)
{
    if (((int *)pictureViewer)[4]++ < 0x20) {
        displayControl->clearR = (((int *)pictureViewer)[4] + 1) * 143 / 32;
        displayControl->clearG = (((int *)pictureViewer)[4] + 1) * 135 / 32;
        displayControl->clearB = (((int *)pictureViewer)[4] + 1) * 83 / 32;
        displayControl->requestFlags |= 8;
    } else {
        startMenuTrail();
        ((int *)pictureViewer)[4] = 0;
        *(short *)((char *)menuGraphics + 0x86) = 2;
    }
}

void stepStagePictureFadeIn(void)
{
    if (((int *)pictureViewer)[4]++ < 0x20) {
        displayControl->clearR = (((int *)pictureViewer)[4] + 1) * 143 / 32;
        displayControl->clearG = (((int *)pictureViewer)[4] + 1) * 135 / 32;
        displayControl->clearB = (((int *)pictureViewer)[4] + 1) * 83 / 32;
        displayControl->requestFlags |= 8;
    } else {
        startMenuTrail();
        ((int *)pictureViewer)[4] = 0;
        *(short *)((char *)menuGraphics + 0x86) = 2;
    }
}

void advancePictureListAfterEffect(void)
{
    if (*(int *)(menuEffects + 0x14) == 2) {
        if (*(short *)(gameDisplayState + 0x954) == 1) {
            if (*(int *)((char *)pictureViewer + 0xC) != 0) {
                initDrawSlotMotion(0, 0xF);
                setActiveDrawSlotMask(0, 0x8000);
                OVL2_GS->menuStep = 3;
            } else {
                reverseDrawSlotMotion(0, 0xF);
                OVL2_GS->menuStep = 0xF;
            }
        } else if ((unsigned short)(*(unsigned short *)(gameDisplayState + 0x954) - 2) < 2 &&
                   *(int *)((char *)pictureViewer + 0xC) == 0) {
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->menuChoice = 4;
            setResidentArenaCursor((int)pictureViewer);
            initDrawSlotMotion(0, 0);
            initDrawSlotMotion(0, 1);
            setActiveDrawSlotMask(0, 3);
            startMenuPathSprites();
            *(char *)(gameDisplayState + 0x95E) = 0;
            *(short *)(gameDisplayState + 0x954) = 0;
        } else {
            OVL2_GS->menuStep = 3;
            initDrawSlotMotion(0, 0xF);
            setActiveDrawSlotMask(0, 0x8000);
        }
    }
}

void waitForPictureListDrawSlot(void) {
    int *a;
    short *b;
    int v;

    a = menuGraphics;
    if (*(short *)(*(int *)((char *)a + 0x16C) + 0xBE) == 1) {
        b = (short *)pictureViewer;
        v = *(int *)((char *)b + 0xC);
        if (v == 0) {
            *(short *)((char *)a + 0x86) = 0xF;
        } else {
            v = 4;
            *(short *)((char *)a + 0x86) = v;
            *(int *)((char *)b + 0x10) = 0;
        }
    }
}

void waitForStagePictureDrawSlot(void) {
    int *a0 = menuGraphics;
    if (*(short *)((char *)a0[0x5B] + 0xBE) == 1) {
        short *v1 = (short *)pictureViewer;
        int t = *(int *)((char *)v1 + 0xC);
        if (t == 0) {
            *(short *)((char *)a0 + 0x86) = 0xF;
        } else {
            *(short *)((char *)a0 + 0x86) = 4;
            *(int *)((char *)v1 + 0x10) = 0;
        }
    }
}

void stepPictureFrameOpening(void)
{
    int *p = (int *)pictureViewer;

    if (p[4] < 0x3C) {
        p[4] = p[4] + 1;
    } else {
        *(short *)((char *)menuGraphics + 0x86) = 5;
    }

    drawPictureFrame();
}

const RECT pictureBackupRect = {0x340, 0x100, 0x40, 0x100};
const RECT pictureStripRect = {0x2C0, 0x100, 0x40, 0x100};

/* State step: relocate the loaded file's offset lists, hand its parts to
 * ignoreMenuBundleEntry, uploadMenuTim (one to four) and uploadMenuTimBundleWithScratchSize, then keep a
 * copy of a screen rectangle; sets state 6. */
int prepareLoadedPicture(void)
{
    int *file;
    int *pics;
    int size;
    int count;

    drawPictureFrame();
    if (OVL2_CX->assetReadPending != 0) {
        return 0;
    }
    /* From here retail leaves the result unset: there is no other return. */
    size = displayScene->streamReadSlot;
    file = (int *)relocateOffsetList((void *)size);
    *(int *)((char *)menuGraphics + 0x28) = size;
    if (*(int *)file[3] != 0) {
        ignoreMenuBundleEntry(file[3]);
    }
    {
        PictureViewer *db = pictureViewer;
        volatile int *dc = menuGridState;

        *(int *)((char *)db + 0xF34) = file[0];
        *(u8 *)(dc[0x17] + 0x33) = pictureRecords[**(short **)((char *)db + 0x189C)].icon;
    }
    count = *(int *)file[1];
    {
        RECT store = pictureBackupRect;

        *(int *)((char *)menuGraphics + 0xB0) = 0;
        *(int *)((char *)menuGraphics + 0xB4) = 0;
        pics = (int *)relocateOffsetList((void *)file[1]);
        {
            RECT strip = pictureStripRect;

            MoveImage(&strip, 0x340, 0x100);
            DrawSync(0);
            *(int *)((char *)pictureViewer + 0x1694) = 0;
            switch (count) {
            case 1:
                uploadMenuTim(pics[0]);
                break;
            case 2:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                break;
            case 3:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                uploadMenuTim(pics[2]);
                break;
            case 4:
                uploadMenuTim(pics[0]);
                uploadMenuTim(pics[1]);
                uploadMenuTim(pics[2]);
                uploadMenuTim(pics[3]);
                break;
            }
            if (*(int *)file[2] != 0) {
                uploadMenuTimBundleWithScratchSize(file[2], 0x4000);
                initBriefingPage();
            }
            setResidentArenaCursor(pics[0]);
            *(int *)((char *)pictureViewer + 0x1694) = (int)allocResidentBytes(0x8100);
            StoreImage(&store, *(u_long **)((char *)pictureViewer + 0x1694));
            DrawSync(0);
            *(short *)((char *)menuGraphics + 0x86) = 6;
        }
    }
}

void queuePictureIntroStream(void *arg)
{
    drawPictureFrame();
    OVL2_PIC->streamEnabled = 1;
    switch (pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].fileId) {
    case 0x174:
    case 0x16A:
    case 0x178:
        OVL2_GS->f12C = 0x912;
        break;
    case 0x14B:
    case 0x10E:
        OVL2_GS->f12C = 0x913;
        break;
    case 0x135:
        OVL2_GS->f12C = 0x915;
        break;
    default:
        OVL2_PIC->streamEnabled = 0;
        break;
    }
    if (queuePictureRequest() != 0) {
        setActiveDrawSlotMask(0, *(int *)((char *)pictureViewer + 0xF30) | 0x800000);
        setMenuRamp(3, 1, 0, 0xA);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x32) = 0;
    }
    if (OVL2_PIC->streamEnabled != 0)
        playGameSample(0x37);
    OVL2_GS->menuStep = 7;
    *(int *)((char *)pictureViewer + 0xF44) = 0xB4;
}

#define DB0_INT(off) (*(int *)((char *)pictureViewer + (off)))

/* State step: while 0x1698 of pictureViewer is set, count 0xF44 down and watch
 * getStreamPlaybackTicks and the confirm button; once slot 3 is idle, set up state 8. */
int stepPictureIntroStream(void)
{
    int r;
    int v;

    r = getMenuRampState(3);
    drawPictureFrame();
    if (OVL2_PIC->streamEnabled != 0) {
        if (getCdStreamTicks() == 0) {
            if (DB0_INT(0xF44) > 0) {
                DB0_INT(0xF44)--;
                return 0;
            }
        }
        if (OVL2_PIC->streamEnabled != 0) {
            if (getStreamPlaybackTicks(*(int *)((char *)menuGraphics + 0x12C)) == -1) {
                setMenuRamp(3, 3, -1, -1);
            } else if (*(int *)(gameDisplayState + 0x12C) & 0x10) {
                setMenuRamp(3, 3, -1, -1);
                requestStreamReset(0, 0);
            }
        }
    }
    if (r == 0) {
        cancelPictureRequest();
        setActiveDrawSlotMask(0, DB0_INT(0xF30) | (1 << DB0_INT(0x1C)));
        DB0_INT(0x16AC) = resetAndSelectPictureRamp(pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].category);
        setMenuRamp(1, 1, 0, 15);
        if (DB0_INT(0x16AC) != 0) {
            setMenuRamp(DB0_INT(0x16AC), 1, 0, 15);
        }
        playGameSample(100);
        v = pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].category;
        if (v == 0) {
            *(char *)(menuGridState[0x17] + 0x32) = 0;
        } else if (v == 1) {
            *(char *)(menuGridState[0x17] + 0x32) = v;
        }
        *(short *)((char *)menuGraphics + 0x86) = 8;
    }
    /* Retail leaves the result unset here: only the early exit returns 0. */
}

const RECT pictureRampRect = {0x340, 0x100, 0xC4, 0x100};

void waitForPictureRamp(void)
{
    RECT buf;
    Ovl2Gs *p;

    drawPictureFrame();
    if (getMenuRampState(1) == 2) {
        p = OVL2_GS;
        p->menuStep = 9;
        p->f1A4 = 0;
        pictureViewer->frameCounter = -1;
        setGameVoiceLevelTarget(p->f130, 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->f134, 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->f138, 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->f13C, 0x32, 0x1E);
        setGameVoiceLevelTarget(OVL2_GS->f140, 0x32, 0x1E);
    } else {
        OVL2_GS->f1A4 += 1;
        buf = pictureRampRect;
        ClearImage(&buf, 0, 0, 0);
    }
}

extern void configurePictureLayout(short kind);

int startPicturePresentation(void *arg)
{
    char *p;
    Ovl2Gs *q;

    drawPictureFrame();
    configurePictureLayout(pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].category);
    p = (char *)pictureViewer;
    q = (Ovl2Gs *)menuGraphics;
    q->f12C = pictureRecords[**(short **)(p + 0x189C)].resourceId;
    ((PictureViewer *)p)->frameCounter = 0;
    setInputSpriteLayout(pictureRecords[**(short **)(p + 0x189C)].inputSpriteLayout, q->fB0, q->fB4);
    if (queuePictureRequest()) {
        OVL2_GS->menuStep = 10;
        *(int *)((char *)pictureViewer + 0xF44) = 0xB4;
    } else {
        OVL2_GS->menuStep = 11;
    }
    OVL2_GS->f128 = 0;
    return 1;
}

void waitForPictureStreamStart(void *arg) {
    int x;

    drawPictureFrame();
    if (getCdStreamTicks() != 0) {
        *(short *)(*(int *)&menuGraphics + 0x86) = 0xB;
        return;
    }
    x = *(int *)((char *)pictureViewer + 0xF44) - 1;
    *(int *)((char *)pictureViewer + 0xF44) = x;
    if (x < 0) {
        *(short *)(*(int *)&menuGraphics + 0x86) = 0xB;
        *(int *)((char *)pictureViewer + 0xF38) = 2;
    }
}

int drawPicturePanelsAndStepText(void);

#define F1D_CX ((Ovl2Ctx *)gameDisplayState)
#define F1D_VW ((char *)pictureViewer)
#define F1D_CUR (*(short **)(F1D_VW + 0x189C))
#define F1D_KIND (pictureRecords[*F1D_CUR].category)

typedef struct { short picturesAdvanced, f2; char pad4[0x189C - 4]; short *cur; } ViewHdr;

void updatePictureDisplay(void *arg)
{
    int i;
    int r;
    char *v;
    Ovl2Gs *gs;
    int idx;
    u8 *seen;

    drawPictureFrame();
    if (F1D_KIND == 8)
        stepBriefingToLastPage();
    if (F1D_KIND == 0xB)
        stepBriefingToPenultimatePage();
    if (*(int *)((char *)OVL2_GS + 0x114) != 0) {
        if (F1D_KIND == 9)
            stepPictureMovie(0x40);
        else
            stepPictureMovie(0x10);
        if (OVL2_GS->f128 == 0) {
            for (i = 0; i < *(int *)(F1D_VW + 0x1650); i++) {
                OVL2_GS->packetCursor = (int)drawPagedTexture(
                    (POLY_FT4 *)OVL2_GS->packetCursor, (u_long *)(*(int *)((char *)OVL2_GS + 8) + 8),
                    (RECT *)(F1D_VW + 0x1654 + i * 8), (RECT *)(F1D_VW + 0x1674 + i * 8));
            }
        }
    }
    r = drawPicturePanelsAndStepText();
    if (r == 1) {
        *(int *)(F1D_VW + 0xF38) = 2;
    } else if (r == 2) {
        restorePictureArenaCursor();
        {
            char *w = F1D_VW;
            Ovl2Gs *g = OVL2_GS;
            *(int *)(w + 0xF38) = 0;
            g->f128 = 1;
        }
    }
    if (*(int *)(F1D_VW + 0xF38) == 1 && (F1D_CX->pressed & 0x10))
        *(int *)(F1D_VW + 0xF38) = 2;
    OVL2_GS->packetCursor = (int)updateAndDrawInputSprites((u_long *)OVL2_GS->activeOrderingTable, (u_long *)OVL2_GS->packetCursor);
    v = F1D_VW;
    gs = OVL2_GS;
    if (*(short *)(v + 2) == 0 || gs->f128 == 1) {
        RECT rect;

        idx = **(short **)(v + 0x189C);
        gs->menuStep = 0xC;
        *(int *)(v + 0x24) = pictureRecords[**(short **)(v + 0x189C)].category;
        seen = (u8 *)F1D_CX + (idx + 0xD98);
        if (*seen == 0) {
            if (**(short **)(v + 0x189C) != 0x58 && **(short **)(v + 0x189C) != 0xA7 &&
                **(short **)(v + 0x189C) != 0x7F && **(short **)(v + 0x189C) != 0x95)
                *seen = 1;
        } else if (*seen == 1) {
            *seen = 2;
        }
        rect = pictureStripRect;
        if (*(int *)(F1D_VW + 0x1694) != 0) {
            LoadImage((RECT *)&rect, *(u_long **)(F1D_VW + 0x1694));
            DrawSync(0);
        }
        if (pictureRecords[*F1D_CUR].fileId == 0x153) {
            Ovl2Ctx *x = F1D_CX;
            if (x->menuModeFlags & 0x20) {
                OVL2_GS->f94 = 0x60000005;
                x->f3A0 = 3;
                x->menuStreamIndex = 0x1D;
                x->f954 = 1;
                F1D_CX->pictureListIndex = 0;
                return;
            }
        }
        {
            ViewHdr *w = (ViewHdr *)F1D_VW;
            w->cur += 2;
            w->picturesAdvanced++;
            F1D_CX->pictureListIndex++;
        }
        {
            char *w = F1D_VW;
            *(short *)(w + 2) = 1;
            *(int *)(w + 0x10) = 0;
            reverseDrawSlotMotion(0, *(int *)(w + 0x1C));
        }
        OVL2_GS->f1A4 = 0x3C;
        setMenuRamp(1, 3, -1, -1);
        if (*(int *)(F1D_VW + 0x16AC) != 0)
            setMenuRamp(*(int *)(F1D_VW + 0x16AC), 3, -1, -1);
        {
            char *w = F1D_VW;
            Ovl2Gs *g = OVL2_GS;
            *(int *)(w + 0xF38) = 0;
            setResidentArenaCursor(*(int *)((char *)g + 0x28));
        }
        (*(int *)(F1D_VW + 0xC))--;
        cancelPictureRequest();
        playGameSample(0x65);
        setGameVoiceLevelTarget(*(int *)((char *)OVL2_GS + 0x130), 0x64, 0x1E);
        setGameVoiceLevelTarget(*(int *)((char *)OVL2_GS + 0x134), 0x64, 0x1E);
        setGameVoiceLevelTarget(*(int *)((char *)OVL2_GS + 0x138), 0x64, 0x1E);
        setGameVoiceLevelTarget(*(int *)((char *)OVL2_GS + 0x13C), 0x64, 0x1E);
        setGameVoiceLevelTarget(*(int *)((char *)OVL2_GS + 0x140), 0x64, 0x1E);
    } else {
        (*(int *)(v + 0x10))++;
    }
}

int queuePreviousPictureRequest(void *arg)
{
    drawPictureFrame();
    if (*(int *)(gameDisplayState + 0x12C) & 0x10)
        setMenuRamp(1, 0, 0, 0);
    if (getMenuRampState(1) != 0)
        return 1;
    {
        setActiveDrawSlotMask(0, *(int *)((char *)pictureViewer + 0xF30));
        OVL2_PIC->streamEnabled = 1;
        switch (pictureRecords[(*(short **)((char *)pictureViewer + 0x189C))[-2]].fileId) {
        case 0x10E:
        case 0x14B:
        case 0x15D:
            OVL2_GS->f12C = 0x914;
            break;
        case 0x135:
            OVL2_GS->f12C = 0x916;
            break;
        default:
            OVL2_PIC->streamEnabled = 0;
            break;
        }
        if (queuePictureRequest() != 0) {
            setActiveDrawSlotMask(0, 0x808000);
            setMenuRamp(3, 1, 0, 0xA);
            *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x32) = 1;
        } else {
            setMenuRamp(3, 0, 0, 0);
        }
        OVL2_GS->menuStep = 0xD;
        *(int *)((char *)pictureViewer + 0xF44) = 0xB4;
    }
}

#define OVL2_VW23 ((char *)pictureViewer)
#define ENTRY_F23CC (pictureRecords[**(short **)(OVL2_VW23 + 0x189C)])

/* PROTO: integer result; only the early exits return 0, the rest falls off the end as retail does. */
int chooseNextPictureStep(void)
{
    int r;

    r = getMenuRampState(3);
    drawPictureFrame();
    if (*(int *)(OVL2_VW23 + 0x1698) != 0) {
        if (getCdStreamTicks() == 0) {
            *(int *)(OVL2_VW23 + 0xF44) -= 1;
            return 0;
        }
        if (*(int *)(OVL2_VW23 + 0x1698) != 0) {
            if (getStreamPlaybackTicks(menuGraphics[0x4B]) == -1) {
                setMenuRamp(3, 3, -1, -1);
            } else if (*(int *)(gameDisplayState + 0x12C) & 0x10) {
                setMenuRamp(3, 3, -1, -1);
                requestStreamReset(0, 0);
            }
        }
    }
    if (r == 0) {
        cancelPictureRequest();
        queueCurrentPictureRead();
        *(int *)(OVL2_VW23 + 0x1C) = pictureDrawSlotForCategory(ENTRY_F23CC.category);
        if (*(int *)(OVL2_VW23 + 0xC) == 0 || ENTRY_F23CC.category == 10) {
            *(short *)((char *)menuGraphics + 0x86) = 14;
            menuGraphics[0x69] = 30;
            return 0;
        }
        switch (ENTRY_F23CC.category) {
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 11:
            if (*(unsigned *)(OVL2_VW23 + 0x24) < 3) {
                *(short *)((char *)menuGraphics + 0x86) = 14;
                menuGraphics[0x69] = 30;
            } else {
                *(short *)((char *)menuGraphics + 0x86) = 5;
            }
            break;
        case 0:
        case 1:
        case 2:
            if (*(unsigned *)(OVL2_VW23 + 0x24) >= 3) {
                *(short *)((char *)menuGraphics + 0x86) = 14;
                *(int *)(OVL2_VW23 + 0x10) = 30;
            } else {
                *(short *)((char *)menuGraphics + 0x86) = 5;
            }
            break;
        }
    }
}

void advancePictureTransition(void *arg)
{
    short *p;
    int x;
    int idx;
    Ovl2Gs *cnt;

    drawPictureFrame();
    p = (short *)pictureViewer;
    x = *(int *)((char *)p + 0x10);
    if (x > 0) {
        *(int *)((char *)p + 0x10) = x - 1;
        return;
    }
    idx = 0;
    if (*(int *)((char *)p + 0xC) != 0) {
        idx = **(short **)((char *)p + 0x189C);
    }
    if (*(int *)((char *)p + 0xC) == 0 || pictureRecords[idx].category == 0xA) {
        cnt = (Ovl2Gs *)menuGraphics;
        x = (unsigned short)cnt->menuStep;
        cnt->menuStep = x + 1;
        reverseDrawSlotMotion(0, 0xF);
        playGameSample(0x5B);
    } else {
        cnt = (Ovl2Gs *)menuGraphics;
        cnt->menuStep = 4;
        *(int *)((char *)p + 0x28) = 1 - *(int *)((char *)p + 0x28);
        initDrawSlotMotion(0, *(int *)((char *)p + 0x1C));
    }
}

#define SINGLE_PIC ((PictureState *)pictureViewer)

/* PROTO: Menu step [5][15] ignores the result. Only the picture-selection path returns zero. */
int finishPictureList(void)
{
    Ovl2Gs *p = OVL2_GS;

    p->records[0][15].phase = 1;
    p->menuChoice = 0;
    p->viewerBank = 6;
    p->menuStep = 0;
    p->fE0 = 0;

    if (SINGLE_PIC->remaining != 0 && pictureRecords[*SINGLE_PIC->current].category == 0xA) {
        Ovl2Ctx *c;

        OVL2_GS->f11C = 1;
        c = OVL2_CX;
        c->pictureListIndex++;
        c->f954 = 2;
        OVL2_CX->menuStreamIndex = pictureSelectionIds[*SINGLE_PIC->current - 8];
        unlockDetailsForPicture(*SINGLE_PIC->current);
        return 0;
    }

    OVL2_CX->pictureListIndex = 0;
    OVL2_CX->menuModeFlags &= ~0x40;
    setResidentArenaCursor((int)pictureViewer);
    setActiveDrawSlotMask(0, 0x8000);
}

#undef SINGLE_PIC

int finishStagePictureList(void)
{
    Ovl2Ctx *c;
    int idx;
    int s;

    if (getMenuRampState(1) == 0) {
        OVL2_GS->menuBank = 0;
        OVL2_GS->menuPhase = 0;
        OVL2_GS->menuChoice = 0;
        setResidentArenaCursor((int)pictureViewer);
        initDrawSlotMotion(0, 1);
        setActiveDrawSlotMask(0, 3);
        setMenuRamp(0xF, 1, 0, 0x19);
        startMenuPathSprites();
        if (*(int *)((char *)pictureViewer + 0xC) != 0 &&
            pictureRecords[**(short **)((char *)pictureViewer + 0x189C)].category == 0xA) {
            OVL2_GS->f11C = 1;
            c = (Ovl2Ctx *)gameDisplayState;
            c->pictureListIndex++;
            c->f954 = 2;
            idx = **(short **)((char *)pictureViewer + 0x189C);
            s = pictureSelectionIds[idx - 8];
            unlockDetailsForPicture(idx);
            ((Ovl2Ctx *)gameDisplayState)->menuStreamIndex = s;
            return 0;
        } else {
            ((Ovl2Ctx *)gameDisplayState)->pictureListIndex = 0;
            ((Ovl2Ctx *)gameDisplayState)->menuModeFlags &= ~0x80;
            ((Ovl2Ctx *)gameDisplayState)->f954 = 0;
        }
    }
}

void finishSinglePicture(void)
{
    if (!getMenuRampState(1)) {
        OVL2_GS->menuBank = 3;
        OVL2_GS->menuPhase = 3;
        OVL2_GS->loadStep = 6;
        setResidentArenaCursor((int)pictureViewer);
    }
}

void checkPictureResourceDisc(void) {
    int *p1;
    int *p2;
    int *p3;
    int *p4;

    if (isDiscResourceAvailable(
            pictureRecords[*(short *)((int)*(int * volatile *)&menuGraphics + 0x124)].resourceId) == 1) {
        setActiveDrawSlotMask(0, 0);
        p1 = *(int * volatile *)&menuGraphics;
        setResidentArenaCursor(*(int *)((int)p1 + 0x28));
        playGameSample(0x3C);
        p2 = *(int * volatile *)&menuGraphics;
        *(char *)((int)p2 + 0x7D) = 2;
        p3 = *(int * volatile *)&menuGraphics;
        *(short *)((int)p3 + 0x86) = 0;
    } else {
        p4 = *(int * volatile *)&menuGraphics;
        *(unsigned short *)((int)p4 + 0x86) =
            *(unsigned short *)((int)p4 + 0x86) + 1;
    }
}

void startPictureDiscChange(void)
{
    int v;

    v = getResourceDiscMask(pictureRecords[OVL2_GS->f124].resourceId);
    if (v == 1 || v == 3) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 0;
        OVL2_GS->menuStep += 1;
    } else if (v == 2) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 1;
        OVL2_GS->menuStep += 1;
    }
}

void waitForPictureDiscLidOpen(void) {
    int a;
    a = getCdRecoveryPhase();
    if (a == 3) {
        *(unsigned short *)((char *)menuGraphics + 0x86) += 1;
    }
    if (*(int *)(gameDisplayState + 0x12C) & 0x20) {
        if (a != 1) {
            a = tryCdStandby();
            if (a == 1) {
                *((char *)menuGraphics + 0x7D) = a;
                *(short *)((char *)menuGraphics + 0x86) = 0;
            } else {
                *((char *)menuGraphics + 0x7D) = 5;
                *(short *)((char *)menuGraphics + 0x86) = 3;
            }
        }
    }
}

void pollPictureDiscChange(void) {
    int a;
    char *p;

    a = getCdRecoveryPhase();
    if (a == 0 || a == 2) {
        p = (char *)menuGraphics;
        *(unsigned short *)(p + 0x86) += 1;
    } else if (a == 1) {
        *(u8 *)((char *)menuGridState[0x17] + 0x3D) = 4;
    }
    if ((*(int *)(gameDisplayState + 0x12C) & 0x20) && a != 1) {
        a = tryCdStandby();
        if (a == 1) {
            *(u8 *)((char *)menuGraphics + 0x7D) = a;
            *(unsigned short *)((char *)menuGraphics + 0x86) = 0;
        } else {
            *(u8 *)((char *)menuGraphics + 0x7D) = 5;
            *(unsigned short *)((char *)menuGraphics + 0x86) = 3;
        }
    }
}

void recheckPictureResourceDisc(void)
{
    if (isDiscResourceAvailable(pictureRecords[OVL2_GS->f124].resourceId) == 1)
    {
        setActiveDrawSlotMask(0, 0);
        setResidentArenaCursor(OVL2_GS->f28);
        playGameSample(0x3C);
        OVL2_GS->menuPhase = 2;
        OVL2_GS->menuStep = 0;
    }
    else
    {
        OVL2_GS->menuStep += 1;
    }
}

void retryPictureDiscChange(void) {
    int idx;
    int r;
    idx = *(short *)((char *)menuGraphics + 0x124);
    r = getResourceDiscMask(pictureRecords[idx].resourceId);
    if (r == 1 || r == 3) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 2;
        *(short *)((char *)menuGraphics + 0x86) = 2;
    } else if (r == 2) {
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 3;
        *(short *)((char *)menuGraphics + 0x86) = r;
    }
}

void checkStageDiscMask(void)
{
    int r;
    int t;

    r = getDiscStatus();
    if (r == 1) {
        t = stageDiscMask[*(short *)(gameDisplayState + 0x38C)];
        if (t == r || t == 3)
            goto A; /* FAKE(goto): the t == 1 and r == 2 tests share the call block A; the labels sit inside later blocks */
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = r;
        goto bump;
    } else if (r == 2) {
        if ((unsigned)(stageDiscMask[*(short *)(gameDisplayState + 0x38C)] - 2) < 2) {
A:
            setActiveDrawSlotMask(0, 3);
            OVL2_GS->menuBank = 0;
            OVL2_GS->menuPhase = 0;
            OVL2_GS->loadStep = 0;
            setResidentArenaCursor((int)pictureMenuState);
            playGameSample(0x3B);
            return;
        }
        goto C;
    }
    if (r == 4 || r == -1) {
C:
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 0;
bump:
        OVL2_GS->menuStep++;
    }
}

void waitForStageDiscLidOpen(void)
{
    if (getCdRecoveryPhase() == 3)
    {
        int *p = *(int *volatile *)&menuGraphics;
        *(short *)((int)p + 0x86) += 1;
    }
}

void pollStageDiscChange(void)
{
    int r;

    r = getCdRecoveryPhase();
    if (r == 0 || r == 2) {
        (*(unsigned short *)((char *)menuGraphics + 0x86))++;
    } else if (r == 1) {
        *(unsigned char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = 4;
    }
}

void recheckStageDiscMask(void)
{
    int r;
    int x;
    int one;
    int t;
    int v;
    r = getDiscStatus();
    one = 1;
    x = 2;
    if (r == one) {
        v = stageDiscMask[*(short *)(gameDisplayState + 0x38C)];
        if (v == one)
            goto A; /* FAKE(goto): both arms share the call tail; the label sits inside the second test */
        x = 3;
        if (v == x)
            goto A;
        goto B;
    }
    if (r == 2) {
        v = stageDiscMask[*(short *)(gameDisplayState + 0x38C)];
        if ((unsigned)(v - 2) < 2) {
A:
            setActiveDrawSlotMask(0, 3);
            *((char *)menuGraphics + 0x7C) = 0;
            *((char *)menuGraphics + 0x7D) = 0;
            t = (int)pictureMenuState;
            *(short *)((char *)menuGraphics + 0x1C6) = 0;
            setResidentArenaCursor(t);
            playGameSample(0x3B);
            return;
        }
        goto B;
    }
    if (r == 4 || r == -1) {
B:
        beginCdStop();
        setActiveDrawSlotMask(0, 0x200000B);
        *(char *)(*(int *)((char *)menuGridState + 0x5C) + 0x3D) = x;
        *(short *)((char *)menuGraphics + 0x86) = one;
    }
}

#define G ((char *)menuGraphics)
#define F(o) (*(int *)(G + o))

void restartMenuVoicesWithNoteOffset(int a)
{
    int r;
    requestGameVoiceKeyOff(F(0x130));
    requestGameVoiceKeyOff(F(0x134));
    requestGameVoiceKeyOff(F(0x138));
    requestGameVoiceKeyOff(F(0x13C));
    requestGameVoiceKeyOff(F(0x140));
    F(0x130) = playGameSample(0x5D);
    F(0x134) = playGameSample(0x5E);
    F(0x138) = playGameSample(0x5F);
    F(0x13C) = playGameSample(0x60);
    F(0x140) = playGameSample(0x61);
    r = getGameSampleDefaultNote(0x5D);
    setGameVoiceNote(F(0x130), (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x5E);
    setGameVoiceNote(F(0x134), (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x5F);
    setGameVoiceNote(F(0x138), (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x60);
    setGameVoiceNote(F(0x13C), (unsigned short)(a + r));
    r = getGameSampleDefaultNote(0x61);
    setGameVoiceNote(F(0x140), (unsigned short)(a + r));
}

#undef F
#undef G

extern unsigned char font4Advances[], font3Advances[];
extern unsigned char font8Advances[], font9Advances[], font56Advances[];

typedef struct {
    unsigned char r, g, b, f28CF;
    int textLength;
    int orderingTables[2];
    u_long *ot;
    int f28E0;
    short x, y;
    short f28E8, f28EA;
    short tpage;
    short clut;
    short cols, sy;
    short tx, ty;
    short u, v;
    unsigned short cx, cy;
    unsigned char w, h, first, prop;
    unsigned char *widths;
    unsigned char abe, abr, spaceWidth;
    char tween;
    short t0, t1;
    short t;
} OverlayFont;

/* Several routines address the same fields relative to the 32 KiB boundary. */
typedef struct {
    char pad0[0xCA4];
    SPRT *cur;
    char padCA8[0x28CC - 0xCA8];
    OverlayFont font;
} OverlayFontView;
#define FONT_VIEW ((OverlayFontView *)(menuText + 0x8000))
#define FONT (FONT_VIEW->font)

/* The text state menuText points to (0xA914 bytes): two buffers of 300 glyph sprites and their cursor, then the print position, colour, font cell and advance, texture origin, CLUT position and per-font flags that selectOverlayFont sets. */
typedef struct {
    char pad0[0x5DC4];
    SPRT sprt[2][300];
    SPRT *cur;
    char pad8CA8[0xA8C8 - 0x8CA8];
    void *f28C8;
    OverlayFont font;
} Ovl2Text;
#define TXT ((Ovl2Text *)menuText)

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(OverlayFontView, cur) + 0x8000 == __builtin_offsetof(Ovl2Text, cur), "upper cursor view");
_Static_assert(__builtin_offsetof(OverlayFontView, font) + 0x8000 == __builtin_offsetof(Ovl2Text, font), "upper font view");
_Static_assert(sizeof(Ovl2Text) == 0xA914, "text state size");
_Static_assert(__builtin_offsetof(Ovl2Text, cur) == 0x8CA4, "glyph cursor");
_Static_assert(__builtin_offsetof(Ovl2Text, font.widths) == 0xA904, "advance table");
#endif

void setOverlayTextPosition(int a0, int a1)
{
    char *p = menuText + 0x8000;
    *(int *)(p + 0x28E4) = (a0 & 0xFFFF) | (a1 << 16);
    *(int *)(p + 0x28E8) = (a0 & 0xFFFF) | (a1 << 16);
}

void setOverlayTextColor(int a0, int a1, int a2)
{
    *(int *)(*(int *)&menuText + 0x8000 + 0x28CC) = a0 | (a1 << 8) | (a2 << 16);
}

void setOverlayTextBlend(short mode)
{
    if (mode == -1) {
        FONT.abe = 0;
        FONT.abr = 0;
    } else {
        FONT.abe = 1;
        FONT.abr = mode;
    }
    FONT.tpage = getTPage(0, FONT.abr, FONT.tx, FONT.ty);
}

void setOverlayTextTweenTime(int arg0)
{
    *(short *)(menuText + 0x8000 + 0x2910) = arg0;
}

void configureOverlayTextTween(int a0, int a1, int a2)
{
    *(char *)(menuText + 0x8000 + 0x290B) = a0;
    *(short *)(menuText + 0x8000 + 0x290C) = a1;
    *(short *)(menuText + 0x8000 + 0x290E) = a2;
}

void setOverlayTextHighlight(int enabled)
{
    /* Disabling blending leaves the previous page mode intact. */
    if (enabled) {
        FONT.cy = 0x15;
        FONT.abe = 1;
        FONT.abr = 2;
    } else {
        FONT.cy = 0x13;
        FONT.abe = 0;
    }
    FONT.tpage = getTPage(0, FONT.abr, FONT.tx, FONT.ty);
    FONT.clut = getClut(FONT.cx, FONT.cy);
}

void selectOverlayFont(int a0)
{
    Ovl2Text *p;

    switch (a0) {
    case 1:
        TXT->font.w = 6;
        TXT->font.h = 6;
        TXT->font.cols = 0x10;
        TXT->font.sy = 2;
        TXT->font.tx = 0x140;
        TXT->font.ty = 0x140;
        TXT->font.cx = 0x140;
        TXT->font.cy = 0x158;
        TXT->font.first = 0x20;
        TXT->font.prop = 0;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 2:
        TXT->font.w = 6;
        TXT->font.h = 6;
        TXT->font.cols = 0x20;
        TXT->font.sy = 2;
        TXT->font.tx = 0x188;
        TXT->font.ty = 0x118;
        TXT->font.cx = 0x180;
        TXT->font.cy = 0x1FE;
        TXT->font.first = 0x20;
        TXT->font.prop = 0;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 3:
        TXT->font.w = 0x10;
        TXT->font.h = 0x15;
        TXT->font.cols = 0x10;
        TXT->font.sy = 1;
        TXT->font.tx = 0x300;
        TXT->font.ty = 0x17E;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x2D;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font3Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 4:
        TXT->font.w = 0x10;
        TXT->font.h = 0x15;
        TXT->font.cols = 0x10;
        TXT->font.sy = 1;
        TXT->font.tx = 0x300;
        TXT->font.ty = 0x100;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x2D;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font4Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 5:
        TXT->font.w = 0xC;
        TXT->font.h = 0x10;
        TXT->font.cols = 0x15;
        TXT->font.sy = 1;
        TXT->font.tx = 0x340;
        TXT->font.ty = 0;
        TXT->font.cx = 0x1A0;
        TXT->font.cy = 0x13;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font56Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 6:
        TXT->font.w = 0xC;
        TXT->font.h = 0x10;
        TXT->font.cols = 0x15;
        TXT->font.sy = 1;
        TXT->font.tx = 0x340;
        TXT->font.ty = 0;
        TXT->font.cx = 0x1A0;
        TXT->font.cy = 0x15;
        TXT->font.first = 0x21;
        TXT->font.prop = 1;
        TXT->font.widths = font56Advances;
        TXT->font.spaceWidth = 4;
        TXT->font.abe = 1;
        TXT->font.abr = 2;
        break;
    case 7:
        TXT->font.w = 6;
        TXT->font.h = 0xA;
        TXT->font.cols = 0x19;
        TXT->font.sy = 1;
        TXT->font.tx = 0x180;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x190;
        TXT->font.cy = 0x1FF;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        break;
    case 8:
        TXT->font.w = 8;
        TXT->font.h = 0x1D;
        TXT->font.cols = 0xC;
        TXT->font.sy = 1;
        TXT->font.tx = 0x396;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x1B0;
        TXT->font.cy = 0x2F;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        TXT->font.prop = 1;
        TXT->font.widths = font8Advances;
        break;
    case 9:
        TXT->font.w = 8;
        TXT->font.h = 0x1D;
        TXT->font.cols = 0xC;
        TXT->font.sy = 1;
        TXT->font.tx = 0x380;
        TXT->font.ty = 0x180;
        TXT->font.cx = 0x1B0;
        TXT->font.cy = 0x30;
        TXT->font.first = 0x30;
        TXT->font.prop = 0;
        TXT->font.spaceWidth = 6;
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        TXT->font.prop = 1;
        TXT->font.widths = font9Advances;
        break;
    }
    p = TXT;
    p->font.tpage = getTPage(0, p->font.abr, p->font.tx, p->font.ty);
    p->font.clut = getClut(p->font.cx, p->font.cy);
    p->font.u = (short)(p->font.tx % 64) * 4;
    p->font.v = p->font.ty % 256;
}

const DebriefLabelText debriefLabelText = {
    "SAM",
    "IRBM",
    "UI;4053",
    "UI;4052",
    "R;701",
    "R;808",
    "R;531",
    "R;501",
    "R;505U",
    "EC;17U",
    "V;22B",
    "AH;66B",
    "B;1C",
    "C;17B",
    "KC777",
    "UI;4054",
    "X;49",
    "XR;900",
    "R;352",
    "R;311",
    "R;103",
    "R;211",
    "R;102",
    "R;201",
    "R;101",
    "Su;43",
    "Su;37",
    "R;201U",
    "R;101U",
    "F;16XFU",
    "F?A;18U",
    "MiG;33",
    "EF2000E",
    "RF;12A2",
    "XFA;36A",
    "F?A;32C",
    "F;22C",
    "A?F;117X",
    "F;15S?MT",
    "F;16XA",
    "F;16XF",
    "F?A;18I",
    "NON",
    "NON TGT",
    "MSSL",
    "GUN",
    "GROUND TGT",
    "AIR TGT",
};

void initOverlayText(void)
{
    int k, j;

    menuText = (char *)allocResidentBytes(0xA914);
    for (k = 0; k < 2; k++) {
        TXT->font.orderingTables[k] = (int)allocResidentBytes(4);
        TXT->cur = TXT->sprt[k];
        TXT->font.abe = 0;
        TXT->font.abr = 0;
        selectOverlayFont(4);
        for (j = 0; j < 300; j++) {
            setlen(TXT->cur, 4);
            setcode(TXT->cur, 0x64);
            TXT->cur->r0 = 0x80;
            TXT->cur->g0 = 0x80;
            TXT->cur->b0 = 0x80;
            TXT->cur++;
        }
    }
    TXT->font.textLength = 0;
    TXT->font.tween = 0;
    setOverlayTextPosition(10, 0xC8);
    setOverlayTextColor(0x80, 0x80, 0x80);
}

void beginOverlayTextFrame(u_long *ot)
{
    char *base;
    char *upper;
    char *context;
    u_long *tag;
    int hi = 0x8000;

    context = gameDisplayState;
    base = menuText;
    *(char **)(base + 0x5DC0) = base + *(int *)(context + 4) * 12000;
    *(char **)(base + hi + 0xCA4) = base + (*(int *)(context + 4) * 6000 + 0x5DC4);
    *(char **)(base + hi + 0x28C8) = base + (*(int *)(context + 4) * 3600 + 0x8CA8);
    upper = base + hi;
    base += *(int *)(context + 4) * 4;
    base += hi;
    tag = *(u_long **)(base + 0x28D4);
    *(u_long **)(upper + 0x28DC) = tag;
    *(u_long **)(upper + 0x28E0) = tag;
    ClearOTagR(*(u_long **)(upper + 0x28DC), 1);
    upper = menuText + hi;
    addPrim(ot, *(u_long **)(upper + 0x28DC));
}

void setOverlayTextOrderingTable(int a0)
{
    if (a0 == -1) {
        char *b = menuText + 0x8000;
        *(int *)(b + 0x28DC) = *(int *)(b + 0x28E0);
    } else {
        char *b = menuText + 0x8000;
        *(int *)(b + 0x28DC) = a0;
    }
}

void drawSpriteGlyph(int c)
{
    SPRT *p;
    int t, q, r, n;
    u16 u, v;

    t = c - FONT.first;
    q = (t & 0xFF) / FONT.cols;
    r = (t & 0xFF) % FONT.cols;
    u = (u16)FONT.u + r * FONT.w;
    v = (u16)FONT.v + q * FONT.h;
    p = FONT_VIEW->cur;
    p->u0 = u;
    p->v0 = v;
    *(int *)&p->w = FONT.w | (FONT.h << 16);
    *(int *)&p->x0 = (u16)FONT.x | (FONT.y << 16);
    p->clut = FONT.clut;
    p->r0 = FONT.r;
    p->g0 = FONT.g;
    p->b0 = FONT.b;
    setSemiTrans(p, FONT.abe);
    p->tag = *FONT.ot | 0x04000000;
    *FONT.ot = (u_long)p << 8 >> 8;
    if (FONT.prop)
        FONT.x += FONT.widths[t & 0xFF];
    else {
        n = FONT.w + 1;
        FONT.x += n;
    }
    FONT_VIEW->cur++;
}

#define OVL2_QCUR (*(POLY_FT4 **)(menuText + 0x5DC0))
/* A textured quad as packed words: position pairs and texture pairs with CLUT and page. */
typedef struct {
    u_long tag;
    u_long rgb;
    u_long xy0, uv0, xy1, uv1, xy2, uv2, xy3, uv3;
} Ovl2QuadW;

/* PROTO: integer result; only the early exit returns 0, the rest falls off the end as retail does. */
int drawQuadGlyph(int a0)
{
    OverlayFontView *p;
    Ovl2QuadW *q;
    unsigned char c;
    short u, v;

    p = FONT_VIEW;
    c = a0 - p->font.first;
    q = (Ovl2QuadW *)OVL2_QCUR;
    u = p->font.u + (c % p->font.cols) * p->font.w;
    v = p->font.v + (c / p->font.cols) * p->font.h;
    q->uv0 = u | (v << 8) | (p->font.clut << 16);
    q->uv1 = (u + (p->font.w - 1)) | (v << 8) | (p->font.tpage << 16);
    q->uv2 = u | ((v + (p->font.h - 1)) << 8);
    q->uv3 = (u + (p->font.w - 1)) | ((v + (p->font.h - 1)) << 8);
    q->rgb = p->font.r | (p->font.g << 8) | (p->font.b << 16);
    if (p->font.tween == 1 && p->font.t < p->font.t0)
        return 0;
    if (p->font.tween == 1 && p->font.t < p->font.t1) {
        q->xy0 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0)) << 16) | (unsigned short)p->font.x;
        q->xy1 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0)) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
        q->xy2 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0) + (p->font.h - 1) * p->font.sy * (p->font.t - p->font.t0) / (p->font.t1 - p->font.t0)) << 16) | (unsigned short)p->font.x;
        q->xy3 = ((p->font.y + p->font.h * p->font.sy / 2 * (p->font.t1 - p->font.t) / (p->font.t1 - p->font.t0) + (p->font.h - 1) * p->font.sy * (p->font.t - p->font.t0) / (p->font.t1 - p->font.t0)) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
    } else {
        q->xy0 = (p->font.y << 16) | (unsigned short)p->font.x;
        q->xy1 = (p->font.y << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
        q->xy2 = ((p->font.y + (p->font.h - 1) * p->font.sy) << 16) | (unsigned short)p->font.x;
        q->xy3 = ((p->font.y + (p->font.h - 1) * p->font.sy) << 16) | ((p->font.x + (p->font.w - 1)) & 0xFFFF);
    }
    setlen(q, 9);
    setcode(q, 0x2C);
    setSemiTrans(q, FONT.abe);
    q->tag = *FONT.ot | 0x09000000;
    *FONT.ot = (u_long)q << 8 >> 8;
    if (FONT.prop)
        FONT.x += FONT.widths[c];
    else
        FONT.x += FONT.w + 1;
    OVL2_QCUR++;
}

void drawOverlaySpriteText(int a0, int a1, unsigned char *s)
{
    int i;
    char *p;
    int n;
    unsigned char *q;

    SetDrawMode(*(void **)(menuText + 0x8000 + 0x28C8), 0, 0, 0, 0);
    addPrim(*(u_long **)(menuText + 0x8000 + 0x28DC), *(u_long **)(menuText + 0x8000 + 0x28C8));
    *(char **)(menuText + 0x8000 + 0x28C8) += 0xC;
    for (i = 0; i < *(int *)(menuText + 0x8000 + 0x28D0); i++) {
        q = s + i;
        if (*q == 10) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
            *(unsigned short *)(menuText + 0x8000 + 0x28E6) += *(unsigned char *)(menuText + 0x8000 + 0x2901) * *(short *)(menuText + 0x8000 + 0x28F2);
        } else if (*q == 9) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
        } else if (*q == 0x20) {
            p = menuText + 0x8000;
            if (*(unsigned char *)(p + 0x2903))
                *(unsigned short *)(p + 0x28E4) += *(unsigned char *)(p + 0x290A);
            else {
                n = *(unsigned char *)(p + 0x2900) + 1;
                *(unsigned short *)(p + 0x28E4) += n;
            }
        } else {
            drawSpriteGlyph(*q);
        }
    }
    SetDrawMode(*(void **)(menuText + 0x8000 + 0x28C8), 0, 0, *(short *)(menuText + 0x8000 + 0x28EC), 0);
    addPrim(*(u_long **)(menuText + 0x8000 + 0x28DC), *(u_long **)(menuText + 0x8000 + 0x28C8));
    *(char **)(menuText + 0x8000 + 0x28C8) += 0xC;
}

void drawOverlayQuadText(int a0, int a1, unsigned char *s)
{
    int i;
    char *p;
    int n;
    unsigned char *q;

    for (i = 0; i < *(int *)(menuText + 0x8000 + 0x28D0); i++) {
        q = s + i;
        if (*q == 10) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
            *(unsigned short *)(menuText + 0x8000 + 0x28E6) += *(unsigned char *)(menuText + 0x8000 + 0x2901) * *(short *)(menuText + 0x8000 + 0x28F2);
        } else if (*q == 9) {
            *(unsigned short *)(menuText + 0x8000 + 0x28E4) = *(unsigned short *)(menuText + 0x8000 + 0x28E8);
        } else if (*q == 0x20) {
            p = menuText + 0x8000;
            if (*(unsigned char *)(p + 0x2903))
                *(unsigned short *)(p + 0x28E4) += *(unsigned char *)(p + 0x290A);
            else {
                n = *(unsigned char *)(p + 0x2900) + 1;
                *(unsigned short *)(p + 0x28E4) += n;
            }
        } else {
            drawQuadGlyph(*q);
        }
    }
}


void drawOverlayString(char *s)
{
    OverlayFontView *p = FONT_VIEW;
    p->font.textLength = strlen(s);
    drawOverlaySpriteText(FONT.x, FONT.y, (unsigned char *)s);
}

void printOverlayQuadText(const char *fmt, ...)
{
    char buf[0x200];
    int t;
    char *p;

    t = formatTextBuffer(buf, fmt, (char *)&fmt + 4);
    p = menuText + 0x8000;
    *(int *)(p + 0x28D0) = t;
    drawOverlayQuadText(*(short *)(p + 0x28E4), *(short *)(p + 0x28E6), buf);
}

void printZeroFilledOverlayQuadText(char *fmt, ...)
{
    char buf[0x200];
    int i;

    *(int *)(menuText + 0x8000 + 0x28D0) = formatTextBuffer(buf, fmt, (char *)&fmt + 4);
    i = 0;
    if (*(int *)(menuText + 0x8000 + 0x28D0) > 0) {
        do {
            if (buf[i] == 0x20) {
                buf[i] = 0x30;
            }
            i++;
        } while (i < *(int *)(menuText + 0x8000 + 0x28D0));
    }
    drawOverlayQuadText(*(short *)(menuText + 0x8000 + 0x28E4),
                  *(short *)(menuText + 0x8000 + 0x28E6), buf);
}


typedef struct { u8 x, y, color, active; } ReplayMarker;
typedef struct { char label[40]; u8 id, value; u8 pad[2]; } MenuEntry;
typedef struct {
    u8 mode, next;
    s16 time;
    u8 pad[12];
    ReplayMarker markers[64];
    MenuEntry first[8], second[8];
    u8 countA, countB, finished, pad3D3;
    u16 ticks;
} MenuLists;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(DebriefLabelText) == 0x180, "label pool");
_Static_assert(sizeof(MenuEntry) == 44, "debrief row");
_Static_assert(__builtin_offsetof(MenuLists, first) == 0x110, "first list");
_Static_assert(__builtin_offsetof(MenuLists, ticks) == 0x3D4, "timer");
#endif

#define LISTS ((MenuLists *)menuLists)
#define REPLAY ((ReplayData *)menuReplay)

POLY_FT4 *drawDebriefMap(POLY_FT4 *p)
{
    POLY_FT4 *q;
    int a, b, y;

    a = REPLAY->path[LISTS->time / 4][0];
    b = REPLAY->path[LISTS->time / 4][1];
    y = (0xFF - b) * 2;
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0xBE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)menuGraphics + 8), q);
    q = p;
    p++;
    setPolyFT4(q);
    setUVWH(q, 0, 0x40, 0x80, 0x40);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    q->tpage = 0x1F;
    q->clut = 0x603C;
    setXYWH(q, 0x54 - a, 0x1BE - y, 0x100, 0x100);
    addPrim(*(u_long **)((char *)menuGraphics + 8), q);
    return p;
}

#define TRAIL_INDEX(age) (LISTS->time / 4 - (age))

/* Draw the last 40 replay segments, fading toward the oldest sample. */
int drawDebriefTrail(int cursor)
{
    LINE_G2 *line;
    DR_MODE *mode;
    int i;
    short bx, by;
    short x0, y0, x1, y1;
    short c0, c1;

    bx = REPLAY->path[LISTS->time / 4][0];
    by = 255 - REPLAY->path[LISTS->time / 4][1];

    for (i = 0; i < 40; i++) {
        if (TRAIL_INDEX(i) > 0 && TRAIL_INDEX(i) < REPLAY->samples) {
            x0 = REPLAY->path[TRAIL_INDEX(i)][0] - bx + 0x53;
            y0 = ((255 - REPLAY->path[TRAIL_INDEX(i)][1]) - by) * 2 + 0xC0;
            x1 = REPLAY->path[TRAIL_INDEX(i) - 1][0] - bx + 0x53;
            y1 = ((255 - REPLAY->path[TRAIL_INDEX(i) - 1][1]) - by) * 2 + 0xC0;

            line = (LINE_G2 *)cursor;
            cursor += sizeof(LINE_G2);
            c0 = 128 - i * 2;
            c1 = 128 - (i + 1) * 2;
            setLineG2(line);
            setSemiTrans(line, 1);
            line->r0 = c0;
            line->g0 = c0;
            line->b0 = c0;
            line->r1 = c1;
            line->g1 = c1;
            line->b1 = c1;
            line->x0 = x0;
            line->y0 = y0;
            line->x1 = x1;
            line->y1 = y1;
            addPrim(OVL2_GS->activeOrderingTable, line);
        }
    }

    mode = (DR_MODE *)cursor;
    cursor += sizeof(DR_MODE);
    SetDrawMode(mode, 0, 0, 0x20, 0);
    addPrim(OVL2_GS->activeOrderingTable, mode);
    return cursor;
}

#undef TRAIL_INDEX

int stepDebriefEvents(void)
{
    ReplayEvent *event;
    ReplayMarker *marker;
    int i, kind, found;
    u8 id;

    if (LISTS->next >= REPLAY->count)
        return 0;
    event = &REPLAY->events[LISTS->next];
    marker = &LISTS->markers[LISTS->next];
    id = event->id;
    if (id < 48)
        kind = 1;
    else if ((unsigned)(id - 0x70) < 5)
        kind = 2;
    else
        kind = 0;
    while (event->time <= LISTS->time && LISTS->next < REPLAY->count) {
        marker->active = 1;
        marker->x = event->x;
        marker->y = event->y;
        marker->color = event->color;
        LISTS->next++;
        found = 0;
        if (kind == 1) {
            for (i = 0; i < LISTS->countA; i++) {
                if (LISTS->first[i].id == event->id) {
                    found = 1;
                    LISTS->first[i].value++;
                    break;
                }
            }
            if (!found) {
                LISTS->first[i].id = event->id;
                strcpy(LISTS->first[i].label, debriefUnitLabels[event->id]);
                LISTS->first[i].value = 1;
                LISTS->countA++;
            }
            playGameSample(0x2E);
        } else if (kind == 2) {
            for (i = 0; i < LISTS->countB; i++) {
                if (LISTS->second[i].id == event->id) {
                    found = 1;
                    LISTS->second[i].value++;
                    break;
                }
            }
            if (!found) {
                LISTS->second[i].id = event->id;
                strcpy(LISTS->second[i].label, debriefTargetLabels[event->id - 0x70]);
                LISTS->second[i].value = 1;
                LISTS->countB++;
            }
            playGameSample(0x2F);
        }
        if (LISTS->next == REPLAY->count)
            break;
        event = &REPLAY->events[LISTS->next];
        marker = &LISTS->markers[LISTS->next];
        id = event->id;
        if (id < 48)
            kind = 1;
        else if ((unsigned)(id - 0x70) < 5)
            kind = 2;
        else
            kind = 0;
    }
    return 1;
}

/* recordDebriefEvent supplies colors 0 through 4. The byte shifts below
 * intentionally wrap before the second diagonal. */
void *drawDebriefMarkers(void *p)
{
    Ovl2PrimSrc2 line;
    DrawModeSrc mode;
    int i, x, y;
    short px, py;
    ReplayMarker *m;

    px = REPLAY->path[LISTS->time / 4][0];
    py = 255 - REPLAY->path[LISTS->time / 4][1];
    for (i = 0; i < 64; i++) {
        m = &LISTS->markers[i];
        if (!m->active)
            return p;
        x = m->x - px;
        y = ((255 - m->y) - py) * 2;
        mode.dfe = 0;
        mode.dtd = 0;
        mode.tp = 0;
        mode.abr = 0;
        mode.x = 0;
        mode.y = 0;
        p = emitMenuDrawMode(&mode, p, (u_long *)menuGraphics[2]);
        if (m->color == 0) {
            line.r = 255;
            line.g = 255;
            line.b = 255;
        }
        if (m->color == 1) {
            line.r = 0;
            line.g = 0;
            line.b = 255;
        }
        if (m->color == 2) {
            line.r = 0;
            line.g = 0;
            line.b = 0;
        }
        if (m->color == 3) {
            line.r = 255;
            line.g = 255;
            line.b = 0;
        }
        if (m->color == 4) {
            line.r = 255;
            line.g = 0;
            line.b = 0;
        }
        line.abe = 1;
        line.x0 = x + 80;
        line.y0 = y + 184;
        line.x1 = x + 88;
        line.y1 = y + 200;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        line.x0 = x + 78;
        line.x1 = x + 86;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        line.r <<= 1;
        line.g <<= 1;
        line.b <<= 1;
        line.x0 = x + 79;
        line.x1 = x + 87;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        line.abe = 1;
        line.r >>= 1;
        line.g >>= 1;
        line.b >>= 1;
        line.x0 = x + 80;
        line.y0 = y + 200;
        line.x1 = x + 88;
        line.y1 = y + 184;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        line.x0 = x + 78;
        line.x1 = x + 86;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        line.abe = 1;
        line.r <<= 1;
        line.g <<= 1;
        line.b <<= 1;
        line.x0 = x + 79;
        line.x1 = x + 87;
        p = emitMenuLinePacket(&line, p, (u_long *)menuGraphics[2]);
        mode.abr = 0;
        p = emitMenuDrawMode(&mode, p, (u_long *)menuGraphics[2]);
    }
    return p;
}

#undef REPLAY

void drawDebriefEventCounts(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (LISTS->first[i].value == 0)
            break;
        setOverlayTextPosition(0xB2, i * 0x16 + 0x36);
        printOverlayQuadText(LISTS->first[i].label);
        setOverlayTextPosition(0x10E, i * 0x16 + 0x3B);
        printZeroFilledOverlayQuadText("%2d\n", LISTS->first[i].value);
    }
    for (i = 0; i < 8; i++) {
        if (LISTS->second[i].value == 0)
            break;
        setOverlayTextPosition(0xB2, i * 0x16 + 0xD8);
        printOverlayQuadText(LISTS->second[i].label);
        setOverlayTextPosition(0x10E, i * 0x16 + 0xDF);
        printZeroFilledOverlayQuadText("%2d\n", LISTS->second[i].value);
    }
}
#undef LISTS

void drawMenuTimer(void)
{
    u8 fraction;
    int ticks;
    short seconds;
    unsigned char *p;

    ticks = ((GameDisplayState *)gameDisplayState)->replay.frames.ticks;
    p = menuLists;
    if (p[0] == 0)
        fraction = 0;
    else if (*(short *)(p + 2) < ticks / 30)
        fraction = func_800ADD48() % 30 + 30;
    else
        fraction = (ticks % 30 * 100) / 30;
    setOverlayTextPosition(30, 0x153);
    seconds = *(unsigned short *)(menuLists + 2);
    printZeroFilledOverlayQuadText("%2d:%2d@%2d", (short)((short)(seconds / 60) % 60), (short)(seconds % 60), fraction & 0xFF);
}

void stepDebriefMode(void)
{
    MenuLists *s = (MenuLists *)menuLists;
    short h;

    h = s->ticks + 1;
    s->ticks = h;
    if (h < debriefDurations[s->mode])
        return;
    if (s->mode == 0)
        s->mode = s->mode + 1;
    else
        s->finished = 1;
    ((MenuLists *)menuLists)->ticks = 0;
}

int advanceDebriefTime(void)
{
    unsigned char *p;
    short *s;

    p = menuLists;
    if (*p != 0) {
        s = (short *)(p + 2);
        if (*s < (unsigned short)(((GameDisplayState *)gameDisplayState)->replay.frames.ticks / 30U)) {
            goto inc; /* FAKE(goto): the increment sits after the return */
        }
    }
    return 0;
inc:
    (*s)++;
}

void drawDebriefModeLabel(void)
{
    setOverlayTextPosition(10, 0x14A);
    printOverlayQuadText("RMODE : %d\n", *menuLists);
}

void initDebriefMarkers(void)
{
    int i;

    i = 0;
    menuReplay = (char *)&((GameDisplayState *)gameDisplayState)->replay;
    do {
        ((MenuLists *)menuLists)->markers[i].active = 0;
        i++;
    } while (i < 0x40);
}

int checkFiveMissionRanks(int a0)
{
    char *p = gameDisplayState + 0x95C;

    if (*(short *)(gameDisplayState + 0x954) != 1)
        return 0;
    if (!(p[0x2E2] || p[0x31E] || p[0x35A] || p[0x396] || a0 == 0x22))
        return 0;
    if (!(p[0x2E7] || p[0x323] || p[0x35F] || p[0x39B] || a0 == 0x27))
        return 0;
    if (!(p[0x2D2] || p[0x30E] || p[0x34A] || p[0x386] || a0 == 0x12))
        return 0;
    if (!(p[0x2F5] || p[0x331] || p[0x36D] || p[0x3A9] || a0 == 0x35))
        return 0;
    if (!p[0x2F0] && !p[0x32C] && !p[0x368] && !p[0x3A4] && a0 != 0x30)
        return 0;
    return 1;
}
