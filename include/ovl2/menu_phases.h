#ifndef OVL2_MENU_PHASES_H
#define OVL2_MENU_PHASES_H

typedef struct {
    int (*init)(void);
    void (*select)(void);
    int (*singlePicture)(void);
    void (*reload)(void);
    void (*open)(void);
    void (*cancel)(void);
} MenuPhases3;

typedef struct {
    int (*init)(void);
    void (*update)(void);
    void (*startLoad)(void);
    void (*load)(void);
} MenuPhases4;

extern void (*menuChoicePhases[2])(void);
extern void (*menuPhases1[2])(void);
extern void (*menuPhases2[2])(void);
extern MenuPhases3 menuPhases3;
extern MenuPhases4 menuPhases4;
extern void (*menuPhases5[2])(void);
extern const void *menuPhaseBanks[6];

/* PSX call view only. The caller discards v0. Native code must use each
 * entry's declared signature, including the void callbacks. */
typedef int (*MenuPhaseDispatch)(void);

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(MenuPhases3) == 0x18, "menu phase bank 3");
_Static_assert(sizeof(MenuPhases4) == 0x10, "menu phase bank 4");
_Static_assert(sizeof(menuPhaseBanks) == 0x18, "menu phase directory");
#endif

#endif
