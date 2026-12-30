#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

/* Opcode zero terminates the list before dispatch. */
void *(*movieCommandHandlers[9])(void *) = {
    advanceMovieOpcodeZero, readMovieCameraPose, readMovieSlotPoseAndFlag,
    readSlotPose, readMovieEffectCommand, readMoviePointAndParticleCommand,
    skipMovieCommandWord, readCameraCommand, readMovieLineCommand,
};

#ifdef REGION_INTERNATIONAL
enum { RED_PULSE_STAGE = 22 };
s16 movieStreamIds[30] = {
#ifdef REGION_EUR
    0, 2091, 2092, 2093, 2094, 2095, 2096, 2097, 2098, 2099,
    2100, 2101, 2102, 2103, 2104, 2105, 2106, 2107, 2108, 2109,
    2110, 2111, 2112, 2113, 2114, 2115, 2116, 2117, 2118, 0,
#else
    0, 2098, 2099, 2100, 2101, 2102, 2103, 2104, 2105, 2106,
    2107, 2108, 2109, 2110, 2111, 2112, 2113, 2114, 2115, 2116,
    2117, 2118, 2119, 2120, 2121, 2122, 2123, 2124, 2125, 0,
#endif
};

u8 movieSlotIndices[30] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 1, 0, 0, 0, 0, 0, 1, 2, 3,
    0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
};
#else
enum { RED_PULSE_STAGE = 0x26 };
s16 movieStreamIds[96] = {
    0x1847, 0x1848, 0x1849, 0x1849, 0x184A, 0x184B, 0x184C, 0x184E,
    0x184F, 0x1850, 0x1851, 0x1852, 0x1853, 0x1853, 0x1854, 0x1855,
    0x1856, 0x1857, 0x1858, 0x1859, 0x185A, 0x185B, 0x185C, 0x185D,
    0x185E, 0x185E, 0x185F, 0x1860, 0x1861, 0x1862, 0x1863, 0x1864,
    0x1864, 0x1864, 0x1865, 0x1866, 0x1867, 0x1868, 0x1869, 0x186A,
    0x186B, 0x186C, 0x186D, 0x186D, 0x186E, 0x186F, 0x1870, 0x1871,
    0x1872, 0x1872, 0x1872, 0x1873, 0x1874, 0x1875, 0x1876, 0x1877,
    0x1878, 0x1879, 0x187A, 0x187A, 0x187B, 0x187C, 0x187D, 0x187D,
    0x187E, 0x187F, 0x1880, 0x1881, 0x1882, 0x1883, 0x1883, 0x1884,
    0x1885, 0x1886, 0x1887, 0x1889, 0x188A, 0x188B, 0x188C, 0x188D,
    0x188E, 0x188F, 0x188F, 0x188F, 0x1890, 0x1891, 0x1892, 0x1893,
    0x1896, 0x1897, 0x1898, 0x1899, 0x1894, 0x1895, 0x184D, 0x1888,
};

u8 movieSlotIndices[96] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0,
    1, 0, 1, 0, 0, 0, 1, 2, 3, 0, 0, 1, 2, 0, 0, 1,
    0, 1, 0, 1, 2, 0, 1, 0, 1, 2, 0, 1, 0, 1, 0, 1,
    2, 0, 0, 0, 1, 2, 0, 1, 2, 3, 0, 1, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0,
    1, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0, 1, 1, 3,
};

#endif
volatile int movieReadComplete;

extern void emitMovieFramePoint(MovieEffectSource *, int);
extern void emitMovieBurst(MovieEffectSource *, int);
extern void emitSeededMoviePoints(MoviePointSource *, int, int);
extern void emitShortMoviePoint(void *);
extern void emitDelayedMoviePoint(MoviePointSource *);
extern void emitRisingMoviePoint(MovieEffectSource *);
extern void emitMovingMoviePoint(MoviePointSource *);
extern void emitTrailingMovieParticle(MoviePointSource *, int);
extern void emitScatteredMovieParticles(MoviePointSource *, int);

