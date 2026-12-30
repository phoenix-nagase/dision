#include "ovl2/picture_pages.h"

/* PROTO: uploadMenuTimsIndividually reloads the header into a1. The resident
 * routine reads the count from the list and overwrites a1. */

/* Used by this file alone; defined in another. */
extern char *textureViewer;

extern unsigned char *saveMenuState;
extern void updateMenuCardPortPolling(void);
extern POLY_FT4 *queueCounterRotatingMenuQuads(short x, short y, u_long *ot, int a, POLY_FT4 *prim);
#define SAVE_MENU ((SaveMenuState *)saveMenuState)

void runMenuPageFrame(void)
{
    switch (OVL2_GS->saveMenuReturnMode) {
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
        ((u8 *)MENU_GRID_SELECTION)[0x10] = 2;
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
        SAVE_MENU->packetCursor = (int)queueCounterRotatingMenuQuads(0xE3, 0x157, OVL2_GS->activeOrderingTable, (OVL2_CX->vsyncTick % 64) << 6, (POLY_FT4 *)SAVE_MENU->packetCursor);
    switch (OVL2_GS->saveMenuReturnMode) {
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
        if (OVL2_GS->saveMenuReturnMode == 0) {
            switch (OVL2_CX->missionSlot) {
            case 0x14:
            case 0x23:
            case 0x28:
            case 0x2D:
                OVL2_CX->menuEntryMode = 2;
                OVL2_CX->menuModeFlags |= 1;
                OVL2_GS->sceneResult = 0x60000003;
                break;
            default:
                OVL2_CX->menuModeFlags &= ~1;
                break;
            }
        }
        OVL2_CX->menuModeFlags &= ~8;
    } else if (SAVE_MENU->exitRequest == 2) {
        closeMenuCardEventHandles();
        OVL2_GS->sceneResult = 0x60000004;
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
#ifdef REGION_JPN
const char timExtension[8] = ".tim";
#else
const char timExtension[8] = {'.', 't', 'i', 'm', 0, 1, (char)0xFD, (char)0xDD};
#endif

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
#ifdef REGION_JPN
    DrawSync(0);
#endif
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

int uploadMenuTimBundle(int bundleAddress)
{
    int *p;
    int val;
    s32 **q;

    p = (int *)allocResidentBytes(0x30000);
    if (*(int *)bundleAddress == 0x1A7A6C55) {
        decodeUlz((void *)bundleAddress, p);
        q = relocateOffsetList(p);
        val = *p;
        uploadTimList(q, val);
    } else {
        q = relocateOffsetList((void *)bundleAddress);
        val = *(int *)bundleAddress;
        uploadTimList(q, val);
    }
    DrawSync(0);
    setResidentArenaCursor((int)p);
    return 1;
}

int uploadMenuTimBundleWithScratchSize(int bundleAddress, int scratchSize)
{
    int r;
    s32 **images;

    r = (int)allocResidentBytes(scratchSize);
    if (*(int *)bundleAddress == 0x1A7A6C55)
    {
        decodeUlz((void *)bundleAddress, (void *)r);
        images = relocateOffsetList((void *)r);
        scratchSize = *(int *)r;
    }
    else
    {
        images = relocateOffsetList((void *)bundleAddress);
        scratchSize = *(int *)bundleAddress;
    }
    uploadTimList(images, scratchSize);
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
            decodeUlz((void *)a, (void *)s);
            a = s;
        }
        uploadTim((void *)a);
        DrawSync(0);
    }
    setResidentArenaCursor(s);
    return 1;
}

void uploadMenuTim(int timAddress)
{
    int s0;

    s0 = (int)allocResidentBytes(0x9000);
    if (*(int *)timAddress == 0x1A7A6C55)
    {
        decodeUlz((void *)timAddress, (void *)s0);
        uploadTim((void *)s0);
    }
    else
    {
        uploadTim((void *)timAddress);
    }
    DrawSync(0);
    setResidentArenaCursor(s0);
}

void uploadMenuTimAt(int timAddress, int x, int y, int clutX, short clutY)
{
    int s1;

    s1 = (int)allocResidentBytes(0x9000);
    if (*(int *)timAddress == 0x1A7A6C55) {
        decodeUlz((void *)timAddress, (void *)s1);
        uploadTimAt((u_long *)s1, (short)x, (short)y, (short)clutX, clutY);
    } else {
        uploadTimAt((u_long *)timAddress, (short)x, (short)y, (short)clutX, clutY);
    }
    DrawSync(0);
    setResidentArenaCursor(s1);
}

void uploadMenuTimsAndPreparePaletteFade(int bundleAddress) {
    Ovl2Gs *p;
    int i;
    int c;

    uploadMenuTimBundleWithScratchSize(bundleAddress, 0x10000);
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
    src = ((PictureViewer *)base)->commandCursor;
    ((PictureViewer *)base)->commandCursor = src + 8;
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
    PanelExpansionCommand *e = p->commandCursor;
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
    PanelFrameCommand *r = g->commandCursor;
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
    a1 = ((PictureViewer *)p)->commandCursor;
    ((PictureViewer *)p)->commandCursor = a1 + 4;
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
    ((Obj_ED7D4 *)r)->prev.x = b0;
    ((Obj_ED7D4 *)r)->prev.y = b1;
    ((Obj_ED7D4 *)r)->prev.z = b2;
    ((Obj_ED7D4 *)r)->prev.w = b3;
}
