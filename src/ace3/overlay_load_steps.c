#include "common.h"

int beginOverlayLoad(int overlay, int loadAddress);
int pollOverlayLoad(int overlay, int loadAddress);

/* dispatchSceneStep starts the overlay read, then polls until it completes. */
int (*overlayLoadSteps[2])(int, int) = {
    beginOverlayLoad,
    pollOverlayLoad,
};
