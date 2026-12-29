#include "common.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_card.h"
#include "ovl2/international_storage.h"

/* These zeroed records occupy space in the overlay image. The card header
 * and TIM transfer state have different sizes on the two releases. */
MenuSaveState menuCardStorage = {0};
MenuTimBatch menuTimStorage = {0};
MenuLoad menuLoadStorage = {0};
