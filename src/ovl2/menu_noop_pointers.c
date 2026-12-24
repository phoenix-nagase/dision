#include "common.h"

extern void menuMode4NoOp(void);

/* Six references between menuStreamRequests and menuMode4Steps.
 * No consumer is known. Mode 4 starts at the following word. */
void (*menuNoOpPointers[6])(void) = {
    menuMode4NoOp, menuMode4NoOp, menuMode4NoOp,
    menuMode4NoOp, menuMode4NoOp, menuMode4NoOp,
};
