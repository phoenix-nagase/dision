#include "common.h"
#include "sdk_internal.h"

volatile unsigned char *D_800B6520 = (volatile unsigned char *)0x1F801800;
volatile unsigned char *D_800B6524 = (volatile unsigned char *)0x1F801801;
volatile unsigned char *D_800B6528 = (volatile unsigned char *)0x1F801802;
volatile unsigned char *D_800B652C = (volatile unsigned char *)0x1F801803;
volatile unsigned int *D_800B6530 = (volatile unsigned int *)0x1F801020;
volatile unsigned short *D_800B6534 = (volatile unsigned short *)0x1F801C00;

extern char cdSyncResult[8];
extern const char cdBiosRevision[];

volatile unsigned char D_800B6538[3] = {0};
CdBiosDebug cdBiosDebug = {
    D_800B6538, cdSyncResult, &cdLastCommand, &cdDriveStatus, &cdLastPosition, cdBiosRevision
};
