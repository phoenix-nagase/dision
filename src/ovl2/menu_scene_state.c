#include "common.h"
#include "ovl2/variables.h"

/* Overlay setup allocates the effect workspace and the map has its own view. */
char *D_80112DA8 = 0;
char *D_80112DAC = 0;
Unk80112DB0 *D_80112DB0 = 0;
Ovl2Cur *D_80112DB4 = 0;
Ovl2Db8 *D_80112DB8 = 0;
Ovl2List *D_80112DBC = 0;
volatile int *menuGridState = 0;
int *menuGraphics = 0;
/* Ground bundle slot zero supplies one shade nibble per map cell. */
u8 *groundShadeMap = 0;
