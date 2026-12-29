#include "ace3/scene_render.h"

/* Shared common with overlay_pending.c for GP-relative accesses. */
int overlayReadPending;

DisplayControl *displayControl;

int overlayCopyMode = 0;
int requestedOverlay = 0;
RECT overlayClearRect = {0, 240, 320, 16};

void clearOverlayReadPending(s32 result)
{
    overlayReadPending = 0;
}

int beginOverlayLoad(int a0, int a1)
{
    int h;

    displayControl->vsyncMode = 0;
    displayControl->requestFlags |= 5;
    if (displayControl->displayMode == 0)
    {
        h = RENDER_HEIGHT;
        if (gameDisplayState->displayBufferIndex != 0)
        {
            gameDisplayState->framePacketCursor = queueVramCopy(
                (u_long *)gameDisplayState->frameOrderingTableTail,
                gameDisplayState->framePacketCursor, 0, 0x100, 0, 0, 0x140, h);
        }
        else
        {
            gameDisplayState->framePacketCursor = queueVramCopy(
                (u_long *)gameDisplayState->frameOrderingTableTail,
                gameDisplayState->framePacketCursor, 0, 0, 0, 0x100, 0x140, h);
        }
        overlayCopyMode = 1;
    }
    else if (displayControl->displayMode == 1)
    {
        overlayCopyMode = 2;
    }
    else
    {
        overlayCopyMode = 0;
    }
    requestedOverlay = a0;
    overlayReadPending = 1;
    enqueueOverlayRead(a0, a1, clearOverlayReadPending);
    return 0x4000000;
}

int pollOverlayLoad(int overlay, int loadAddress)
{
    int t;
    RECT *r;

    if (getActiveStreamId() == requestedOverlay)
    {
        r = (RECT *)0x1F800000;
        t = getStreamReadProgress(0);
        switch (overlayCopyMode)
        {
        case 1:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = RENDER_HEIGHT;
            gameDisplayState->framePacketCursor = drawSignedFadeRect(
                gameDisplayState->frameOrderingTable,
                gameDisplayState->framePacketCursor, (u_long *)0x1F800000, -t);
            break;
        case 2:
            r->x = 0;
            r->y = 0;
            r->w = 0x140;
            r->h = 2 * RENDER_HEIGHT;
            gameDisplayState->framePacketCursor = drawSignedFadeRect(
                gameDisplayState->frameOrderingTable,
                gameDisplayState->framePacketCursor, (u_long *)0x1F800000, -t);
            break;
        }
    }
    if (overlayReadPending != 0)
    {
        return 0;
    }
#ifndef REGION_EUR
    if (displayControl->displayMode == 0)
    {
        VSync(0);
        ClearImage(&overlayClearRect, 0, 0, 0);
        DrawSync(0);
    }
#endif
    displayControl->clearR = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 8;
    return 0x2000000;
}

void clearAssetReadPending(s32 result)
{
    gameDisplayState->assetReadPending = 0;
}
