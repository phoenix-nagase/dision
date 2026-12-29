#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern unsigned char *recordPageState;
extern MenuMovieDecoder *menuMovieDecoder;

extern MovieRequest *movieRequest;

extern int peekResidentArena(int);
extern char *initPictureMovieDecoderArena(int, int, char *, unsigned, unsigned,
                                          unsigned, int, int, int, int);
extern void queuePictureMoviePlayback(void);
extern int primePictureMovieFrame(int);
extern int decodeAvailablePictureMovieFrame(int);
extern int syncPictureMovieFrameOutput(MenuMovieDecoder *, int);
extern int stopMovieDecoder(void);
extern int getMovieDisplayPage(void);

#define SET_MOVIE_ORIGIN() do { \
    screen = displayControl; \
    screen->movieDisplay.screen.x = screen->screenX; \
    screen->movieDisplay.screen.y = screen->screenY; \
} while (0)

/* The interlace byte store precedes both pointer reloads. */
#define SET_MOVIE_FLAGS(dest, slot) do { \
    (dest)->movieDisplay.isinter = 0; \
    /* FAKE(asm): keep the request address out of v1 during pointer reloads. */ \
    __asm__ volatile("" : : : "$3"); \
    displayControl->movieDisplay.isrgb24 = (*(slot))->rgb24; \
} while (0)

#define SET_MOVIE_DISPLAY() do { \
    DisplayControl *dest; \
    MovieRequest **slot; \
    getMovieDisplayPage(); \
    dest = displayControl; \
    slot = &movieRequest; \
    SET_MOVIE_FLAGS(dest, slot); \
    /* FAKE(asm): leave the display address high half in a2. */ \
    __asm__ volatile("" : : : "$4", "$5"); \
    SET_MOVIE_ORIGIN(); \
    screen->movieDraw.isbg = 1; \
    displayControl->movieDraw.r0 = 0; \
    displayControl->movieDraw.g0 = 0; \
    displayControl->movieDraw.b0 = 0; \
} while (0)

int stepPictureMoviePlayback(int mask)
{
    MenuMovieDecoder *decoder;
    RECT r;
    int page;
    /* FAKE(asm): both origin updates use a1 as the display pointer. */
    register DisplayControl *screen __asm__("$5");

    switch (movieRequest->state) {
    case 0:
        initPictureMovieDecoderArena(
            movieRequest->streamId, movieRequest->rgb24,
            (char *)peekResidentArena(0), 0x12300, 0xC404,
            movieRequest->rgb24 ? 0x1800 : 0x1000,
            movieRequest->pos[0].x + movieRequest->offsetX,
            movieRequest->pos[0].y + movieRequest->offsetY,
            movieRequest->pos[1].x + movieRequest->offsetX,
            movieRequest->pos[1].y + movieRequest->offsetY);
        queuePictureMoviePlayback();
        movieRequest->state = 1;
        break;

    case 1:
        if (OVL2_CX->displayBufferIndex == 0 && primePictureMovieFrame(1)) {
            movieRequest->state = 2;
            SET_MOVIE_DISPLAY();
        }
        if (menuMovieDecoder->stopRequested != 1)
            return 0;
        stopMovieDecoder();
        movieRequest->state = 3;
        break;

    case 2:
        if (OVL2_CX->pressed & mask)
            menuMovieDecoder->stopRequested = 1;
        if (menuMovieDecoder->stopRequested == 1) {
            stopMovieDecoder();
            movieRequest->state = 3;
        }
        /* Continue through the latch check even after setting state 3. */
        decoder = menuMovieDecoder;
        if (decoder->decodeStopLatched == 0) {
            if (decodeAvailablePictureMovieFrame(1))
                menuMovieDecoder->decodeStopLatched = 1;
        } else if (decoder->outputDone == 1) {
            syncPictureMovieFrameOutput(decoder, 0);
            stopMovieDecoder();
            page = getMovieDisplayPage();
            r.x = movieRequest->pos[page].x;
            r.y = movieRequest->pos[page].y;
            r.h = movieRequest->height;
            if (movieRequest->rgb24) {
                int w = movieRequest->width;

                w = w * 3 >> 1;
                r.w = w;
            } else {
                r.w = movieRequest->width;
            }
            ClearImage(&r, 0, 0, 0);
            movieRequest->state = 3;
            break;
        }
        SET_MOVIE_DISPLAY();
        break;

    case 3:
        movieRequest->state = 4;
        break;

    case 4:
        return 1;
    }
    return 0;
}

#undef SET_MOVIE_DISPLAY
#undef SET_MOVIE_FLAGS
#undef SET_MOVIE_ORIGIN

int stepPictureMovie(int mask)
{
    int val = OVL2_GS->pictureMovieState;
    if (val == 0x4000) {
        beginPictureMovie();
        return 0;
    }
    if (val == 0x10000) {
        finishPictureMovie();
        return 1;
    }
    if (stepPictureMoviePlayback(mask)) {
        OVL2_GS->pictureMovieState = 0x10000;
    }
    return 0;
}

