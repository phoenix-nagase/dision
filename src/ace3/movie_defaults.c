#include "common.h"
#include "ace3/structs.h"
#include "ace3/viewport.h"
#include "psyq/libgpu.h"

extern StreamRequest streamRequest;
extern MenuStreamRecord menuStreamRecords[];
extern MovieInputState movieInputStorage;

StreamRequest *streamRequestPtr = &streamRequest;
s32 movieUploadPage = 0;
MenuStreamRecord *menuStreamTable = menuStreamRecords;

/* RGB24 extends each 320-pixel page by 160 VRAM words. Save both pages. */
RECT movieBackupRect[1] = {{320, 0, 160, 256 + RENDER_HEIGHT}};
MovieInputState *movieInputState = &movieInputStorage;
