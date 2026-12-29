#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"
#include "ace3/terrain_draw.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StreamDisplay) == 0x64, "resident stream display");
_Static_assert(__builtin_offsetof(StreamDisplay, cursor) == 0x34, "packet cursor");
_Static_assert(__builtin_offsetof(StreamDisplay, strip) == 0x58, "strip backup");
_Static_assert(__builtin_offsetof(StreamDisplay, texture) == 0x5C, "texture backup");
_Static_assert(__builtin_offsetof(MovieInputState, showInput) == 4, "movie input flag");
_Static_assert(sizeof(Unk800586AC) == 0x20, "stream parameters");
_Static_assert(sizeof(HudPackets) == 0x94, "HUD sprites and quads");
_Static_assert(__builtin_offsetof(HudState, count) == 0x10, "HUD count");
_Static_assert(__builtin_offsetof(Unk80063E4C, dim) == 0x28, "HUD dim count");
_Static_assert(sizeof(Unk8005E178) == 0x424, "HUD packet buffer");
_Static_assert(sizeof(DrawParts) == 0xA0, "draw parts stride");
_Static_assert(sizeof(Unk800BD080_C8) == 0xA4, "effect stride");
_Static_assert(__builtin_offsetof(ParticlePools, weaponProjectileMask) == 0x1548, "active effects");
#endif

void *movieDisplayState;
MovieInputState *movieInputState;
MovieStreamState *movieStreamState;
static s32 missionGuidanceFlags;

#define streamDisplay ((StreamDisplay *)movieDisplayState)

MovieRequest *movieRequest;
StreamRequest *streamRequestPtr;
s32 restoreRgb24MovieVram(void);

/* One frame: take this frame's packet buffer and two-entry ordering table.
 * When stepMoviePlayback says so, close with restoreRgb24MovieVram and return the next
 * state; otherwise draw the table. */
int tickRgb24Movie(void)
{
    int frame;

    frame = gameDisplayState->displayBufferIndex;
    movieRequest->activeOt = movieRequest->ot[frame];
    movieRequest->cursor = movieRequest->packets[frame];
    ClearOTagR(movieRequest->activeOt, 2);
    if (stepMoviePlayback()) {
        restoreRgb24MovieVram();
#ifndef REGION_INTERNATIONAL
        if (~gameDisplayState->menuRecordBlock.menuModeFlags & 0x10) {
            switch (gameDisplayState->menuStreamIndex) {
            case 9:
            case 21:
            case 23:
            case 25:
            case 28:
                return 0x60000007;
            }
        }
#endif
        return gameDisplayState->f3A0 | 0x60000000;
    }
    if (streamRequestPtr->showInput != 0) {
        movieRequest->cursor = updateAndDrawInputSprites(movieRequest->activeOt, movieRequest->cursor);
    }
    DrawOTag(&movieRequest->activeOt[1]);
    return 0;
}

typedef struct {
    u8 samples[4][38];
} BorderShape;

const BorderShape streamBorderShape = {{
    {
        16, 14, 12, 10, 8, 8, 9, 10, 10, 11, 12, 12, 13, 12, 11, 10, 10, 11, 12,
        13, 14, 15, 15, 16, 15, 14, 14, 13, 12, 11, 10, 9, 9, 8, 10, 12, 14, 16
    },
    {
        21, 19, 17, 15, 13, 13, 14, 15, 15, 14, 13, 13, 14, 15, 16, 16, 17, 18, 19,
        19, 18, 17, 17, 16, 16, 15, 14, 13, 12, 13, 14, 14, 13, 13, 15, 17, 19, 21
    },
    {
        12, 11, 10, 10, 9, 8, 7, 7, 8, 9, 10, 10, 11, 12, 13, 14, 15, 15, 14,
        13, 12, 12, 13, 14, 15, 16, 16, 17, 18, 19, 20, 20, 19, 18, 17, 16, 16, 16
    },
    {
        21, 22, 22, 21, 20, 19, 19, 18, 18, 17, 16, 16, 15, 15, 16, 17, 18, 19, 20,
        21, 20, 19, 18, 18, 17, 18, 18, 19, 19, 18, 17, 16, 15, 14, 14, 15, 16, 17
    },
}};

DisplayControl *displayControl;
int initPictureStreamArena(int, int, int, int, int, int, int, int, int, int, int, int);
void queueStreamPlayback(void);
void markStreamComplete(s32 status);
int requestPictureStreamReset(void);
int isStreamWriteBankZero(void);
int primePictureStream(int);
int tickStreamDisplay(int);

s32 stepPictureStream(void)
{
    RECT r;
    RECT r2;
    int v;
    DisplayControl *p;
    unsigned t;
    switch (streamDisplay->state) {
    case 0:
        v = peekResidentArena(0);
        initPictureStreamArena(streamDisplay->streamId, streamDisplay->mode, v, 0x47C0,
                      streamDisplay->params[0], streamDisplay->params[1], streamDisplay->params[2], streamDisplay->params[3],
                      streamDisplay->params[4], streamDisplay->params[5], streamDisplay->params[6], streamDisplay->params[7]);
        queueStreamPlayback();
        streamDisplay->state = 1;
        break;
    case 1:
        if (gameDisplayState->displayBufferIndex == 0) {
            gameDisplayState->displayBufferIndex = 0;
            if (primePictureStream(1)) {
                streamDisplay->state = 2;
            } else {
                streamDisplay->countdown--;
                if (streamDisplay->countdown <= 0)
                    movieStreamState->stopRequested = 1;
                if (movieStreamState->stopRequested) {
                    if (movieInputState->showInput)
                        setInputSpriteLayout(0xFF, 0, 0);
                    streamDisplay->state = 3;
                }
            }
        }
        movieStreamState->pictureTicks++;
        break;
    case 2:
        if (gameDisplayState->input.pressed & 0x40)
            movieStreamState->stopRequested = 1;
        if (tickStreamDisplay(0)) {
            streamDisplay->state = 3;
            movieStreamState->pictureTicks = 0;
        }
        break;
    case 3:
        requestPictureStreamReset();
        isStreamWriteBankZero();
        r.x = 0; r.y = 0; r.w = 0x140; r.h = 0x1E0;
        ClearImage(&r, 0, 0, 0);
        if (gameDisplayState->displayBufferIndex == 0) {
            streamDisplay->state = 4;
        }
        return 0;
    case 4:
        r2.x = 0; r2.y = 0; r2.w = 0x140; r2.h = 0x1E0;
        ClearImage(&r2, 0, 0, 0);
        streamDisplay->state = 5;
        break;
    case 5:
        streamDisplay->state = 6;
        break;
    case 6:
        t = gameDisplayState->flags;
        p = displayControl;
        gameDisplayState->flags = t & 0xEFFFFFFF;
        p->displayMode = 0;
        p->vsyncMode = 2;
        p->requestFlags |= 5;
        streamDisplay->state = 7;
        break;
    case 7:
        streamDisplay->state = 8;
        break;
    case 8:
        streamDisplay->state = 9;
        break;
    case 9:
        return 1;
    }
    return 0;
}

void initPictureStreamState(Unk800586AC *a);

int initPictureStreamArena(int a0, int a1, int cursor, int size, int p5, int p6,
                  int p7, int p8, int p9, int p10, int p11, int p12)
{
    Unk800586AC setup;

    movieStreamState = (MovieStreamState *)cursor;
    cursor += sizeof(MovieStreamState);
    setup.ringAddress = cursor;
    setup.ringBytes = (((unsigned)size + 3) >> 2) << 2;
    cursor += setup.ringBytes;
    setup.streamId = a0;
    setup.f0.word = a1;
    setup.f10[0] = p5;
    setup.f10[1] = p6;
    setup.f10[2] = p7;
    setup.f10[3] = p8;
    setup.f10[4] = p9;
    setup.f10[5] = p10;
    setup.f10[6] = p11;
    setup.f10[7] = p12;
    initPictureStreamState(&setup);
    requestStreamReset(0, 0);
    return cursor;
}

void initPictureStreamState(Unk800586AC *a)
{
    int i, j, k;
    movieStreamState->streamId = a->streamId;
    movieStreamState->ringBytes = a->ringBytes;
    movieStreamState->ringAddress = a->ringAddress;
    movieStreamState->fA1 = a->f0.mode;
    movieStreamState->writeBank = 0;
    movieStreamState->displayBank = 0;
    movieStreamState->stopRequested = 0;
    movieStreamState->effectKind = 0;
    movieStreamState->pictureTicks = movieStreamState->effectTicks = movieStreamState->entriesActive = 0;
    movieStreamState->pendingTransition = 0;
    movieStreamState->entryIndex = 0;
    movieStreamState->pictureIndex = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            movieStreamState->entries[i][j].kind = 0;
            movieStreamState->entries[i][j].startTick = 0;
            movieStreamState->entries[i][j].endTick = 0;
            for (k = 0; k < 4; k++) {
                movieStreamState->entries[i][j].params[k] = -1;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            movieStreamState->tileClutFlags[i][j] = 0;
        }
    }
}

void queueStreamPlayback(void)
{
    int flags = movieInputState->showInput ? 0x3000 : 0x2000;
    enqueueStreamPlayback(movieStreamState->streamId, movieStreamState->ringAddress, movieStreamState->ringBytes, flags, markStreamComplete);
}

void markStreamComplete(s32 status)
{
    movieStreamState->stopRequested = 1;
}

int requestPictureStreamReset(void)
{
    requestStreamReset(0, 0);
    return 1;
}

int isStreamWriteBankZero(void)
{
    return !movieStreamState->writeBank;
}

s32 processStreamPictureChunk(MovieStreamState *p);

int primePictureStream(int nonblocking)
{
    volatile int remaining;

    if (nonblocking) {
        if (!processStreamPictureChunk(movieStreamState))
            return 0;
    } else {
        remaining = 120;
        for (;;) {
            if (processStreamPictureChunk(movieStreamState))
                return 1;
            pumpStreamQueue();
            VSync(0);
            remaining--;
            if (remaining < 0) {
                movieStreamState->stopRequested = 1;
                break;
            }
        }
    }
    return 1;
}

extern RECT streamImageRects[];
extern u_long *streamImageSources[];

