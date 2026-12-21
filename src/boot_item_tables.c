#include "common.h"

/* The first three height thresholds govern expansion. The last two
   govern contraction, with the final step gated by the frame counter. */
int bootHeightTargets[5] = {48, 60, 70, 60, 48};
int bootHeightSteps[5] = {8, 4, 2, -1, -1};

/* The curve shifts each row horizontally. The extra row offsets apply
   only during the half-open interval starting at bootStripeStart. */
int bootCurveTargets[4] = {-48, 92, -8, 0};
int bootCurveSteps[4] = {-6, 14, -10, 2};
/* FAKE(var): unsized array declarations in the caller keep both
   timing reads inside the row loop. Each occupies one word here. */
int bootStripeStart[] = {45};
int bootStripeDuration[] = {20};

/* Nine transitions select among the ten CLUTs initialized at startup. */
int bootPaletteFrames[9] = {8, 15, 20, 30, 40, 45, 55, 60, 65};

/* Four 4-bit pixels per VRAM word. The five uploads are consecutive in
   the source image even though their destinations occupy two VRAM rows. */
enum {
    ROWS = 48,
    W0 = 16, W1 = 17, W2 = 22, W3 = 15, W4 = 21,
    IMAGE1 = W0 * ROWS / 2,
    IMAGE2 = IMAGE1 + W1 * ROWS / 2,
    IMAGE3 = IMAGE2 + W2 * ROWS / 2,
    IMAGE4 = IMAGE3 + W3 * ROWS / 2
};

int bootItemPixelWidths[5] = {4 * W0, 4 * W1, 4 * W2, 4 * W3, 4 * W4};
int bootItemPixelHeights[5] = {ROWS, ROWS, ROWS, ROWS, ROWS};
int bootItemWordWidths[5] = {W0, W1, W2, W3, W4};
int bootItemHeights[5] = {ROWS, ROWS, ROWS, ROWS, ROWS};
int bootItemX[5] = {960, 976, 993, 983, 962};
int bootItemY[5] = {0, 0, 0, 64, 64};

extern u_long bootItemImages[];
u_long *bootItemPixels[5] = {
    bootItemImages, bootItemImages + IMAGE1, bootItemImages + IMAGE2,
    bootItemImages + IMAGE3, bootItemImages + IMAGE4
};
