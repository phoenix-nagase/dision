extern void func_800DDFA4(unsigned char *);
extern void func_800DE078(unsigned char *);

/* Bank 9 waits for the record resources, then handles confirm or cancel. */
void (*recordConfirmSteps[2])(unsigned char *) = {func_800DDFA4, func_800DE078};