s32 processStreamPictureChunk(MovieStreamState *p)
{
    u_int *data;
    StreamSectorHeader *h;
    u8 type, state, frame, index, last;
    s32 i, j, slot;
    s32 baseX, baseY, color, word;
    s16 *palette;

    if (acquireStreamChunk(&data, &h))
        return 0;
    if (!h->chunkKey)
        p->stopRequested = 1;
    type = h->fC & 15;
    state = h->fC >> 4;
    frame = h->fD;
    index = h->imageBlockIndex;
    last = h->f13 & 15;
    if (index < 2) {
        palette = (s16 *)data;
        palette += 10;
        for (color = 0; color < 256; color++, palette++) {
            if (*palette)
                *palette |= 0x8000;
        }
    } else {
        for (word = 0x23D; word < 0x465; word++)
            data[word] = data[word + 1];
    }
    if (index == last + 15) {
        p->writeBank = !p->writeBank;
        if (frame == 1)
            p->writeBank = 0;
        for (i = 0; i < 5; i++) {
            p->entries[p->writeBank][i].kind = 0;
            p->entries[p->writeBank][i].startTick = -1;
            p->entries[p->writeBank][i].endTick = -1;
            for (j = 0; j < 4; j++)
                p->entries[p->writeBank][i].params[j] = 0;
        }
    }
    /* The final four image blocks each supply two tile flags. */
    switch (index) {
    case 17:
        p->tileClutFlags[p->writeBank][0] = h->f13 >> 4;
        break;
    case 16:
        p->tileClutFlags[p->writeBank][1] = h->f13 >> 4;
        break;
    case 15:
        p->tileClutFlags[p->writeBank][2] = h->f13 >> 4;
        break;
    case 14:
        p->tileClutFlags[p->writeBank][3] = h->f13 >> 4;
        break;
    case 13:
        p->tileClutFlags[p->writeBank][4] = h->f13 >> 4;
        break;
    case 12:
        p->tileClutFlags[p->writeBank][5] = h->f13 >> 4;
        break;
    case 11:
        p->tileClutFlags[p->writeBank][6] = h->f13 >> 4;
        break;
    case 10:
        p->tileClutFlags[p->writeBank][7] = h->f13 >> 4;
        break;
    case 9:
        p->tileClutFlags[p->writeBank][8] = h->f13 >> 4;
        break;
    case 8:
        p->tileClutFlags[p->writeBank][9] = h->f13 >> 4;
        break;
    case 7:
        p->tileClutFlags[p->writeBank][10] = h->f13 >> 4;
        break;
    case 6:
        p->tileClutFlags[p->writeBank][11] = h->f13 >> 4;
        break;
    case 5:
        p->tileClutFlags[p->writeBank][12] = h->f13 >> 4;
        p->tileClutFlags[p->writeBank][16] = h->f13 >> 4;
        break;
    case 4:
        p->tileClutFlags[p->writeBank][13] = h->f13 >> 4;
        p->tileClutFlags[p->writeBank][17] = h->f13 >> 4;
        break;
    case 3:
        p->tileClutFlags[p->writeBank][14] = h->f13 >> 4;
        p->tileClutFlags[p->writeBank][18] = h->f13 >> 4;
        break;
    case 2:
        p->tileClutFlags[p->writeBank][15] = h->f13 >> 4;
        p->tileClutFlags[p->writeBank][19] = h->f13 >> 4;
        break;
    }
    if ((h->f10 & 15) == 1) {
        slot = h->f10 >> 4;
        p->entries[p->writeBank][slot].kind = h->f11 & 15;
        p->entries[p->writeBank][slot].startTick = h->entryStartTick;
        p->entries[p->writeBank][slot].endTick = h->entryEndTick;
        for (i = 0; i < 4; i++)
            p->entries[p->writeBank][slot].params[i] = h->entryParams[i];
    }
    if (!type) {
        if (index >= 2) {
            if (!p->writeBank) {
                baseX = 0x300;
                baseY = 0;
            } else {
                baseX = 0x380;
                baseY = 0;
            }
            streamImageRects[index].x = baseX - (((index - 2) % 4) - 3) * 32;
            streamImageRects[index].y = baseY - ((index - 2) / 4 - 3) * 70;
            streamImageRects[index].w = 32;
            streamImageRects[index].h = 70;
        } else {
            streamImageRects[index].x = 0x300;
            streamImageRects[index].w = 256;
            streamImageRects[index].h = 1;
            if (!p->writeBank) {
                if (index != 0) {
                    if (index == 1)
                        streamImageRects[1].y = 0x118;
                } else {
                    streamImageRects[0].y = 0x119;
                }
            } else {
                if (index != 0) {
                    if (index == 1)
                        streamImageRects[1].y = 0x11A;
                } else {
                    streamImageRects[0].y = 0x11B;
                }
            }
        }
        streamImageSources[index] = (u_long *)(data + 5);
        LoadImage(&streamImageRects[index], (u_long *)(data + 5));
    }
    if (state == 1) {
        if (frame != 1)
            p->pendingTransition = 1;
        else
            p->pendingTransition = 2;
    }
    releaseStreamChunk(h);
    return 1;
}

extern RECT streamFadeRect[];
u32 *drawStreamEntry(MovieStreamState *, u32 *, u32 *);
u32 *drawStreamBorder(u32 *, u32 *);
u_long *drawStreamNoiseRect(u_long *, u_long *, RECT *, int);

int tickStreamDisplay(int unused)
{
    RECT rect;
    int v;
    int shade;
    MovieStreamState *p;

    if (movieStreamState->pendingTransition != 0) {
        if (movieStreamState->pendingTransition == 1) {
            movieStreamState->displayBank ^= 1;
            movieStreamState->pictureIndex++;
        } else {
            movieStreamState->displayBank = 0;
            movieStreamState->pictureIndex = 0;
            movieStreamState->entriesActive = 1;
        }
        movieStreamState->pendingTransition = 0;
        p = movieStreamState;
        p->entryIndex = 0;
        p->pictureTicks = 0;
        movieStreamState->effectKind = 0;
    }
    if (movieStreamState->entriesActive == 1) {
        streamDisplay->cursor = (u_long *)drawStreamEntry(movieStreamState, (u32 *)streamDisplay->cursor, (u32 *)streamDisplay->curOt);
    } else {
        rect = streamFadeRect[0];
        v = movieStreamState->pictureTicks - 30;
        if ((u32)v < 181) {
            if ((u32)v < 64) {
                shade = 4096 - (v << 6);
            } else if ((u32)(movieStreamState->pictureTicks - 94) < 52) {
                shade = 0;
            } else {
                v = movieStreamState->pictureTicks - 146;
                shade = 4096;
                if ((u32)v < 64)
                    shade = v << 6;
            }
            if (shade < 0)
                shade = 0;
            streamDisplay->cursor = drawStreamNoiseRect(streamDisplay->curOt + 3, streamDisplay->cursor, &rect, shade);
        }
        streamDisplay->cursor = (u_long *)drawStreamBorder((u32 *)streamDisplay->cursor, (u32 *)streamDisplay->curOt);
    }

    processStreamPictureChunk(movieStreamState);
    movieStreamState->pictureTicks++;
    return movieStreamState->stopRequested == 1;
}

u32 *drawStreamTiles(MovieStreamState *ctx, u32 *p, u32 *ot);
u32 *fadeStreamTiles(MovieStreamState *ctx, u32 *p, u32 *ot);
u32 *drawStreamFadeRect(MovieStreamState *ctx, u32 *p, u32 *ot);
u32 *drawZoomedStreamPicture(MovieStreamState *ctx, u32 *p, u32 *ot);
u32 *drawScrollingStreamPicture(MovieStreamState *ctx, u32 *p, u32 *ot);

/* One pass of the entries entry in use: when the time (pictureTicks) reaches the end of
 * the entry go to the next, when it reaches an entry's startTick take that entry's
 * kind; then draw by kind (effectKind), counting passes in effectTicks, and the border. */
u32 *drawStreamEntry(MovieStreamState *ctx, u32 *p, u32 *ot)
{
    u32 *r;

    if (ctx->pictureTicks == ctx->entries[ctx->displayBank][ctx->entryIndex].endTick + ctx->entries[ctx->displayBank][ctx->entryIndex].params[3]) {
        ctx->effectKind = 0;
        ctx->effectTicks = 0;
        ctx->entryIndex++;
    }
    if (ctx->pictureTicks == ctx->entries[ctx->displayBank][ctx->entryIndex].startTick) {
        ctx->effectKind = ctx->entries[ctx->displayBank][ctx->entryIndex].kind;
        ctx->effectTicks = 0;
    }
    switch (ctx->effectKind) {
    case 0:
        p = drawStreamTiles(ctx, p, ot);
        break;
    case 1:
        r = drawStreamTiles(ctx, p, ot);
        p = fadeStreamTiles(ctx, r, ot);
        ctx->effectTicks++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        r = drawStreamTiles(ctx, p, ot);
        p = drawStreamFadeRect(ctx, r, ot);
        ctx->effectTicks++;
        break;
    case 6:
        p = drawZoomedStreamPicture(ctx, p, ot);
        ctx->effectTicks++;
        break;
    case 7:
        p = drawScrollingStreamPicture(ctx, p, ot);
        ctx->effectTicks++;
        break;
    case 8:
    case 9:
        p = drawStreamTiles(ctx, p, ot);
        ctx->effectTicks++;
        break;
    }
    return drawStreamBorder(p, ot);
}

u32 *drawStreamTiles(MovieStreamState *ctx, u32 *p, u32 *ot)
{
    s32 page, clut;
    s16 shade, time, duration;
    s32 frames;
    s16 width;
    s32 i, height, u, v;
    s32 left, top;
    s32 x, y;
    u32 rgb;

    page = clut = 0;
    shade = 128;
    left = 32;
    top = 100;
    if (ctx->effectKind == 1) {
        frames = ctx->entries[movieStreamState->displayBank][movieStreamState->entryIndex].endTick
               - ctx->entries[movieStreamState->displayBank][movieStreamState->entryIndex].startTick - 1;
        shade = -(ctx->effectTicks << 7) / frames + 128;
        if (shade > 128)
            shade = 128;
        if (shade < 0)
            shade = 0;
    }
    if (ctx->effectKind == 8) {
        duration = ctx->entries[ctx->displayBank][ctx->entryIndex].params[0];
        /* Pulse amplitude. The tile loop reuses v for the texture coordinate. */
        v = (u16)ctx->entries[ctx->displayBank][ctx->entryIndex].params[1];
        if (!duration) {
            duration = 16;
            v = 8;
        }
        time = 0;
        if (ctx->effectTicks < duration * 2)
            time = ctx->effectTicks;
        shade = time * time * -(s16)v / (duration * duration)
              + time * ((s16)v + (s16)v) / duration + 128;
        if (shade > 255)
            shade = 255;
        if (shade < 0)
            shade = 0;
    }
    rgb = (shade << 16) | (shade << 8) | shade;

    /* The last tile row starts on the next texture page. */
    for (i = 0; i < 20; i++) {
        width = 64;
        switch (i / 4) {
        case 3: height = 46; break;
        case 4: height = 24; break;
        default: height = 70; break;
        }
        switch (ctx->displayBank) {
        case 0:
            page = i < 16 ? 0x8C : 0x9C;
            clut = !ctx->tileClutFlags[0][i] ? 0x4630 : 0x4670;
            break;
        case 1:
            page = i < 16 ? 0x8E : 0x9E;
            clut = !ctx->tileClutFlags[ctx->displayBank][i] ? 0x46B0 : 0x46F0;
            break;
        }
        x = left | ((i % 4) * width);
        u = (i % 4) * width;
        switch (i / 4) {
        case 3:
            y = top + 210;
            v = 210;
            break;
        case 4:
            y = top | 256;
            v = 0;
            break;
        default:
            y = top + height * (i / 4);
            v = height * (i / 4);
            break;
        }
        p[1] = page;
        p[3] = (y << 16) | (s16)x;
        p[4] = (clut << 16) | ((v & 255) << 8) | (u & 255);
        p[5] = (height << 16) | width;
        p[2] = rgb;
        ((u8 *)p)[11] = 0x64;
        ((u8 *)p)[7] = 0xE1;
        ((u8 *)p)[6] = 0;
        p[0] = ot[3] | 0x05000000;
        ot[3] = ((u32)p << 8) >> 8;
        p += 6;
    }
    return p;
}

/* Kind 1: the other tile set (displayBank ^ 1) faded in over this one, 20
 * semitransparent sprites. Link the page last so it runs first. */
u32 *fadeStreamTiles(MovieStreamState *ctx, u32 *p, u32 *ot)
{
    u16 page, clut;
    s16 shade;
    s32 frames;
    s16 width;
    s32 i, height;
    u8 u, v;
    SPRT *sprite;
    s32 left, top;
    s16 x, y;
    u32 color, cmd, blue, green, xy, uv, hi, lo;
    s32 set;

    frames = ctx->entries[movieStreamState->displayBank][movieStreamState->entryIndex].endTick
           - ctx->entries[movieStreamState->displayBank][movieStreamState->entryIndex].startTick - 1;
    shade = (ctx->effectTicks << 7) / frames;
    page = clut = 0;
    left = 32;
    top = 100;
    set = ctx->displayBank ^ 1;
    if (shade > 128)
        shade = 128;
    if (shade < 0)
        shade = 0;

    for (i = 0; i < 20; i++) {
        /* The fourth row ends at the page boundary. */
        width = 64;
        if (i / 4 == 3)
            height = 46;
        else if (i / 4 == 4)
            height = 24;
        else
            height = 70;
        switch (set) {
        case 0:
            page = i < 16 ? 0xAC : 0xBC;
            clut = !ctx->tileClutFlags[0][i] ? 0x4630 : 0x4670;
            break;
        case 1:
            page = i < 16 ? 0xAE : 0xBE;
            clut = !ctx->tileClutFlags[set][i] ? 0x46B0 : 0x46F0;
            break;
        }
        x = left | ((i % 4) * width);
        u = (i % 4) * width;
        switch (i / 4) {
        case 3:
            y = top + 210;
            v = 210;
            break;
        case 4:
            y = top | 256;
            v = 0;
            break;
        default:
            y = top + height * (i / 4);
            v = height * (i / 4);
            break;
        }

        blue = shade << 16;
        green = shade << 8;
        xy = ((u32)y << 16) | x;
        color = blue | green | shade;
        cmd = 0x66000000;
        uv = ((u32)clut << 16) | (v << 8) | u;

        sprite = (SPRT *)p;
        *(u32 *)&sprite->x0 = xy;
        p[1] = color | cmd;
        *(u32 *)&sprite->u0 = uv;
        *(u32 *)&sprite->w = (height << 16) | width;
        setSemiTrans(sprite, 1);
        sprite->tag = ot[2] | 0x04000000;
        ot[2] = ((u32)p << 8) >> 8;
        p += 5;

        lo = 0xFFFFFF;
        hi = 0xFF000000;
        setlen(p, 1);
        p[1] = page | 0xE1000200;
        p[0] = (p[0] & hi) | (ot[2] & lo);
        ot[2] = (ot[2] & hi) | ((u32)p & lo);
        p += 2;
    }
    return p;
}

