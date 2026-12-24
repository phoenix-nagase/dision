#include "common.h"
#include "psyq/stdio.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int CD_init(void);
extern int CD_initvol(void);

extern CdlCB cdReadCompletion;
extern int cdReadModeFlags;
int tryCdInit(void);

void deliverCdSyncEvent(u_char reason, u_char *result);
void deliverCdReadyEvent(u_char reason, u_char *result);
void deliverCdReadCompletionEvent(u_char reason, u_char *result);

int CdInit(void)
{
    int retries = 4;

    while (tryCdInit() != 1) {
        if (!retries--) {
            printf("CdInit: Init failed\n");
            return 0;
        }
    }
    cdSyncHandler = deliverCdSyncEvent;
    cdReadyHandler = deliverCdReadyEvent;
    cdReadCompletion = deliverCdReadCompletionEvent;
    cdReadModeFlags = 0;
    return 1;
}

int tryCdInit(void)
{
    if (CD_init() != 0)
        return 0;
    return CD_initvol() == 0;
}

/* def_cbsync */
/* Three wrappers that forward one fixed pair of arguments. The last two are
   byte-identical to each other. */
void deliverCdSyncEvent(u_char reason, u_char *result) {
    DeliverEvent(0xF0000003, 0x20);
}

/* def_cbready */
void deliverCdReadyEvent(u_char reason, u_char *result) {
    DeliverEvent(0xF0000003, 0x40);
}

/* Read completion signals the same event as data ready. */
void deliverCdReadCompletionEvent(u_char reason, u_char *result) {
    DeliverEvent(0xF0000003, 0x40);
}
