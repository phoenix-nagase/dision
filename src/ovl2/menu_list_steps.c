#include "common.h"
#include "ovl2/menu_list.h"

extern void stepMenuChoiceOpening(void);
extern void stepMenuChoice(void);
extern void commitMenuChoice(void);

extern void showDetailList(void);
extern void updateDetailListSelection(void);
extern void applyDetailListChoice(void);
extern void finishSelectedDetailLoad(void);
extern void stepMenuDetail(void);
extern void closeDetailPage(void);

/* These labels are stored in reverse order. The final two bytes following
 * the SC000 terminator are zero in the first release. */
const char sceneCodeText[66][8] = {
    "SC065", "SC064", "SC063", "SC062", "SC061",
    "SC060", "SC059", "SC058", "SC057", "SC056",
    "SC055", "SC054", "SC053", "SC052", "SC051",
    "SC050", "SC049", "SC048", "SC047", "SC046",
    "SC045", "SC044", "SC043", "SC042", "SC041",
    "SC040", "SC039", "SC038", "SC037", "SC036",
    "SC035", "SC034", "SC033", "SC032", "SC031",
    "SC030", "SC029", "SC028", "SC027", "SC026",
    "SC025", "SC024", "SC023", "SC022", "SC021",
    "SC020", "SC019", "SC018", "SC017", "SC016",
    "SC015", "SC014", "SC013", "SC012", "SC011",
    "SC010", "SC009", "SC008", "SC007", "SC006",
    "SC005", "SC004", "SC003", "SC002", "SC001",
#ifdef REGION_JPN
    "SC000"
#else
    "SC000\0\023 "
#endif
};

void (*menuChoiceSteps[3])(void) = {
    stepMenuChoiceOpening, stepMenuChoice, commitMenuChoice,
};

const char *sceneCodeLabels[66] = {
    sceneCodeText[65], sceneCodeText[64], sceneCodeText[63], sceneCodeText[62],
    sceneCodeText[61], sceneCodeText[60], sceneCodeText[59], sceneCodeText[58],
    sceneCodeText[57], sceneCodeText[56], sceneCodeText[55], sceneCodeText[54],
    sceneCodeText[53], sceneCodeText[52], sceneCodeText[51], sceneCodeText[50],
    sceneCodeText[49], sceneCodeText[48], sceneCodeText[47], sceneCodeText[46],
    sceneCodeText[45], sceneCodeText[44], sceneCodeText[43], sceneCodeText[42],
    sceneCodeText[41], sceneCodeText[40], sceneCodeText[39], sceneCodeText[38],
    sceneCodeText[37], sceneCodeText[36], sceneCodeText[35], sceneCodeText[34],
    sceneCodeText[33], sceneCodeText[32], sceneCodeText[31], sceneCodeText[30],
    sceneCodeText[29], sceneCodeText[28], sceneCodeText[27], sceneCodeText[26],
    sceneCodeText[25], sceneCodeText[24], sceneCodeText[23], sceneCodeText[22],
    sceneCodeText[21], sceneCodeText[20], sceneCodeText[19], sceneCodeText[18],
    sceneCodeText[17], sceneCodeText[16], sceneCodeText[15], sceneCodeText[14],
    sceneCodeText[13], sceneCodeText[12], sceneCodeText[11], sceneCodeText[10],
    sceneCodeText[9], sceneCodeText[8], sceneCodeText[7], sceneCodeText[6],
    sceneCodeText[5], sceneCodeText[4], sceneCodeText[3], sceneCodeText[2],
    sceneCodeText[1], sceneCodeText[0],
};

int detailResourceIds[62] = {
    186, 187, 188, 189, 190, 191, 192, 193, 194, 195,
    196, 197, 198, 199, 200, 201, 202, 203, 204, 205,
    206, 207, 208, 209, 210, 211, 212, 213, 214, 215,
    216, 217, 218, 219, 220, 221, 222, 223, 224, 225,
    226, 227, 228, 229, 230, 231, 232, 233, 234, 235,
    236, 237, 238, 239, 240, 241, 242, 243, 244, 245,
    246, 247,
};

MenuDetail menuDetails[62] = {
    {0, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {3, {1, 0, 1, 0, 1, 0, 0, 0}},
    {2, {1, 2, 1, 2, 0, 0, 0, 0}},
    {3, {1, 0, 1, 0, 1, 0, 0, 0}},
    {3, {1, 0, 1, 0, 1, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {3, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {0, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
    {1, {0, 0, 0, 0, 0, 0, 0, 0}},
    {1, {1, 0, 0, 0, 0, 0, 0, 0}},
    {2, {1, 0, 1, 0, 0, 0, 0, 0}},
};

void (*detailListSteps[])(void) = {
    showDetailList, updateDetailListSelection, applyDetailListChoice,
    finishSelectedDetailLoad, stepMenuDetail, closeDetailPage,
};
