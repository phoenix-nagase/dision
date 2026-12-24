#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libpress.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/stdio.h"

StreamRequest *streamRequestPtr;
MovieDecoder *movieDecoder;
MovieRequest *movieRequest;
extern RECT movieBackupRect[];
DisplayControl *displayControl;
RECT movieClearRect;
extern s32 streamSectorPending;
static s32 D_800BD040;
MenuStreamRecord *menuStreamTable;
s32 movieUploadPage;

s32 getMovieDisplayRect(RECT *arg0)
{
    MovieDecoder *p = movieDecoder;
    s32 i = p->f2 == 0;
    arg0->x = p->f18[i].x;
    arg0->y = p->f18[i].y;
    arg0->w = p->f18[0].w;
    arg0->h = p->f18[0].h;
    return 1;
}

s32 getMovieDisplayPage(void)
{
    return movieDecoder->f2 == 0;
}

void resetMovieDecoder(void)
{
    DecDCTReset(0);
    DecDCTvlcSize2(0);
    DecDCToutCallback(uploadMovieSlice);
    DecDCTvlcBuild(movieDecoder->f30);
    movieDecoder->f4 = 0;
    movieDecoder->f3 = 1;
}

void configureMovieBuffers(Unk80056B88 *arg0)
{
    movieDecoder->f11038 = arg0->f4;
    movieDecoder->f1103C = arg0->f8;
    movieDecoder->f11040 = arg0->fC;
    movieDecoder->f8[0] = arg0->f10[0];
    movieDecoder->f8[1] = arg0->f10[1];
    movieDecoder->f10[0] = arg0->f18[0];
    movieDecoder->f10[1] = arg0->f18[1];
    movieDecoder->f5 = arg0->f0;
    movieDecoder->f18[0].x = arg0->f20;
    movieDecoder->f18[0].y = arg0->f22;
    movieDecoder->f18[1].x = arg0->f24;
    movieDecoder->f18[1].y = arg0->f26;
    movieDecoder->f18[0].w = 0;
    movieDecoder->f18[0].h = 0;
    movieDecoder->f18[1].w = 0;
    movieDecoder->f18[1].h = 0;
    movieDecoder->f28[0] = arg0->f20;
    movieDecoder->f28[1] = arg0->f22;
    if (arg0->f0 != 0) {
        movieDecoder->f28[2] = 0x18;
    } else {
        movieDecoder->f28[2] = 0x10;
    }
    movieDecoder->f28[3] = 0;
    movieDecoder->f0 = movieDecoder->f1 = 0;
    movieDecoder->f11032 = 0;
    movieDecoder->f11030 = 0;
    movieDecoder->f11036 = 0;
    movieDecoder->f2 = 0;
    movieDecoder->f3 = 0;
}

void markMovieStreamEnded(s32 result)
{
    movieDecoder->f4 = 1;
}

u8 *initMovieDecoderArena(s32 arg0, s32 arg1, u8 *arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)
{
    Unk80056B88 a;
    movieDecoder = (MovieDecoder *)arg2;
    arg2 += sizeof(MovieDecoder);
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
    s32 flags = (streamRequestPtr->f4 != 0) << 14;
    if (movieDecoder->f5 != 0) {
        flags |= 0x800;
    }
    enqueueStreamPlayback(movieDecoder->f11038, movieDecoder->f11040, movieDecoder->f1103C, flags, markMovieStreamEnded);
}

