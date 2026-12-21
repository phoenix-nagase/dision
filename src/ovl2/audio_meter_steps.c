extern void initAudioMeter(void);
extern void stepAudioMeter(void);

void (*audioMeterSteps[2])(void) = {initAudioMeter, stepAudioMeter};
