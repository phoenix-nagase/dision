#ifndef OVL2_PICTURE_BANKS_H
#define OVL2_PICTURE_BANKS_H

/* All three viewers share the slot types up to the final step. */
typedef struct {
    void (*init)(void);
    void (*step1)(void);
    void (*step2)(void);
    void (*step3)(void);
    void (*step4)(void);
    int (*step5)(void);
    void (*step6)(void *);
    int (*step7)(void);
    void (*step8)(void);
    int (*step9)(void *);
    void (*step10)(void *);
    void (*step11)(void *);
    int (*step12)(void *);
    int (*step13)(void);
    void (*step14)(void *);
} PictureStepPrefix;

/* The dispatch views preserve the two PSX call sites. Host callers must
 * use the individual signatures and skip null entries. */
typedef union {
    struct {
        PictureStepPrefix prefix;
        int (*finish)(void);
    } steps;
    void (*dispatch[16])(void);
} PictureListBank;

typedef union {
    struct {
        PictureStepPrefix prefix;
        void (*finish)(void);
    } steps;
    int (*dispatch[16])(void);
} SinglePictureBank;

extern PictureListBank pictureListBank;
extern PictureListBank stagePictureBank;
extern SinglePictureBank singlePictureBank;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(PictureStepPrefix) == 0x3C, "picture finish offset");
_Static_assert(sizeof(PictureListBank) == 0x40, "picture list bank");
_Static_assert(sizeof(SinglePictureBank) == 0x40, "single picture bank");
#endif

#endif
