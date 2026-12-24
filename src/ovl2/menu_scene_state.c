#include "common.h"
#include "ovl2/variables.h"

/* Overlay setup allocates the effect workspace and the map has its own view. */
char *menuEffects = 0;
char *groundView = 0;
PictureViewer *pictureViewer = 0;
Ovl2Cur *drawScriptCursor = 0;
PictureMenuState *pictureMenuState = 0;
Ovl2List *resultsList = 0;
volatile int *menuGridState = 0;
int *menuGraphics = 0;
/* Ground bundle slot zero supplies one shade nibble per map cell. */
u8 *groundShadeMap = 0;
