/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef StarterIDriver_H
#define StarterIDriver_H

#include "StarterBoard.h"
#include "../GIDrivers.h"

//-----------------------------------------------------------------------------
// Starter primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

// Starter board register map.

#define BOARD_ID                0x0000
#define INVENTORY_EEPROM        0x0001

C_DRIVER_API IDRIVERS_API STISTATUS StarterBoardInit (UINT slot);
#ifdef __cplusplus
extern StiStarterBoard* StarterGetTestHeadBoard (UINT slot);
extern StarterHardwareStatus* StarterGetHs (UINT slot);
#endif
#endif