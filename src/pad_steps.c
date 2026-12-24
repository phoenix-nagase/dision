#include "common.h"
#include "sdk_internal.h"

int beginPadTransfer(PadPort *);
int sendPadSerialCommand(PadPort *);
int readPadReplyId(PadPort *);
int checkPadReplyAck(PadPort *);
int finishPadTransfer(PadPort *);

int (*padSerialSteps[5])(PadPort *) = {
    beginPadTransfer, sendPadSerialCommand, readPadReplyId, checkPadReplyAck, finishPadTransfer
};
