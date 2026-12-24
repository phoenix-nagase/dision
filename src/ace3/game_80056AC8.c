#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

Unk800BCD8C *D_800BCD8C;
Unk800BD048 *D_800BD048;
MovieRequest *D_800BD044;
extern RECT movieBackupRect[];
Unk800BCE48 *D_800BCE48;
RECT D_800BD038;
extern s32 streamSectorPending;
static s32 D_800BD040;
MenuStreamRecord *D_800BCD94;
s32 D_800BCD90;

s32 getMovieDisplayRect(RECT *arg0)
{
    Unk800BD048 *p = D_800BD048;
    s32 i = p->f2 == 0;
    arg0->x = p->f18[i].x;
    arg0->y = p->f18[i].y;
    arg0->w = p->f18[0].w;
    arg0->h = p->f18[0].h;
    return 1;
}

s32 getMovieDisplayPage(void)
{
    return D_800BD048->f2 == 0;
}

void resetMovieDecoder(void)
{
    DecDCTReset(0);
    DecDCTvlcSize2(0);
    DecDCToutCallback(uploadMovieSlice);
    DecDCTvlcBuild(D_800BD048->f30);
    D_800BD048->f4 = 0;
    D_800BD048->f3 = 1;
}

void configureMovieBuffers(Unk80056B88 *arg0)
{
    D_800BD048->f11038 = arg0->f4;
    D_800BD048->f1103C = arg0->f8;
    D_800BD048->f11040 = arg0->fC;
    D_800BD048->f8[0] = arg0->f10[0];
    D_800BD048->f8[1] = arg0->f10[1];
    D_800BD048->f10[0] = arg0->f18[0];
    D_800BD048->f10[1] = arg0->f18[1];
    D_800BD048->f5 = arg0->f0;
    D_800BD048->f18[0].x = arg0->f20;
    D_800BD048->f18[0].y = arg0->f22;
    D_800BD048->f18[1].x = arg0->f24;
    D_800BD048->f18[1].y = arg0->f26;
    D_800BD048->f18[0].w = 0;
    D_800BD048->f18[0].h = 0;
    D_800BD048->f18[1].w = 0;
    D_800BD048->f18[1].h = 0;
    D_800BD048->f28[0] = arg0->f20;
    D_800BD048->f28[1] = arg0->f22;
    if (arg0->f0 != 0) {
        D_800BD048->f28[2] = 0x18;
    } else {
        D_800BD048->f28[2] = 0x10;
    }
    D_800BD048->f28[3] = 0;
    D_800BD048->f0 = D_800BD048->f1 = 0;
    D_800BD048->f11032 = 0;
    D_800BD048->f11030 = 0;
    D_800BD048->f11036 = 0;
    D_800BD048->f2 = 0;
    D_800BD048->f3 = 0;
}

void markMovieStreamEnded(s32 result)
{
    D_800BD048->f4 = 1;
}

u8 *initMovieDecoderArena(s32 arg0, s32 arg1, u8 *arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)
{
    Unk80056B88 a;
    D_800BD048 = (Unk800BD048 *)arg2;
    arg2 += sizeof(Unk800BD048);
    arg3 = (arg3 + 3) >> 2;
    arg4 = (arg4 + 3) >> 2;
    arg5 = (arg5 + 3) >> 2;
    a.fC = (s32)arg2;
    arg2 += arg3 * 4;
    a.f4 = arg0;
    a.f8 = arg3 * 4;
    a.f10[0] = (u_int *)arg2;
    a.f0 = arg1;
    arg2 += arg4 * 4;
    a.f10[1] = (u_int *)arg2;
    arg2 += arg4 * 4;
    a.f18[0] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.f18[1] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.f20 = arg6;
    a.f22 = arg7;
    a.f24 = arg8;
    a.f26 = arg9;
    configureMovieBuffers(&a);
    resetMovieDecoder();
    requestStreamReset(0, 0);
    return arg2;
}

void queueMoviePlayback(void)
{
    s32 flags = (D_800BCD8C->f4 != 0) << 14;
    if (D_800BD048->f5 != 0) {
        flags |= 0x800;
    }
    enqueueStreamPlayback(D_800BD048->f11038, D_800BD048->f11040, D_800BD048->f1103C, flags, markMovieStreamEnded);
}

