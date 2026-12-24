extern void func_800D911C(unsigned char *);
extern void stepControlCalibration(unsigned char *);

/* Bank 2 receives panelMenuState, which both steps read through the global. */
void (*calibrationSteps[2])(unsigned char *) = {func_800D911C, stepControlCalibration};
