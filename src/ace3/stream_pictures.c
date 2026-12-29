#include "ace3/stream_hud.h"

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StreamDisplay) == 0x64, "resident stream display");
_Static_assert(__builtin_offsetof(StreamDisplay, cursor) == 0x34, "packet cursor");
_Static_assert(__builtin_offsetof(StreamDisplay, strip) == 0x58, "strip backup");
_Static_assert(__builtin_offsetof(StreamDisplay, texture) == 0x5C, "texture backup");
_Static_assert(__builtin_offsetof(MovieInputState, showInput) == 4, "movie input flag");
_Static_assert(sizeof(PictureStreamSetup) == 0x20, "stream parameters");
_Static_assert(sizeof(HudPackets) == 0x94, "HUD sprites and quads");
_Static_assert(__builtin_offsetof(HudState, count) == 0x10, "HUD count");
_Static_assert(__builtin_offsetof(MissionHudFrame, dim) == 0x28, "HUD dim count");
_Static_assert(sizeof(HudInstrumentPackets) == 0x424, "HUD packet buffer");
_Static_assert(sizeof(DrawParts) == 0xA0, "draw parts stride");
_Static_assert(sizeof(WeaponProjectile) == 0xA4, "effect stride");
_Static_assert(__builtin_offsetof(ParticlePools, weaponProjectileMask) == 0x1548, "active effects");
#endif

MovieStreamState *movieStreamState;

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
        return gameDisplayState->returnSceneIndex | 0x60000000;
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

void initPictureStreamState(PictureStreamSetup *a);

int initPictureStreamArena(int a0, int a1, int cursor, int size, int p5, int p6,
                  int p7, int p8, int p9, int p10, int p11, int p12)
{
    PictureStreamSetup setup;

    movieStreamState = (MovieStreamState *)cursor;
    cursor += sizeof(MovieStreamState);
    setup.ringAddress = cursor;
    setup.ringBytes = (((unsigned)size + 3) >> 2) << 2;
    cursor += setup.ringBytes;
    setup.streamId = a0;
    setup.modeWord.word = a1;
    setup.displayParams[0] = p5;
    setup.displayParams[1] = p6;
    setup.displayParams[2] = p7;
    setup.displayParams[3] = p8;
    setup.displayParams[4] = p9;
    setup.displayParams[5] = p10;
    setup.displayParams[6] = p11;
    setup.displayParams[7] = p12;
    initPictureStreamState(&setup);
    requestStreamReset(0, 0);
    return cursor;
}

void initPictureStreamState(PictureStreamSetup *a)
{
    int i, j, k;
    movieStreamState->streamId = a->streamId;
    movieStreamState->ringBytes = a->ringBytes;
    movieStreamState->ringAddress = a->ringAddress;
    movieStreamState->streamMode = a->modeWord.mode;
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
    type = h->pictureStateAndType & 15;
    state = h->pictureStateAndType >> 4;
    frame = h->frameMode;
    index = h->imageBlockIndex;
    last = h->tileClutAndEndOffset & 15;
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
        p->tileClutFlags[p->writeBank][0] = h->tileClutAndEndOffset >> 4;
        break;
    case 16:
        p->tileClutFlags[p->writeBank][1] = h->tileClutAndEndOffset >> 4;
        break;
    case 15:
        p->tileClutFlags[p->writeBank][2] = h->tileClutAndEndOffset >> 4;
        break;
    case 14:
        p->tileClutFlags[p->writeBank][3] = h->tileClutAndEndOffset >> 4;
        break;
    case 13:
        p->tileClutFlags[p->writeBank][4] = h->tileClutAndEndOffset >> 4;
        break;
    case 12:
        p->tileClutFlags[p->writeBank][5] = h->tileClutAndEndOffset >> 4;
        break;
    case 11:
        p->tileClutFlags[p->writeBank][6] = h->tileClutAndEndOffset >> 4;
        break;
    case 10:
        p->tileClutFlags[p->writeBank][7] = h->tileClutAndEndOffset >> 4;
        break;
    case 9:
        p->tileClutFlags[p->writeBank][8] = h->tileClutAndEndOffset >> 4;
        break;
    case 8:
        p->tileClutFlags[p->writeBank][9] = h->tileClutAndEndOffset >> 4;
        break;
    case 7:
        p->tileClutFlags[p->writeBank][10] = h->tileClutAndEndOffset >> 4;
        break;
    case 6:
        p->tileClutFlags[p->writeBank][11] = h->tileClutAndEndOffset >> 4;
        break;
    case 5:
        p->tileClutFlags[p->writeBank][12] = h->tileClutAndEndOffset >> 4;
        p->tileClutFlags[p->writeBank][16] = h->tileClutAndEndOffset >> 4;
        break;
    case 4:
        p->tileClutFlags[p->writeBank][13] = h->tileClutAndEndOffset >> 4;
        p->tileClutFlags[p->writeBank][17] = h->tileClutAndEndOffset >> 4;
        break;
    case 3:
        p->tileClutFlags[p->writeBank][14] = h->tileClutAndEndOffset >> 4;
        p->tileClutFlags[p->writeBank][18] = h->tileClutAndEndOffset >> 4;
        break;
    case 2:
        p->tileClutFlags[p->writeBank][15] = h->tileClutAndEndOffset >> 4;
        p->tileClutFlags[p->writeBank][19] = h->tileClutAndEndOffset >> 4;
        break;
    }
    if ((h->entrySlotAndCommand & 15) == 1) {
        slot = h->entrySlotAndCommand >> 4;
        p->entries[p->writeBank][slot].kind = h->entryKindFlags & 15;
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
     * In jpn1 that aliases widths[0], still unwritten on the first side.
     * For stream 12 the preceding upload can leave the VSync counter
     * sample in bytes 32 through 35. See docs/runtime.md. */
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
