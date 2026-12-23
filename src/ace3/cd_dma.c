#include "common.h"

volatile unsigned int *cdRomDelay = (volatile unsigned int *)0x1F801018;
volatile unsigned int *cdDmaPriority = (volatile unsigned int *)0x1F8010F0;
volatile unsigned int *cdDmaAddress = (volatile unsigned int *)0x1F8010B0;
volatile unsigned int *cdDmaBlock = (volatile unsigned int *)0x1F8010B4;
volatile unsigned int *cdDmaControl = (volatile unsigned int *)0x1F8010B8;
