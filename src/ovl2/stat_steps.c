#include "common.h"

extern void func_800F9E68(void);
extern void func_800F9EC8(void);
extern void func_800FA4E4(void);
extern void func_800FA860(void);
extern void func_800FA8E0(void);
extern void func_800FAA48(void);
extern void initStatPanel(void);
extern void runStatPanel(void);

/* The panel's own state is the first halfword at D_80112E10. */
void (*statPanelSteps[6])(void) = {
    func_800F9E68, func_800F9EC8, func_800FA4E4,
    func_800FA860, func_800FA8E0, func_800FAA48
};

/* The outer dispatcher selects this pair with menu index 2. */
void (*statPanelHandlers[2])(void) = {
    initStatPanel, runStatPanel
};
