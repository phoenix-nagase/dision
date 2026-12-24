#include "common.h"
#include "ovl2/variables.h"

Ovl2Dd0 *D_80112DD0 = 0;
int D_80112DD4 = 0; /* Page arrow countdown. */
char *D_80112DD8 = 0;
unsigned char *panelMenuState = 0;

/* formatMenuSaveTime replaces spaces across all twelve bytes after formatting. */
char D_80112DE0[12] = {0};
CardHeader *cardHeader = 0;
Unk80112DF0 *menuCardState = 0;
