#include "common.h"
#include "ovl2/picture_banks.h"

extern void initPictureList(void);
extern void initStagePictureList(void);
extern void initSinglePicture(void);
extern void stepPictureListFadeIn(void);
extern void stepStagePictureFadeIn(void);
extern void advancePictureListAfterEffect(void);
extern void waitForPictureListDrawSlot(void);
extern void waitForStagePictureDrawSlot(void);
extern void stepPictureFrameOpening(void);
extern int prepareLoadedPicture(void);
extern void queuePictureIntroStream(void *);
extern int stepPictureIntroStream(void);
extern void waitForPictureRamp(void);
extern int startPicturePresentation(void *);
extern void waitForPictureStreamStart(void *);
extern void updatePictureDisplay(void *);
extern int queuePreviousPictureRequest(void *);
extern int chooseNextPictureStep(void);
extern void advancePictureTransition(void *);
extern int finishPictureList(void);
extern int finishStagePictureList(void);
extern void finishSinglePicture(void);

/* Banks 5 and 7 of the menu directory at 0x8010B1E8. */
PictureListBank pictureListBank = {{
    {
        initPictureList, stepPictureListFadeIn, advancePictureListAfterEffect, waitForPictureListDrawSlot,
        stepPictureFrameOpening, prepareLoadedPicture, queuePictureIntroStream, stepPictureIntroStream,
        waitForPictureRamp, startPicturePresentation, waitForPictureStreamStart, updatePictureDisplay,
        queuePreviousPictureRequest, chooseNextPictureStep, advancePictureTransition
    },
    finishPictureList
}};

PictureListBank stagePictureBank = {{
    {
        initStagePictureList, stepStagePictureFadeIn, advancePictureListAfterEffect, waitForStagePictureDrawSlot,
        stepPictureFrameOpening, prepareLoadedPicture, queuePictureIntroStream, stepPictureIntroStream,
        waitForPictureRamp, startPicturePresentation, waitForPictureStreamStart, updatePictureDisplay,
        queuePreviousPictureRequest, chooseNextPictureStep, advancePictureTransition
    },
    finishStagePictureList
}};

/* dispatchSinglePictureStep forwards the return register. The single viewer starts
 * at step 0 and its initializer advances directly to step 4. */
SinglePictureBank singlePictureBank = {{
    {
        initSinglePicture, 0, 0, waitForStagePictureDrawSlot,
        stepPictureFrameOpening, prepareLoadedPicture, queuePictureIntroStream, stepPictureIntroStream,
        waitForPictureRamp, startPicturePresentation, waitForPictureStreamStart, updatePictureDisplay,
        queuePreviousPictureRequest, chooseNextPictureStep, advancePictureTransition
    },
    finishSinglePicture
}};