/* Kinds 2 to 5: a shaded rectangle over the picture, fading in (2, 4) or
 * out (3, 5) over the entry's span, then the blend mode for what follows. */
u32 *drawStreamFadeRect(MovieStreamState *ctx, u32 *p, u32 *ot)
{
    s16 slope, base;
    s16 start, end;
    s16 shade, level;
    s32 span;
    s32 mode, kind;

    base = slope = 0;
    start = ctx->entries[ctx->displayBank][ctx->entryIndex].startTick + ctx->entries[ctx->displayBank][ctx->entryIndex].params[0];
    if (ctx->entries[ctx->displayBank][ctx->entryIndex].params[1] != 0)
        end = ctx->entries[ctx->displayBank][ctx->entryIndex].params[1];
    else
        end = ctx->entries[ctx->displayBank][ctx->entryIndex].endTick;
    span = end - start;
    switch (ctx->effectKind) {
    case 2:
    case 4:
        slope = 255;
        base = 0;
        break;
    case 3:
    case 5:
        slope = -255;
        base = 255;
        break;
    }
    if (ctx->pictureTicks >= start)
        shade = base + ctx->effectTicks * slope / span;
    else
        shade = base;
    level = 255;
    if (shade < 256) {
        level = shade;
        if (shade < 0)
            level = 0;
    }
    level &= 255;
    p[1] = (level << 16) | (level << 8) | level | 0x62000000;
    p[2] = 0x640020;
    p[3] = 0x1180100;
    p[0] = ot[1] | 0x03000000;
    ot[1] = ((u32)p << 8) >> 8;
    mode = 0;
    kind = ctx->effectKind;
    p += 4;
    if (kind >= 2) {
        if (kind < 4)
            mode = 0x20;
        else if (kind < 6)
            mode = 0x40;
    }
    ((u8 *)p)[3] = 1;
    p[1] = mode | 0xE1000200;
    p[0] = (p[0] & 0xFF000000) | (ot[1] & 0xFFFFFF);
    ot[1] = (ot[1] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return p + 2;
}

u32 *drawZoomedStreamPicture(MovieStreamState *ctx, u32 *p, u32 *ot)
{
    int set = ctx->displayBank;
    int scale = ctx->entries[set][ctx->entryIndex].params[2];
    short w = 256 / scale;
    short h = 280 / scale;
    int clut = 0;
    int tpage = 0;
    unsigned char u, v;
    short top = 100;
    short left = 0x20;
    short width = 0x100;
    short height = 0x118;

    u = (u8)ctx->entries[set][ctx->entryIndex].params[0] - w / 2;
    v = (u8)ctx->entries[set][ctx->entryIndex].params[1] - h / 2;
    switch (set) {
    case 0:
        tpage = 0x8C;
        clut = 0x4630;
        break;
    case 1:
        tpage = 0x8E;
        clut = 0x46B0;
        break;
    }
    p[1] = 0x808080;
    p[2] = (top << 16) | left;
    p[3] = (clut << 16) | (v << 8) | u;
    p[4] = (top << 16) | (left + width);
    p[5] = (tpage << 16) | (v << 8) | (u + w - 1);
    p[6] = ((height + top) << 16) | left;
    p[7] = ((v + h - 1) << 8) | u;
    p[8] = ((height + top) << 16) | (left + width);
    p[9] = ((v + h - 1) << 8) | (u + w - 1);
    setPolyFT4(p);
    addPrim(&ot[3], p);
    return p + 10;
}

/* Kind 7: the picture scrolling by effectTicks, as one textured quad, or two when
 * it wraps past the texture page. */
u32 *drawScrollingStreamPicture(MovieStreamState *ctx, u32 *buf, u32 *ot)
{
    s32 page, clut;
    s16 left, width;
    s32 top;
    s32 rate;
    u16 step;
    u32 rgb;
    s32 i, count;
    u8 u, uSpan, v;
    s16 height, vSpan;
    s32 y;
    u32 *p;
    s32 scaled, frame, dy, doubleU;
    s16 remaining;

    rate = 3;
    left = 32;
    width = 256;
    step = 4;
    frame = ctx->effectTicks;
    doubleU = (frame << 1) * rate;
    page = clut = 0;
    p = buf;
    top = 100;
    uSpan = ~doubleU;
    u = frame * rate;
    dy = frame << 2;
    v = dy;
    scaled = dy * 2;
    remaining = 280 - scaled;
    if (v + remaining < 256) {
        count = 1;
        height = 280;
        vSpan = 24 - scaled;
    } else {
        count = 2;
        height = dy + 256;
        vSpan = ~dy;
    }

    for (i = 0; i < count; i++) {
        if (i == 1) {
            v = 0;
            top = step * ctx->effectTicks + 356;
            vSpan = height = 24 - step * ctx->effectTicks;
        }
        switch (ctx->displayBank) {
        case 0:
            page = i == 0 ? 0x8C : 0x9C;
            clut = 0x4630;
            break;
        case 1:
            page = i == 0 ? 0x8E : 0x9E;
            clut = 0x46B0;
            break;
        }
        rgb = 0x808080;
        y = (s16)top;
        p[1] = rgb;
        p[2] = ((u32)y << 16) | left;
        p[3] = (clut << 16) | (v << 8) | u;
        p[4] = ((u32)y << 16) | (left + width);
        p[5] = (page << 16) | (v << 8) | (u + uSpan);
        p[6] = ((u32)(y + height) << 16) | left;
        p[7] = ((v + (vSpan & 255)) << 8) | u;
        p[8] = ((u32)(y + height) << 16) | (left + width);
        p[9] = ((v + (vSpan & 255)) << 8) | (u + uSpan);
        setPolyFT4(p);
        addPrim(ot + 3, p);
        p += 10;
    }
    return p;
}

extern u8 profileJitter[4][38];
extern s32 profileChoices[4];

#define LINK_BORDER() { \
    p[0] = *ot | 0x08000000; \
    *ot = ((u32)p << 8) >> 8; \
    p += 9; \
}

#define BORDER_VERTICAL(op) { \
    p[2] = (start << 16) | edge; \
    p[6] = (end << 16) | edge; \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x030303; \
    p[5] = 0xFFFFFF; \
    p[4] = (start << 16) | (edge op dx); \
    p[8] = (end << 16) | (edge op nextWidth); \
    p[7] = 0x030303; \
    LINK_BORDER(); \
}

#define BORDER_CORNER(op) { \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x3A030303; \
    p[5] = 0x3AFFFFFF; \
    p[7] = 0x3A030303; \
    p[2] = (start << 16) | edge; \
    p[4] = (start << 16) | (edge op dx); \
    p[6] = (end << 16) | edge; \
    p[8] = (end << 16) | (edge op nextWidth); \
    LINK_BORDER(); \
}

#define BORDER_HORIZONTAL(op) { \
    p[2] = (edge << 16) | start; \
    p[6] = (edge << 16) | end; \
    p[1] = 0x3AFFFFFF; \
    p[3] = 0x030303; \
    p[5] = 0xFFFFFF; \
    p[4] = ((edge op dy) << 16) | start; \
    p[8] = ((edge op nextWidth) << 16) | end; \
    p[7] = 0x030303; \
    LINK_BORDER(); \
}

u32 *drawStreamBorder(u32 *prim, u32 *ot) {
    BorderShape shape;
    u8 widths[4][38];
    u32 *p;
    s32 side, i;
    s16 phase;
    u16 midpoint;
    s16 edge;
    s32 count;
    s16 framesPerPhase, phases;
    s32 range;
    s32 period, amplitude;
    s32 jitter;
    s16 dy;
    s16 start, end, dx, nextWidth;

    shape = streamBorderShape;
    p = prim;
    period = 10;
    amplitude = 8;

    /* The profile draw is repeated for every sample. Only the last draw
     * survives, but the intermediate draws advance the random sequence. */
    if ((s32)gameDisplayState->presentationCount % (period * amplitude) == period * amplitude - 1) {
        range = amplitude;
        for (side = 0; side < 4; side++) {
            for (i = 0; i < 38; i++) {
                profileJitter[side][i] = range * rand() / 32767;
                profileChoices[side] = rand() * 4 / 32767;
            }
        }
    }

    /* The original selects row 4 past the table when rand() == 32767.
     * In jpn1 that aliases widths[0], still unwritten on the first side. */
    framesPerPhase = amplitude;
    phases = period;
    phase = (s32)gameDisplayState->presentationCount % (phases * framesPerPhase) / framesPerPhase;
    midpoint = (u16)phases >> 1;
    for (side = 0; side < 4; side++) {
        for (i = 0; i < 38; i++) {
            if (phase % phases < midpoint) {
                jitter = profileJitter[side][i];
                widths[side][i] = phase * (shape.samples[profileChoices[side]][i] + jitter) / midpoint + 16;
            } else {
                jitter = profileJitter[side][i];
                widths[side][i] = shape.samples[profileChoices[side]][i] + jitter + 16
                    - (phase - midpoint) * (shape.samples[profileChoices[side]][i] + jitter) / midpoint;
            }
        }
    }

    /* Left and right edges have two extra runs for the rounded corners. */
    for (side = 0; side < 4; side++) {
        switch (side) {
        case 0:
            count = 36;
            dy = 8;
            edge = 32;
            for (i = 0; i < count; i++) {
                start = 100 + i * dy;
                end = start + dy;
                dx = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_VERTICAL(+);
            }
            dy = 4;
            edge = 32;
            for (i = 0; i < 8; ) {
                start = 100 + dy * i;
                end = 100 + dy * (i + 1);
                dx = i * i / 2 - 8 * i + 32;
                i++;
                nextWidth = i * i / 2 - 8 * i + 32;
                BORDER_CORNER(+);
            }
            dy = 4;
            edge = 32;
            for (i = 0; i < 8; ) {
                start = 348 + dy * i;
                end = 348 + dy * (i + 1);
                dx = i * i / 2;
                i++;
                nextWidth = i * i / 2;
                BORDER_CORNER(+);
            }
            break;
        case 1:
            count = 36;
            dy = 8;
            edge = 288;
            for (i = 0; i < count; i++) {
                start = 100 + i * dy;
                end = start + dy;
                dx = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_VERTICAL(-);
            }
            dy = 4;
            edge = 288;
            for (i = 0; i < 8; ) {
                start = 100 + dy * i;
                end = 100 + dy * (i + 1);
                dx = i * i / 2 - 8 * i + 32;
                i++;
                nextWidth = i * i / 2 - 8 * i + 32;
                BORDER_CORNER(-);
            }
            dy = 4;
            edge = 288;
            for (i = 0; i < 8; ) {
                start = 348 + dy * i;
                end = 348 + dy * (i + 1);
                dx = i * i / 2;
                i++;
                nextWidth = i * i / 2;
                BORDER_CORNER(-);
            }
            break;
        case 2:
            count = 33;
            dx = 8;
            edge = 100;
            for (i = 0; i < count; i++) {
                start = 32 + i * dx;
                end = start + dx;
                dy = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_HORIZONTAL(+);
            }
            break;
        case 3:
            count = 33;
            dx = 8;
            edge = 380;
            for (i = 0; i < count; i++) {
                start = 32 + i * dx;
                end = start + dx;
                dy = widths[side][i];
                nextWidth = widths[side][i + 1];
                BORDER_HORIZONTAL(-);
            }
            break;
        }
    }
    setlen(p, 1);
    p[1] = 0xE1000240;
    addPrim(ot, p);
    return p + 2;
}
#undef BORDER_VERTICAL
#undef BORDER_CORNER
#undef BORDER_HORIZONTAL
#undef LINK_BORDER

