extern void func_800D911C(unsigned char *);
extern void func_800DA444(unsigned char *);

/* Bank 2 receives D_80112DDC, which both steps read through the global. */
void (*calibrationSteps[2])(unsigned char *) = {func_800D911C, func_800DA444};
