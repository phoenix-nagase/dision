#include "common.h"
#include "structs.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "psyq/libgpu.h"

extern void *movieDisplayState;
#define ovl3Display ((Ovl3State *)movieDisplayState)
extern GameDisplayState *gameDisplayState;
extern DisplayControl *displayControl;
extern MenuStreamRecord *menuStreamTable;
extern void *allocResidentBytes(int);

int initCreditsScene(void)
{
    DisplayControl *flags;

    if (gameDisplayState->displayBufferIndex == 0)
        return 0;
    flags = displayControl;
    flags->clearR = 0;
    flags->displayMode = 1;
    flags->vsyncMode = 0;
    displayControl->clearG = 0;
    displayControl->clearB = 0;
    displayControl->requestFlags |= 9;
    gameDisplayState->flags |= 0x10000000;
    movieDisplayState = allocResidentBytes(sizeof(Ovl3State));
    ovl3Display->packets[0] = allocResidentBytes(CREDITS_PACKET_BYTES);
    ovl3Display->packets[1] = allocResidentBytes(CREDITS_PACKET_BYTES);
    ovl3Display->width = 0x140;
    ovl3Display->state = 0;
    ovl3Display->height = 0xF0;
    ovl3Display->streamId = menuStreamTable[CREDITS_STREAM].streamId;
    ovl3Display->f5C = 0;
    {
        RECT rect = { 0x140, 0, 0xA0, 0x200 };
        RECT clear;

        ovl3Display->leftVramBackup = allocResidentBytes(0x28000);
        StoreImage(&rect, ovl3Display->leftVramBackup);
        rect.x = 0x1E0;
        rect.y = 0x100;
        rect.w = 0x60;
        rect.h = 0x100;
        ovl3Display->rightVramBackup = allocResidentBytes(0xC000);
        StoreImage(&rect, ovl3Display->rightVramBackup);
        clear.x = 0;
        clear.y = 0;
        clear.w = 0x1E0;
        clear.h = 0xF0;
        ClearImage(&clear, 0, 0, 0);
        clear.x = 0;
        clear.y = 0x100;
        ClearImage(&clear, 0, 0, 0);
    }
    DrawSync(0);
    ovl3UploadImages();
    ovl3Display->start = gameDisplayState->presentationCount;
    ovl3Display->f68 = 1;
    initCreditsMarker(&ovl3Display->marker);
    initCreditsPictures(&ovl3Display->records);
    return 0x04000000;
}