void *readMoviePointAndParticleCommand(void *command)
{
    char *p = command;
    unsigned op;

    op = *(unsigned *)p >> 8;
    op &= 0x1F;

    switch (op) {
    case 0: case 1: case 2: case 3: case 4: case 5:
        emitMovieFramePoint((MovieEffectSource *)p, op);
        break;
    case 8: case 9:
        emitMovieBurst((MovieEffectSource *)p, op - 8);
        break;
    case 10:
        emitSeededMoviePoints((MoviePointSource *)p, *(short *)(p + 8), 0);
        break;
    case 11:
        emitSeededMoviePoints((MoviePointSource *)p, *(short *)(p + 8), 1);
        break;
    case 12:
        emitSeededMoviePoints((MoviePointSource *)p, *(short *)(p + 8), 2);
        break;
    case 13: case 17:
        emitShortMoviePoint(p);
        break;
    case 14: case 18: case 19:
        emitDelayedMoviePoint((MoviePointSource *)p);
        break;
    case 15:
        emitRisingMoviePoint((MovieEffectSource *)p);
        break;
    case 20:
        emitMovingMoviePoint((MoviePointSource *)p);
        break;
    case 21:
        emitTrailingMovieParticle((MoviePointSource *)p, 0);
        break;
    case 22:
        emitTrailingMovieParticle((MoviePointSource *)p, 1);
        break;
    case 23:
        emitTrailingMovieParticle((MoviePointSource *)p, 2);
        break;
    case 31:
        emitScatteredMovieParticles((MoviePointSource *)p, 4);
        break;
    default:
        break;
    }
    return p + 0x18;
}

void *skipMovieCommandWord(void *cursor)
{
    return (u8 *)cursor + 4;
}

void *readMovieLineCommand(void *arg) {
    void *s0;

    s0 = arg;
    emitMovieLineEffect(s0);
    return (u8 *)s0 + 0x20;
}

void *advanceMovieOpcodeZero(void *p)
{
    return (u32 *)p + 1;
}

void *dispatchMovieCommands(void *a)
{
    int v;

    while ((v = *(int *)a & 0x7F) != 0) {
        a = movieCommandHandlers[v](a);
    }
    return a;
}

void markMovieCommandStreamEnded(s32 result)
{
    movieReadComplete = 1;
}

StageScene *stageScene;
GameDisplayState *gameDisplayState;
u32 movieFrameAddress;
int movieTransitionState, movieStreamPrimed, movieSkipRequested;
union { int value; u16 low; } movieLastFrame;
unsigned short movieFramesLeft;
extern void setMovieCameraMode(void);
extern int initMovieSounds(void);
extern void resetEffectPools(void);

void startMovieCommandPlayback(void) {
#ifndef REGION_INTERNATIONAL
    int idx;
    int h;
#endif
    int **tbl;
    void *p;
    int k;

    movieFrameAddress = 0x80201000;
    tbl = (int **)stageScene->movieCommandSlots;
    movieLastFrame.value = *tbl[movieSlotIndices[gameDisplayState->stageIndex]] - 1;
    movieFramesLeft = movieLastFrame.low;
    movieSkipRequested = 0;
    setMovieCameraMode();
    stageScene->flags |= 1;
    gameDisplayState->flags |= 0x10000000;
    requestStreamReset(0, 0);
    p = allocResidentBytes(0x48C0);
    k = gameDisplayState->stageIndex;
    movieReadComplete = 0;
    enqueueStreamPlayback(movieStreamIds[k],
                  (int)p, 0x48C0, 0x3000, markMovieCommandStreamEnded);
    initMovieSounds();
    resetEffectPools();
    resetMessageChannels();
    resetParticlePools();
#ifndef REGION_USA
    setInputSpriteLayout(1, 0, 0);
#endif
#ifndef REGION_INTERNATIONAL
    h = gameDisplayState->f3AC;
#endif
    movieStreamPrimed = 0;
#ifndef REGION_INTERNATIONAL
    if (h != 0) {
        idx = gameDisplayState->stageIndex;
        switch (idx) {
        case 5: case 15: case 19: case 21: case 37: case 39: case 40:
        case 46: case 54: case 60: case 72: case 75: case 76: case 84:
        case 88: case 89: case 90: case 92: case 93:
            requestSceneChange(0x40, stageScene->sceneArgument);
            movieTransitionState = 5;
            return;
        }
    }
#endif
    requestSceneChange(0x20, stageScene->sceneArgument);
    movieTransitionState = 0;
}

extern void clearActiveEffectMask(void);
extern void clearObjectDrawFlags(void);
extern void restoreSceneAfterMovie(int);

