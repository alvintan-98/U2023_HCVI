/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
//----------------------------------------------------------------------------
// Class that holds the DLL specific - global Instrument Drivers stuff.
//---------------------------------------------------------------------------- 

#ifndef GIDrivers_H
#define GIDrivers_H

#include "IDriversEntry.h"


enum SLOT_NUM 
{	
	SLOT0 = 0,
	SLOT1,
	SLOT2,
	SLOT3,
	SLOT4,
	SLOT5,
	SLOT6,
	SLOT7,
	SLOT8,
	SLOT9,
	SLOT10,
	SLOT11,
	SLOT12,
	SLOT13,
	SLOT14,
	SLOT15,
	SLOT16,
	SLOT17,
	SLOT18,
	SLOT19,
	SLOT20,
	SLOT21,
	SLOT22
};
    
typedef enum
{	
	STISTATUS_OK = 0,
	STISTATUS_WARNING,
	STISTATUS_ERROR
} STISTATUS;
    
// enumeration listing SBA addressable Inventory EERPOMs
#define INV_EEPROM_BASE     0x0001
#define INV_EEPROM_DUT_MAIN 0x0008
#define INV_EEPROM_DUT_AUX  0x0009

#define BURST_READ_BUFFERS  1
#define BURST_WRITE_BUFFERS 1
//#define MAX_BURST_SIZE  (1024 * 4096)    // 2 MB samples on DigHs board.
#define MAX_BURST_SIZE  (1024 * 512)    // Due to suspected Hss board problem.
#define MAX_BURST_SAMPLES (MAX_BURST_SIZE / sizeof(STEPREG))

#endif
