#include "common.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "ace3/resident.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/string.h"

extern struct MovieStreamState *movieStreamState;
extern void *movieDisplayState;
#define ovl3Display ((Ovl3State *)movieDisplayState)

extern GameDisplayState *gameDisplayState;
extern DisplayControl *displayControl;
extern RECT ovl3FirstClear;
extern RECT ovl3SecondClear;
extern int peekResidentArena(int);
extern int prepareCreditsStreamBuffer(int, int, int, unsigned int, short, short, short, short, short, short, short, short);
extern void queueCreditsPlayback(void);
extern int pollCreditsStream(int);
extern int drawMovieFrame(int);
extern int requestCreditsStreamReset(void);
extern int isCreditsUploadBankZero(void);

int stepCreditsPlayback(void)
{
    int v;
    switch (ovl3Display->state) {
    case 0:
        v = peekResidentArena(0);
        prepareCreditsStreamBuffer(ovl3Display->streamId, ovl3Display->f5C, v, 0xD740,
                      ovl3Display->s[0], ovl3Display->s[1], ovl3Display->s[2],
                      ovl3Display->s[3], ovl3Display->s[4], ovl3Display->s[5],
                      ovl3Display->s[6], ovl3Display->s[7]);
        queueCreditsPlayback();
        ovl3Display->state = 1;
        break;
    case 1:
        if (gameDisplayState->displayBufferIndex == 0) {
            gameDisplayState->displayBufferIndex = 0;
            if (pollCreditsStream(1)) {
                ovl3Display->state = 2;
            } else if (movieStreamState->stopRequested == 1) {
                ovl3Display->state = 3;
            }
        }
        movieStreamState->pictureTicks = movieStreamState->pictureTicks + 1;
        break;
    case 2:
        if (gameDisplayState->input.pressed & 0x40)
            movieStreamState->stopRequested = 1;
        if (drawMovieFrame(0))
            ovl3Display->state = 3;
        break;
    case 3:
        requestCreditsStreamReset();
        isCreditsUploadBankZero();
        ovl3FirstClear.x = 0;
        ovl3FirstClear.w = 0x140;
        ovl3FirstClear.y = 0;
        ovl3FirstClear.h = 0xF0;
        ClearImage(&ovl3FirstClear, 0, 0, 0);
        if (gameDisplayState->displayBufferIndex != 0)
            return 0;
        ovl3Display->state = 4;
        break;
    case 4:
        isCreditsUploadBankZero();
        ovl3SecondClear.x = 0;
        ovl3SecondClear.w = 0x140;
        ovl3SecondClear.y = 0;
        ovl3SecondClear.h = 0xF0;
        ClearImage(&ovl3SecondClear, 0, 0, 0);
        ovl3Display->state = 5;
        break;
    case 5:
        gameDisplayState->flags &= 0xEFFFFFFF;
        displayControl->displayMode = 0;
        displayControl->vsyncMode = 2;
        displayControl->requestFlags |= 5;
        return 1;
    }
    return 0;
}

int prepareCreditsStreamBuffer(int a0, int a1, int a2, unsigned int a3, short q0, short q1, short q2, short q3, short q4, short q5, short q6, short q7)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fc;
        short s[8];
    } l;
    int n;

    movieStreamState = (void *)a2;
    a2 += sizeof(*movieStreamState);
    n = (a3 + 3) / 4 * 4;
    l.fc = a2;
    a2 += n;
    l.f4 = a0;
    l.f8 = n;
    l.f0 = a1;
    l.s[0] = q0;
    l.s[1] = q1;
    l.s[2] = q2;
    l.s[3] = q3;
    l.s[4] = q4;
    l.s[5] = q5;
    l.s[6] = q6;
    l.s[7] = q7;
    initCreditsStreamState(&l);
    requestStreamReset(0, 0);
    return a2;
}

