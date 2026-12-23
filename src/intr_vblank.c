#include "common.h"

/* startIntrVSync clears eight callback words and the live VBlank count. */
int vsyncCallbackSlots[8] = {0};