s32 primeMovieFrame(s32 arg0)
{
    volatile s32 n;
    if (arg0 != 0) {
        if (expandMovieFrameVlc(D_800BD048) == 0) {
            return 0;
        }
    } else {
        n = 0x78;
        while (expandMovieFrameVlc(D_800BD048) == 0) {
            pumpStreamQueue();
            VSync(0);
            n--;
            if (n < 0) {
                printf("GMV : timeout VLC\n");
                D_800BD048->f4 = 1;
                break;
            }
        }
    }
    return 1;
}

s32 stopMovieDecoder(void)
{
    requestStreamReset(0, 0);
    DecDCToutCallback(0);
    return 1;
}

s32 decodeMovieFrameAndPrefetch(s32 arg0)
{
    volatile s32 n;
    if (D_800BD048->f4 != 0) {
        return 1;
    }
    D_800BD048->f3 = 0;
    DecDCTin(D_800BD048->f8[D_800BD048->f0], D_800BD048->f5 | 2);
    DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    n = 0x40000;
    while (expandMovieFrameVlc(D_800BD048) == 0) {
        if (D_800BD048->f4 == 1 || --n <= 0) {
            if (n <= 0) {
                printf("GMV : timeout VLC\n");
                D_800BD048->f4 = 1;
            }
            break;
        }
    }
    syncMovieFrameOutput(D_800BD048, arg0);
    return 0;
}

s32 decodeAvailableMovieFrame(s32 arg0)
{
    if (D_800BD048->f4 != 0) {
        return 1;
    }
    if (expandMovieFrameVlc(D_800BD048) == 0) {
        return 0;
    }
    D_800BD048->f3 = 0;
    DecDCTin(D_800BD048->f8[D_800BD048->f0], D_800BD048->f5 | 2);
    DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    syncMovieFrameOutput(D_800BD048, arg0);
    return 0;
}

s32 syncMovieFrameOutput(Unk800BD048 *arg0, s32 arg1)
{
    volatile s32 n;
    volatile s32 done;
    n = 0x40000;
    if (arg1 != 0) {
        return arg0->f3;
    }
    while (arg0->f3 == 0) {
        done = D_800BD048->f4;
        n--;
        if (n <= 0 || done != 0) {
            if (n <= 0) {
                printf("GMV : timeout DCT\n");
            }
            arg0->f2 = arg0->f2 == 0;
            arg0->f3 = 1;
            arg0->f28[0] = arg0->f18[arg0->f2].x;
            arg0->f28[1] = arg0->f18[arg0->f2].y;
        }
    }
    return 1;
}

void uploadMovieSlice(void)
{
    if (D_800BD048->f5 != 0 && streamSectorPending > 0) {
        readStreamSector();
        streamSectorPending = 0;
    }
    LoadImage((RECT *)D_800BD048->f28, (u_long *)D_800BD048->f10[D_800BD048->f1]);
    D_800BD048->f1 ^= 1;
    D_800BD048->f28[0] += D_800BD048->f28[2];
    if ((s16)D_800BD048->f28[0] < D_800BD048->f18[D_800BD048->f2].x + D_800BD048->f18[D_800BD048->f2].w) {
        DecDCTout(D_800BD048->f10[D_800BD048->f1], D_800BD048->f11036);
    } else {
        D_800BD048->f3 = 1;
        D_800BD048->f2 ^= 1;
        D_800BD048->f28[0] = D_800BD048->f18[D_800BD048->f2].x;
        D_800BD048->f28[1] = D_800BD048->f18[D_800BD048->f2].y;
    }
}

s32 expandMovieFrameVlc(Unk800BD048 *arg0)
{
    u_int *data;
    Unk8002B9EC *h;
    s32 hh;
    s32 w;
    if (acquireStreamChunk(&data, &h) != 0) {
        return 0;
    }
    if (h->f6 == 0) {
        arg0->f4 = 1;
    }
    arg0->f11034 = h->f6;
    hh = h->fA;
    if (arg0->f11032 != hh) {
        arg0->f11032 = hh;
        arg0->f11036 = (hh * (s16)arg0->f28[2]) >> 1;
        arg0->f28[3] = hh;
        arg0->f18[1].h = hh;
        arg0->f18[0].h = hh;
    }
    if (arg0->f11030 != h->f8) {
        w = h->f8;
        arg0->f11030 = w;
        if (arg0->f5 != 0) {
            w = (w * 3) >> 1;
        }
        arg0->f18[1].w = w;
        arg0->f18[0].w = w;
    }
    arg0->f0 ^= 1;
    DecDCTvlc2(data, arg0->f8[arg0->f0], arg0->f30);
    releaseStreamChunk(h);
    return 1;
}

