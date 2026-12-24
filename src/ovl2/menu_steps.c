#include "common.h"

extern void idlePanelLoad(void);
extern void queueResultsListRead(void);
extern void waitForResultsListRead(void);
extern void queueRecordConfirmRead(void);
extern void waitForRecordConfirmRead(void);

void (*D_8010AC6C[])(void) = {
    idlePanelLoad, queueResultsListRead, waitForResultsListRead, queueRecordConfirmRead,
    waitForRecordConfirmRead,
};