void initCreditsStreamState(void *arg)
{
    int *a = arg;
    struct MovieStreamState *p;
    int i, j, k;

    p = movieStreamState;
    p->streamId = a[1];
    p->ringBytes = a[2];
    p->ringAddress = a[3];
    p->streamMode = *(unsigned char *)a;
    movieStreamState->writeBank = 0;
    movieStreamState->displayBank = 0;
    movieStreamState->stopRequested = 0;
    movieStreamState->effectKind = 0;
    movieStreamState->effectTicks = 0;
    movieStreamState->pictureTicks = 0;
    movieStreamState->entriesActive = 0;
    movieStreamState->pendingTransition = 0;
    movieStreamState->entryIndex = 0;
    movieStreamState->pictureIndex = 0;
    movieStreamState->entryIndex = 0;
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

void queueCreditsPlayback(void) {
    struct MovieStreamState *s = movieStreamState;

    enqueueStreamPlayback(
        s->streamId,
        s->ringAddress,
        s->ringBytes,
        0x2000,
        markCreditsStreamComplete);
}

void markCreditsStreamComplete(s32 unused)
{
    movieStreamState->stopRequested = 1;
}

int requestCreditsStreamReset(void)
{
    requestStreamReset(0, 0);
    return 1;
}

int isCreditsUploadBankZero(void) {
    return movieStreamState->writeBank == 0;
}

extern int consumeCreditsChunk(struct MovieStreamState *);

/* Try the stream step once, or up to 121 frames; flag a timeout in stopRequested. */
int pollCreditsStream(int once)
{
    volatile int tries;

    if (once != 0) {
        if (consumeCreditsChunk(movieStreamState) == 0)
            return 0;
    } else {
        tries = 0x78;
        while (1) {
            if (consumeCreditsChunk(movieStreamState) != 0)
                break;
            pumpStreamQueue();
            VSync(0);
            tries--;
            if (tries < 0) {
                movieStreamState->stopRequested = 1;
                break;
            }
        }
    }
    return 1;
}

extern RECT ovl3PageRects[10];
extern u_long *ovl3PageSources[10];

int consumeCreditsChunk(struct MovieStreamState *s)
{
    u_int *data;
    StreamSectorHeader *chunk;
    u8 lo;
    u8 hi;
    s32 n;
    u8 page;
    u8 mode;
    s32 i, j, k;
    s32 x, y;

    if (acquireStreamChunk(&data, &chunk) != 0) {
        return 0;
    }
    if (chunk->chunkKey == 0) {
        s->stopRequested = 1;
    }
    lo = chunk->pictureStateAndType & 0xF;
    hi = chunk->pictureStateAndType >> 4;
    n = chunk->tileClutAndEndOffset & 0xF;
    page = chunk->imageBlockIndex;
    mode = chunk->frameMode;
    if (page == 0) {
        s16 *p;

        p = (s16 *)data;
        p += 10;
        for (i = 0; i < 0x100; i++, p++) {
            if (*p != 0) {
                *p |= 0x8000;
            }
        }
    } else {
        for (j = 0; j < 0x1426; j++) {
            s16 skip = j / 573;

            data[j] = data[j + skip];
        }
    }
    if (page == n + 7) {
        s->writeBank = s->writeBank == 0;
        if (mode == 1) {
            s->writeBank = 0;
        }
        for (k = 0; k < 5; k++) {
            s->entries[s->writeBank][k].kind = 0;
            s->entries[s->writeBank][k].startTick = -1;
            s->entries[s->writeBank][k].endTick = -1;
            for (j = 0; j < 4; j++) {
                s->entries[s->writeBank][k].params[j] = 0;
            }
        }
    }
    switch (page) {
    case 17:
        s->tileClutFlags[s->writeBank][0] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 16:
        s->tileClutFlags[s->writeBank][1] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 15:
        s->tileClutFlags[s->writeBank][2] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 14:
        s->tileClutFlags[s->writeBank][3] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 13:
        s->tileClutFlags[s->writeBank][4] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 12:
        s->tileClutFlags[s->writeBank][5] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 11:
        s->tileClutFlags[s->writeBank][6] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 10:
        s->tileClutFlags[s->writeBank][7] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 9:
        s->tileClutFlags[s->writeBank][8] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 8:
        s->tileClutFlags[s->writeBank][9] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 7:
        s->tileClutFlags[s->writeBank][10] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 6:
        s->tileClutFlags[s->writeBank][11] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 5:
        s->tileClutFlags[s->writeBank][12] = chunk->tileClutAndEndOffset >> 4;
        s->tileClutFlags[s->writeBank][16] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 4:
        s->tileClutFlags[s->writeBank][13] = chunk->tileClutAndEndOffset >> 4;
        s->tileClutFlags[s->writeBank][17] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 3:
        s->tileClutFlags[s->writeBank][14] = chunk->tileClutAndEndOffset >> 4;
        s->tileClutFlags[s->writeBank][18] = chunk->tileClutAndEndOffset >> 4;
        break;
    case 2:
        s->tileClutFlags[s->writeBank][15] = chunk->tileClutAndEndOffset >> 4;
        s->tileClutFlags[s->writeBank][19] = chunk->tileClutAndEndOffset >> 4;
        break;
    }
    if ((chunk->entrySlotAndCommand & 0xF) == 1) {
        s32 slot = chunk->entrySlotAndCommand >> 4;

        s->entries[s->writeBank][slot].kind = chunk->entryKindFlags & 0xF;
        s->entries[s->writeBank][slot].startTick = chunk->entryStartTick;
        s->entries[s->writeBank][slot].endTick = chunk->entryEndTick;
        for (k = 0; k < 4; k++) {
            s->entries[s->writeBank][slot].params[k] = chunk->entryParams[k];
        }
    }
    if (lo == 0) {
        if (page != 0) {
            s32 col;

            if (s->writeBank == 0) {
                x = 0x140;
                y = 0;
            } else {
                x = 0x200;
                y = 0;
            }
            col = page - 1;
            ovl3PageRects[page].x = x - (col % 4 - 3) * 40;
            ovl3PageRects[page].y = y - (col / 4 - 1) * CREDITS_PAGE_STRIDE;
            ovl3PageRects[page].w = 40;
            ovl3PageRects[page].h = CREDITS_PAGE_HEIGHT;
        } else {
            ovl3PageRects[0].x = CREDITS_CLUT_X;
            ovl3PageRects[0].w = 0x100;
            ovl3PageRects[0].h = 1;
            if (s->writeBank == 0) {
                ovl3PageRects[0].y = CREDITS_CLUT_Y;
            } else {
                ovl3PageRects[0].y = CREDITS_CLUT_Y + 1;
            }
        }
        ovl3PageSources[page] = (u_long *)(data + 5);
        LoadImage(&ovl3PageRects[page], (u_long *)(data + 5));
    }
    if (hi == 1) {
        if (mode != 1) {
            s->pendingTransition = 1;
        } else {
            s->pendingTransition = 2;
        }
    }
#ifdef REGION_USA
    DrawSync(0);
#endif
    releaseStreamChunk(chunk);
    return 1;
}

extern u_long *drawCreditsMarkerTrail(St_8011B328 *, u_long *, u_long *);
extern u_long *drawScrollingPictures(Ovl3Records *, u_long *, u_long *);

#ifdef REGION_INTERNATIONAL
INCLUDE_RODATA(OVL3_ASM "/credits_playback", creditsCaptions);
INCLUDE_RODATA(OVL3_ASM "/credits_playback", creditsEndFirst);
INCLUDE_RODATA(OVL3_ASM "/credits_playback", creditsEndSecond);
INCLUDE_RODATA(OVL3_ASM "/credits_playback", creditsOpening);

#include "../international/ovl3/credits_frame.inc"
#else
#define MOVIE_GREY(g) (0x66000000 | ((g) << 16) | ((g) << 8) | (g))

/* Insert the sprite first so the page command runs before it. Leave p
 * on the two-word page command. Each pair of shorts packs into one word. */
#define LINK_MOVIE_SPRITE(p, sprite, x, y, width, h, u, v, clut, mode) \
    *(u_long *)&(sprite)->x0 = ((u32)(y) << 16) | (x); \
    *(u_long *)&(sprite)->u0 = ((u32)(clut) << 16) | ((v) << 8) | (u); \
    *(u_long *)&(sprite)->w = ((u32)(h) << 16) | (width); \
    (sprite)->tag = *ovl3Display->curOt | 0x04000000; \
    *ovl3Display->curOt = (u_long)(sprite) << 8 >> 8; \
    (p) += 5; \
    setlen(p, 1); \
    (p)[1] = (mode); \
    addPrim(ovl3Display->curOt, p)

/* Pictures 336 and 337 share a palette and fade together. */
#define DRAW_MOVIE_PICTURE(index, color) \
    sprite = (SPRT *)p; \
    x = ovl3Display->records.x[index]; \
    y = ovl3Display->records.y[index]; \
    w = ovl3Display->records.w[index]; \
    h = ovl3Display->records.h[index]; \
    clut = getClut(320, 480); \
    u = ovl3Display->records.u[index]; \
    v = ovl3Display->records.v[index]; \
    tpage = ovl3Display->records.tpage[index]; \
    p[1] = (color); \
    LINK_MOVIE_SPRITE(p, sprite, x, y, w, h, u, v, clut, 0xE1000200 | (tpage & 0x9FF)); \
    p += 2

int drawMovieFrame(int unused)
{
    u_long *base;
    MovieStreamState *stream;

    if (movieStreamState->pendingTransition != 0) {
        if (movieStreamState->pendingTransition == 1) {
            movieStreamState->displayBank ^= 1;
            movieStreamState->pictureIndex++;
        } else {
            movieStreamState->displayBank = 0;
            movieStreamState->pictureIndex = 0;
            movieStreamState->entriesActive = 1;
            ovl3Display->start = gameDisplayState->presentationCount;
        }
        stream = movieStreamState;
        stream->pendingTransition = 0;
        stream->pictureTicks = 0;
        movieStreamState->entryIndex = 0;
        movieStreamState->effectKind = 0;
    }
    if (movieStreamState->entriesActive == 1) {
        int start, now;

        ovl3Display->marker.elapsed = gameDisplayState->presentationCount - ovl3Display->start;
        now = gameDisplayState->presentationCount;
        start = ovl3Display->start;
        ovl3Display->records.elapsed = now - start;
        ovl3Display->cursor = drawCreditsStreamEntry(movieStreamState, ovl3Display->cursor, ovl3Display->curOt, start);
        base = drawCreditsMarkerTrail(&ovl3Display->marker, ovl3Display->curOt, ovl3Display->cursor);
        ovl3Display->cursor = base;
        if (ovl3Display->records.y[336] >= 0xBE) {
            ovl3Display->cursor = drawScrollingPictures(&ovl3Display->records, ovl3Display->curOt, base);
        } else if (movieStreamState->pictureIndex < 0x17) {
            u_long *p;
            short x, y, w, h;
            u8 u, v;
            u16 clut, tpage;
            SPRT *sprite;

            p = base;
            DRAW_MOVIE_PICTURE(336, 0x66808080);
            DRAW_MOVIE_PICTURE(337, 0x66808080);
            ovl3Display->cursor = p;
        } else if (movieStreamState->pictureTicks < 0x80) {
            u_long *p;
            u8 g;
            short x, y, w, h;
            u8 u, v;
            u16 clut, tpage;
            SPRT *sprite;

            g = 0x80 - movieStreamState->pictureTicks;
            p = base;
            DRAW_MOVIE_PICTURE(336, MOVIE_GREY(g));
            DRAW_MOVIE_PICTURE(337, MOVIE_GREY(g));
            ovl3Display->cursor = p;
        } else {
            u_long *p;
            u8 g;
            short x, y, w, h;
            u8 u, v;
            u16 clut, tpage;
            SPRT *sprite;

            clut = getClut(320, 480);
            p = base;
            if ((u32)(movieStreamState->pictureTicks - 200) < 0x40) {
                g = (movieStreamState->pictureTicks - 200) * 2;
            } else if ((u32)(movieStreamState->pictureTicks - 0x108) < 0x2C8) {
                g = 0x80;
            } else if ((u32)(movieStreamState->pictureTicks - 0x3D0) < 0x40) {
                g = 0x80 - (movieStreamState->pictureTicks - 0x3D0) * 2;
            } else {
                g = 0;
            }
            sprite = (SPRT *)p;
            x = ovl3Display->records.x[338];
            y = 400;
            w = ovl3Display->records.w[338];
            h = ovl3Display->records.h[338];
            u = ovl3Display->records.u[338];
            v = ovl3Display->records.v[338];
            tpage = ovl3Display->records.tpage[338];
            p[1] = MOVIE_GREY(g);
            LINK_MOVIE_SPRITE(p, sprite, x, y, w, h, u, v, clut, 0xE1000200 | (tpage & 0x9FF));
            p += 2;
            ovl3Display->cursor = p;
        }
        if (movieStreamState->pictureIndex == 0) {
            u_long *p = ovl3Display->cursor;

            if (movieStreamState->pictureTicks < 0x80) {
                u8 g = 0x80 - movieStreamState->pictureTicks;
                SPRT *sprite = (SPRT *)p;

                p[1] = MOVIE_GREY(g);
                LINK_MOVIE_SPRITE(p, sprite, 32, 200, 256, 20, 0, 20, getClut(320, 480), 0xE100002F);
                ovl3Display->cursor = p + 2;
            }
        }
    } else {
        u_long *p;
        u8 g;
        u16 clut;
        SPRT *sprite;

        clut = getClut(320, 480);
        p = ovl3Display->cursor;
        if ((u32)(movieStreamState->pictureTicks - 0xB4) < 0x80) {
            g = movieStreamState->pictureTicks - 0xB4;
            p[1] = MOVIE_GREY(g);
        } else if (movieStreamState->pictureTicks >= 0x134) {
            p[1] = 0x66808080;
        } else {
            p[1] = 0x66000000;
        }
        sprite = (SPRT *)p;
        LINK_MOVIE_SPRITE(p, sprite, 32, 200, 256, 20, 0, 20, clut, 0xE100002F);
        ovl3Display->cursor = p + 2;
    }
    consumeCreditsChunk(movieStreamState);
    movieStreamState->pictureTicks++;
    return movieStreamState->stopRequested == 1;
}

#undef DRAW_MOVIE_PICTURE
#undef LINK_MOVIE_SPRITE
#undef MOVIE_GREY
#endif

/* The caller also passes the sequence start frame. States outside 0..5
 * leave the incoming packet cursor unchanged. */
u_long *drawCreditsStreamEntry(struct MovieStreamState *s, u_long *cursor, u_long *ot, int start)
{
    if (s->pictureTicks == s->entries[s->displayBank][s->entryIndex].endTick + s->entries[s->displayBank][s->entryIndex].params[3]) {
        s->effectKind = 0;
        s->effectTicks = 0;
        s->entryIndex = s->entryIndex + 1;
    }
    if (s->pictureTicks == s->entries[s->displayBank][s->entryIndex].startTick) {
        s->effectKind = s->entries[s->displayBank][s->entryIndex].kind;
        s->effectTicks = 0;
    }
    switch (s->effectKind) {
    case 0:
        cursor = drawCreditsPictureTiles(s, cursor, ot);
        break;
    case 1:
        /* Keep this case separate for the original switch layout. */
        cursor = drawCreditsPictureTiles(s, cursor, ot);
        s->effectTicks = s->effectTicks + 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        cursor = drawCreditsPictureTiles(s, cursor, ot);
        s->effectTicks = s->effectTicks + 1;
        break;
    }
    return cursor;
}

/* Queue the four 0x18-byte texture-page + sprite packets of the picture,
 * faded by the sequence state, and return the advanced cursor. */
u_long *drawCreditsPictureTiles(struct MovieStreamState *s, u_long *cursor, u_long *ot)
{
    short level;
    short x, y, w, h;
    u8 u, v;
    u16 tpage, clut;
    int color;
    int i;
    int span;

    if (s->effectKind == 4) {
        span = s->entries[s->displayBank][s->entryIndex].endTick - s->entries[s->displayBank][s->entryIndex].startTick;
        level = -(s->effectTicks << 7) / span + 0x80;
        if (level > 0x80)
            level = 0x80;
        if (level < 0)
            level = 0;
    } else if (s->effectKind == 5) {
        span = s->entries[s->displayBank][s->entryIndex].endTick - s->entries[s->displayBank][s->entryIndex].startTick;
        level = (s->effectTicks << 7) / span;
        if (level > 0x80)
            level = 0x80;
        if (level < 0)
            level = 0;
    } else {
        level = 0x80;
    }
    color = (level << 16) | (level << 8) | level;
#ifdef REGION_INTERNATIONAL
#define TOP_HEIGHT CREDITS_PAGE_HEIGHT
#define BOTTOM_HEIGHT CREDITS_PAGE_HEIGHT
#else
#define TOP_HEIGHT 256
#define BOTTOM_HEIGHT 224
#endif
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            w = 0x100;
            h = TOP_HEIGHT;
            x = 0;
            y = 0;
            u = 0;
            v = 0;
            if (s->displayBank == 0) {
                tpage = 0x85;
                clut = CREDITS_BANK0;
            } else {
                tpage = 0x88;
                clut = CREDITS_BANK1;
            }
            break;
        case 1:
            w = 0x40;
            h = TOP_HEIGHT;
            x = 0x100;
            y = 0;
            u = 0;
            v = 0;
            if (s->displayBank == 0) {
                tpage = 0x87;
                clut = CREDITS_BANK0;
            } else {
                tpage = 0x8A;
                clut = CREDITS_BANK1;
            }
            break;
        case 2:
            w = 0x100;
            h = BOTTOM_HEIGHT;
            x = 0;
            y = TOP_HEIGHT;
            u = 0;
            v = 0;
            if (s->displayBank == 0) {
                tpage = 0x95;
                clut = CREDITS_BANK0;
            } else {
                tpage = 0x98;
                clut = CREDITS_BANK1;
            }
            break;
        case 3:
            w = 0x40;
            h = BOTTOM_HEIGHT;
            x = 0x100;
            y = TOP_HEIGHT;
            u = 0;
            v = 0;
            if (s->displayBank == 0) {
                tpage = 0x97;
                clut = CREDITS_BANK0;
            } else {
                tpage = 0x9A;
                clut = CREDITS_BANK1;
            }
            break;
#ifdef REGION_INTERNATIONAL
        default:
            w = 0;
            h = 0;
            x = -1024;
            y = -1024;
            u = 0;
            v = 0;
            clut = 0;
            tpage = 0;
            break;
#endif
        }
        cursor[1] = tpage;
        cursor[3] = (y << 16) | x;
        cursor[4] = (clut << 16) | (v << 8) | u;
        cursor[5] = (h << 16) | w;
        cursor[2] = color;
        ((u8 *)cursor)[11] = 0x64;
        ((u8 *)cursor)[7] = 0xE1;
        ((u8 *)cursor)[6] = 0;
        if (s->pictureIndex == CREDITS_LAST_FRAME) {
            *cursor = ot[2] | 0x05000000;
            ot[2] = (u_long)cursor << 8 >> 8;
        } else {
            *cursor = ot[4] | 0x05000000;
            ot[4] = (u_long)cursor << 8 >> 8;
        }
        cursor += 6;
    }
    return cursor;
}

