#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgpu.h"

extern Unk800BCD8C streamRequest;
extern MenuStreamRecord menuStreamRecords[31];
extern Unk800BCDA0 D_800C79A0;

Unk800BCD8C *D_800BCD8C = &streamRequest;
s32 D_800BCD90 = 0;
MenuStreamRecord *D_800BCD94 = menuStreamRecords;

/* RGB24 extends each 320-pixel page by 160 VRAM words. Save both pages. */
RECT movieBackupRect[1] = {{320, 0, 160, 256 + 240}};
Unk800BCDA0 *D_800BCDA0 = &D_800C79A0;
