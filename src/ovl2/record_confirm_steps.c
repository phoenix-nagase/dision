extern void finishRecordConfirmSetup(unsigned char *);
extern void handleRecordConfirmInput(unsigned char *);

/* Bank 9 waits for the record resources, then handles confirm or cancel. */
void (*recordConfirmSteps[2])(unsigned char *) = {finishRecordConfirmSetup, handleRecordConfirmInput};
