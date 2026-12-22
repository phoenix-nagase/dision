#include "common.h"

/* The polling calls and the interrupt handler share these eight-byte replies. */
char cdSyncResult[8];
char cdReadyResult[8];
char cdEndResult[8];

int cdTimeoutFrame;
int cdTimeoutPolls;
const char *cdTimeoutCaller;
