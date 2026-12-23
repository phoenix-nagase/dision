#include "common.h"

/* startIntrVSync sets timer 1 mode to 0x100. */
volatile unsigned int *timer1ModeReg = (volatile unsigned int *)0x1F801114;
