#include "common.h"
#include "psyq/libapi.h"
#include "ovl2/structs.h"
#include "ovl2/menu_banks.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "ace3/game_frame.h"
#include "ovl2/panel.h"

extern GameFrame *gameFrames; /* Resident gameFrames. */
extern void updateCameraPose(StageCamera *);

const RECT viewerCaptureRect = {0, 0, 320, 480};

INCLUDE_RODATA("asm/jpn1/ovl2/nonmatchings/menu_viewer", viewerCapturePath);

extern char viewerCapturePath[];

typedef struct {
    u32 magic, mode, blockSize, origin, dimensions;
} CaptureHeader;

void writeViewerTimCapture(void)
{
    CaptureHeader *header = (CaptureHeader *)0x80200000;
    RECT s;
    int id;

    s = viewerCaptureRect;
    header->magic = 0x10;
    header->mode = 2;
    header->blockSize = 0x2580C;
    header->origin = 0;
    header->dimensions = 0x1E00140;
    s.y = 0;
    StoreImage2(&s, (u_long *)0x80200014);
    id = open(viewerCapturePath, 0x202);
    write(id, header, 0x4B014);
    close(id);
}

typedef struct {
    u32 tag;
    u8 pad4[4];
    short x, y;
    u8 padC[4];
} Ovl2TrailRec;

typedef struct {
    u8 pad0[0x250];
    Ovl2TrailRec t[20];
} Ovl2TrailBlk;

void drawTwinOrbitTrails(short px, short py)
{
    Ovl2TrailBlk *b = (Ovl2TrailBlk *)OVL2_GS->activeGraphicsBuffer;
    unsigned *ot = (unsigned *)OVL2_CX->sceneOrderingTableSlot;
    short i, j;
    Ovl2TrailRec *head;

    for (i = 0; i < 2; i++) {
        for (j = 9; j > 0; j--) {
            /* FAKE(expr): integer addition keeps the record offset before the base address. */
            Ovl2TrailRec *r = (Ovl2TrailRec *)(
                (i * 10 + j) * sizeof(*r) + (u32)b + sizeof(b->pad0));
            r->x = b->t[j - 1 + i * 10].x;
            r->y = b->t[j - 1 + i * 10].y;
            addPrim(ot, &b->t[i * 10 + j]);
        }
        if (i == 0) {
            head = &b->t[0];
            head->x = px + rsin(OVL2_GS->animationTick << 6) / 600;
            head->y = py + rsin(OVL2_GS->animationTick << 6) / 300 + rcos(OVL2_GS->animationTick << 6) / 600;
        }
        if (i == 1) {
            head = &b->t[10];
            head->x = px + rsin((OVL2_GS->animationTick << 6) + 0x400) / 600;
            head->y = py + (-rsin((OVL2_GS->animationTick << 6) + 0x400) / 300)
                + rcos((OVL2_GS->animationTick << 6) + 0x400) / 600;
        }
        addPrim(ot, &b->t[i * 10]);
    }
}

void beginStageHandoff(void)
{
    OVL2_CX->menuEntryMode = 1;
    setActiveDrawSlotMask(0, 0x1004001);
    OVL2_GS->menuStep = 1;
    setMenuTrailState(3);
    retractMenuPathSprites();
    playGameSample(0x68);
    if (OVL2_CX->menuModeFlags & 0x10) {
        ((unsigned char *)((MenuGridPrefix *)menuGridState)->selection)[0x2E] = 0;
    } else {
        ((unsigned char *)((MenuGridPrefix *)menuGridState)->selection)[0x2E] = 1;
    }
}

void waitForStageHandoffTrail(void)
{
    int *p = (int *)gameDisplayState;

    if ((p[0x4B] & 0x10) && !(p[0x4A] & 0x2F)) {
        setMenuTrailState(0);
    }

    if (((MenuEffectState *)menuEffects)->ringState == 0) {
        setMenuRamp(1, 3, 0x1E, 0);
        setMenuRamp(0xF, 3, -1, -1);
        setMenuRamp(0xB, 3, -1, -1);
        OVL2_GS->menuStep++;
    }
}

