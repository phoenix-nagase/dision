#include "mdec_ports.h"

volatile unsigned int *mdecInputAddress = (volatile unsigned int *)0x1F801080;
volatile unsigned int *mdecInputBlock = (volatile unsigned int *)0x1F801084;
volatile unsigned int *mdecInputControl = (volatile unsigned int *)0x1F801088;
volatile unsigned int *mdecOutputAddress = (volatile unsigned int *)0x1F801090;
volatile unsigned int *mdecOutputBlock = (volatile unsigned int *)0x1F801094;
volatile unsigned int *mdecOutputControl = (volatile unsigned int *)0x1F801098;
volatile unsigned int *mdecGpuAddress = (volatile unsigned int *)0x1F8010A0;
volatile unsigned int *mdecGpuBlock = (volatile unsigned int *)0x1F8010A4;
volatile unsigned int *mdecGpuControl = (volatile unsigned int *)0x1F8010A8;
volatile unsigned int *mdecCdAddress = (volatile unsigned int *)0x1F8010B0;
volatile unsigned int *mdecCdBlock = (volatile unsigned int *)0x1F8010B4;
volatile unsigned int *mdecCdControl = (volatile unsigned int *)0x1F8010B8;
volatile unsigned int *mdecCommand = (volatile unsigned int *)0x1F801820;
volatile unsigned int *mdecStatus = (volatile unsigned int *)0x1F801824;
volatile unsigned int *mdecDmaPriority = (volatile unsigned int *)0x1F8010F0;