extern MenuStreamRecord *menuStreamTable;
/* One RECT. Declared without a size: retail reaches it with a split lui, which
 * the compiler emits only for an object it does not take for small data. */
extern RECT streamCaptureRect[];

/* Set up the screen: flags, the context movieDisplayState with its two packet
 * buffers, two saved screen areas, then clear the frame buffers and start
 * the stream. */
void beginStageStream(void)
{
    RECT rect;
    RECT screen;

    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    setResidentArenaCursor(stageScene->savedArenaCursor);
    displayControl->displayMode = 1;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    movieDisplayState = allocResidentBytes(sizeof(StreamDisplay));
    streamDisplay->packets[0] = allocResidentBytes(0x2000);
    streamDisplay->packets[1] = allocResidentBytes(0x2000);
    streamDisplay->height = 0x1E0;
    streamDisplay->state = 0;
    streamDisplay->width = 0x140;
    streamDisplay->countdown = 0x78;
    streamDisplay->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamDisplay->mode = 0;
    rect = streamCaptureRect[0];
    streamDisplay->strip = allocResidentBytes(0x2800);
    StoreImage(&rect, streamDisplay->strip);
    rect.x = 0x300;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x11C;
    streamDisplay->texture = allocResidentBytes(0x23800);
    StoreImage(&rect, streamDisplay->texture);
    screen.x = 0;
    screen.y = 0;
    screen.w = 0x140;
    screen.h = 0x1F0;
    ClearImage(&screen, 0, 0, 0);
    DrawSync(0);
    if (gameDisplayState->f39C & gameDisplayState->f3A7) {
        movieInputState->showInput = menuStreamTable[gameDisplayState->menuStreamIndex].inputMode == 1;
    } else {
        movieInputState->showInput = 0;
    }
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(10, 0, 0);
    }
#ifdef REGION_INTERNATIONAL
    requestSceneChange(0x40000, stageScene->sceneArgument);
#else
    if (gameDisplayState->f3AC != 0 && (gameDisplayState->menuStreamIndex == 0xC || gameDisplayState->menuStreamIndex == 0x1B)) {
        displayControl->vsyncMode = 2;
        displayControl->displayMode = 0;
        displayControl->requestFlags |= 5;
        requestSceneChange(0x80000, stageScene->sceneArgument);
    } else {
        requestSceneChange(0x40000, stageScene->sceneArgument);
    }
#endif
}

void tickStageStream(void)
{
    if (stageScene->sceneState == 0x20000) {
        beginStageStream();
    } else if (stageScene->sceneState == 0x80000) {
        restoreStreamScreen();
    } else {
        s32 i = gameDisplayState->displayBufferIndex;
        StreamDisplay *p = movieDisplayState;

        p->curOt = p->ot[i];
        p->cursor = p->packets[i];
        ClearOTagR(p->curOt, 5);
        if (stepPictureStream() != 0) {
            requestSceneChange(0x80000, stageScene->sceneArgument);
        } else {
            if (movieInputState->showInput != 0) {
                streamDisplay->cursor = updateAndDrawInputSprites(streamDisplay->curOt, streamDisplay->cursor);
            }
            DrawOTag(streamDisplay->curOt + 4);
        }
    }
}

/* The two stream paths restore distinct copies of the strip rectangle. */
RECT streamFadeRect[1] = {{32, 100, 256, 280}};
RECT streamCaptureRect[1] = {{0, 240, 320, 16}};
RECT streamRestoreRect = {0, 240, 320, 16};
RECT streamTextureRect = {768, 0, 256, 284};
RECT menuStreamRestoreRect = {0, 240, 320, 16};

void restoreStreamScreen(void)
{
    RECT rect;

    requestStreamReset(0, 0);
    setResidentArenaCursor(stageScene->savedArenaCursor);
    initStageDrawBuffersAndReplay(stageScene->savedArenaCursor);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage(&streamRestoreRect, streamDisplay->strip);
    LoadImage(&streamTextureRect, streamDisplay->texture);
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    dispatchNextMissionScene();
}

int beginMenuStream(void)
{
    RECT rect;
    RECT screen;

    if (gameDisplayState->displayBufferIndex == 0) {
        return 0;
    }
    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    displayControl->displayMode = 1;
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    movieDisplayState = allocResidentBytes(sizeof(StreamDisplay));
    streamDisplay->packets[0] = allocResidentBytes(0x2000);
    streamDisplay->packets[1] = allocResidentBytes(0x2000);
    streamDisplay->state = 0;
    streamDisplay->width = 0x140;
    streamDisplay->height = 0x1E0;
    streamDisplay->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamDisplay->mode = 0;
    rect = streamCaptureRect[0];
    streamDisplay->strip = allocResidentBytes(0x2800);
    StoreImage(&rect, streamDisplay->strip);
    screen.x = 0;
    screen.y = 0;
    screen.w = 0x140;
    screen.h = 0x1E0;
    ClearImage(&screen, 0, 0, 0);
    DrawSync(0);
    if (gameDisplayState->f39C & gameDisplayState->f3A7) {
        movieInputState->showInput = menuStreamTable[gameDisplayState->menuStreamIndex].inputMode == 1;
    } else {
        movieInputState->showInput = 0;
    }
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(10, 0, 0);
    }
    return 0x4000000;
}

int restoreMenuStreamStrip(void);

int tickMenuStream(void)
{
    s32 i = gameDisplayState->displayBufferIndex;
    StreamDisplay *p = movieDisplayState;

    p->curOt = p->ot[i];
    p->cursor = p->packets[i];
    ClearOTagR(p->curOt, 5);
    if (stepPictureStream() != 0) {
        restoreMenuStreamStrip();
        return gameDisplayState->f3A0 | 0x60000000;
    }
    if (movieInputState->showInput != 0)
        streamDisplay->cursor = updateAndDrawInputSprites(streamDisplay->curOt, streamDisplay->cursor);
    DrawOTag(streamDisplay->curOt + 4);
    return 0;
}

