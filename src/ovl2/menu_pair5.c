#include "common.h"

extern void initMenuBank5(void);
extern void handleMenuBank5Cancel(void);

void (*menuPhases5[2])(void) = {initMenuBank5, handleMenuBank5Cancel};
