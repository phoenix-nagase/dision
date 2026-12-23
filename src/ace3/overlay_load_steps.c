#include "common.h"

int func_8009B6B8(int overlay, int loadAddress);
int func_8009B7CC(int overlay, int loadAddress);

/* func_80026350 starts the overlay read, then polls until it completes. */
int (*overlayLoadSteps[2])(int, int) = {
    func_8009B6B8,
    func_8009B7CC,
};