int restoreMenuStreamStrip(void)
{
    RECT rect;

    requestStreamReset(0, 0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage(&menuStreamRestoreRect, streamDisplay->strip);
    if (movieInputState->showInput != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    return 1;
}

static u8 savedPoseUses;

void resetSavedPose(void)
{
    savedPoseUses = 0;
}

extern ObjectPose savedPose;
void clearHudCueMessage(void);
void resetEffectPools(void);
void selectMissionFlightControl(s32);
void setInitialFlightCamera(s32);
void setZeroGravityTransitionControl(void);
void resetPlayerFlightAtPose(ObjectPose *);
void prepareMissionGuidanceActors(void);
s32 enableGuidanceSecondaryModels(void);
void resetHudWarningColors(void);

void initMissionGuidance(void)
{
    ObjectPose pose;
    s32 mission = CURRENT_MISSION;
    s32 variant = stageScene->sceneArgument;
    s32 flags = 0;
    s32 special = 0;
    Unk800B3B94 *entry;
    s32 radius;
    s16 angle;
    s32 x, z;
    s32 offset;

    missionPhaseState->savedGuidanceVariant = missionPhaseState->guidanceVariant;
    if (mission == 4 && variant == 0) {
        flags = 0x207;
        missionActorGroupIndex = 0;
    } else if (mission == 4 && variant == 1) {
        flags = 0x100;
        missionActorGroupIndex = 1;
    } else if (mission == 4 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 2;
    } else if (mission == 7 && variant == 0) {
        flags = 0x2001;
        special = 1;
        missionActorGroupIndex = 3;
    } else if (mission == 7 && variant == 1) {
        flags = 0x8000;
        missionActorGroupIndex = 4;
    } else if (mission == 7 && variant == 2) {
        flags = 0x101;
        missionActorGroupIndex = 5;
    } else if (mission == 9 && variant == 0) {
        flags = 0x400;
        missionActorGroupIndex = 6;
    } else if (mission == 9 && variant == 1) {
        flags = 0x401;
        missionActorGroupIndex = 7;
    } else if (mission == 14) {
        flags = 0x101;
        missionActorGroupIndex = 8;
    } else if (mission == 24) {
        flags = 0x402;
        missionActorGroupIndex = 9;
    } else if (mission == 25) {
        flags = 0x102;
        missionActorGroupIndex = 10;
    } else if (mission == 29 && variant == 0) {
        flags = 0x208;
        missionActorGroupIndex = 11;
    } else if (mission == 29 && variant == 1) {
        flags = 0x803;
        missionActorGroupIndex = 12;
    } else if (mission == 29 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 13;
    } else if (mission == 31) {
        flags = 0x4009;
        special = 1;
        missionActorGroupIndex = 14;
    } else if (mission == 33) {
        flags = 0x104;
        missionActorGroupIndex = 15;
    } else if (mission == 34) {
        flags = 0x2003;
        special = 1;
        missionActorGroupIndex = 16;
    } else if (mission == 41 && variant == 0) {
        flags = 0x2006;
        special = 1;
        missionActorGroupIndex = 17;
    } else if (mission == 41 && variant == 1) {
        flags = 0x105;
        missionActorGroupIndex = 18;
    } else if (mission == 42) {
        flags = 0x1000;
        missionActorGroupIndex = 19;
    } else if (mission == 44 && variant == 0) {
        flags = 0x803;
        missionActorGroupIndex = 20;
    } else if (mission == 44 && variant == 1) {
        flags = 0x20B;
        missionActorGroupIndex = 21;
    } else if (mission == 44 && variant == 2) {
        flags = 0x8000;
        missionActorGroupIndex = 22;
    } else if (mission == 50) {
        flags = 0x2003;
        special = 1;
        missionActorGroupIndex = 23;
    }
    missionGuidanceFlags = flags;
    clearHudCueMessage();
    if (flags & 0x6000) {
        missionPhaseState->timerMode = 0xFF;
        missionPhaseState->timerFrames = 0;
    } else if (flags & 0x8000) {
        missionPhaseState->timerMode = 0;
    } else {
        missionPhaseState->timerMode = 1;
        missionPhaseState->timerFrames = 5400;
    }
    resetEffectPools();
    clearDisplayMessage();
    if (~flags & 0x8000)
        selectMissionFlightControl(flags);
    setInitialFlightCamera(flags);
    if (special) {
        setTakeoffHoldControl();
    } else if (flags & 0x8000) {
        enterWeaponInhibitedFlight();
        missionPhaseState->guidanceCounter = 0;
    } else if (flags & 0x1000) {
        setZeroGravityTransitionControl();
    } else {
        enterWeaponInhibitedFlight();
    }
    gameDisplayState->flags |= 0x10000000;
    initFlightSounds();
    setInputSpriteLayout(0, 0, 0);
    if (flags & 0x300) {
        entry = &targetSites[flags & 0xFF];
        pose.position.vx = entry->position.vx;
        pose.position.vy = entry->position.vy - 0x1000000;
        pose.position.vz = entry->position.vz;
        pose.rotation.vx = 0;
        pose.rotation.vy = entry->rotation.vy;
        pose.rotation.vz = 0;
        radius = 0x6000;
        if (CURRENT_MISSION == 33)
            radius = 0x9000;
        if (gameDisplayState->difficulty == 0) {
            angle = entry->rotation.vy + 0x2000;
        } else if (gameDisplayState->difficulty == 1) {
            angle = (rand() & 0x3FF) + 0x1E00;
            angle = entry->rotation.vy + angle;
        } else if (gameDisplayState->difficulty >= 2) {
            offset = (rand() & 0xFFF) + 0x1800;
            angle = entry->rotation.vy + offset;
            pose.rotation.vy = angle - 0x2000;
#ifdef REGION_INTERNATIONAL
        } else {
            angle = entry->rotation.vy + 0x2000;
#endif
        }
        x = radius * angleSinTable[angle & 0x3FFF];
        z = radius * angleSinTable[(angle & 0x3FFF) + 0x1000];
        pose.position.vx += x >> 2;
        pose.position.vz += z >> 2;
    } else if (flags & 0xC00) {
        pose.position.vx = 0;
        pose.position.vy = -0x2710000;
        pose.position.vz = 0;
        pose.rotation.vx = 0;
        pose.rotation.vy = 0;
        pose.rotation.vz = 0;
    } else if (flags & 0x1000) {
        pose.position.vx = 0;
        pose.position.vy = -0x2710000;
        pose.position.vz = 0;
        pose.rotation.vx = 0;
        pose.rotation.vy = 0;
        pose.rotation.vz = 0;
    } else {
        if (!savedPoseUses) {
            pose.position = sceneObjectSlots[0]->position;
            pose.position.vy = -0x2710000;
            pose.rotation.vx = 0;
            pose.rotation.vy = sceneObjectSlots[0]->rotation.vy;
            pose.rotation.vz = 0;
            savedPose = pose;
        } else {
            pose = savedPose;
        }
        savedPoseUses++;
    }
    if (!(flags & 0x6000))
        resetPlayerFlightAtPose(&pose);
    prepareMissionGuidanceActors();
    enableGuidanceSecondaryModels();
    resetHudWarningColors();
}

void tickMissionGuidanceIntro(void)
{
    s32 pad = missionGuidanceFlags;
    s32 id;
    if (missionPhaseState->dispatchCount == 1 && (pad & 0x6000)) {
        if (*(s32 *)&stageScene->sceneTicks < 0x10) {
            stageScene->packetCursor = drawScreenNoiseFade((u_long *)((char *)stageScene->activeOrderingTable + 8), stageScene->packetCursor, 0x1000 - (*(s32 *)&stageScene->sceneTicks << 8));
        }
    }
    if (*(s32 *)&stageScene->sceneTicks > 0x3C) {
        if (getRadioCueState() == 0) {
            if (pad & 0x8000)
                enterWeaponInhibitedFlight();
            else
                startSelectedFlightControl();
            if (pad & 0x300)
                id = 0xB;
            else if (pad & 0x400)
                id = 0x13;
            else if (pad & 0x800)
                id = 0x1D;
            else if (pad & 0x2000)
                id = 0xF;
            else if (pad & 0x4000)
                id = 0x1B;
            else if (pad & 0x1000)
                id = 0x27;
            else if (pad & 0x8000)
                id = 0x2D;
            selectDisplayMessage(id);
            requestSceneChange(0x800, stageScene->sceneArgument);
        }
    }
    if (getPlayerControlFlags() & 0x7000) {
        cancelRadioCues();
        missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
        requestSceneChange(0x2000, 1);
        gameDisplayState->flags |= 0x10000000;
    }
}

s32 setGameVoiceLevelTarget(u32, s32, s32);
s32 missionSoundTransitionNoOp(void);
s32 restoreMissionActorTasks(void);
void setMissionTransitionCameraMode(void);

void tickMissionGuidanceExit(void)
{
    s32 id = 0xFF;
    s32 state = getPlayerControlFlags();
    s32 end;
    s32 trigger;
    s32 flags;

    if (stageScene->sceneArgument & 2) {
        if (state & 0x7000) {
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            stageScene->sceneArgument = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x2000, 1);
            gameDisplayState->flags |= 0x10000000;
            return;
        }
        flags = missionGuidanceFlags;
        if (flags & 0x300) {
            id = 0xC;
            trigger = end = 270;
            if (stageScene->sceneTicks == 0) {
                setGameVoiceLevelTarget(0, 0, 150);
                setGameVoiceLevelTarget(1, 30, 150);
                setGameVoiceLevelTarget(2, 20, 150);
            }
        } else if (flags & 0x400) {
            id = 0x14;
            trigger = end = 360;
        } else if (flags & 0x800) {
            id = 0x2B;
            trigger = end = 360;
        } else if (flags & 0x6000) {
            id = 0x31;
            end = 120;
            trigger = -1;
        } else if (flags & 0x1000) {
            id = 0x2F;
            trigger = end = 180;
        } else if (flags & 0x8000) {
            trigger = end = 90;
            state = 0x200;
        }
        if (stageScene->sceneTicks == trigger) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            missionPhaseState->blendDuration = 30;
            missionPhaseState->blendFrame = 0;
        }
        if ((state & 0x200) && stageScene->sceneTicks > end && !getRadioCueState() && !missionPhaseState->blendActive) {
            restoreMissionActorTasks();
            if (!missionPhaseState->route)
                missionSoundTransitionNoOp();
            else
                resetFlightSounds();
            dispatchNextMissionScene();
        }
    } else if (stageScene->sceneArgument & 0x20) {
        if (state & 0x7000) {
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            stageScene->sceneArgument = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x2000, 1);
            gameDisplayState->flags |= 0x10000000;
        }
        if (stageScene->sceneTicks == 120) {
            missionPhaseState->blendMode = 2;
            missionPhaseState->blendActive = 1;
            missionPhaseState->blendDuration = 30;
            missionPhaseState->blendFrame = 0;
        }
        if (stageScene->sceneTicks >= 120 && !getRadioCueState() && !missionPhaseState->blendActive) {
            restoreMissionActorTasks();
            if (!missionPhaseState->route)
                missionSoundTransitionNoOp();
            else
                resetFlightSounds();
            dispatchNextMissionScene();
        }
    } else if (stageScene->sceneArgument) {
        flags = missionGuidanceFlags;
        if (flags & 0x300)
            id = 0x29;
        else if (flags & 0x400)
            id = 0x2A;
        else if (flags & 0x800)
            id = 0x2C;
        else if (flags & 0x1000)
            id = 0x30;
        if (!stageScene->sceneTicks)
            cancelRadioCues();
        if (stageScene->sceneTicks >= 120) {
            restoreMissionActorTasks();
            resetFlightSounds();
            cancelRadioCues();
            missionPhaseState->guidanceVariant = missionPhaseState->savedGuidanceVariant;
            requestSceneChange(0x1000, missionPhaseState->savedGuidanceVariant);
            setMissionTransitionCameraMode();
        }
    } else if (stageScene->sceneTicks >= 150 && !getRadioCueState()) {
        restoreMissionActorTasks();
        if (!missionPhaseState->route)
            missionSoundTransitionNoOp();
        else
            resetFlightSounds();
        dispatchNextMissionScene();
    }
    if (!stageScene->sceneTicks && id != 0xFF)
        selectDisplayMessage(id);
}


#ifdef REGION_INTERNATIONAL
extern u8 *autopilotStartText[5], *autopilotModeText[5];
extern u8 autopilotStartX[], autopilotModeX[];
INCLUDE_RODATA(RESIDENT_ASM "/game_800581C4", autopilotPrompts);
#else
extern char autopilotStartPrompt[];
extern char autopilotModePrompt[];

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", autopilotStartPrompt);
INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_800581C4", autopilotModePrompt);
#endif

void tickMissionGuidance(void)
{
    MissionActorGroup *entry = &missionActorGroups[missionActorGroupIndex];
    s32 state;
    u8 mode;

    if (stageScene->sceneState == 0x400) {
        tickMissionGuidanceIntro();
        return;
    }
    if (stageScene->sceneState == 0x2000) {
        tickMissionGuidanceExit();
        return;
    }
    if (stageScene->sceneState == 0x1000)
        return;
    state = getPlayerControlFlags();
    mode = entry->mode;
    if (mode != 7 && (~state & 0x200)) {
        if (mode == 2 || mode == 3 ||
            ((mode == 0 || mode == 1 || mode == 5 || mode == 6 || mode == 4) &&
             stageScene->sceneTicks < 300)) {
            if (~state & 0x40) {
                if (gameDisplayState->input.pressed & 0x40) {
                    engageFlightAutopilot();
                    startHudCueMessage(9);
                    clearPadEffects();
                    missionPhaseState->timerFrames = 0;
                    missionPhaseState->timerMode = 0xFF;
                }
                if (stageScene->sceneTicks & 0x10) {
#ifdef REGION_INTERNATIONAL
                    u8 *start = autopilotStartText[gameDisplayState->languageId];
                    u8 *modeText = autopilotModeText[gameDisplayState->languageId];

                    setCaptionColor(0, 0x83, 0);
                    setCaptionPosition(autopilotStartX[gameDisplayState->languageId], RENDER_HEIGHT - 42);
                    stageScene->packetCursor = emitCaptionText(stageScene->activeOrderingTable, stageScene->packetCursor, start);
                    setCaptionPosition(autopilotModeX[gameDisplayState->languageId], RENDER_HEIGHT - 28);
                    stageScene->packetCursor = emitCaptionText(stageScene->activeOrderingTable, stageScene->packetCursor, modeText);
#else
                    stageScene->packetCursor = drawPromptText(stageScene->activeOrderingTable, stageScene->packetCursor,
                                                    0x50, 0xD0, 0x8300, autopilotStartPrompt);
                    stageScene->packetCursor = drawPromptText(stageScene->activeOrderingTable, stageScene->packetCursor,
                                                    0x60, 0xD8, 0x8300, autopilotModePrompt);
#endif
                }
            }
        }
    }
    if (stageScene->sceneTicks == 3600)
        selectDisplayMessage(10);
    if (state & 0x7000)
        requestSceneChange(0x2000, 1);
    else if (stageScene->sceneTicks >= 5400)
        requestSceneChange(0x2000, 4);
    else if (state & 0x80)
        requestSceneChange(0x2000, 2);
    else if (state & 0x100)
        requestSceneChange(0x2000, 0x10);
    else if (state & 0x200)
        requestSceneChange(0x2000, 0);
    else if (entry->mode == 7) {
        if (missionPhaseState->guidanceCounter >= 390) {
            requestSceneChange(0x2000, 2);
            missionPhaseState->mode7Result = 1;
        }
        if (missionPhaseState->guidanceCounter < 0) {
            requestSceneChange(0x2000, 0x20);
            missionPhaseState->mode7Result = 0;
        }
        if (stageScene->sceneTicks == 900) {
            if (missionPhaseState->guidanceCounterUp == 1) {
                requestSceneChange(0x2000, 2);
                missionPhaseState->mode7Result = 1;
            } else {
                requestSceneChange(0x2000, 0x20);
                missionPhaseState->mode7Result = 0;
            }
        }
    }
}

#ifdef REGION_INTERNATIONAL
typedef struct {
    s16 x, y;
    u16 f4, f6;
    u8 r, g, b;
    s32 fC;
} CaptionStyle;

extern CaptionStyle captionStyle;

void initCaptionStyle(void)
{
    captionStyle.f4 = 0x3A;
    captionStyle.f6 = 0x1E16;
    captionStyle.x = 0;
    captionStyle.y = 0;
    captionStyle.r = 0x83;
    captionStyle.g = 0x83;
    captionStyle.b = 0x83;
    captionStyle.fC = 0;
}

void setCaptionPosition(int x, int y)
{
    captionStyle.x = x;
    captionStyle.y = y;
}

void setCaptionColor(int r, int g, int b)
{
    captionStyle.r = r;
    captionStyle.g = g;
    captionStyle.b = b;
}

extern u8 captionGlyphs[][4];

u_long *emitCaptionText(u_long *ot, u_long *p, u8 *text)
{
    SPRT *sprite = (SPRT *)p;
    DR_TPAGE *page;
    int count = 0;
    CaptionStyle *style = &captionStyle;
    u8 (*table)[4] = captionGlyphs;
    s16 x = style->x;
    s16 y = style->y;
    u8 c;
    u8 *rect;

    while ((c = *text) != 0) {
        if (c == '\n') {
            x = style->x;
            y += (s8)table[0][3];
        } else if (c == '\t') {
            int tab = table[0][2] * 4;
            x = (x / tab + 1) * tab;
        } else if (c == ' ') {
            x += table[0][2];
        } else if (c > ' ') {
            c -= ' ';
            /* PSX GCC adds the byte index to the table address in this order. */
            rect = (u8 *)(c * sizeof(*table) + (u_long)table);
            setSprt(sprite);
            sprite->r0 = style->r;
            sprite->g0 = style->g;
            sprite->b0 = style->b;
            sprite->x0 = x;
            sprite->y0 = y + (s8)rect[3];
            sprite->u0 = rect[0];
            sprite->v0 = rect[1];
            sprite->w = rect[2];
            sprite->h = (s8)table[0][3];
            sprite->clut = style->f6;
            setSemiTrans(sprite, 1);
            addPrim(ot, sprite);
            sprite++;
            x += rect[2];
            count++;
        }
        text++;
    }
    if (count > 0) {
        page = (DR_TPAGE *)sprite;
        setlen(page, 1);
        page->code[0] = 0xE1000200 | (style->f4 & 0x9FF);
        addPrim(ot, page);
        p = (u_long *)(page + 1);
    }
    return p;
}
#endif

