#include "common.h"

#ifndef REGION_INTERNATIONAL
/* Initial row curve shared by the items and banner. */
int bootInitialCurve = 132;
#endif

int bootPaletteX = 0;
int bootPaletteY = 485;

/* The 4-bit banner packs four pixels per VRAM word. */
int bootBannerWidth = 192;
int bootBannerHeight = 12;
int bootBannerWordWidth = 48;
int bootBannerRows = 12;
int bootBannerX = 960;
int bootBannerY = 128;
int bootBannerClutX = 0;
int bootBannerClutY = 486;