void beginStageMovie(void)
{
    DrawSync(0);
    if (gameDisplayState->f3A8 == 7 || gameDisplayState->f3A8 == 0x10 || gameDisplayState->f3A8 == 0xC) {
        requestSceneChange(0x20000, stageScene->sceneArgument);
        return;
    }
    if (gameDisplayState->f39C & gameDisplayState->f3A7) {
        D_800BCD8C->f4 = D_800BCD94[gameDisplayState->f3A8].f2 == 1;
    } else {
        D_800BCD8C->f4 = 0;
    }
    gameDisplayState->f0 |= 0x10000000;
    D_800BCE48->f14 = 0;
    setResidentArenaCursor(stageScene->f2B8);
    D_800BD044 = allocResidentBytes(sizeof(MovieRequest));
    D_800BD044->packets[0] = allocResidentBytes(0x400);
    D_800BD044->packets[1] = allocResidentBytes(0x400);
    D_800BD044->state = 0;
    D_800BD044->pos[0].x = 0;
    D_800BD044->pos[0].y = 0;
    D_800BD044->pos[1].x = 0;
    D_800BD044->pos[1].y = 0x100;
    D_800BD044->width = 0x140;
    D_800BD044->height = 0xF0;
    D_800BD044->offsetX = 0;
    D_800BD044->offsetY = 0x20;
    D_800BD044->f34 = D_800BCD94[gameDisplayState->f3A8].streamId;
    D_800BD044->rgb24 = 0;
    D_800BD044->f3C = 0;
    D_800BD044->timeout = 0x78;
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x140;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    if (D_800BCD8C->f4 != 0) {
        setInputSpriteLayout(7, 0, 0);
    }
    if (gameDisplayState->f3AC != 0) {
        if (gameDisplayState->f3A8 == 0xC || gameDisplayState->f3A8 == 0x1B) {
            requestSceneChange(0x10000, stageScene->sceneArgument);
        } else {
            requestSceneChange(0x8000, stageScene->sceneArgument);
        }
    } else if (gameDisplayState->f3A8 == 0x1D || gameDisplayState->f3A8 == 0x1E) {
        requestSceneChange(0x10000, stageScene->sceneArgument);
    } else {
        requestSceneChange(0x8000, stageScene->sceneArgument);
    }
}

