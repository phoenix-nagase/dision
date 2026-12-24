#include "common.h"
#include "structs.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "psyq/libgpu.h"

extern void *D_800BD050;
#define ovl3Display ((Ovl3State *)D_800BD050)
extern GameDisplayState *gameDisplayState;
extern Unk800BCE48 *D_800BCE48;
extern MenuStreamRecord *D_800BCD94;
extern void *allocResidentBytes(int);

int func_8011BB7C(void)
{
    Unk800BCE48 *flags;

    if (gameDisplayState->f4 == 0)
        return 0;
    flags = D_800BCE48;
    flags->f10 = 0;
    flags->f4 = 1;
    flags->f14 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 9;
    gameDisplayState->f0 |= 0x10000000;
    D_800BD050 = allocResidentBytes(sizeof(Ovl3State));
    ovl3Display->packets[0] = allocResidentBytes(0x2000);
    ovl3Display->packets[1] = allocResidentBytes(0x2000);
    ovl3Display->width = 0x140;
    ovl3Display->state = 0;
    ovl3Display->height = 0xF0;
    ovl3Display->f58 = D_800BCD94[30].streamId;
    ovl3Display->f5C = 0;
    {
        RECT rect = { 0x140, 0, 0xA0, 0x200 };
        RECT clear;

        ovl3Display->f60 = allocResidentBytes(0x28000);
        StoreImage(&rect, ovl3Display->f60);
        rect.x = 0x1E0;
        rect.y = 0x100;
        rect.w = 0x60;
        rect.h = 0x100;
        ovl3Display->f64 = allocResidentBytes(0xC000);
        StoreImage(&rect, ovl3Display->f64);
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
    ovl3Display->start = gameDisplayState->f24;
    ovl3Display->f68 = 1;
    func_8011B328(&ovl3Display->marker);
    func_8011B39C(&ovl3Display->records);
    return 0x04000000;
}
