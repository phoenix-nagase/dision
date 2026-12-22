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

extern MapPhases mapPhaseSteps;

#endif
