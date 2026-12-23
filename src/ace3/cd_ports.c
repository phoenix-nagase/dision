#include "common.h"
#include "sdk_internal.h"

volatile unsigned char *cdReg0 = (volatile unsigned char *)0x1F801800;
volatile unsigned char *cdReg1 = (volatile unsigned char *)0x1F801801;
volatile unsigned char *cdReg2 = (volatile unsigned char *)0x1F801802;
volatile unsigned char *cdReg3 = (volatile unsigned char *)0x1F801803;
volatile unsigned int *cdCommonDelay = (volatile unsigned int *)0x1F801020;
volatile unsigned short *cdSpuRegs = (volatile unsigned short *)0x1F801C00;

extern char cdSyncResult[8];
extern const char cdBiosRevision[];

volatile unsigned char cdInterruptStatus[3] = {0};
CdBiosDebug cdBiosDebug = {
    cdInterruptStatus, cdSyncResult, &cdLastCommand, &cdDriveStatus, &cdLastPosition, cdBiosRevision
};