void updateStageHandoffFade(void)
{
    int s0;
    int v;

    s0 = getMenuRampValue(1);
    if (getMenuRampState(1) == 0) {
        v = OVL2_CX->missionSlot;
        if (v == 0x10) {
            OVL2_CX->menuStreamIndex = 8;
            OVL2_CX->returnSceneIndex = 2;
            OVL2_GS->sceneResult = 0x60000005;
        } else if (v == 0x25) {
            OVL2_CX->menuStreamIndex = 0x1A;
            OVL2_CX->missionSlot = 0x39;
            OVL2_CX->returnSceneIndex = 2;
            OVL2_GS->sceneResult = 0x60000005;
        } else if (v == 0x2A) {
            OVL2_CX->missionSlot = 0x38;
            OVL2_GS->sceneResult = 0x60000002;
        } else {
            OVL2_GS->sceneResult = 0x60000002;
        }
    } else {
        displayControl->clearR = s0 * 143 / 30;
        displayControl->clearG = s0 * 135 / 30;
        displayControl->clearB = s0 * 83 / 30;
        displayControl->requestFlags |= 8;
    }
}

void requestSceneTwoOnConfirm(void)
{
    char *p = gameDisplayState;
    int *q;

    if (((Ovl2Ctx *)p)->pressed & 0x10)
    {
        if (!(((Ovl2Ctx *)p)->held & 0x2F))
        {
            q = menuGraphics;
            *(int *)(p + 0x3B0) = 2;
            q[0x25] = 0x60000002;
        }
    }
}

void armPictureListConfirm(void)
{
    OVL2_GS->menuStep = 1;
}

void enterPictureListOnConfirm(void)
{
    char *p = gameDisplayState;

    if (((Ovl2Ctx *)p)->pressed & 0x10)
    {
        if (!(((Ovl2Ctx *)p)->held & 0x2F))
        {
            OVL2_GS->viewerBank = 5;
            OVL2_GS->menuStep = 0;
        }
    }
}

void selectInitialViewerBank(void)
{
    OVL2_GS->menuChoice = 0;
    OVL2_GS->menuPhase = 1;
    switch (OVL2_CX->menuEntryMode) {
    case 0:
        OVL2_GS->viewerBank = 1;
        break;
    case 1:
        OVL2_GS->viewerBank = 5;
        break;
    case 2:
        if (OVL2_CX->menuModeFlags & 0x80) {
            OVL2_GS->viewerBank = 7;
        } else if (OVL2_CX->menuModeFlags & 0x40) {
            OVL2_GS->viewerBank = 5;
        } else {
            OVL2_GS->viewerBank = 7;
        }
        break;
    case 3:
        OVL2_GS->viewerBank = 8;
        break;
    default:
        OVL2_GS->viewerBank = 7;
        break;
    }
    if (OVL2_CX->menuModeFlags & 0x20) {
        OVL2_GS->viewerBank = 5;
        OVL2_GS->menuStep = 0;
    } else if (OVL2_CX->menuModeFlags & 8) {
        OVL2_GS->viewerBank = 6;
    } else if (OVL2_CX->missionSlot == 0x3B) {
        OVL2_GS->viewerBank = 8;
    }
    OVL2_GS->menuStep = 0;
}

void drawOverlayScene(void)
{
    Ovl2Cam *c;
    DRAWENV *env;
    u_long *p;
    u_long *q;
    int x, y, w, h, centerX;
    int drawX, drawY, restoreX, restoreY;
    Ovl2Cam *after;
    GameFrame *frame;

    updateCameraPose(stageScene->activeCamera);
    TransposeMatrix(&stageScene->cameraMatrix, &stageScene->viewMatrix);
    frame = &gameFrames[OVL2_CX->displayBufferIndex];
    env = frame->draw;
    x = env->ofs[0];
    y = env->ofs[1];
    w = env->clip.w;
    h = env->clip.h;

    c = stageScene;
    p = (u_long *)c->packetCursor;
    c->packetCursor += 12;
    c->drawX = x;
    c->drawY = y;
    centerX = x + (w >> 1);
    c->centerX = centerX;
    c->centerY = y + (h >> 1);
    drawX = c->drawX;
    drawY = c->drawY;
    p[2] = 0;
    p[1] = ((u32)drawY << 11) | drawX | 0xE5000000;
    addPrim((u_long *)c->activeOrderingTable + 1, p);

    /* Retail leaves the full center X in a3. The resident renderer
       treats it as a work pointer. See docs/runtime.md. */
    q = drawSceneObjects((s32)c->drawTablesPrefix, (u_long *)c->activeOrderingTable + 1, (u_long *)c->packetCursor, (s32 *)centerX);

    after = stageScene;
    restoreX = after->centerX;
    restoreY = after->centerY;
    after->packetCursor = (int)(q + 3);
    q[2] = 0;
    q[1] = ((u32)restoreY << 11) | restoreX | 0xE5000000;
    addPrim((u_long *)after->activeOrderingTable + 0xFFF, q);
}


void dispatchMenuViewerStep(void)
{
    Ovl2Gs *g = OVL2_GS;

    ((MenuAction const *)menuViewerBanks[g->viewerBank])[g->menuStep]();
}
