#include "common.h"
#include "psyq/libgpu.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern unsigned char *D_80112E1C;
extern Unk80112E18 *D_80112E18;

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800FD028", func_800FD028);

int stepPictureMovie(int mask)
{
    int *p;
    int val;

    p = menuGraphics;
    val = *(int *)((char *)p + 0x114);
    if (val == 0x4000) {
        beginPictureMovie();
        return 0;
    }
    if (val == 0x10000) {
        finishPictureMovie();
        return 1;
    }
    if (func_800FD028(mask)) {
        p = menuGraphics;
        *(int *)((char *)p + 0x114) = 0x10000;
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
    setUVWH(p, c->x, c->y + ((1 - D_80112E18->f2) << 7), c->w, c->h);
    p->tpage = 0x11D;
    addPrim(ot, p);
    return p + 1;
}

int prepareGroundLoad(void)
{
    int flags;

    *((char *)menuGraphics + 0x7C) = 0;
    *((char *)menuGraphics + 0x7D) = 0;

    flags = *(int *)(gameDisplayState + 0x96C);
    if (flags & 0x20) {
        *(short *)(gameDisplayState + 0x38C) = 0x3B;
    } else if (flags & 0x8) {
        *(short *)((char *)menuGraphics + 0x1C6) = 3;
    }
    return 0x4000000;
}

int stepGroundLoad(void)
{
    int ret;

    if (*(short *)((char *)menuGraphics + 0x1C6) != 0 &&
        (*(int *)((char *)gameDisplayState + 0x96C) & 8) == 0) {
        return 0x4000000;
    }

    ret = groundLoadSteps[*(u8 *)((char *)menuGraphics + 0x7D)]();

    if (ret == 0) {
        return 0;
    }
    if (ret == 1) {
        *(u8 *)((char *)menuGraphics + 0x7D) += 1;
        return 0;
    }
    if (ret == 2) {
        *(short *)((char *)menuGraphics + 0x88) = 0;
        *(short *)((char *)menuGraphics + 0x8A) = 0;
        *(short *)((char *)menuGraphics + 0x1C6) = 1;
        return 0x4000000;
    }
    return 2;
}

void uploadPageRow(int page, int row)
{
    Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
    u8 *p = D_80112E1C;
    u8 *entry = p + (row + page * 4);
    int index = entry[6];
    int *table = q->f1D4;

    uploadMenuTimAt(table[index], 0x3C0, 0x154, 0x180, 6);
}

void uploadPageRows(int page)
{
    int i;
    int n;
    int total;

    for (i = 0; i < 4; i++)
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0x35 + i] = 0;
    total = *(s16 *)(D_80112E1C + 0x42);
    if (page < total / 4)
        n = 4;
    else
        n = (s16)(total % 4);
    for (i = 0; i < n; i++) {
        Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
        u8 *p = D_80112E1C;
        u8 *entry = p + (i + page * 4);
        int index = entry[6];
        int *table = q->f1D4;
        uploadMenuTimAt(table[index], 0x3C0, 0x154 + i * 0x12, 0x180, 6);
        ((u8 *)((MenuGridPrefix *)menuGridState)->selection)[0x35 + i] = 2;
    }
}

void uploadRecordPageSelection(int arg)
{
    u8 *p = D_80112E1C;
    Ovl2Gs *q = (Ovl2Gs *)menuGraphics;
    u8 *entry = p + (arg + p[5] * 4);
    int index = entry[6];
    int *table = q->f1DC;
    int mode = 1;

    uploadMenuTimAt(table[index], 0x3C0, 0x100, 0x300, mode);
}

void showRecordPage(void)
{
    unsigned char one = 1;

    *D_80112E1C = one;
    uploadPageRows(D_80112E1C[5]);
    uploadRecordPageSelection(D_80112E1C[4]);
    *(unsigned char *)(menuGridState[0x17] + 0x2F) = one;
}

/* Frames the page arrow stays lit after a page change. */
extern int D_80112DD4;

#define PG_ROW (D_80112E1C[4])
#define PG_PAGE (D_80112E1C[5])
#define PG_COUNT (*(short *)(D_80112E1C + 0x42))
#define PG_LAST ((PG_COUNT - 1) / 4)
#define PG_ARROWS (*(unsigned char *)(menuGridState[0x17] + 0x33))
#define PAD_HELD (*(int *)(gameDisplayState + 0x128))
#define PAD_NEW (*(int *)(gameDisplayState + 0x12C))
#define PAD_REPEAT (*(int *)(gameDisplayState + 0x130))