#undef TOP_HEIGHT
#undef BOTTOM_HEIGHT

#define MARKER_BRIGHT 0x40
#define MARKER_DIM 3
#define MARKER_RGB(r, g, b) (((b) << 16) | ((g) << 8) | (r))
#define MARKER_X(x) ((x) + m->width / 2)
#define MARKER_Y(y) ((y) + m->height / 2)

/* Each coordinate occupies one half of the packet word. */
#define MARKER_VERTEX(dst, px, py) { \
    u16 x = (px); \
    u16 y = (py); \
    (dst) = ((u32)y << 16) | x; \
}
#define TRAIL_CENTER(dst, n) \
    MARKER_VERTEX(dst, MARKER_X(m->trailX[n]), MARKER_Y(m->trailY[n]))
#define TRAIL_RIGHT(dst, n) \
    MARKER_VERTEX(dst, m->halfWidth[n] + MARKER_X(m->trailX[n]), \
                  MARKER_Y(m->trailY[n]) - m->halfWidth[n])
#define TRAIL_LEFT(dst, n) \
    MARKER_VERTEX(dst, MARKER_X(m->trailX[n]) - m->halfWidth[n], \
                  m->halfWidth[n] + MARKER_Y(m->trailY[n]))

static inline u8 clampTrailBrightness(s16 value)
{
    if (value < MARKER_DIM)
        return MARKER_DIM;
    return value;
}

