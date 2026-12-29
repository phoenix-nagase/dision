#include "common.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_menu_page1.h"

void resetMenuPageItems(void)
{
    int i;

    for (i = 0; i < 32; i++) {
        MenuPageItem *item = &menuPage1->items[i];
        item->flags = 0;
        item->f8 = 0;
        item->fA = 0;
        item->f6 = -1;
        item->f1E = -1;
        item->f20 = -1;
    }
}

void resetMenuPageObjects(void)
{
    int i;

    menuPage1->selectedObject = 0;
    for (i = 0; i < 8; i++) {
        MenuPageObject *obj = &menuPage1->objects[i];
        obj->flags = 0;
        obj->itemIndex = 0;
        obj->value = 0;
        obj->fA = 0;
        obj->f8 = 0;
        obj->f6 = 0;
        setMenuEntryValue(i + 1, 0);
    }
}

void resetMenuPageCounters(void)
{
    menuPage1->moveSpeed = 0;
    menuPage1->moveFrames = 0;
    menuPage1->f530 = 0;
    menuPage1->heading = 0;
    menuPage1->f534 = 0;
}
