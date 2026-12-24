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

void (*D_8010B9F0[])(void) = {
    checkPictureResourceDisc, startPictureDiscChange, waitForPictureDiscLidOpen, pollPictureDiscChange,
    recheckPictureResourceDisc, retryPictureDiscChange,
};

void (*D_8010BA08[])(void) = {
    checkStageDiscMask, waitForStageDiscLidOpen, pollStageDiscChange, recheckStageDiscMask,
};
