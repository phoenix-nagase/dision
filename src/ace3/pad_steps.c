#include "common.h"
#include "sdk_internal.h"

int func_8009C6E0(PadPort *);
int func_8009C728(PadPort *);
int func_8009C800(PadPort *);
int func_8009C8AC(PadPort *);
int func_8009C970(PadPort *);

int (*padSerialSteps[5])(PadPort *) = {
    func_8009C6E0, func_8009C728, func_8009C800, func_8009C8AC, func_8009C970
};
