#include "common.h"
#include "ovl2/variables.h"

DetailPageState *detailPageState = 0;
int pageArrowFrames = 0; /* Page arrow countdown. */
char *audioMeter = 0;
unsigned char *panelMenuState = 0;

/* formatMenuSaveTime replaces spaces across all twelve bytes after formatting. */
char menuSaveTimeText[12] = {0};
CardHeader *cardHeader = 0;
MenuCardState *menuCardState = 0;
