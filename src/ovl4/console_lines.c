#include "common.h"

/* Names follow the first slot using each string in the overlay pool. */
extern u8 consoleLine000[], consoleLine001[], consoleLine002[];
extern u8 consoleLine003[], consoleLine004[], consoleLine005[];
extern u8 consoleLine006[], consoleLine007[], consoleLine008[];
extern u8 consoleLine009[], consoleLine010[], consoleLine011[];
extern u8 consoleLine012[], consoleLine013[], consoleLine014[];
extern u8 consoleLine015[];

u8 *consoleLines[16] = {
    consoleLine000, consoleLine001, consoleLine002, consoleLine003,
    consoleLine004, consoleLine005, consoleLine006, consoleLine007,
    consoleLine008, consoleLine009, consoleLine010, consoleLine011,
    consoleLine012, consoleLine013, consoleLine014, consoleLine015,
};