s32 primeMovieFrame(s32 arg0)
{
    volatile s32 n;
    if (arg0 != 0) {
        if (expandMovieFrameVlc(movieDecoder) == 0) {
            return 0;
        }
    } else {
        n = 0x78;
        while (expandMovieFrameVlc(movieDecoder) == 0) {
            pumpStreamQueue();
            VSync(0);
            n--;
            if (n < 0) {
                printf("GMV : timeout VLC\n");
                movieDecoder->f4 = 1;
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
    if (movieDecoder->f4 != 0) {
        return 1;
    }
    movieDecoder->f3 = 0;
    DecDCTin(movieDecoder->f8[movieDecoder->f0], movieDecoder->f5 | 2);
    DecDCTout(movieDecoder->f10[movieDecoder->f1], movieDecoder->f11036);
    n = 0x40000;
    while (expandMovieFrameVlc(movieDecoder) == 0) {
        if (movieDecoder->f4 == 1 || --n <= 0) {
            if (n <= 0) {
                printf("GMV : timeout VLC\n");
                movieDecoder->f4 = 1;
            }
            break;
        }
    }
    syncMovieFrameOutput(movieDecoder, arg0);
    return 0;
}

s32 decodeAvailableMovieFrame(s32 arg0)
{
    if (movieDecoder->f4 != 0) {
        return 1;
    }
    if (expandMovieFrameVlc(movieDecoder) == 0) {
        return 0;
    }
    movieDecoder->f3 = 0;
    DecDCTin(movieDecoder->f8[movieDecoder->f0], movieDecoder->f5 | 2);
    DecDCTout(movieDecoder->f10[movieDecoder->f1], movieDecoder->f11036);
    syncMovieFrameOutput(movieDecoder, arg0);
    return 0;
}

s32 syncMovieFrameOutput(MovieDecoder *arg0, s32 arg1)
{
    volatile s32 n;
    volatile s32 done;
    n = 0x40000;
    if (arg1 != 0) {
        return arg0->f3;
    }
    while (arg0->f3 == 0) {
        done = movieDecoder->f4;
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
    if (movieDecoder->f5 != 0 && streamSectorPending > 0) {
        readStreamSector();
        streamSectorPending = 0;
    }
    LoadImage((RECT *)movieDecoder->f28, (u_long *)movieDecoder->f10[movieDecoder->f1]);
    movieDecoder->f1 ^= 1;
    movieDecoder->f28[0] += movieDecoder->f28[2];
    if ((s16)movieDecoder->f28[0] < movieDecoder->f18[movieDecoder->f2].x + movieDecoder->f18[movieDecoder->f2].w) {
        DecDCTout(movieDecoder->f10[movieDecoder->f1], movieDecoder->f11036);
    } else {
        movieDecoder->f3 = 1;
        movieDecoder->f2 ^= 1;
        movieDecoder->f28[0] = movieDecoder->f18[movieDecoder->f2].x;
        movieDecoder->f28[1] = movieDecoder->f18[movieDecoder->f2].y;
    }
}

s32 expandMovieFrameVlc(MovieDecoder *arg0)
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
    if (gameDisplayState->menuStreamIndex == 7 || gameDisplayState->menuStreamIndex == 0x10 || gameDisplayState->menuStreamIndex == 0xC) {
        requestSceneChange(0x20000, stageScene->sceneArgument);
        return;
    }
    if (gameDisplayState->f39C & gameDisplayState->f3A7) {
        streamRequestPtr->f4 = menuStreamTable[gameDisplayState->menuStreamIndex].f2 == 1;
    } else {
        streamRequestPtr->f4 = 0;
    }
    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    setResidentArenaCursor(stageScene->f2B8);
    movieRequest = allocResidentBytes(sizeof(MovieRequest));
    movieRequest->packets[0] = allocResidentBytes(0x400);
    movieRequest->packets[1] = allocResidentBytes(0x400);
    movieRequest->state = 0;
    movieRequest->pos[0].x = 0;
    movieRequest->pos[0].y = 0;
    movieRequest->pos[1].x = 0;
    movieRequest->pos[1].y = 0x100;
    movieRequest->width = 0x140;
    movieRequest->height = 0xF0;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0x20;
    movieRequest->f34 = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    movieRequest->rgb24 = 0;
    movieRequest->f3C = 0;
    movieRequest->timeout = 0x78;
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x140;
    movieClearRect.h = 0xF0;
    ClearImage(&movieClearRect, 1, 1, 1);
    movieClearRect.x = 0;
    movieClearRect.y = 0x100;
    ClearImage(&movieClearRect, 1, 1, 1);
    if (streamRequestPtr->f4 != 0) {
        setInputSpriteLayout(7, 0, 0);
    }
    if (gameDisplayState->f3AC != 0) {
        if (gameDisplayState->menuStreamIndex == 0xC || gameDisplayState->menuStreamIndex == 0x1B) {
            requestSceneChange(0x10000, stageScene->sceneArgument);
        } else {
            requestSceneChange(0x8000, stageScene->sceneArgument);
        }
    } else if (gameDisplayState->menuStreamIndex == 0x1D || gameDisplayState->menuStreamIndex == 0x1E) {
        requestSceneChange(0x10000, stageScene->sceneArgument);
    } else {
        requestSceneChange(0x8000, stageScene->sceneArgument);
    }
}

void finishStageMovie(void)
{
    gameDisplayState->flags &= ~0x10000000;
    displayControl->vsyncMode = 2;
    if (streamRequestPtr->f4 != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    setResidentArenaCursor(stageScene->f2B8);
    initStageDrawBuffersAndReplay(stageScene->f2B8);
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x140;
    movieClearRect.h = 0xF0;
    ClearImage(&movieClearRect, 1, 1, 1);
    movieClearRect.x = 0;
    movieClearRect.y = 0x100;
    ClearImage(&movieClearRect, 1, 1, 1);
    dispatchNextMissionScene();
}

/* Show the frame buffer just decoded and aim the drawing at the other one. */
#define MOVIE_FLIP() \
    n = getMovieDisplayPage(); \
    displayControl->requestFlags |= 0x30; \
    movieUploadPage = n; \
    SetDefDispEnv(&displayControl->movieDisplay, movieRequest->pos[n].x, movieRequest->pos[n].y, movieRequest->width, movieRequest->height); \
    displayControl->movieDisplay.isinter = 0; \
    displayControl->movieDisplay.isrgb24 = movieRequest->rgb24; \
    displayControl->movieDisplay.screen.x = displayControl->screenX; \
    displayControl->movieDisplay.screen.y = displayControl->screenY; \
    n ^= 1; \
    if (movieRequest->rgb24 != 0) { \
        SetDefDrawEnv(&displayControl->movieDraw, movieRequest->pos[n].x, movieRequest->pos[n].y, movieRequest->width * 3 >> 1, movieRequest->height); \
    } else { \
        SetDefDrawEnv(&displayControl->movieDraw, movieRequest->pos[n].x, movieRequest->pos[n].y, movieRequest->width, movieRequest->height); \
    } \
    displayControl->movieDraw.isbg = 1; \
    displayControl->movieDraw.r0 = 0; \
    displayControl->movieDraw.g0 = 0; \
    displayControl->movieDraw.b0 = 0

s32 stepMoviePlayback(void)
{
    s32 n;
    s32 k;

    switch (movieRequest->state) {
    case 0:
        initMovieDecoderArena(movieRequest->f34, movieRequest->rgb24, (u8 *)peekResidentArena(0), 0x12300, 0x1B804,
                      movieRequest->rgb24 != 0 ? 0x2100 : 0x1600,
                      movieRequest->pos[0].x + movieRequest->offsetX, movieRequest->pos[0].y + movieRequest->offsetY,
                      movieRequest->pos[1].x + movieRequest->offsetX, movieRequest->pos[1].y + movieRequest->offsetY);
        queueMoviePlayback();
        movieRequest->state = 1;
        break;
    case 1:
        if (gameDisplayState->displayBufferIndex != 0) {
            return 0;
        }
        if (primeMovieFrame(1) != 0) {
            movieRequest->state = 2;
            MOVIE_FLIP();
        } else {
            if (--movieRequest->timeout <= 0) {
                printf("GMV : FirstSync timeout\n");
                movieDecoder->f4 = 1;
            }
            if (movieDecoder->f4 == 0) {
                return 0;
            }
            if (streamRequestPtr->f4 != 0) {
                setInputSpriteLayout(0xFF, 0, 0);
            }
            stopMovieDecoder();
            movieRequest->state = 3;
        }
        break;
    case 2:
        if (gameDisplayState->input.pressed & 0x40) {
            movieDecoder->f4 = 1;
        }
        if (decodeMovieFrameAndPrefetch(0) != 0) {
            stopMovieDecoder();
            k = getMovieDisplayPage();
            movieClearRect.x = movieRequest->pos[k].x;
            movieClearRect.y = movieRequest->pos[k].y;
            movieClearRect.h = movieRequest->height;
            movieUploadPage = k;
            if (movieRequest->rgb24 != 0) {
                s32 t = movieRequest->width;

                t = t * 3 >> 1;
                movieClearRect.w = t;
            } else {
                movieClearRect.w = movieRequest->width;
            }
            ClearImage(&movieClearRect, 1, 1, 1);
            if (streamRequestPtr->f4 != 0) {
                setInputSpriteLayout(0xFF, 0, 0);
            }
            movieRequest->state = 3;
        } else {
            MOVIE_FLIP();
        }
        break;
    case 3:
        movieRequest->state = 4;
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
        s32 i = gameDisplayState->displayBufferIndex;
        movieRequest->activeOt = movieRequest->ot[i];
        movieRequest->cursor = movieRequest->packets[i];
        ClearOTagR(movieRequest->activeOt, 2);
        if (stepMoviePlayback() != 0) {
            requestSceneChange(0x10000, stageScene->sceneArgument);
        } else {
            if (streamRequestPtr->f4 != 0) {
                movieRequest->cursor = updateAndDrawInputSprites(movieRequest->activeOt, movieRequest->cursor);
            }
            DrawOTag(movieRequest->activeOt + 1);
        }
    }
}

void markMovieInputReadComplete(s32 result)
{
    streamRequestPtr->f8 = 0;
}

s32 beginMovieInputRead(void)
{
    s32 n;
    D_800BD040 = 0;
    requestStreamReset(0, 0);
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 8;
    if (gameDisplayState->menuStreamIndex == 0) {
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
    streamRequestPtr->f4 = gameDisplayState->f39C & gameDisplayState->f3A7;
    n = menuStreamTable[gameDisplayState->menuStreamIndex].f4;
    if (streamRequestPtr->f4 != 0 && n != 0) {
        streamRequestPtr->f0 = allocResidentBytes(streamReadSize(n));
        streamRequestPtr->f8 = 1;
        enqueueStreamRead(n, streamRequestPtr->f0, markMovieInputReadComplete);
    } else {
        streamRequestPtr->f0 = 0;
        streamRequestPtr->f4 = 0;
    }
    return 0x4000000;
}

s32 pollMovieInputUpload(void)
{
    StreamRequest *p = streamRequestPtr;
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
    if (gameDisplayState->menuStreamIndex == 7 || gameDisplayState->menuStreamIndex == 0x10 || gameDisplayState->menuStreamIndex == 0xC) {
        return 0x60000006;
    }
    if (gameDisplayState->menuStreamIndex == 0x1D) {
        return 0x60000008;
    }
    if (gameDisplayState->menuStreamIndex == 0x1E) {
        return 0x60000007;
    }
    if (D_800BD040 == 0) {
        displayControl->displayMode = 0;
        displayControl->vsyncMode = 0;
        displayControl->clearR = 0;
        displayControl->clearG = 0;
        displayControl->clearB = 0;
        displayControl->requestFlags |= 9;
        gameDisplayState->flags |= 0x10000004;
    }
    D_800BD040++;
    if (D_800BD040 < 3) {
        return 0;
    }
    if (gameDisplayState->displayBufferIndex == 0) {
        return 0;
    }
    movieRequest = allocResidentBytes(sizeof(MovieRequest));
    movieRequest->packets[0] = allocResidentBytes(0x400);
    movieRequest->packets[1] = allocResidentBytes(0x400);
    movieRequest->state = 0;
    movieRequest->pos[0].x = 0;
    movieRequest->pos[0].y = 0;
    movieRequest->pos[1].x = 0;
    movieRequest->pos[1].y = 0x100;
    movieRequest->width = 0x140;
    movieRequest->height = 0xF0;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0x20;
    movieRequest->f34 = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamSectorPending = 0;
    movieRequest->rgb24 = 1;
    movieRequest->timeout = 0x78;
    r = movieBackupRect[0];
    movieRequest->f3C = allocResidentBytes(0x26C00);
    StoreImage(&r, movieRequest->f3C);
    DrawSync(0);
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x1E0;
    movieClearRect.h = 0xF0;
    ClearImage(&movieClearRect, 1, 1, 1);
    movieClearRect.x = 0;
    movieClearRect.y = 0x100;
    ClearImage(&movieClearRect, 1, 1, 1);
    DrawSync(0);
    if (streamRequestPtr->f4 != 0) {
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
    LoadImage(&r, movieRequest->f3C);
    DrawSync(0);
    gameDisplayState->flags &= ~4;
    return 1;
}