void finishMovieCommandPlayback(void)
{
    u8 idx;
    u32 *base;
    GameDisplayState *p;
#ifndef REGION_INTERNATIONAL
    int flag;
#endif

    requestStreamReset(0, 0);
    idx = movieSlotIndices[gameDisplayState->stageIndex];
    base = stageScene->movieCommandSlots;
    movieFrameAddress = base[idx] + 4;
    clearActiveEffectMask();
    clearObjectDrawFlags();
    dispatchMovieCommands((void *)movieFrameAddress);
#ifndef REGION_USA
    setInputSpriteLayout(0xFF, 0, 0);
#endif
    stopMovieSounds();
    p = gameDisplayState;
    p->flags &= ~0x10000000;
#ifdef REGION_INTERNATIONAL
    restoreSceneAfterMovie(0);
#else
    switch (p->stageIndex) {
    case 2:
    case 4:
    case 0x14:
    case 0x1E:
    case 0x44:
    case 0x55:
        flag = 1;
        break;
    default:
        flag = 0;
        break;
    }
    restoreSceneAfterMovie(flag);
#endif
}

extern void updateMovieTransition(void);
extern int getReadyStreamChunkCount(void);
extern void clearMovieFrameEffects(void);
extern void stepRedMoviePulse(int t);
extern void triggerMovieSparkGroup(int a0);

/* The movie stream being played: its data, its header, the frames in the
 * current chunk, the frame within the chunk, and a wait counter. */
u_int *movieChunkData;
StreamSectorHeader *movieChunkHeader;
static s16 movieChunkFrames;
static s16 movieChunkIndex;
static s32 movieWaitTicks;

void stepMovieCommandPlayback(void)
{
    s32 mode;
    s32 ready;
    s32 size;

    mode = stageScene->sceneState;
    if (mode == 0x10) {
        startMovieCommandPlayback();
        updateMovieTransition();
        movieChunkIndex = 0;
        movieWaitTicks = 0;
        return;
    }
    if (mode == 0x40) {
        updateMovieTransition();
        finishMovieCommandPlayback();
        movieTransitionState = 0;
        return;
    }
#ifndef REGION_INTERNATIONAL
    if (movieFramesLeft < 0x17) {
        setInputSpriteLayout(0xFF, 0, 0);
    }
#endif
    updateMovieTransition();
    ready = getReadyStreamChunkCount();
    if (movieStreamPrimed != 0) {
        if (ready < 2 && movieReadComplete != 1) {
            movieStreamPrimed = 0;
            return;
        }
        if (movieChunkIndex == 0) {
            if (acquireStreamChunk(&movieChunkData, &movieChunkHeader)) {
                movieStreamPrimed = 0;
                if (movieReadComplete == 0) {
                    return;
                }
                movieTransitionState = 5;
                requestSceneChange(0x40, stageScene->sceneArgument);
                return;
            }
            movieChunkFrames = (u8)movieChunkHeader->widthOrFrameCount;
        }
        movieFrameAddress = (u32)movieChunkData + movieChunkIndex * 0x23C;
        movieFramesLeft = movieChunkHeader->chunkKey - movieChunkIndex;
        if (gameDisplayState->stageIndex == RED_PULSE_STAGE) {
            stepRedMoviePulse(movieLastFrame.value - movieFramesLeft + 2);
        }
#ifndef REGION_INTERNATIONAL
        else if (gameDisplayState->stageIndex == 0x48) {
            triggerMovieSparkGroup(movieLastFrame.value - movieFramesLeft + 2);
        }
#endif
    } else {
        if (ready >= 4 || movieReadComplete == 1) {
            movieStreamPrimed = 1;
            movieChunkIndex = 0;
            movieWaitTicks = 0;
            if (movieTransitionState == 0) {
                movieTransitionState = 1;
            }
            return;
        }
        if (++movieWaitTicks < 0x96) {
            return;
        }
        movieTransitionState = 5;
        requestSceneChange(0x40, stageScene->sceneArgument);
        return;
    }
    clearActiveEffectMask();
    clearObjectDrawFlags();
    size = *(s32 *)movieFrameAddress;
    clearMovieFrameEffects();
    dispatchMovieCommands((void *)(movieFrameAddress + 4));
    updateStageEffects();
#ifdef REGION_INTERNATIONAL
    applyMovieSlots((void *)(movieFrameAddress + ((u32)size >> 2 << 2)));
#else
    mode = gameDisplayState->stageIndex;
    if (mode != 0x4B && mode != 0x25) {
        applyMovieSlots((void *)(movieFrameAddress + ((u32)size >> 2 << 2)));
    }
#endif
    movieChunkIndex++;
    if (movieChunkIndex >= movieChunkFrames) {
        releaseStreamChunk(movieChunkHeader);
        movieChunkIndex = 0;
    }
}
