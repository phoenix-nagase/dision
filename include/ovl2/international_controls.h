#ifndef OVL2_INTERNATIONAL_CONTROLS_H
#define OVL2_INTERNATIONAL_CONTROLS_H

#include "types.h"

typedef struct {
    int binding;
    short up, down, left, right, fromTop, fromBottom, x, y;
} MenuControlCell;

typedef struct {
    short phase, step;
    short subphase, substep;
    int editing, flags, options;
    u8 buttons[16], axes[4], reversed[4], sensitivity, mode;
    short selection;
    u8 profile;
    u8 pad31[3];
    int deviceKind;
    u8 axis, button, axisChoice, buttonChoice;
    u8 previousAxis, pad3D[3];
    int previousReverse, alternate;
    MenuControlCell *layouts[4];
    u8 high[4], low[4], f60[4], f64[4], rangeStep;
    u8 pad69[3];
    int slide;
    short horizontal, vertical;
    int alternateSlide;
} MenuControls;

typedef struct {
    short u, v, w, h;
    u16 cx, cy;
} MenuControlIcon;

typedef int (*MenuControlStep)(void);

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuControlCell) == 20, "control layout stride");
_Static_assert(sizeof(MenuControlIcon) == 12, "control icon stride");
_Static_assert(sizeof(MenuControls) == 0x78, "controller menu allocation");
_Static_assert(__builtin_offsetof(MenuControls, profile) == 0x30, "controller profile");
_Static_assert(__builtin_offsetof(MenuControls, layouts) == 0x48, "control layouts");
_Static_assert(__builtin_offsetof(MenuControls, slide) == 0x6C, "control list slide");
#endif

extern MenuControls *menuControls;
extern MenuControlCell menuControlLayout0[], menuControlLayout1[], menuControlLayout2[], menuControlLayout3[];
extern u8 menuControlCounts[4];
extern short menuControlAxes[4];

#endif
