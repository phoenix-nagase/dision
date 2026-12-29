#include "common.h"
#include "ace3/structs.h"

#ifdef REGION_INTERNATIONAL
extern const u8 stageLabelData[];
extern const u8 shortPromptText[];

/* Shared spellings keep their original pointers, including duplicates
 * across the five language columns. */
static const u8 *promptLanguages[17][5] = {
    {
        shortPromptText + 0x8, stageLabelData + 0x18, stageLabelData + 0xC,
        stageLabelData, shortPromptText,
    },
    {
        shortPromptText + 0x18, stageLabelData + 0x28, shortPromptText + 0x18,
        shortPromptText + 0x10, shortPromptText + 0x10,
    },
    {
        shortPromptText + 0x28, stageLabelData + 0x34, shortPromptText + 0x20,
        shortPromptText + 0x28, shortPromptText + 0x28,
    },
    {
        shortPromptText + 0x40, shortPromptText + 0x3C, shortPromptText + 0x38,
        shortPromptText + 0x34, shortPromptText + 0x30,
    },
    {
        shortPromptText + 0x50, shortPromptText + 0x48, shortPromptText + 0x44,
        shortPromptText + 0x50, shortPromptText + 0x50,
    },
    {
        shortPromptText + 0x74, shortPromptText + 0x6C, shortPromptText + 0x64,
        shortPromptText + 0x5C, shortPromptText + 0x54,
    },
    {
        stageLabelData + 0x80, stageLabelData + 0x70, stageLabelData + 0x64,
        stageLabelData + 0x58, stageLabelData + 0x44,
    },
    {
        shortPromptText + 0x80, shortPromptText + 0x7C, shortPromptText + 0x80,
        shortPromptText + 0x80, shortPromptText + 0x80,
    },
    {
        shortPromptText + 0x88, shortPromptText + 0x84, shortPromptText + 0x88,
        shortPromptText + 0x88, shortPromptText + 0x88,
    },
    {
        stageLabelData + 0xDC, stageLabelData + 0xC8, stageLabelData + 0xB4,
        stageLabelData + 0xA0, stageLabelData + 0x8C,
    },
    {
        stageLabelData + 0x138, stageLabelData + 0x124, stageLabelData + 0x114,
        stageLabelData + 0x100, stageLabelData + 0xEC,
    },
    {
        stageLabelData + 0x1B8, stageLabelData + 0x194, stageLabelData + 0x178,
        stageLabelData + 0x160, stageLabelData + 0x148,
    },
    {
        shortPromptText + 0x8C, shortPromptText + 0x8C, shortPromptText + 0x8C,
        shortPromptText + 0x8C, shortPromptText + 0x8C,
    },
    {
        shortPromptText + 0x98, shortPromptText + 0x98, stageLabelData + 0x1E0,
        shortPromptText + 0x90, stageLabelData + 0x1D4,
    },
    {
        shortPromptText + 0xB8, shortPromptText + 0xB0, shortPromptText + 0xA8,
        shortPromptText + 0xA0, shortPromptText + 0xA8,
    },
    {
        shortPromptText + 0xC8, shortPromptText + 0xC8, shortPromptText + 0xC8,
        shortPromptText + 0xC8, shortPromptText + 0xC0,
    },
    {
        shortPromptText + 0xD8, stageLabelData + 0x1F8, stageLabelData + 0x1EC,
        shortPromptText + 0xD0, stageLabelData + 0x1EC,
    },
};

const u8 **promptTranslations[17] = {
    promptLanguages[0], promptLanguages[1], promptLanguages[2], promptLanguages[3],
    promptLanguages[4], promptLanguages[5], promptLanguages[6], promptLanguages[7],
    promptLanguages[8], promptLanguages[9], promptLanguages[10], promptLanguages[11],
    promptLanguages[12], promptLanguages[13], promptLanguages[14], promptLanguages[15],
    promptLanguages[16],
};
#else
PauseSprite pauseSprites[] = {
    {{128, 64, 0x5D96, 67, 10}},
    {{128, 77, 0x5D16, 36, 6}},
    {{128, 84, 0x5D16, 29, 6}},
    {{180, 84, 0x5D16, 30, 6}},
    {{158, 84, 0x5D16, 20, 6}},
    {{128, 91, 0x5D16, 50, 6}},
    {{180, 91, 0x5D16, 63, 6}},
    {{172, 98, 0x5D16, 39, 6}},
    {{128, 98, 0x5D16, 41, 6}},
    {{212, 84, 0x5D16, 19, 6}},
    {{166, 77, 0x5D16, 50, 6}},
    {{200, 64, 0x5D16, 31, 6}},
    {{200, 70, 0x5D16, 32, 6}},
    {{230, 98, 0x5D16, 20, 6}},
    {{128, 105, 0x5D96, 70, 10}},
};

PauseSprite exitSprites[] = {
    {{128, 105, 0x5D96, 29, 10}},
    {{198, 105, 0x5D96, 53, 10}},
};
#endif

s32 pauseRows[] = {1, 12, 23, 34, 45};
s32 confirmRows[] = {2, 13};
