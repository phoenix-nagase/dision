#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

/* HASM: hand-written assembly */

int _card_clear(int value) {
    _new_card();
    _card_write(value, 0x3F, 0);
}