void initHudPackets(HudPackets *p)
{
    POLY_F4 *quad = p->quads;
    SPRT *sprite;
    int i;

    for (i = 0; i < 2; i++) {
        setPolyF4(quad);
        setSemiTrans(quad, 1);
        quad++;
    }
    sprite = p->sprites;
    for (i = 0; i < 5; i++) {
        setSprt(sprite);
        sprite->clut = 0x7F98;
        setSemiTrans(sprite, 1);
        sprite++;
    }
    p->sprites[0].u0 = 0;
    p->sprites[0].v0 = 25;
    p->sprites[0].w = 68;
    p->sprites[0].h = 20;
    p->sprites[0].x0 = 10;
    p->sprites[0].y0 = (RENDER_CENTER_Y + 8);
    setaddr(&p->quads[0], &p->quads[1]);
    setaddr(&p->quads[1], &p->sprites[0]);
}

void drawHudSpeed(HudState *h, u_long *ot, HudPackets *p)
{
    SPRT *sprite;
    POLY_F4 *a, *b;
    s32 value;
    s32 x;
    s32 i;
    s32 angle;
    s32 y;

    sprite = p->sprites + 1;
    x = 64;
    value = (h->speed * 28) >> 12;
    for (i = 0; i < 4; i++) {
        setHudDigitSprite(value % 10, x, (RENDER_CENTER_Y + 17), 1, sprite, h->color);
        value /= 10;
        addPrim(ot, sprite);
        if (!value)
            break;
        x -= 10;
        sprite++;
    }
    y = (RENDER_CENTER_Y + 17);
    x = 20;
    b = &p->quads[1];
    p->sprites[0].r0 = h->r;
    p->sprites[0].g0 = h->g;
    p->sprites[0].b0 = h->b;
    a = &p->quads[0];
    angle = (h->speed << 2) & 0x3FFF;
    a->r0 = b->r0 = h->lineR;
    a->g0 = b->g0 = h->lineG;
    a->b0 = b->b0 = h->lineB;

    value = (angleSinTable[(angle - 0x600) & 0x3FFF] * 37) >> 16;
    a->x0 = value + x;
    b->x0 = x - value;
    value = -(angleSinTable[((angle - 0x600) & 0x3FFF) + 0x1000] * 37) >> 16;
    a->y0 = value + y;
    b->y0 = y - value;
    value = (angleSinTable[angle] * 37) >> 16;
    a->x1 = value + x;
    b->x1 = x - value;
    value = -(angleSinTable[angle + 0x1000] * 37) >> 16;
    a->y1 = value + y;
    b->y1 = y - value;
    a->x2 = b->x2 = x;
    a->y2 = b->y2 = y;
    value = (angleSinTable[(angle + 0x600) & 0x3FFF] * 37) >> 16;
    a->x3 = value + x;
    b->x3 = x - value;
    value = -(angleSinTable[((angle + 0x600) & 0x3FFF) + 0x1000] * 37) >> 16;
    a->y3 = value + y;
    b->y3 = y - value;
    addPrims(ot, a, p->sprites);
}

void initAltitudePackets(AltitudePackets *packets)
{
    SPRT *p = packets->sprites;
    int i;

    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x82;
    p->v0 = 0xF;
    p->w = 0x36;
    p->h = 0x10;
    p->x0 = 0xEF;
    p->y0 = (RENDER_CENTER_Y - 24);
    CatPrim(p, p + 1);
    p++;
    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0xB8;
    p->v0 = 0xF;
    p->w = 0x13;
    p->h = 0x29;
    p->x0 = 0x125;
    p->y0 = (RENDER_CENTER_Y - 24);
    p++;

    for (i = 2; i < 7; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p->u0 = 0x24;
        p->v0 = 0x2D;
        p->w = 6;
        p->h = 0xA;
        p->x0 = 0x12E;
        if (i < 6)
            setaddr(p, p + 1);
        p++;
    }

    for (i = 7; i < 13; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p++;
    }
}

void drawHudAltitude(HudState *h, u_long *ot, AltitudePackets *p)
{
    SPRT *sprite;
    DR_AREA *clip, *restore;
    s32 value;
    s32 scroll;
    s32 x;
    s32 i;
    s32 y;
    RECT rect;

    value = (-(h->altitude >> 12) * 2) / 3;
    scroll = (value / 10) % 10;
    if (value > 99999)
        value = 99999;
    else if (value < -9999)
        value = -9999;
    if (value < 0) {
        sprite = p->sprites + 12;
        setHudDigitSprite(11, 243, (RENDER_CENTER_Y - 17), 0, sprite, h->color);
        value = -value;
        addPrim(ot, p->sprites + 12);
    }
    sprite = p->sprites + 7;
    x = 283;
    for (i = 0; i < 5; i++) {
        setHudDigitSprite(value % 10, x, (RENDER_CENTER_Y - 18), 1, sprite, h->color);
        value /= 10;
        addPrim(ot, sprite);
        if (!value)
            break;
        x -= 10;
        sprite++;
    }
    sprite = p->sprites;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    sprite++;
    if (scroll < 0)
        scroll += 10;
    i = 2;
    y = scroll + (RENDER_CENTER_Y - 24);
    for (; i < 7; i++) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
        sprite->y0 = (i - 3) * 10 + y;
        sprite++;
    }
    rect.x = 302;
    rect.y = (RENDER_CENTER_Y - 24);
    rect.w = 6;
    rect.h = 40;
    if (gameDisplayState->displayBufferIndex == 1)
        rect.y += 256;
    clip = &p->area[0];
    SetDrawArea(clip, &rect);
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = RENDER_HEIGHT;
    if (gameDisplayState->displayBufferIndex == 1)
        rect.y += 256;
    restore = &p->area[1];
    SetDrawArea(restore, &rect);
    CatPrim(p->sprites + 1, clip);
    CatPrim(clip, p->sprites + 2);
    CatPrim(p->sprites + 6, restore);
    addPrims(ot, p->sprites, restore);
}

void initHudTimerPackets(SPRT *arg0)
{
    SPRT *p = arg0;
    s32 i = 2;

    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x44;
    p->v0 = 0x19;
    p->w = 0x3C;
    p->h = 0xE;
    p->x0 = 0xC;
    p->y0 = 0xCE + HUD_BOTTOM_OFFSET;
    p++;
    setSprt(p);
    p->clut = 0x7F98;
    setSemiTrans(p, 1);
    p->u0 = 0x32;
    p->v0 = 0x31;
    p->w = 5;
    p->h = 6;
    p->x0 = 0xE;
    p->y0 = 0xD2 + HUD_BOTTOM_OFFSET;
    p++;
    for (; i < 7; i++) {
        setSprt(p);
        p->clut = 0x7F98;
        setSemiTrans(p, 1);
        p++;
    }
    p = arg0;
    for (i = 0; i < 6; i++) {
        setaddr(p, p + 1);
        p++;
    }
}

void drawHudTimer(HudState *h, u_long *ot, SPRT *p)
{
#ifdef REGION_EUR
    enum { HUD_HZ = 25, TIMER_Y = 231, BLINK_SCALE = 4, BLINK_DIVISOR = 25 };
#else
    enum { HUD_HZ = 30, TIMER_Y = 211, BLINK_SCALE = 2, BLINK_DIVISOR = 15 };
#endif
    s32 left, right;
    s32 color;
    SPRT *marker;

    if (h->mode == 1 && h->frames < (60 * HUD_HZ)) {
        left = h->frames / HUD_HZ;
        right = (h->frames % HUD_HZ) * 100 / HUD_HZ;
    } else {
        left = h->frames / (60 * HUD_HZ);
        right = (h->frames / HUD_HZ) % 60;
    }
    if (h->mode == 1 || h->r)
        color = 1;
    else
        color = 0;
    marker = p + 2;
    setHudDigitSprite(left / 10, 24, TIMER_Y, 1, marker, color);
    marker = p + 3;
    setHudDigitSprite(left % 10, 34, TIMER_Y, 1, marker, color);
    marker = p + 4;
    setHudDigitSprite(10, 44, TIMER_Y, 1, marker, color);
    marker = p + 5;
    setHudDigitSprite(right / 10, 49, TIMER_Y, 1, marker, color);
    marker = p + 6;
    setHudDigitSprite(right % 10, 59, TIMER_Y, 1, marker, color);
    if (h->mode == 1) {
        p->r0 = 0x83;
        p->g0 = 0;
        p->b0 = 0;
    } else {
        p->r0 = h->r;
        p->g0 = h->g;
        p->b0 = h->b;
    }
    marker = p + 1;
    if (h->mode == 1) {
        if (h->frames & 4)
            marker->r0 = 0;
        else
            marker->r0 = 0x83;
        marker->g0 = 0;
        marker->b0 = 0;
    } else if ((h->frames * BLINK_SCALE / BLINK_DIVISOR) & 1) {
        marker->r0 = 0;
        marker->g0 = 0;
        marker->b0 = 0;
    } else {
        marker->r0 = h->r;
        marker->g0 = h->g;
        marker->b0 = h->b;
    }
    addPrims(ot, p, &p[6]);
}

void initHudDamagePackets(SPRT *arg0)
{
    s32 i;

    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7F98;
    arg0->u0 = 0xDC;
    arg0->v0 = 0;
    arg0->w = 0x24;
    arg0->h = 0x11;
    arg0->x0 = 0xEE;
    arg0->y0 = 0xD2 + HUD_BOTTOM_OFFSET;
    setaddr(arg0, arg0 + 1);
    arg0++;
    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7E18;
    arg0->u0 = 0xD8;
    arg0->v0 = 0xA0;
    arg0->w = 0x25;
    arg0->h = 0x30;
    arg0->x0 = 0x112;
    arg0->y0 = 0xB6 + HUD_BOTTOM_OFFSET;
    arg0++;
    setSprt(arg0);
    setSemiTrans(arg0, 1);
    arg0->clut = 0x7F5B;
    arg0->u0 = 0xD8;
    arg0->v0 = 0xD0;
    arg0->w = 0x28;
    arg0->h = 0x28;
    arg0->x0 = 0x107;
    arg0->y0 = 0xAC + HUD_BOTTOM_OFFSET;
    arg0++;
    for (i = 3; i < 6; i++) {
        setSprt(arg0);
        setSemiTrans(arg0, 1);
        arg0->clut = 0x7F98;
        arg0++;
    }
}

