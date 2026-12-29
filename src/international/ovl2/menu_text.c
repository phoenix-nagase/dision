#include "common.h"
#include "ovl2/international_menu.h"
#include "ovl2/variables.h"

#define DISPLAY ((GameDisplayState *)gameDisplayState)

char *menuLanguageText(int index, s32 *data)
{
    data += (u32)data[DISPLAY->languageId + 1] >> 2;
    return (char *)(data + ((u32)data[index + 1] >> 2));
}

char *menuResultLine(int group, int line, s32 *data)
{
    data += (u32)data[DISPLAY->languageId + 1] >> 2;
    data += (u32)data[group + 1] >> 2;
    return (char *)(data + ((u32)data[line + 1] >> 2));
}

int menuResultLineCount(int group, s32 *data)
{
    data += (u32)data[DISPLAY->languageId + 1] >> 2;
    data += (u32)data[group + 1] >> 2;
    return *data;
}
