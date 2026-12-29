#include "types.h"

/* Same five language slots as the title's loading screen. */
extern char loadingText[];
char *loadingLabels[5] = {
    loadingText + 0x44, loadingText + 0x38, loadingText + 0x20,
    loadingText + 0x14, loadingText,
};
