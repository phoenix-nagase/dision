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
static s32 movieInputWaitFrames;
MenuStreamRecord *menuStreamTable;
s32 movieUploadPage;

s32 getMovieDisplayRect(RECT *arg0)
{
    MovieDecoder *p = movieDecoder;
    s32 i = p->writePage == 0;
    arg0->x = p->pageRects[i].x;
    arg0->y = p->pageRects[i].y;
    arg0->w = p->pageRects[0].w;
    arg0->h = p->pageRects[0].h;
    return 1;
}

s32 getMovieDisplayPage(void)
{
    return movieDecoder->writePage == 0;
}

void resetMovieDecoder(void)
{
    DecDCTReset(0);
    DecDCTvlcSize2(0);
    DecDCToutCallback(uploadMovieSlice);
    DecDCTvlcBuild(movieDecoder->vlcTable);
    movieDecoder->stopRequested = 0;
    movieDecoder->outputDone = 1;
}

void configureMovieBuffers(MovieBufferSetup *arg0)
{
    movieDecoder->streamId = arg0->streamId;
    movieDecoder->streamRingBytes = arg0->streamRingBytes;
    movieDecoder->streamRingAddress = arg0->streamRingAddress;
    movieDecoder->input[0] = arg0->input[0];
    movieDecoder->input[1] = arg0->input[1];
    movieDecoder->output[0] = arg0->output[0];
    movieDecoder->output[1] = arg0->output[1];
    movieDecoder->rgb24 = arg0->rgb24;
    movieDecoder->pageRects[0].x = arg0->page0X;
    movieDecoder->pageRects[0].y = arg0->page0Y;
    movieDecoder->pageRects[1].x = arg0->page1X;
    movieDecoder->pageRects[1].y = arg0->page1Y;
    movieDecoder->pageRects[0].w = 0;
    movieDecoder->pageRects[0].h = 0;
    movieDecoder->pageRects[1].w = 0;
    movieDecoder->pageRects[1].h = 0;
    movieDecoder->sliceRect[0] = arg0->page0X;
    movieDecoder->sliceRect[1] = arg0->page0Y;
    if (arg0->rgb24 != 0) {
        movieDecoder->sliceRect[2] = 0x18;
    } else {
        movieDecoder->sliceRect[2] = 0x10;
    }
    movieDecoder->sliceRect[3] = 0;
    movieDecoder->inputIndex = movieDecoder->outputIndex = 0;
    movieDecoder->frameHeight = 0;
    movieDecoder->frameWidth = 0;
    movieDecoder->sliceWords = 0;
    movieDecoder->writePage = 0;
    movieDecoder->outputDone = 0;
}

void markMovieStreamEnded(s32 result)
{
    movieDecoder->stopRequested = 1;
}

u8 *initMovieDecoderArena(s32 arg0, s32 arg1, u8 *arg2, u32 arg3, u32 arg4, u32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)
{
    MovieBufferSetup a;
    movieDecoder = (MovieDecoder *)arg2;
    arg2 += sizeof(MovieDecoder);
    arg3 = (arg3 + 3) >> 2;
    arg4 = (arg4 + 3) >> 2;
    arg5 = (arg5 + 3) >> 2;
    a.streamRingAddress = (s32)arg2;
    arg2 += arg3 * 4;
    a.streamId = arg0;
    a.streamRingBytes = arg3 * 4;
    a.input[0] = (u_int *)arg2;
    a.rgb24 = arg1;
    arg2 += arg4 * 4;
    a.input[1] = (u_int *)arg2;
    arg2 += arg4 * 4;
    a.output[0] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.output[1] = (u_int *)arg2;
    arg2 += arg5 * 4;
    a.page0X = arg6;
    a.page0Y = arg7;
    a.page1X = arg8;
    a.page1Y = arg9;
    configureMovieBuffers(&a);
    resetMovieDecoder();
    requestStreamReset(0, 0);
    return arg2;
}