POLY_FT4 *drawPagedTexture(POLY_FT4 *p, u_long *ot, RECT *r, RECT *c)
{
    setPolyFT4(p);
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    setXYWH(p, r->x, r->y, r->w, r->h);
    setUVWH(p, c->x, c->y + ((1 - menuMovieDecoder->writePage) << 7), c->w, c->h);
    p->tpage = 0x11D;
    addPrim(ot, p);
    return p + 1;
}

int prepareGroundLoad(void)
{
    int flags;

    *((char *)menuGraphics + 0x7C) = 0;
    *((char *)menuGraphics + 0x7D) = 0;

    flags = OVL2_CX->menuModeFlags;
    if (flags & 0x20) {
        OVL2_CX->missionSlot = 0x3B;
    } else if (flags & 0x8) {
        OVL2_GS->loadStep = 3;
    }
    return 0x4000000;
}

int stepGroundLoad(void)
{
    int ret;

    if (OVL2_GS->loadStep != 0 &&
        (OVL2_CX->menuModeFlags & 8) == 0) {
        return 0x4000000;
    }

    ret = groundLoadSteps[OVL2_GS->menuPhase]();

    if (ret == 0) {
        return 0;
    }
    if (ret == 1) {
        OVL2_GS->menuPhase += 1;
        return 0;
    }
    if (ret == 2) {
        *(short *)((char *)menuGraphics + 0x88) = 0;
        OVL2_GS->sceneEntryStep = 0;
        OVL2_GS->loadStep = 1;
        return 0x4000000;
    }
    return 2;
}

void uploadPageRow(int page, int row)
{
    Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
    u8 *p = recordPageState;
    u8 *entry = p + (row + page * 4);
    int index = entry[6];
    int *table = q->listLabelImages;

    uploadMenuTimAt(table[index], 0x3C0, 0x154, 0x180, 6);
}

void uploadPageRows(int page)
{
    int i;
    int n;
    int total;

    /* Both loops access the four rowStatus bytes at +0x35. */
    for (i = 0; i < 4; i++)
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0x35 + i] = 0;
    total = ((RecordPage *)recordPageState)->count;
    if (page < total / 4)
        n = 4;
    else
        n = (s16)(total % 4);
    for (i = 0; i < n; i++) {
        Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
        u8 *p = recordPageState;
        u8 *entry = p + (i + page * 4);
        int index = entry[6];
        int *table = q->listLabelImages;
        uploadMenuTimAt(table[index], 0x3C0, 0x154 + i * 0x12, 0x180, 6);
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0x35 + i] = 2;
    }
}

void uploadRecordPageSelection(int arg)
{
    u8 *p = recordPageState;
    Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
    u8 *entry = p + (arg + p[5] * 4);
    int index = entry[6];
    int *table = q->selectionImages;
    int mode = 1;

    uploadMenuTimAt(table[index], 0x3C0, 0x100, 0x300, mode);
}

void showRecordPage(void)
{
    unsigned char one = 1;

    *recordPageState = one;
    uploadPageRows(recordPageState[5]);
    uploadRecordPageSelection(recordPageState[4]);
    ((MenuDrawSelection *)menuGridState[0x17])->recordPageVisible = one;
}

/* Frames the page arrow stays lit after a page change. */
extern int pageArrowFrames;

#define PG_ROW (((RecordPage *)recordPageState)->row)
#define PG_PAGE (((RecordPage *)recordPageState)->page)
#define PG_COUNT (((RecordPage *)recordPageState)->count)
#define PG_LAST ((PG_COUNT - 1) / 4)
#define PG_ARROWS (((MenuDrawSelection *)menuGridState[0x17])->view.list.pageArrow)
#define PAD_HELD (*(int *)(gameDisplayState + 0x128))
#define PAD_NEW (*(int *)(gameDisplayState + 0x12C))
#define PAD_REPEAT (*(int *)(gameDisplayState + 0x130))

