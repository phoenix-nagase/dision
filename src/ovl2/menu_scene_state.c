#include "common.h"
#include "ovl2/variables.h"

/* Overlay setup allocates the effect workspace and the map has its own view. */
char *D_80112DA8 = 0;
char *D_80112DAC = 0;
Unk80112DB0 *D_80112DB0 = 0;
Ovl2Cur *D_80112DB4 = 0;
Ovl2Db8 *D_80112DB8 = 0;
Ovl2List *D_80112DBC = 0;
volatile int *D_80112DC0 = 0;
int *D_80112DC4 = 0;
/* Ground bundle slot zero supplies the packed height samples. */
u8 *D_80112DC8 = 0;