void queueMoviePlayback(void)
{
    s32 flags = (streamRequestPtr->showInput != 0) << 14;
    if (movieDecoder->rgb24 != 0) {
        flags |= 0x800;
    }
    enqueueStreamPlayback(movieDecoder->streamId, movieDecoder->streamRingAddress, movieDecoder->streamRingBytes, flags, markMovieStreamEnded);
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
                movieDecoder->stopRequested = 1;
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
    if (movieDecoder->stopRequested != 0) {
        return 1;
    }
    movieDecoder->outputDone = 0;
    DecDCTin(movieDecoder->input[movieDecoder->inputIndex], movieDecoder->rgb24 | 2);
    DecDCTout(movieDecoder->output[movieDecoder->outputIndex], movieDecoder->sliceWords);
    n = 0x40000;
    while (expandMovieFrameVlc(movieDecoder) == 0) {
        if (movieDecoder->stopRequested == 1 || --n <= 0) {
            if (n <= 0) {
                printf("GMV : timeout VLC\n");
                movieDecoder->stopRequested = 1;
            }
            break;
        }
    }
    syncMovieFrameOutput(movieDecoder, arg0);
    return 0;
}

s32 decodeAvailableMovieFrame(s32 arg0)
{
    if (movieDecoder->stopRequested != 0) {
        return 1;
    }
    if (expandMovieFrameVlc(movieDecoder) == 0) {
        return 0;
    }
    movieDecoder->outputDone = 0;
    DecDCTin(movieDecoder->input[movieDecoder->inputIndex], movieDecoder->rgb24 | 2);
    DecDCTout(movieDecoder->output[movieDecoder->outputIndex], movieDecoder->sliceWords);
    syncMovieFrameOutput(movieDecoder, arg0);
    return 0;
}

s32 syncMovieFrameOutput(MovieDecoder *arg0, s32 arg1)
{
    volatile s32 n;
    volatile s32 done;
    n = 0x40000;
    if (arg1 != 0) {
        return arg0->outputDone;
    }
    while (arg0->outputDone == 0) {
        done = movieDecoder->stopRequested;
        n--;
        if (n <= 0 || done != 0) {
            if (n <= 0) {
                printf("GMV : timeout DCT\n");
            }
            arg0->writePage = arg0->writePage == 0;
            arg0->outputDone = 1;
            arg0->sliceRect[0] = arg0->pageRects[arg0->writePage].x;
            arg0->sliceRect[1] = arg0->pageRects[arg0->writePage].y;
        }
    }
    return 1;
}

void uploadMovieSlice(void)
{
    if (movieDecoder->rgb24 != 0 && streamSectorPending > 0) {
        readStreamSector();
        streamSectorPending = 0;
    }
    LoadImage((RECT *)movieDecoder->sliceRect, (u_long *)movieDecoder->output[movieDecoder->outputIndex]);
    movieDecoder->outputIndex ^= 1;
    movieDecoder->sliceRect[0] += movieDecoder->sliceRect[2];
    if ((s16)movieDecoder->sliceRect[0] < movieDecoder->pageRects[movieDecoder->writePage].x + movieDecoder->pageRects[movieDecoder->writePage].w) {
        DecDCTout(movieDecoder->output[movieDecoder->outputIndex], movieDecoder->sliceWords);
    } else {
        movieDecoder->outputDone = 1;
        movieDecoder->writePage ^= 1;
        movieDecoder->sliceRect[0] = movieDecoder->pageRects[movieDecoder->writePage].x;
        movieDecoder->sliceRect[1] = movieDecoder->pageRects[movieDecoder->writePage].y;
    }
}

s32 expandMovieFrameVlc(MovieDecoder *arg0)
{
    u_int *data;
    StreamSectorHeader *h;
    s32 hh;
    s32 w;
    if (acquireStreamChunk(&data, &h) != 0) {
        return 0;
    }
    if (h->chunkKey == 0) {
        arg0->stopRequested = 1;
    }
    arg0->f11034 = h->chunkKey;
    hh = h->frameHeight;
    if (arg0->frameHeight != hh) {
        arg0->frameHeight = hh;
        arg0->sliceWords = (hh * (s16)arg0->sliceRect[2]) >> 1;
        arg0->sliceRect[3] = hh;
        arg0->pageRects[1].h = hh;
        arg0->pageRects[0].h = hh;
    }
    if (arg0->frameWidth != h->widthOrFrameCount) {
        w = h->widthOrFrameCount;
        arg0->frameWidth = w;
        if (arg0->rgb24 != 0) {
            w = (w * 3) >> 1;
        }
        arg0->pageRects[1].w = w;
        arg0->pageRects[0].w = w;
    }
    arg0->inputIndex ^= 1;
    DecDCTvlc2(data, arg0->input[arg0->inputIndex], arg0->vlcTable);
    releaseStreamChunk(h);
    return 1;
}

