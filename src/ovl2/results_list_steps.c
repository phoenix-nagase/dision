extern void initResultsList(void);
extern void stepResultsList(void);

void (*resultsListSteps[2])(void) = {initResultsList, stepResultsList};
