#include "ovl2/debrief.h"

const char *debriefUnitLabels[48] = {
    debriefLabelText.labelNON, debriefLabelText.labelFA18I, debriefLabelText.labelF16XF,
    debriefLabelText.labelF16XA, debriefLabelText.labelF15SMT, debriefLabelText.labelAF117X,
    debriefLabelText.labelF22C, debriefLabelText.labelFA32C, debriefLabelText.labelXFA36A,
    debriefLabelText.labelRF12A2, debriefLabelText.labelEF2000E, debriefLabelText.labelMiG33,
    debriefLabelText.labelFA18U, debriefLabelText.labelF16XFU, debriefLabelText.labelR101U,
    debriefLabelText.labelR201U, debriefLabelText.labelSu37, debriefLabelText.labelSu43,
    debriefLabelText.labelR101, debriefLabelText.labelR201, debriefLabelText.labelR102,
    debriefLabelText.labelR211, debriefLabelText.labelR103, debriefLabelText.labelR311,
    debriefLabelText.labelR352, debriefLabelText.labelXR900, debriefLabelText.labelX49,
    debriefLabelText.labelUI4054, debriefLabelText.labelXFA36A, debriefLabelText.labelSu43,
    debriefLabelText.labelR103, debriefLabelText.labelKC777, debriefLabelText.labelRF12A2,
    debriefLabelText.labelC17B, debriefLabelText.labelB1C, debriefLabelText.labelAH66B,
    debriefLabelText.labelV22B, debriefLabelText.labelEC17U, debriefLabelText.labelR505U,
    debriefLabelText.labelR352, debriefLabelText.labelR501, debriefLabelText.labelR531,
    debriefLabelText.labelR808, debriefLabelText.labelR701, debriefLabelText.labelUI4052,
    debriefLabelText.labelUI4053, debriefLabelText.labelIRBM, debriefLabelText.labelSAM,
};

const char *debriefTargetLabels[5] = {
    debriefLabelText.labelAIRTGT, debriefLabelText.labelGROUNDTGT, debriefLabelText.labelGUN,
    debriefLabelText.labelMSSL, debriefLabelText.labelNONTGT,
};

short debriefDurations[2] = {15, 3599};
