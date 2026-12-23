#ifndef MDEC_PORTS_H
#define MDEC_PORTS_H

extern volatile unsigned int *mdecInputAddress;
extern volatile unsigned int *mdecInputBlock;
extern volatile unsigned int *mdecInputControl;
extern volatile unsigned int *mdecOutputAddress;
extern volatile unsigned int *mdecOutputBlock;
extern volatile unsigned int *mdecOutputControl;
extern volatile unsigned int *mdecGpuAddress;
extern volatile unsigned int *mdecGpuBlock;
extern volatile unsigned int *mdecGpuControl;
extern volatile unsigned int *mdecCdAddress;
extern volatile unsigned int *mdecCdBlock;
extern volatile unsigned int *mdecCdControl;
extern volatile unsigned int *mdecCommand;
extern volatile unsigned int *mdecStatus;
extern volatile unsigned int *mdecDmaPriority;

#endif