void beginStageMovie(void)
{
    DrawSync(0);
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->menuStreamIndex == 2) {
#else
    if (gameDisplayState->menuStreamIndex == 7 || gameDisplayState->menuStreamIndex == 0x10 || gameDisplayState->menuStreamIndex == 0xC) {
#endif
        requestSceneChange(0x20000, stageScene->sceneArgument);
        return;
    }
    if (gameDisplayState->inputPanelEnabled & gameDisplayState->streamInputEnabled) {
        streamRequestPtr->showInput = menuStreamTable[gameDisplayState->menuStreamIndex].inputMode == 1;
    } else {
        streamRequestPtr->showInput = 0;
    }
    gameDisplayState->flags |= 0x10000000;
    displayControl->vsyncMode = 0;
    setResidentArenaCursor(stageScene->savedArenaCursor);
    movieRequest = allocResidentBytes(sizeof(MovieRequest));
    movieRequest->packets[0] = allocResidentBytes(0x400);
    movieRequest->packets[1] = allocResidentBytes(0x400);
    movieRequest->state = 0;
    movieRequest->pos[0].x = 0;
    movieRequest->pos[0].y = 0;
    movieRequest->pos[1].x = 0;
    movieRequest->pos[1].y = 0x100;
    movieRequest->width = 0x140;
    movieRequest->height = RENDER_HEIGHT;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0x20;
    movieRequest->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    movieRequest->rgb24 = 0;
    movieRequest->vramBackup = 0;
    movieRequest->timeout = 0x78;
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x140;
    movieClearRect.h = RENDER_HEIGHT;
    ClearImage(&movieClearRect, 1, 1, 1);
    movieClearRect.x = 0;
    movieClearRect.y = 0x100;
    ClearImage(&movieClearRect, 1, 1, 1);
    if (streamRequestPtr->showInput != 0) {
        setInputSpriteLayout(7, 0, 0);
    }
#ifdef REGION_INTERNATIONAL
    /* The stream index is read again after the startup calls. */
    if (gameDisplayState->menuStreamIndex == 2) {
        requestSceneChange(0x10000, stageScene->sceneArgument);
    } else {
        requestSceneChange(0x8000, stageScene->sceneArgument);
    }
#else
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
#endif
}

void finishStageMovie(void)
{
    gameDisplayState->flags &= ~0x10000000;
    displayControl->vsyncMode = 2;
    if (streamRequestPtr->showInput != 0) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
    setResidentArenaCursor(stageScene->savedArenaCursor);
    initStageDrawBuffersAndReplay(stageScene->savedArenaCursor);
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x140;
    movieClearRect.h = RENDER_HEIGHT;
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
#ifdef REGION_INTERNATIONAL
        if (!gameDisplayState->menuStreamIndex) {
            if (movieRequest->rgb24)
                movieRequest->offsetX += 12;
            else
                movieRequest->offsetX += 8;
#ifndef REGION_EUR
            movieRequest->offsetY = 8;
#endif
        }
#endif
        initMovieDecoderArena(movieRequest->streamId, movieRequest->rgb24, (u8 *)peekResidentArena(0), 0x12300,
#ifdef REGION_INTERNATIONAL
                      0x23004, movieRequest->rgb24 != 0 ? 0x2A00 : 0x1C00,
#else
                      0x1B804, movieRequest->rgb24 != 0 ? 0x2100 : 0x1600,
#endif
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
                movieDecoder->stopRequested = 1;
            }
            if (movieDecoder->stopRequested == 0) {
                return 0;
            }
            if (streamRequestPtr->showInput != 0) {
                setInputSpriteLayout(0xFF, 0, 0);
            }
            stopMovieDecoder();
            movieRequest->state = 3;
        }
        break;
    case 2:
        if (gameDisplayState->input.pressed & 0x40) {
            movieDecoder->stopRequested = 1;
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
            if (streamRequestPtr->showInput != 0) {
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
            if (streamRequestPtr->showInput != 0) {
                movieRequest->cursor = updateAndDrawInputSprites(movieRequest->activeOt, movieRequest->cursor);
            }
            DrawOTag(movieRequest->activeOt + 1);
        }
    }
}