void finishStageMovie(void)
{
    gameDisplayState->f0 &= ~0x10000000;
    D_800BCE48->f14 = 2;
    if (D_800BCD8C->f4 != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    setResidentArenaCursor(stageScene->f2B8);
    func_800323F8(stageScene->f2B8);
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x140;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    dispatchNextMissionScene();
}

/* Show the frame buffer just decoded and aim the drawing at the other one. */
#define MOVIE_FLIP() \
    n = getMovieDisplayPage(); \
    D_800BCE48->f0 |= 0x30; \
    D_800BCD90 = n; \
    SetDefDispEnv(&D_800BCE48->movieDisplay, D_800BD044->pos[n].x, D_800BD044->pos[n].y, D_800BD044->width, D_800BD044->height); \
    D_800BCE48->movieDisplay.isinter = 0; \
    D_800BCE48->movieDisplay.isrgb24 = D_800BD044->rgb24; \
    D_800BCE48->movieDisplay.screen.x = D_800BCE48->screenX; \
    D_800BCE48->movieDisplay.screen.y = D_800BCE48->screenY; \
    n ^= 1; \
    if (D_800BD044->rgb24 != 0) { \
        SetDefDrawEnv(&D_800BCE48->movieDraw, D_800BD044->pos[n].x, D_800BD044->pos[n].y, D_800BD044->width * 3 >> 1, D_800BD044->height); \
    } else { \
        SetDefDrawEnv(&D_800BCE48->movieDraw, D_800BD044->pos[n].x, D_800BD044->pos[n].y, D_800BD044->width, D_800BD044->height); \
    } \
    D_800BCE48->movieDraw.isbg = 1; \
    D_800BCE48->movieDraw.r0 = 0; \
    D_800BCE48->movieDraw.g0 = 0; \
    D_800BCE48->movieDraw.b0 = 0

s32 stepMoviePlayback(void)
{
    s32 n;
    s32 k;

    switch (D_800BD044->state) {
    case 0:
        initMovieDecoderArena(D_800BD044->f34, D_800BD044->rgb24, (u8 *)peekResidentArena(0), 0x12300, 0x1B804,
                      D_800BD044->rgb24 != 0 ? 0x2100 : 0x1600,
                      D_800BD044->pos[0].x + D_800BD044->offsetX, D_800BD044->pos[0].y + D_800BD044->offsetY,
                      D_800BD044->pos[1].x + D_800BD044->offsetX, D_800BD044->pos[1].y + D_800BD044->offsetY);
        queueMoviePlayback();
        D_800BD044->state = 1;
        break;
    case 1:
        if (gameDisplayState->f4 != 0) {
            return 0;
        }
        if (primeMovieFrame(1) != 0) {
            D_800BD044->state = 2;
            MOVIE_FLIP();
        } else {
            if (--D_800BD044->timeout <= 0) {
                printf("GMV : FirstSync timeout\n");
                D_800BD048->f4 = 1;
            }
            if (D_800BD048->f4 == 0) {
                return 0;
            }
            if (D_800BCD8C->f4 != 0) {
                setInputSpriteLayout(0xFF, 0, 0);
            }
            stopMovieDecoder();
            D_800BD044->state = 3;
        }
        break;
    case 2:
        if (gameDisplayState->input.pressed & 0x40) {
            D_800BD048->f4 = 1;
        }
        if (decodeMovieFrameAndPrefetch(0) != 0) {
            stopMovieDecoder();
            k = getMovieDisplayPage();
            D_800BD038.x = D_800BD044->pos[k].x;
            D_800BD038.y = D_800BD044->pos[k].y;
            D_800BD038.h = D_800BD044->height;
            D_800BCD90 = k;
            if (D_800BD044->rgb24 != 0) {
                s32 t = D_800BD044->width;

                t = t * 3 >> 1;
                D_800BD038.w = t;
            } else {
                D_800BD038.w = D_800BD044->width;
            }
            ClearImage(&D_800BD038, 1, 1, 1);
            if (D_800BCD8C->f4 != 0) {
                setInputSpriteLayout(0xFF, 0, 0);
            }
            D_800BD044->state = 3;
        } else {
            MOVIE_FLIP();
        }
        break;
    case 3:
        D_800BD044->state = 4;
        break;
    case 4:
        return 1;
    }
    return 0;
}

#undef MOVIE_FLIP
#undef ENV

void stepStageMovieScene(void)
{
    if (stageScene->sceneState == 0x4000) {
        beginStageMovie();
    } else if (stageScene->sceneState == 0x10000) {
        finishStageMovie();
    } else {
        s32 i = gameDisplayState->f4;
        D_800BD044->activeOt = D_800BD044->ot[i];
        D_800BD044->cursor = D_800BD044->packets[i];
        ClearOTagR(D_800BD044->activeOt, 2);
        if (stepMoviePlayback() != 0) {
            requestSceneChange(0x10000, stageScene->sceneArgument);
        } else {
            if (D_800BCD8C->f4 != 0) {
                D_800BD044->cursor = updateAndDrawInputSprites(D_800BD044->activeOt, D_800BD044->cursor);
            }
            DrawOTag(D_800BD044->activeOt + 1);
        }
    }
}

void markMovieInputReadComplete(s32 result)
{
    D_800BCD8C->f8 = 0;
}

s32 beginMovieInputRead(void)
{
    s32 n;
    D_800BD040 = 0;
    requestStreamReset(0, 0);
    D_800BCE48->f10 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 8;
    if (gameDisplayState->f3A8 == 0) {
        gameDisplayState->f3A4++;
        if ((gameDisplayState->f3A4 & 3) != 1) {
            if ((gameDisplayState->input.held & 0x300) == 0x300) {
                gameDisplayState->f3A5 = 2;
            } else {
                gameDisplayState->f3A5 = 1;
            }
            return 0x60000002;
        }
    }
    D_800BCD8C->f4 = gameDisplayState->f39C & gameDisplayState->f3A7;
    n = D_800BCD94[gameDisplayState->f3A8].f4;
    if (D_800BCD8C->f4 != 0 && n != 0) {
        D_800BCD8C->f0 = allocResidentBytes(streamReadSize(n));
        D_800BCD8C->f8 = 1;
        enqueueStreamRead(n, D_800BCD8C->f0, markMovieInputReadComplete);
    } else {
        D_800BCD8C->f0 = 0;
        D_800BCD8C->f4 = 0;
    }
    return 0x4000000;
}

s32 pollMovieInputUpload(void)
{
    Unk800BCD8C *p = D_800BCD8C;
    s32 **s;
    if (p->f4 == 0 || p->f0 == 0) {
        return 0x4000000;
    }
    if (p->f8 == 0) {
        s = relocateOffsetList(p->f0);
        uploadTimList(relocateOffsetList(*s), **s);
        DrawSync(0);
        return 0x4000000;
    }
    return 0;
}

s32 prepareRgb24Movie(void)
{
    RECT r;
    if (gameDisplayState->f3A8 == 7 || gameDisplayState->f3A8 == 0x10 || gameDisplayState->f3A8 == 0xC) {
        return 0x60000006;
    }
    if (gameDisplayState->f3A8 == 0x1D) {
        return 0x60000008;
    }
    if (gameDisplayState->f3A8 == 0x1E) {
        return 0x60000007;
    }
    if (D_800BD040 == 0) {
        D_800BCE48->f4 = 0;
        D_800BCE48->f14 = 0;
        D_800BCE48->f10 = 0;
        D_800BCE48->f11 = 0;
        D_800BCE48->f12 = 0;
        D_800BCE48->f0 |= 9;
        gameDisplayState->f0 |= 0x10000004;
    }
    D_800BD040++;
    if (D_800BD040 < 3) {
        return 0;
    }
    if (gameDisplayState->f4 == 0) {
        return 0;
    }
    D_800BD044 = allocResidentBytes(sizeof(MovieRequest));
    D_800BD044->packets[0] = allocResidentBytes(0x400);
    D_800BD044->packets[1] = allocResidentBytes(0x400);
    D_800BD044->state = 0;
    D_800BD044->pos[0].x = 0;
    D_800BD044->pos[0].y = 0;
    D_800BD044->pos[1].x = 0;
    D_800BD044->pos[1].y = 0x100;
    D_800BD044->width = 0x140;
    D_800BD044->height = 0xF0;
    D_800BD044->offsetX = 0;
    D_800BD044->offsetY = 0x20;
    D_800BD044->f34 = D_800BCD94[gameDisplayState->f3A8].streamId;
    streamSectorPending = 0;
    D_800BD044->rgb24 = 1;
    D_800BD044->timeout = 0x78;
    r = movieBackupRect[0];
    D_800BD044->f3C = allocResidentBytes(0x26C00);
    StoreImage(&r, D_800BD044->f3C);
    DrawSync(0);
    D_800BD038.x = 0;
    D_800BD038.y = 0;
    D_800BD038.w = 0x1E0;
    D_800BD038.h = 0xF0;
    ClearImage(&D_800BD038, 1, 1, 1);
    D_800BD038.x = 0;
    D_800BD038.y = 0x100;
    ClearImage(&D_800BD038, 1, 1, 1);
    DrawSync(0);
    if (D_800BCD8C->f4 != 0) {
        setInputSpriteLayout(9, 0, 0);
    }
    return 0x4000000;
}

s32 restoreRgb24MovieVram(void)
{
    RECT r;
    requestStreamReset(0, 0);
    DecDCToutCallback(0);
    r = movieBackupRect[0];
    VSync(0);
    LoadImage(&r, D_800BD044->f3C);
    DrawSync(0);
    gameDisplayState->f0 &= ~4;
    return 1;
}