/* Move the credits marker, update its trail and return the next packet. */
u_long *drawCreditsMarkerTrail(St_8011B328 *m, u_long *ot, u_long *p)
{
    int times[1][2] = { { 0x30FC, 0x3AC0 } };
    short xs[1][2] = { { 0x136, -0x20 } };
    short ys[1][2] = { { 0xB4, 0x50 } };
    const int minHalfWidth = 1;
    const int maxHalfWidth = 3;
    u_long *q;
    u8 bright = MARKER_BRIGHT;
    u8 dim = MARKER_DIM;
    s16 dt, dx, dy, e;
    int ox, oy;
    int i, j;

    if (m->elapsed >= times[m->leg][0] && m->elapsed < times[m->leg][1]) {
        dt = times[m->leg][1] - times[m->leg][0];
        dx = xs[m->leg][1] - xs[m->leg][0];
        dy = ys[m->leg][1] - ys[m->leg][0];
        e = m->elapsed - times[m->leg][0];
        if (e == 0x41A) {
            m->fading = 1;
            m->fadeStart = m->elapsed;
        }
        ox = dx * e / dt;
        oy = dy * e / dt;
        m->x = xs[m->leg][0] + ox;
        m->y = ys[m->leg][0] + oy;

        /* Copy the TILE color and code. Retail leaves the tag untouched. */
        memcpy(&p[1], &m->tileColor, sizeof(m->tileColor));
        p[2] = ((u32)m->y << 16) | (u16)m->x;
        p[3] = ((u32)m->height << 16) | m->width;
        p += 4;

        if ((s16)(e % 100) == 0 && e != 0) {
            m->lastPoint++;
            m->trailX[m->lastPoint] = m->x;
            m->trailY[m->lastPoint] = m->y;
            m->brightness[m->lastPoint] = bright;
            m->halfWidth[m->lastPoint] = minHalfWidth;
        }
    }
    q = p;

    if (m->elapsed == times[m->leg][0]) {
        m->lastPoint = 0;
        m->litPoints = 1;
        m->fading = 0;
        m->fadeStart = 0;
        m->trailX[m->lastPoint] = xs[m->leg][0];
        m->trailY[m->lastPoint] = ys[m->leg][0];
        m->brightness[m->lastPoint] = MARKER_BRIGHT;
        m->halfWidth[m->lastPoint] = minHalfWidth;
    }
    if (m->elapsed == times[m->leg][1]) {
        m->leg++;
        if (m->fading == 0) {
            m->fading = 1;
            m->fadeStart = m->elapsed;
        }
        m->lastPoint++;
        m->trailX[m->lastPoint] = m->x;
        m->trailY[m->lastPoint] = m->y;
        m->brightness[m->lastPoint] = MARKER_BRIGHT;
        m->halfWidth[m->lastPoint] = minHalfWidth;
    }

    if (m->fading == 1) {
        int t = m->elapsed - m->fadeStart;
        int k;

        for (k = 0; k < m->litPoints; k++) {
            int age = t - k * 100;
            int fade = MARKER_BRIGHT - MARKER_DIM;
            s16 level = MARKER_BRIGHT - age * fade / 200;
            int grow = maxHalfWidth - minHalfWidth;

            m->brightness[k] = clampTrailBrightness(level);
            if (age >= 100) {
                s16 halfWidth = (age - 100) * grow / 100 + minHalfWidth;

                if (halfWidth > maxHalfWidth) {
                    halfWidth = maxHalfWidth;
                }
                m->halfWidth[k] = halfWidth;
            }
        }
        if (t % 100 == 0 && t != 0) {
            if (m->litPoints <= m->lastPoint) {
                m->litPoints++;
            }
        }
    }

    /* Retail rereads leg after advancing it. At the end tick this can read
     * past the sole time pair into the packed X values and a stack gap. */
    if (times[m->leg][0] <= m->elapsed && m->elapsed <= times[m->leg][1]) {
        for (i = 0; i < 2; i++) {
            u_long color;
            u8 c;

            color = MARKER_RGB(MARKER_BRIGHT, bright, bright) | 0x3A000000;
            q[1] = color;
            c = m->brightness[m->lastPoint];
            color = MARKER_RGB(c, c, c);
            q[3] = color;
            color = MARKER_RGB(MARKER_DIM, dim, dim);
            q[5] = color;
            q[7] = color;
            MARKER_VERTEX(q[2], MARKER_X(m->x), MARKER_Y(m->y));
            TRAIL_CENTER(q[4], m->lastPoint);
            switch (i) {
            case 0:
                MARKER_VERTEX(q[6], MARKER_X(m->x) + minHalfWidth, MARKER_Y(m->y) - minHalfWidth);
                TRAIL_RIGHT(q[8], m->lastPoint);
                break;
            case 1:
                MARKER_VERTEX(q[6], MARKER_X(m->x) - minHalfWidth, MARKER_Y(m->y) + minHalfWidth);
                TRAIL_LEFT(q[8], m->lastPoint);
                break;
            }
            *q = ot[3] | 0x08000000;
            ot[3] = (u_long)q << 8 >> 8;
            q += 9;
        }
    }

    /* Two shaded quads per recorded segment, one on each side. */
    for (i = 0; i < m->lastPoint; i++) {
        for (j = 0; j < 2; j++) {
            u_long color;
            u8 c;

            c = m->brightness[i + 1];
            color = MARKER_RGB(c, c, c);
            q[1] = color | 0x3A000000;
            c = m->brightness[i];
            color = MARKER_RGB(c, c, c);
            q[3] = color;
            color = MARKER_RGB(MARKER_DIM, dim, dim);
            q[5] = color;
            q[7] = color;
            TRAIL_CENTER(q[2], i + 1);
            TRAIL_CENTER(q[4], i);
            switch (j) {
            case 0:
                TRAIL_RIGHT(q[6], i + 1);
                TRAIL_RIGHT(q[8], i);
                break;
            case 1:
                TRAIL_LEFT(q[6], i + 1);
                TRAIL_LEFT(q[8], i);
                break;
            }
            *q = ot[3] | 0x08000000;
            ot[3] = (u_long)q << 8 >> 8;
            q += 9;
        }
    }

    if (m->lastPoint < m->fading) {
        m->fading = 0;
        m->fadeStart = 0;
    }

    p = q;
    setlen(p, 1);
    p[1] = 0xE1000020;
    addPrim(&ot[3], p);
    return p + 2;
}

