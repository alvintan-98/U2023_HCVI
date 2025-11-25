/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// The Dtt code is used to communicate with DS1621 Digital 
// Thermometer and Thermostat using the OEM system StepBus.
// ========================================================================= 

#ifndef DTT_DS1621_H
#define DTT_DS1621_H

#include "IDriversEntry.h"
#include "GOemTester.h"

C_DRIVER_API IDRIVERS_API double SbaReadTemperature(UINT slot, USHORT device, STEPREG slotOffset);
C_DRIVER_API IDRIVERS_API BOOL SbaInitDtt(UINT slot, USHORT device, STEPREG slotOffset);

unsigned short DS1621ReadCount(unsigned int box, unsigned short module, unsigned int addr, int pipeline);
unsigned short DS1621ReadSlope(unsigned int box, unsigned short module, unsigned int addr, int pipeline);
double DCTMReadAccurateTemperature(UINT slot, USHORT device, STEPREG slotOffset);

#endif
