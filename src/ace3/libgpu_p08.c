#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void CatPrim(void *tag, void *address) {
    *(int *)tag = (*(int *)tag & 0xFF000000) | ((int)address & 0xFFFFFF);
}