void handleRecordPageInput(void)
{
    int arrows;

    if (D_80112DD4 == 0) {
        arrows = 0;
        if (PG_PAGE < PG_LAST)
            arrows = 2;
        if (PG_PAGE != 0)
            arrows |= 1;
        setDrawSelectionByte(0x31, arrows);
        PG_ARROWS = 0;
    } else {
        D_80112DD4--;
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
            D_80112DD4 = 0xC;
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
                D_80112DD4 = 0xC;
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
            D_80112DD4 = 0xC;
        }
        uploadPageRows(PG_PAGE);
        uploadRecordPageSelection(PG_ROW);
    }
    if (PAD_REPEAT & 0x100) {
        if (PG_PAGE != 0) {
            PG_PAGE--;
            playGameSample(0x3D);
            PG_ARROWS = 1;
            D_80112DD4 = 0xC;
        }
        uploadPageRows(PG_PAGE);
        uploadRecordPageSelection(PG_ROW);
    }
    if ((PAD_NEW & 0x10) && (PAD_HELD & 0x2F) == 0) {
        *(short *)(D_80112E1C + 2) = 1;
        D_80112E1C[0] = 2;
        playGameSample(0x3C);
    }
    if ((PAD_NEW & 0x20) && (PAD_HELD & 0x5F) == 0) {
        *(short *)(D_80112E1C + 2) = 2;
        D_80112E1C[0] = 2;
        playGameSample(0x3B);
    }
    *(unsigned char *)(menuGridState[0x17] + 0x34) = PG_ROW;
}

void applyRecordPageAction(void) {
    int i;

    if (*(short *)(D_80112E1C + 2) == 1) {
        D_80112E1C[0] = 3;
        setActiveDrawSlotMask(0, 0x8000003);
        uploadPageRow(D_80112E1C[5], D_80112E1C[4]);
    }
    if (*(short *)(D_80112E1C + 2) == 2) {
        D_80112E1C[1] = 2;
    }
    for (i = 0x31; i < 0x39; i++) {
        (*(unsigned char **)((char *)menuGridState + 0x5C))[i] = 0;
    }
    (*(unsigned char **)((char *)menuGridState + 0x5C))[0x2F] = 0;
}

void showRecordDifficultyMenu(void)
{
    *D_80112E1C = 4;
    *(unsigned char *)(*(int *)((char *)menuGridState + 0x5C) + 0x2F) = 1;
}

void handleRecordDifficultyInput(void)
{
    ((char *)menuGridState[23])[0x33] = 0;
    if (*(int *)(gameDisplayState + 0x130) & 2) {
        int a = ((GameDisplayState *)gameDisplayState)->difficulty;
        if (a < 2) {
            ((GameDisplayState *)gameDisplayState)->difficulty = a + 1;
            playGameSample(0x3D);
        }
    }
    if (*(int *)(gameDisplayState + 0x130) & 1) {
        int b = ((GameDisplayState *)gameDisplayState)->difficulty;
        if (b > 0) {
            ((GameDisplayState *)gameDisplayState)->difficulty = b - 1;
            playGameSample(0x3D);
        }
    }
    if (*(int *)(gameDisplayState + 0x130) & 0x10) {
        if (!(*(int *)(gameDisplayState + 0x128) & 0x20)) {
            unsigned char *p = D_80112E1C;
            *(short *)(p + 2) = 1;
            p[0] = 5;
            playGameSample(0x3C);
        }
    }
    if (*(int *)(gameDisplayState + 0x130) & 0x20) {
        if (!(*(int *)(gameDisplayState + 0x128) & 0x10)) {
            unsigned char *q = D_80112E1C;
            *(short *)(q + 2) = 2;
            q[0] = 5;
            playGameSample(0x3B);
        }
    }
    ((char *)menuGridState[23])[0x34] = *(unsigned char *)(gameDisplayState + 0x394);
}

void applyRecordDifficultyAction(void)
{
    int p = (int)D_80112E1C;

    switch (*(short *)(p + 2)) {
    case 1:
        *(u8 *)p = *(u8 *)p + 1;
        break;
    case 2:
        uploadPageRows(*(u8 *)(p + 5));
        uploadRecordPageSelection(*(u8 *)(D_80112E1C + 4));
        setActiveDrawSlotMask(0, 0x4000003);
        *(u8 *)D_80112E1C = 0;
        break;
    }

    *(u8 *)(*(int *)((int *)menuGridState + 0x17) + 0x2F) = 0;
}

void selectPageEntry(void)
{
    u8 *p;
    int pos;

    OVL2_GS->discStep = 0;
    p = D_80112E1C;
    pos = p[4] + p[5] * 4;
    setDiscCheckStage((pos + p)[6]);
    D_80112E1C[0]++;
}
