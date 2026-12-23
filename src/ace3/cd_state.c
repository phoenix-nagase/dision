#include "common.h"
#include "sdk_internal.h"

CdlCB cdSyncHandler = 0;
CdlCB cdReadyHandler = 0;
int cdDebugLevel = 0;
WordByte cdDriveStatus = {0};
int cdStatusExtra = 0;
int cdLidOpenCount = 0;
CdlLOC cdLastPosition = {2, 0, 0, 0};
u8 cdLastMode = 0;
u8 cdLastCommand = 0;