void markMovieInputReadComplete(s32 result)
{
    streamRequestPtr->inputReadPending = 0;
}

s32 beginMovieInputRead(void)
{
    s32 n;
    movieInputWaitFrames = 0;
    requestStreamReset(0, 0);
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 8;
    if (gameDisplayState->menuStreamIndex == 0) {
        gameDisplayState->movieInputReadCount++;
        if ((gameDisplayState->movieInputReadCount & 3) != 1) {
            if ((gameDisplayState->input.held & 0x300) == 0x300) {
                gameDisplayState->replayCycleMode = 2;
            } else {
                gameDisplayState->replayCycleMode = 1;
            }
#ifdef REGION_INTERNATIONAL
            gameDisplayState->stageCycleIndex++;
#endif
            return 0x60000002;
        }
    }
    streamRequestPtr->showInput = gameDisplayState->inputPanelEnabled & gameDisplayState->streamInputEnabled;
    n = menuStreamTable[gameDisplayState->menuStreamIndex].inputSpriteStreamId;
    if (streamRequestPtr->showInput != 0 && n != 0) {
        streamRequestPtr->inputSpriteData = allocResidentBytes(streamReadSize(n));
        streamRequestPtr->inputReadPending = 1;
        enqueueStreamRead(n, streamRequestPtr->inputSpriteData, markMovieInputReadComplete);
    } else {
        streamRequestPtr->inputSpriteData = 0;
        streamRequestPtr->showInput = 0;
    }
    return 0x4000000;
}

s32 pollMovieInputUpload(void)
{
    StreamRequest *p = streamRequestPtr;
    s32 **s;
    if (p->showInput == 0 || p->inputSpriteData == 0) {
        return 0x4000000;
    }
    if (p->inputReadPending == 0) {
        s = relocateOffsetList(p->inputSpriteData);
        uploadTimList(relocateOffsetList(*s), **s);
        DrawSync(0);
        return 0x4000000;
    }
    return 0;
}

s32 prepareRgb24Movie(void)
{
    RECT r;
#ifdef REGION_INTERNATIONAL
    if (gameDisplayState->menuStreamIndex == 2) {
        return 0x60000007;
    }
#else
    if (gameDisplayState->menuStreamIndex == 7 || gameDisplayState->menuStreamIndex == 0x10 || gameDisplayState->menuStreamIndex == 0xC) {
        return 0x60000006;
    }
    if (gameDisplayState->menuStreamIndex == 0x1D) {
        return 0x60000008;
    }
    if (gameDisplayState->menuStreamIndex == 0x1E) {
        return 0x60000007;
    }
#endif
    if (movieInputWaitFrames == 0) {
        displayControl->displayMode = 0;
        displayControl->vsyncMode = 0;
        displayControl->clearR = 0;
        displayControl->clearG = 0;
        displayControl->clearB = 0;
        displayControl->requestFlags |= 9;
        gameDisplayState->flags |= 0x10000004;
    }
    movieInputWaitFrames++;
    if (movieInputWaitFrames < 3) {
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
    movieRequest->height = RENDER_HEIGHT;
    movieRequest->offsetX = 0;
    movieRequest->offsetY = 0x20;
    movieRequest->streamId = menuStreamTable[gameDisplayState->menuStreamIndex].streamId;
    streamSectorPending = 0;
    movieRequest->rgb24 = 1;
    movieRequest->timeout = 0x78;
    r = movieBackupRect[0];
#ifdef REGION_EUR
    movieRequest->vramBackup = allocResidentBytes(0x28000);
#else
    movieRequest->vramBackup = allocResidentBytes(0x26C00);
#endif
    StoreImage(&r, movieRequest->vramBackup);
    DrawSync(0);
    movieClearRect.x = 0;
    movieClearRect.y = 0;
    movieClearRect.w = 0x1E0;
    movieClearRect.h = RENDER_HEIGHT;
    ClearImage(&movieClearRect, 1, 1, 1);
    movieClearRect.x = 0;
    movieClearRect.y = 0x100;
    ClearImage(&movieClearRect, 1, 1, 1);
    DrawSync(0);
    if (streamRequestPtr->showInput != 0) {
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
    LoadImage(&r, movieRequest->vramBackup);
    DrawSync(0);
    gameDisplayState->flags &= ~4;
    return 1;
}
