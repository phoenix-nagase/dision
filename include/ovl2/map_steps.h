#ifndef OVL2_MAP_STEPS_H
#define OVL2_MAP_STEPS_H

typedef void (*MapStep)(void);
typedef struct {
    MapStep first, second;
    int (*third)(void);
} MapMiddle;

typedef struct {
    MapStep *intro;
    MapMiddle *middle;
    MapStep *exit;
} MapPhases;

typedef struct {
    int (*init)(void);
    MapStep frame;
} MapScreenSteps;

extern MapStep mapIntroSteps[2];
extern MapScreenSteps mapScreenSteps;
extern MapPhases mapPhaseSteps;

#endif
