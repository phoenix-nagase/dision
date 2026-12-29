#include "common.h"

typedef int (*MenuLoadStep)(void);

extern int bindMenuLoadingList(void);
extern int startMenuLoadAnimation(void);

MenuLoadStep menuLoadOpening[] = {
    bindMenuLoadingList, startMenuLoadAnimation
};

extern int measureMenuLoad(void);

MenuLoadStep menuLoadMeasure[] = {
    measureMenuLoad
};

extern int requestMissionMenuAssets(void);
extern int pollMissionMenuAssets(void);
extern int initMissionMenuAssets(void);
extern int uploadMissionMenuAssets(void);

MenuLoadStep menuLoadMission[] = {
    requestMissionMenuAssets, pollMissionMenuAssets, initMissionMenuAssets, uploadMissionMenuAssets
};

extern int requestCommonMenuAssets(void);
extern int pollCommonMenuAssets(void);
extern int initCommonMenuAssets(void);
extern int uploadCommonMenuAssets(void);
extern int stepMenuLoadAnimation(void);

MenuLoadStep menuLoadCommon[] = {
    requestCommonMenuAssets, pollCommonMenuAssets, initCommonMenuAssets, uploadCommonMenuAssets, stepMenuLoadAnimation
};

extern int finishMenuLoad(void);

MenuLoadStep menuLoadFinish[] = {
    finishMenuLoad
};

MenuLoadStep *menuLoadSteps[5] = {
    menuLoadOpening, menuLoadMeasure, menuLoadMission, menuLoadCommon, menuLoadFinish
};