void handleRecordPageInput(void)
{
    int arrows;

    if (pageArrowFrames == 0) {
        arrows = 0;
        if (PG_PAGE < PG_LAST)
            arrows = 2;
        if (PG_PAGE != 0)
            arrows |= 1;
        setDrawSelectionByte(0x31, arrows);
        PG_ARROWS = 0;
    } else {
        pageArrowFrames--;
    }
    if (PAD_REPEAT & 2) {
        if (PG_ROW < 3) {
            if (PG_ROW + PG_PAGE * 4 < PG_COUNT - 1) {
                PG_ROW++;
                playGameSample(0x3D);
            }
        } else if (PG_PAGE < PG_LAST) {
            PG_ROW = 0;
            PG_PAGE++;
            uploadPageRows(PG_PAGE);
            PG_ARROWS = 2;
            pageArrowFrames = 0xC;
            playGameSample(0x3D);
        }
        uploadRecordPageSelection(PG_ROW);
    }
    if (PAD_REPEAT & 1) {
        if (PG_ROW == 0) {
            if (PG_PAGE != 0) {
                PG_ROW = 3;
                PG_PAGE--;
                uploadPageRows(PG_PAGE);
                PG_ARROWS = 1;
                pageArrowFrames = 0xC;
                playGameSample(0x3D);
            }
        } else {
            PG_ROW--;
            playGameSample(0x3D);
        }
        uploadRecordPageSelection(PG_ROW);
    }
    if (PAD_REPEAT & 0x200) {
        if (PG_PAGE < PG_LAST) {
            PG_PAGE++;
            if (PG_ROW + PG_PAGE * 4 >= PG_COUNT - 1)
                PG_ROW = (PG_COUNT - 1) % 4;
            playGameSample(0x3D);
            PG_ARROWS = 2;
            pageArrowFrames = 0xC;
        }
        uploadPageRows(PG_PAGE);
        uploadRecordPageSelection(PG_ROW);
    }
    if (PAD_REPEAT & 0x100) {
        if (PG_PAGE != 0) {
            PG_PAGE--;
            playGameSample(0x3D);
            PG_ARROWS = 1;
            pageArrowFrames = 0xC;
        }
        uploadPageRows(PG_PAGE);
        uploadRecordPageSelection(PG_ROW);
    }
    if ((PAD_NEW & 0x10) && (PAD_HELD & 0x2F) == 0) {
        ((RecordPage *)recordPageState)->action = 1;
        recordPageState[0] = 2;
        playGameSample(0x3C);
    }
    if ((PAD_NEW & 0x20) && (PAD_HELD & 0x5F) == 0) {
        ((RecordPage *)recordPageState)->action = 2;
        recordPageState[0] = 2;
        playGameSample(0x3B);
    }
    ((MenuDrawSelection *)menuGridState[0x17])->view.list.selectedRow = PG_ROW;
}

void applyRecordPageAction(void) {
    int i;

    if (((RecordPage *)recordPageState)->action == 1) {
        recordPageState[0] = 3;
        setActiveDrawSlotMask(0, 0x8000003);
        uploadPageRow(recordPageState[5], recordPageState[4]);
    }
    if (((RecordPage *)recordPageState)->action == 2) {
        recordPageState[1] = 2;
    }
    for (i = 0x31; i < 0x39; i++) {
        (((u8 *)((MenuGridPrefix *)menuGridState)->selection))[i] = 0;
    }
    ((MenuGridPrefix *)menuGridState)->selection->recordPageVisible = 0;
}

void showRecordDifficultyMenu(void)
{
    *recordPageState = 4;
    ((MenuGridPrefix *)menuGridState)->selection->recordPageVisible = 1;
}

void handleRecordDifficultyInput(void)
{
    ((MenuDrawSelection *)menuGridState[0x17])->view.recordDifficulty.pageArrow = 0;
    if (OVL2_CX->pressedOrRepeat & 2) {
        int a = ((GameDisplayState *)gameDisplayState)->difficulty;
        if (a < 2) {
            ((GameDisplayState *)gameDisplayState)->difficulty = a + 1;
            playGameSample(0x3D);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 1) {
        int b = ((GameDisplayState *)gameDisplayState)->difficulty;
        if (b > 0) {
            ((GameDisplayState *)gameDisplayState)->difficulty = b - 1;
            playGameSample(0x3D);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x10) {
        if (!(OVL2_CX->held & 0x20)) {
            unsigned char *p = recordPageState;
            ((RecordPage *)p)->action = 1;
            p[0] = 5;
            playGameSample(0x3C);
        }
    }
    if (OVL2_CX->pressedOrRepeat & 0x20) {
        if (!(OVL2_CX->held & 0x10)) {
            unsigned char *q = recordPageState;
            ((RecordPage *)q)->action = 2;
            q[0] = 5;
            playGameSample(0x3B);
        }
    }
    ((MenuDrawSelection *)menuGridState[0x17])->view.recordDifficulty.difficulty =
        *(u8 *)&((GameDisplayState *)gameDisplayState)->difficulty;
}

void applyRecordDifficultyAction(void)
{
    RecordPage *p = (RecordPage *)recordPageState;

    switch (p->action) {
    case 1:
        p->step++;
        break;
    case 2:
        uploadPageRows(p->page);
        uploadRecordPageSelection(((RecordPage *)recordPageState)->row);
        setActiveDrawSlotMask(0, 0x4000003);
        *(u8 *)recordPageState = 0;
        break;
    }

    ((MenuGridPrefix *)menuGridState)->selection->recordPageVisible = 0;
}

void selectPageEntry(void)
{
    u8 *p;
    int pos;

    OVL2_GS->discStep = 0;
    p = recordPageState;
    pos = p[4] + p[5] * 4;
    setDiscCheckStage((pos + p)[6]);
    recordPageState[0]++;
}