#undef TRAIL_LEFT
#undef TRAIL_RIGHT
#undef TRAIL_CENTER
#undef MARKER_VERTEX
#undef MARKER_Y
#undef MARKER_X
#undef MARKER_RGB
#undef MARKER_DIM
#undef MARKER_BRIGHT

extern int ovl3ScrollStep;

#ifdef REGION_INTERNATIONAL
#include "../international/ovl3/credits_scroll.inc"
#else
u_long *drawScrollingPictures(Ovl3Records *p, u_long *ot, u_long *prim)
{
    int i;
    u_long *tail;
    u8 step;
    u_long *q;
    short x, y, w, h;
    u8 u, v;
    u16 tpage, clut;

    ovl3ScrollStep = 0x202;
    step = *(u8 *)&ovl3ScrollStep;
    q = prim;
    for (i = p->firstPicture; i < 0x152; i++) {
        int period = 2; /* FAKE(var): a literal folds the signed remainder into a bit test */

        if (p->elapsed % period == 0)
            p->y[i] -= step;
    }
    for (i = p->firstPicture; i < 0x152; i++) {
        if (p->y[i] >= 0x1F5)
            break;
        p->lastPicture = i;
    }
    for (i = 0; i < p->lastPicture; i++) {
        if (p->y[i] >= -0x31)
            break;
        p->firstPicture = i + 1;
    }
    /* Even an empty range emits the final texture page command. */
    i = p->firstPicture;
    if (i > p->lastPicture) {
        tail = q;
    } else {
        do {
            x = p->x[i];
            y = p->y[i];
            w = p->w[i];
            h = p->h[i];
            tpage = p->tpage[i];
            u = p->u[i];
            v = p->v[i];
            clut = p->clut;
            q[1] = 0x66808080;
            q[2] = ((u32)y << 16) | x;
            q[3] = ((u32)clut << 16) | (v << 8) | u;
            q[4] = ((u32)h << 16) | w;
            *q = *ot | 0x04000000;
            *ot = (u_long)q << 8 >> 8;
            q += 5;
            setlen(q, 1);
            q[1] = (tpage & 0x9FF) | 0xE1000200;
            addPrim(ot, q);
            q += 2;
        } while (++i <= p->lastPicture);
        tail = q;
    }
    setlen(tail, 1);
    tail[1] = 0xE1000220;
    addPrim(ot, tail);
    return tail + 2;
}

#endif

extern int restoreCreditsVram(void);

int tickCreditsScene(void)
{
    int frame = gameDisplayState->displayBufferIndex;

    ovl3Display->curOt = ovl3Display->ot[frame];
    ovl3Display->cursor = ovl3Display->packets[frame];
    ClearOTagR(ovl3Display->curOt, 6);
    if (stepCreditsPlayback() != 0) {
        restoreCreditsVram();
        return gameDisplayState->returnSceneIndex | 0x60000000;
    } else {
        DrawOTag(ovl3Display->curOt + 5);
        return 0;
    }
}

static RECT uploadLeft = {320, 0, 160, 512};
static RECT uploadRight = {480, 256, 96, 256};

int restoreCreditsVram(void)
{
    requestStreamReset(0, 0);
    LoadImage(&uploadLeft, ovl3Display->leftVramBackup);
    LoadImage(&uploadRight, ovl3Display->rightVramBackup);
    return 1;
}
