#ifndef OVL2_MENU_BANKS_H
#define OVL2_MENU_BANKS_H

/* The PSX dispatchers call one word per step and ignore the result.
 * Preserve the individual signatures at initialization. A host caller
 * must use the actual signature, including for the second entry. */
typedef void (*MenuAction)(void);
typedef union {
    struct {
        MenuAction init;
        int (*step1)(void);
        MenuAction step2;
        MenuAction draw;
    } steps;
    MenuAction dispatch[4];
} MenuBank6;

extern const void *menuPageBanks[19];
extern MenuBank6 menuBank6;

typedef struct {
    MenuAction init;
    int (*advance)(void);
    MenuAction frame;
} RecordViewerSteps;

extern RecordViewerSteps recordViewerSteps;
extern const void *menuViewerBanks[9];

#endif