void drawHudDamage(HudState *h, u_long *ot, SPRT *p)
{
    SPRT *sprite;
    s32 level;
    s32 percent;
    s32 row;
    u8 red, green;

    if (h->gauge > 4096)
        level = 4096;
    else if (h->gauge < 0)
        level = 0;
    else
        level = h->gauge;
    percent = (level * 100) >> 12;
    sprite = p;
    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
#ifdef REGION_INTERNATIONAL
    green = (percent * 0x83) / 100;
    red = 0x83 - green;
    if (percent < 20 && (h->frames & 1))
        red >>= 2;
    sprite = p + 1;
#else
    sprite++;
#endif
    if (sharedHudState.warningState && (h->flags & 0x20)) {
        sprite->r0 = h->r;
        sprite->g0 = h->g;
        sprite->b0 = h->b;
    } else {
#ifndef REGION_INTERNATIONAL
        green = (percent * 0x83) / 100;
        red = 0x83 - green;
        if (percent < 20 && (h->frames & 1))
            red >>= 2;
#endif
        sprite->r0 = red;
        sprite->g0 = green;
        sprite->b0 = 0;
    }
    row = 15 - (level >> 8);
    if (row < 0)
        row = 0;
    row = (row & 3) + (row & 12) * 16;
    sprite->clut = row + 0x7E18;
    addPrims(ot, p, p + 1);
    if (h->flags & 0x20) {
        sprite = p + 2;
        if (sharedHudState.warningState) {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        } else {
            sprite->r0 = red;
            sprite->g0 = green;
            sprite->b0 = 0;
        }
        addPrim(ot, p + 2);
    }
    percent = 100 - percent;
    sprite = p + 3;
    if (percent >= 100) {
        setHudDigitSprite(1, 238, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    if (percent >= 10) {
        setHudDigitSprite((percent / 10) % 10, 244, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
        sprite++;
    }
    setHudDigitSprite(percent % 10, 252, 219 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
    addPrim(ot, sprite);
}

void initHudAmmoPackets(Unk8005D844 *p)
{
    int i;

    p->packetLength = 4;
    p->code = 0x66;
    p->clut = 0x7F98;
    p->u0 = 0x9E;
    p->v0 = 0x21;
    p->w = 0x19;
    p->h = 0x14;
    p->x0 = 0xEE;
    p->y0 = 0xBE + HUD_BOTTOM_OFFSET;
    p++;
    for (i = 1; i < 5; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p->u0 = 0x38;
        p->v0 = 0x30;
        p->w = 5;
        p->h = 7;
        p->x0 = 0xED + i * 5;
        p->y0 = 0xB6 + HUD_BOTTOM_OFFSET;
        p++;
    }
    for (i = 5; i < 7; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p->u0 = 0x38;
        p->v0 = 0x30;
        p->w = 5;
        p->h = 7;
        p->x0 = 0xE3 + i * 5;
        p->y0 = 0xAD + HUD_BOTTOM_OFFSET;
        p++;
    }
    for (i = 7; i < 10; i++) {
        p->packetLength = 4;
        p->code = 0x66;
        p->clut = 0x7F98;
        p++;
    }
}

/* The marks row and the count under it: the base sprite, one sprite per
 * mark (dimmed below dim or below marks - count), then up to three digits. */
void drawHudAmmo(HudState *h, u_long *ot, void *arg2)
{
    SPRT *base = arg2;
    SPRT *sprite = arg2;
    s32 i;
    s32 used;

    sprite->r0 = h->r;
    sprite->g0 = h->g;
    sprite->b0 = h->b;
    addPrim(ot, sprite);
    sprite++;
    used = h->marks - h->count;
    for (i = 0; i < h->marks; i++) {
        if (i < h->dim || i < used) {
            sprite->r0 = h->r >> 2;
            sprite->g0 = h->g >> 2;
            sprite->b0 = h->b >> 2;
        } else {
            sprite->r0 = h->r;
            sprite->g0 = h->g;
            sprite->b0 = h->b;
        }
        addPrim(ot, sprite);
        sprite++;
    }
    if (h->count >= 100) {
        sprite = base + 7;
        setHudDigitSprite(1, 237, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 8;
    if (h->count >= 10) {
        setHudDigitSprite(h->count / 10 % 10, 243, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
        addPrim(ot, sprite);
    }
    sprite = base + 9;
    setHudDigitSprite(h->count % 10, 251, 200 + HUD_BOTTOM_OFFSET, 1, sprite, h->color);
    addPrim(ot, sprite);
}

void initHudLowerRightFrame(Unk8005DCA8 *arg0)
{
    LINE_F2 *line;
    SPRT *sprt;

    setSprt(&arg0->frameSprite);
    arg0->frameSprite.clut = 0x7F18;
    arg0->frameSprite.u0 = 0xDA;
    arg0->frameSprite.v0 = 0x11;
    arg0->frameSprite.w = 0x26;
    arg0->frameSprite.h = 0x27;
    arg0->frameSprite.x0 = 0xE6;
    arg0->frameSprite.y0 = 0xA4;
    setSemiTrans(&arg0->frameSprite, 1);
    sprt = &arg0->cornerSprite;
    sprt->u0 = 0x2A;
    sprt->v0 = 0x2F;
    sprt->w = 8;
    sprt->h = 8;
    setSprt(sprt);
    sprt->clut = 0x7F18;
    sprt->x0 = 0xDF;
    sprt->y0 = 0xDB + HUD_BOTTOM_OFFSET;
    setSemiTrans(sprt, 1);
    line = &arg0->bottomLine;
    setLineF2(line);
    line->x0 = 0;
    line->y0 = 0xE2 + HUD_BOTTOM_OFFSET;
    line->x1 = 0xDE;
    line->y1 = 0xE2 + HUD_BOTTOM_OFFSET;
    setSemiTrans(line, 1);
    line = &arg0->verticalLine;
    setLineF2(line);
    line->x0 = 0xE6;
    line->y0 = 0xDA + HUD_BOTTOM_OFFSET;
    line->x1 = 0xE6;
    line->y1 = 0xCB;
    setSemiTrans(line, 1);
    line = &arg0->rightLine;
    setLineF2(line);
    line->x0 = 0x10C;
    line->y0 = 0xA4;
    line->x1 = 0x140;
    line->y1 = 0xA4;
    setSemiTrans(line, 1);
    CatPrim(&arg0->frameSprite, sprt);
    CatPrim(sprt, &arg0->bottomLine);
    CatPrim(&arg0->bottomLine, &arg0->verticalLine);
    CatPrim(&arg0->verticalLine, line);
}

void drawHudLowerRightFrame(HudState *arg0, u_long *arg1, void *arg2)
{
    u_long *ot;
    char *d;
    int i;

    ot = arg1;
    i = 0;
    d = (char *)arg2 + 6;
loop1:
    d[-2] = arg0->r;
    d[-1] = arg0->g;
    d[0] = arg0->b;
    i = i + 1;
    d += 0x14;
    if (i < 2) goto loop1; /* FAKE(goto): closes the first copy loop; a do-while here does not match */

    i = 0;
    d = (char *)arg2 + 0x2E;
loop2:
    d[-2] = arg0->lineR >> 1;
    d[-1] = arg0->lineG >> 1;
    d[0] = arg0->lineB >> 1;
    i = i + 1;
    d += 0x10;
    if (i < 3) goto loop2;

    *(u32 *)((char *)arg2 + 0x48) = (*(u32 *)((char *)arg2 + 0x48) & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)arg2 & 0xFFFFFF);
}

void initHudUpperLeftFrame(Unk8005DEFC *arg0)
{
    LINE_F2 *line;
    SPRT *sprt;

    line = &arg0->leftLine;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0;
    line->y0 = RADAR_CENTER_Y - 1;
    line->x1 = 4;
    line->y1 = RADAR_CENTER_Y - 1;
    line = &arg0->topLine;
    setLineF2(line);
    setSemiTrans(line, 1);
    line->x0 = 0x55;
    line->y0 = PANEL_TOP_Y;
    line->x1 = 0x140;
    line->y1 = PANEL_TOP_Y;
    setSprt(&arg0->frameSprite);
    setSemiTrans(&arg0->frameSprite, 1);
    arg0->frameSprite.clut = 0x7F98;
    arg0->frameSprite.x0 = 5;
    arg0->frameSprite.y0 = PANEL_TOP_Y - 2;
    arg0->frameSprite.u0 = 0;
    arg0->frameSprite.v0 = 0x37;
    arg0->frameSprite.w = 0x50;
    arg0->frameSprite.h = 0x49;
    sprt = &arg0->overlaySprite;
    setSprt(sprt);
    setSemiTrans(sprt, 1);
    sprt->clut = 0x7F98;
    sprt->x0 = 9;
    sprt->y0 = PANEL_TOP_Y - 2;
    sprt->u0 = 0x18;
    sprt->v0 = 0x2D;
    sprt->w = 0xC;
    sprt->h = 0xA;
    CatPrim(&arg0->leftLine, line);
    CatPrim(line, &arg0->frameSprite);
    CatPrim(&arg0->frameSprite, sprt);
}

void drawHudUpperLeftFrame(HudState *arg0, u_long *arg1, void *arg2)
{
    u8 *d = (u8 *)arg2;
    u8 *p;

    p = d + 0x28;
    p[4] = arg0->lineR >> 1;
    p[5] = arg0->lineG >> 1;
    p[6] = arg0->lineB >> 1;

    p = d + 0x38;
    p[4] = arg0->lineR >> 1;
    p[5] = arg0->lineG >> 1;
    p[6] = arg0->lineB >> 1;

    d[4] = arg0->r >> 1;
    d[5] = arg0->g >> 1;
    d[6] = arg0->b >> 1;

    p = d + 0x14;
    p[4] = arg0->r >> 1;
    p[5] = arg0->g >> 1;
    p[6] = arg0->b >> 1;

    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*(u32 *)arg1 & 0xFFFFFF);

    d += 0x28;
    *(u32 *)arg1 = (*(u32 *)arg1 & 0xFF000000) | ((u32)d & 0xFFFFFF);
}

void initHudInstrumentPackets(void *arg)
{
    Unk8005E178 *p = arg;
    initHudPackets(&p->speed);
    initAltitudePackets(&p->altitude);
    initHudTimerPackets(p->timer);
    initHudDamagePackets(p->damage);
    initHudAmmoPackets(p->ammo);
    initHudLowerRightFrame(&p->lowerRightFrame);
    initHudUpperLeftFrame(&p->upperLeftFrame);
    SetDrawTPage(&p->page, 0, 1, 0x36);
}

void drawHudInstruments(HudState *arg0, u_long *arg1, Unk8005E178 *arg2)
{
    if (arg0->flags & 1) {
        drawHudSpeed(arg0, arg1, &arg2->speed);
    }
    if (arg0->flags & 2) {
        drawHudAltitude(arg0, arg1, &arg2->altitude);
    }
    if (arg0->flags & 4) {
        drawHudTimer(arg0, arg1, arg2->timer);
    }
    if (arg0->flags & 0x10) {
        drawHudDamage(arg0, arg1, arg2->damage);
    }
    if (arg0->flags & 8) {
        drawHudAmmo(arg0, arg1, arg2->ammo);
    }
    if (arg0->flags & 0x40) {
        drawHudLowerRightFrame(arg0, arg1, &arg2->lowerRightFrame);
    }
    if (arg0->flags & 0x80) {
        drawHudUpperLeftFrame(arg0, arg1, &arg2->upperLeftFrame);
    }
    addPrim(arg1, &arg2->page);
}

static Unk8005E178 **flightHudSlots;

void allocateFlightHudPackets(void)
{
    int i;
    Unk8005E178 *packets;
    Unk8005E178 **slot;

    flightHudSlots = allocResidentBytes(2 * sizeof(*flightHudSlots));
    for (i = 0; i < 2; i++) {
        packets = allocResidentBytes(sizeof(*packets));
        slot = flightHudSlots + i;
        *slot = packets;
        initHudInstrumentPackets(packets);
    }
}

void drawFlightHud(Unk80063E4C *p)
{
    HudState h;
    Unk8005E178 **slot;

    h.flags = 0x7F;
    h.altitude = p->position->vy + missionParameters->altitudeOffset + 0x42000;
    h.speed = p->speed;
    h.gauge = p->healthRatio;
    h.count = p->count;
    h.marks = p->marks;
    h.dim = p->dim;
    h.mode = sharedHudState.timerMode;
    h.frames = sharedHudState.timerFrames;
    h.color = sharedHudState.digitColor;
    h.lineR = sharedHudState.brightRed;
    h.lineG = sharedHudState.brightGreen;
    h.lineB = sharedHudState.brightBlue;
    h.r = sharedHudState.dimRed;
    h.g = sharedHudState.dimGreen;
    h.b = sharedHudState.dimBlue;
    slot = flightHudSlots;
    slot += gameDisplayState->displayBufferIndex;
    drawHudInstruments(&h, stageScene->activeOrderingTable, *slot);
}

void *appendHudInstruments(void *a0, void *a1, void *a2)
{
    void *s0 = a0;
    void *s2 = a1;
    void *s1 = a2;

    initHudInstrumentPackets(s1);
    drawHudInstruments(s0, s2, s1);
    return (char *)s1 + sizeof(Unk8005E178);
}

int updateTerrainCellModel(int a0, int a1, int a2)
{
    StageScene *g;
    unsigned short *p;
    unsigned s0;

    g = stageScene;
    p = (u16 *)((a1 << 9) + ((a0 << 1) + (s32)g->terrain.tileMap));
    s0 = *p;
    if (a2) {
        *p = a2 | (s0 & 0xFE00);
        if (g->flags & 2) {
            recordReplayTerrainCellChange(a0, a1, a2, s0 & 0x1FF);
        }
    }
    return s0 & 0x1FF;
}

extern s32 terrainFootprintMinX, terrainFootprintMinZ;
TerrainEntry *buildTerrainCellList(u16 *data, TerrainGrid *grid, TerrainEntry *entry)
{
    u32 previous = 0, current = 0;
    int row = 0, col, first;
    int originX = grid->offsetX, originZ = grid->offsetZ;
    int z = grid->startZ;
    int height = grid->position.vy;
    int tileX = grid->tileX, tileZ = grid->tileZ;

    originX -= 1024;
    originZ -= 1024;
    while (row < grid->height) {
        int x = grid->startX;
        int depth = z * 2048;

        depth -= originZ;
        first = -1;
        col = 0;
        while (col < grid->width) {
            u32 bit = 1u << col;
            if (grid->masks[row] & bit) {
                s16 rawX = tileX + x;
                s16 mapX = rawX;
                s16 rawZ = tileZ + z;
                s16 mapZ = rawZ;
                int flags;

                if (rawX < 0)
                    mapX = rawX & 7;
                if (rawZ < 0)
                    mapZ = rawZ & 7;
                if (mapX >= 0x100)
                    mapX = (mapX & 7) | 0xF8;
                if (mapZ >= 0x100)
                    mapZ = (mapZ & 7) | 0xF8;
                flags = (s16)(data + mapX)[mapZ << 8];
                if (flags & 0x1FF) {
                    flags |= col << 16;
                    current |= bit;
                    if (first >= 0) {
                        if (((previous >> (col - 1)) & 3) == 3)
                            flags |= 0xE000000;
                        else
                            flags |= 0x8000000;
                    } else {
                        first = col;
                        flags |= 0x400000;
                    }
                    entry->pos.vx = (x * 2048) - originX;
                    entry->pos.vy = -height;
                    entry->pos.vz = depth;
                    entry->flags = flags;
                    entry++;
                }
            }
            x++;
            col++;
        }
        previous = current;
        current = 0;
        z++;
        row++;
    }
    entry->flags = 0x200000;
    return entry + 1;
}

u_long *drawTerrainGrid(StageTerrain *terrain, TerrainGrid *grid, u_long *ot, u_long *p)
{
    TerrainDraw *s;
    s32 rowA[32], rowB[32];
    TerrainEntry *cell = (TerrainEntry *)p;

    p = (u_long *)buildTerrainCellList(terrain->tileMap, grid, cell);
    s = (TerrainDraw *)0x1F800000;
    s->ot = ot;
    s->prim = (POLY_GT3 *)p;
    s->rowA = rowA;
    s->rowB = rowB;
    s->trans[0] = terrainFootprintMinX + 0x7C00;
    s->trans[2] = terrainFootprintMinZ + 0x7C00;
    s->trans[1] = stageScene->viewMatrix.t[1];
    ApplyRotMatrixLV((VECTOR *)s->trans, (VECTOR *)s->trans);
    drawTerrainCellList(cell, terrain->cellModels, s);
    setlen(s->prim, 1);
    ((u_long *)s->prim)[1] = 0xE1000228;
    *(u_long *)s->prim = ot[0xFFE] | 0x01000000;
    ot[0xFFE] = (u32)s->prim << 8 >> 8;
    s->prim = (POLY_GT3 *)((u_long *)s->prim + 2);
    return (u_long *)s->prim;
}

/* Set the GTE depth cue slope and offset for the near and far distances. */
void setDepthCueRange(int nearZ, int farZ, int scale)
{
    long long offset, farTerm;
    int slope;
    int bias;

    offset = (long long)(nearZ - farZ) * 0x1000000 / nearZ * scale / farZ;
    slope = 0x100000000LL / offset;
    if ((unsigned)slope + 0x8000 > 0xFFFF) {
        if (slope > 0) {
            slope = 0x7FFF;
        } else {
            slope = -0x8000;
        }
        offset = (long long)((unsigned long long)-slope << 16) * scale / nearZ;
        farTerm = (long long)((unsigned long long)slope << 16) * scale / farZ;
        /* With the slope clipped, shift the ramp so the far end still reaches full fog. */
        offset += 0x1000000 - (offset + farTerm);
    } else {
        offset = (long long)((unsigned long long)-slope << 16) * scale / nearZ;
    }
    if (offset > 0x7FFFFFFFLL) {
        bias = 0x7FFFFFFF;
    } else if (offset < -0x7FFFFFFFLL) {
        bias = -0x7FFFFFFF;
    } else {
        bias = offset;
    }
    gte_ctc2(slope, 27);
    gte_ctc2(bias, 28);
}

void buildRangeThresholds(int a0, int a1, s16 *a2) {
    short *p;
    int d;
    int i;
    int n;
    int v;

    p = a2;
    d = a1 - a0;
    i = 0;
    do {
        n = i + 1;
        v = ((n * d) / 16 + a0) >> 3;
        if (v >= 0xFFE) {
            v = 0xFFD;
        }
        if (v < 0) {
            v = 0;
        }
        *p = v;
        i = n;
        p++;
    } while (i < 16);
    *p = 0xFFE;
}

/* Fades `count` 15-bit colours from src into dst towards the far colour (the
   three bytes at arg3, scaled by 16) by the factor val, keeping bit 15. A
   zero colour stays zero. */
void fadePaletteToFarColor(unsigned short *dst, unsigned short *src, int count, int arg3, int val)
{
    int i;
    unsigned int v;
    unsigned int r;
    unsigned char *p = (unsigned char *)arg3;
    unsigned int a, b, c;

    a = p[0] << 4;
    b = p[1] << 4;
    c = p[2] << 4;
    gte_ctc2(a, 21);
    gte_ctc2(b, 22);
    gte_ctc2(c, 23);
    gte_mtc2(val, 8);

    for (i = 0; i < count; i++)
    {
        v = *src++;
        if (v != 0)
        {
            gte_mtc2(v, 28);
            gte_nop();
            gte_intpl();
            gte_mfc2(r, 29);
            if (v & 0x8000)
            {
                r |= 0x8000;
            }
        }
        else
        {
            r = 0;
        }
        *dst++ = r;
    }
}

const char storeImageError[] = "StoreImage is -1\n";

extern RECT stripSourceRect[];
extern int printf(const char *fmt, ...);

void initStageDepthPalettes(int arg0, short *p, int n)
{
    unsigned short a[0x400];
    unsigned short b[0x400];
    RECT st;
    RECT rect;
    int s2, s6, i, k;
#ifndef REGION_EUR
    int s1, s7;
#endif

    st = stripSourceRect[0];
    DrawSync(0);
    if (StoreImage(&st, (u_long *)a) == -1)
        printf(storeImageError);
    DrawSync(0);
    s2 = 0x140;
    s6 = 0x180;
#ifndef REGION_EUR
    s1 = 0;
    s7 = 0xF0;
#endif
    i = 0;
    do {
        fadePaletteToFarColor(b, a, 0x400, arg0, rsin(i << 6));
#ifdef REGION_EUR
        if (!(i & 1)) {
#else
        if (i & 1) {
            rect.x = s1;
            s1 += 0x40;
            rect.y = s7;
            rect.w = 0x10;
            rect.h = 0x10;
            if (s1 >= 0x100) {
                s1 = 0;
                s7 = 0x1F0;
            }
            LoadImage(&rect, (u_long *)b);
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x100));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x200));
            rect.x += 0x10;
            LoadImage(&rect, (u_long *)(b + 0x300));
        } else {
#endif
            rect.x = s2;
            s2 += 0x10;
#ifdef REGION_EUR
            rect.w = 0x10;
#endif
            rect.h = 0x40;
            rect.y = s6;
#ifndef REGION_EUR
            rect.w = 0x10;
#endif
            if (s2 >= 0x180) {
                s2 = 0x140;
                s6 += 0x40;
            }
            LoadImage(&rect, (u_long *)b);
#ifdef REGION_EUR
            DrawSync(0);
#endif
        }
        i++;
#ifndef REGION_EUR
        DrawSync(0);
#endif
    } while (i < 0x10);
    for (k = 0; k < n; k++) {
        p[3] = a[p[0]];
        p += 6;
    }
}

typedef struct {
    u16 index;
    s16 shift;
    s16 offset;
    s16 rgb555;
    u8 r, g, b;
    u8 padB;
} Unk8005EDC8;

/* Interpolate each palette entry, then queue a one-pixel VRAM upload at each of 16 depths. */
u_long *queueAnimatedPaletteUpdates(u_long *ot, u_long *buf, char *rec, int n)
{
    u8 *c;
    int c0;
    int c1;
    int c2;
    int frame;
    int k;
    /* FAKE(var): reuse green and blue for the depth cue and packet index. */
    int i;
    int j;
    u_long *p; /* FAKE(var): copying the packet cursor after k keeps n in s2 and ot in s3. */

    k = 0;
    p = buf;
    c = (u8 *)stageScene->terrain.environment + 8;
    c0 = c[0] << 4;
    c1 = c[1] << 4;
    c2 = c[2] << 4;
    frame = (int)gameDisplayState->frameCounter;
    for (; k < n; k++, rec += sizeof(Unk8005EDC8)) {
        Unk8005EDC8 *entry = (Unk8005EDC8 *)rec;
        int a;
        int y;
        int v;
        int x;
        s16 *slot;
        int mask;
        int xy;

        a = entry->rgb555;
        gte_mtc2(a, 28);
        a = entry->r << 4;
        i = entry->g << 4;
        j = entry->b << 4;
        gte_ctc2(a, 21);
        gte_ctc2(i, 22);
        gte_ctc2(j, 23);
        i = (u32)frame << entry->shift;
        i += entry->offset;
        i = (angleSinTable[i & 0x3FFF] >> 3) + 0x800;
        gte_mtc2(i, 8);
        gte_intpl();
        slot = stageScene->rangeThresholds;
        i = 0;
        v = entry->index;
        /* Retail tests the shifted red byte here, so the mask bit is always clear. */
        mask = a & 0x8000;
        x = (v & 0xF) + 0x140;
        y = ((s16)v >> 4) + 0x100;
        gte_mfc2(a, 22);
        gte_ldfcdir(c0, c1, c2);
        gte_mtc2(a, 6);
        j = i;
        xy = ((u32)y << 16) | x;
        do {
            u_long *bucket;
            int col;

            gte_mtc2(i, 8);
            gte_dpcs();
            bucket = ot + *slot;
            gte_mfc2_n(col, 29);
            col |= mask;
            p[0] = 0x05000000;
            p[4] = col;
            col = 0x01000000;
            p[1] = 0xA0000000;
            p[2] = xy;
            p[3] = 0x10001;
            p[5] = col;
            addPrim(bucket, p);
            p += 6;
            j++;
            i += 0x100;
            slot++;
        } while (j < 16);
    }
    return p;
}

/* Clear the texture cache, then copy a 16 by 24 strip within VRAM. */
const DR_MOVE stripMovePacket = {
    0x05000000, {0x01000000, 0x80000000, (280 << 16) | 320, (256 << 16) | 320, (24 << 16) | 16}
};

/* Queue the same VRAM copy at each of the 16 strip depths. */
u_long *queueStripMoves(u_long *ot, u_long *cursor)
{
    DR_MOVE packet = stripMovePacket;
    s16 *idx = stageScene->rangeThresholds;
    u_long command, source, destination, size;
    u_long *head = cursor;
    int i;

    for (i = 0; i < 16; i++, head = cursor + 1) {
        u_long *entry = ot + *idx++;

        head[0] = packet.tag;
        head[1] = packet.code[0];

        command = packet.code[1];
        source = packet.code[2];
        destination = packet.code[3];
        size = packet.code[4];
        head[3] = source;
        head[4] = destination;
        head[5] = size;
        head[2] = command;
        addPrim(entry, head);

        /* The next packet starts one word past the copy size. */
        cursor = &head[5];
    }
    return head;
}

void setStripMovesEnabled(int a0) {
    if (a0 != 0) {
        stageScene->flags |= 4;
    } else {
        stageScene->flags &= ~4;
    }
}
