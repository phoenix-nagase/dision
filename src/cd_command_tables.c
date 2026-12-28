#include "common.h"
#include "sdk_internal.h"

/* Shared diagnostics used by CD_sync, CD_ready and CD_cw. */
const char cdTimeoutMessage[] = "CD timeout: ";
const char cdTimeoutState[28] = "%s:(%s) Sync=%s, Ready=%s\n";

extern const char cdCommandName1B[];
extern const char cdCommandName16[];
extern const char cdCommandName15[];
extern const char cdCommandName14[];
extern const char cdCommandName13[];
extern const char cdCommandName11[];
extern const char cdCommandName10[];
extern const char cdUnusedName[];
extern const char cdCommandName0E[];
extern const char cdCommandName0D[];
extern const char cdCommandName0C[];
extern const char cdCommandName0B[];
extern const char cdCommandName0A[];
extern const char cdCommandName09[];
extern const char cdCommandName08[];
extern const char cdCommandName07[];
extern const char cdCommandName06[];
extern const char cdCommandName05[];
extern const char cdCommandName04[];
extern const char cdCommandName03[];
extern const char cdCommandName02[];
extern const char cdCommandName01[];
extern const char cdCommandName00[];
extern const char cdInterruptName5[];
extern const char cdInterruptName4[];
extern const char cdInterruptName3[];
extern const char cdInterruptName2[];
extern const char cdInterruptName1[];
extern const char cdInterruptName0[];

const char *cdCommandNames[32] = {
    cdCommandName00, cdCommandName01, cdCommandName02, cdCommandName03,
    cdCommandName04, cdCommandName05, cdCommandName06, cdCommandName07,
    cdCommandName08, cdCommandName09, cdCommandName0A, cdCommandName0B,
    cdCommandName0C, cdCommandName0D, cdCommandName0E, cdUnusedName,
    cdCommandName10, cdCommandName11, cdUnusedName, cdCommandName13,
    cdCommandName14, cdCommandName15, cdCommandName16, cdUnusedName,
    cdUnusedName, cdUnusedName, cdUnusedName, cdCommandName1B,
    cdUnusedName, cdUnusedName, cdUnusedName, cdUnusedName,
};

const char *cdInterruptNames[8] = {
    cdInterruptName0, cdInterruptName1, cdInterruptName2, cdInterruptName3,
    cdInterruptName4, cdInterruptName5, cdUnusedName, cdUnusedName,
};

int cdWaitsForCompletion[32] = {
    0, 0, 0, 0, 0, 0, 0, 1,
    1, 1, 1, 0, 0, 0, 0, 0,
    0, 0, 1, 0, 0, 1, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0,
};

CdCommandInfo cdCommandInfo = {
    { /* resetsReady */
        0, 0, 0, 1, 1, 1, 1, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 1, 1, 0,
        0, 0, 0, 1, 0, 0, 0, 0,
    },
    { /* ackHasStatus */
        1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
        0, 0, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1,
    },
    { /* parameterCount */
        0, 0, 3, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 2, 1, 0,
        0, 0, 1, 0, 1, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
    },
};
