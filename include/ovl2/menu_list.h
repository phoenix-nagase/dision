#ifndef OVL2_MENU_LIST_H
#define OVL2_MENU_LIST_H

typedef struct {
    int count;
    unsigned char flags[8]; /* Two script values per page. */
} MenuDetail;

extern void (*menuChoiceSteps[3])(void);
extern int detailResourceIds[62];
extern MenuDetail menuDetails[62];

/* Both searches use only rows 0 through 61. */
extern unsigned char detailStages[66][4];
extern short detailPictures[66][8];

#endif
