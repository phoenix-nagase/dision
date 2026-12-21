#ifndef OVL2_MENU_LIST_H
#define OVL2_MENU_LIST_H

typedef struct {
    int count;
    unsigned char flags[8]; /* Two script values per page. */
} MenuDetail;

extern void (*menuChoiceSteps[3])(void);
extern int detailResourceIds[62];
extern MenuDetail menuDetails[62];

#endif
