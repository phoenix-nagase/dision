#include "common.h"

/* Shared diagnostics used by CD_sync, CD_ready and CD_cw. */
const char cdTimeoutMessage[] = "CD timeout: ";
const char cdTimeoutState[28] = "%s:(%s) Sync=%s, Ready=%s\n";

extern char cdCommandName1B[];
extern char cdCommandName16[];
extern char cdCommandName15[];
extern char cdCommandName14[];
extern char cdCommandName13[];
extern char cdCommandName11[];
extern char cdCommandName10[];
extern char cdUnusedName[];
extern char cdCommandName0E[];
extern char cdCommandName0D[];
extern char cdCommandName0C[];
extern char cdCommandName0B[];
extern char cdCommandName0A[];
extern char cdCommandName09[];
extern char cdCommandName08[];
extern char cdCommandName07[];
extern char cdCommandName06[];
extern char cdCommandName05[];
extern char cdCommandName04[];
extern char cdCommandName03[];
extern char cdCommandName02[];
extern char cdCommandName01[];
extern char cdCommandName00[];
extern char cdInterruptName5[];
extern char cdInterruptName4[];
extern char cdInterruptName3[];
extern char cdInterruptName2[];
extern char cdInterruptName1[];
extern char cdInterruptName0[];

char *cdCommandNames[32] = {
    cdCommandName00, cdCommandName01, cdCommandName02, cdCommandName03,
    cdCommandName04, cdCommandName05, cdCommandName06, cdCommandName07,
    cdCommandName08, cdCommandName09, cdCommandName0A, cdCommandName0B,
    cdCommandName0C, cdCommandName0D, cdCommandName0E, cdUnusedName,
    cdCommandName10, cdCommandName11, cdUnusedName, cdCommandName13,
    cdCommandName14, cdCommandName15, cdCommandName16, cdUnusedName,
    cdUnusedName, cdUnusedName, cdUnusedName, cdCommandName1B,
    cdUnusedName, cdUnusedName, cdUnusedName, cdUnusedName,
};

char *cdInterruptNames[8] = {
    cdInterruptName0, cdInterruptName1, cdInterruptName2, cdInterruptName3,
    cdInterruptName4, cdInterruptName5, cdUnusedName, cdUnusedName,
};

int cdWaitsForCompletion[32] = {
    0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 1, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0,
};

int cdResetsReady[32] = {
    0, 0, 0, 1, 1, 1, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 0,
    0, 0, 0, 1, 0, 0, 0, 0,
};

int cdAckHasStatus[32] = {
    1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    0, 0, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
};

int cdParameterCount[32] = {
    0, 0, 3, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 2, 1, 0,
    0, 0, 1, 0, 1, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};
