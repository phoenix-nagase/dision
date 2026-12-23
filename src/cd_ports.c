#include "common.h"
#include "sdk_internal.h"

volatile unsigned char *D_80193474 = (volatile unsigned char *)0x1F801800;
volatile unsigned char *D_80193478 = (volatile unsigned char *)0x1F801801;
volatile unsigned char *D_8019347C = (volatile unsigned char *)0x1F801802;
volatile unsigned char *D_80193480 = (volatile unsigned char *)0x1F801803;
volatile unsigned int *D_80193484 = (volatile unsigned int *)0x1F801020;
volatile unsigned short *D_80193488 = (volatile unsigned short *)0x1F801C00;

extern char cdSyncResult[8];
extern const char cdBiosRevision[];

volatile unsigned char D_8019348C[3] = {0};
CdBiosDebug cdBiosDebug = {
    D_8019348C, cdSyncResult, &cdLastCommand, &cdDriveStatus, &cdLastPosition, cdBiosRevision
};
