#include "common.h"
#include "sdk_internal.h"

int func_80135F68(PadPort *);
int func_80135FB0(PadPort *);
int func_80136088(PadPort *);
int func_80136148(PadPort *);
int func_801361D4(PadPort *);

int (*padSerialSteps[5])(PadPort *) = {
    func_80135F68, func_80135FB0, func_80136088, func_80136148, func_801361D4
};
