#include "common.h"

extern void idlePanelLoad(void);
extern void queueResultsListRead(void);
extern void waitForResultsListRead(void);
extern void queueRecordConfirmRead(void);
extern void waitForRecordConfirmRead(void);

void (*panelLoadSteps[])(void) = {
    idlePanelLoad, queueResultsListRead, waitForResultsListRead, queueRecordConfirmRead,
    waitForRecordConfirmRead,
};
