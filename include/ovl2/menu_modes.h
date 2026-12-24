#ifndef OVL2_MENU_MODES_H
#define OVL2_MENU_MODES_H

typedef struct {
    void (*step0)(void);
    void (*step1)(void);
    void (*step2)(void);
    void (*step3)(void);
    void (*step4)(void);
    void (*step5)(void);
    int (*step6)(void);
} MenuMode0Steps;

typedef struct {
    void (*step0)(void);
    int (*step1)(void);
} MenuMode1Steps;

typedef struct {
    void (*step0)(void);
    int (*step1)(void);
    void (*step2)(void);
    void (*step3)(void);
    void (*step4)(void);
    void (*step5)(void);
    int (*step6)(void);
    void (*step7)(void);
} MenuMode3Steps;

typedef struct {
    void (*step0)(void);
    void (*step1)(void);
    void (*step2)(void);
    int (*step3)(void);
} MenuMode6Steps;

extern MenuMode0Steps menuMode0Steps;
extern MenuMode1Steps menuMode1Steps;
extern void (*calibrationSteps[2])(unsigned char *);
extern MenuMode3Steps menuMode3Steps;
extern void (*menuMode4Steps[1])(void);
extern void (*resultsListSteps[2])(void);
extern MenuMode6Steps menuMode6Steps;
extern void (*audioMeterSteps[2])(void);
extern void (*previewSteps[7])(void);
extern void (*recordConfirmSteps[2])(unsigned char *);
extern void (*menuFadeSteps[4])(void);
extern const void *menuModeBanks[11];

/* The PSX dispatcher passes the context and ignores v0. Native callers
 * must use each slot's declared arguments and return type. */
typedef void (*MenuModeDispatch)(unsigned char *);

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuMode0Steps) == 0x1C, "menu mode 0");
_Static_assert(sizeof(MenuMode1Steps) == 0x08, "menu mode 1");
_Static_assert(sizeof(MenuMode3Steps) == 0x20, "menu mode 3");
_Static_assert(sizeof(MenuMode6Steps) == 0x10, "menu mode 6");
_Static_assert(sizeof(menuModeBanks) == 0x2C, "menu mode directory");
#endif

#endif
