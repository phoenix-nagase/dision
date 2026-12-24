#include "common.h"

extern void checkPictureResourceDisc(void);
extern void startPictureDiscChange(void);
extern void waitForPictureDiscLidOpen(void);
extern void pollPictureDiscChange(void);
extern void recheckPictureResourceDisc(void);
extern void retryPictureDiscChange(void);
extern void checkStageDiscMask(void);
extern void waitForStageDiscLidOpen(void);
extern void pollStageDiscChange(void);
extern void recheckStageDiscMask(void);

void (*pictureDiscSteps[])(void) = {
    checkPictureResourceDisc, startPictureDiscChange, waitForPictureDiscLidOpen, pollPictureDiscChange,
    recheckPictureResourceDisc, retryPictureDiscChange,
};

void (*stageDiscMaskSteps[])(void) = {
    checkStageDiscMask, waitForStageDiscLidOpen, pollStageDiscChange, recheckStageDiscMask,
};
