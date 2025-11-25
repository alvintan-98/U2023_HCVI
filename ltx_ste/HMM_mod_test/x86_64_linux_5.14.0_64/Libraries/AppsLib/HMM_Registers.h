#ifndef HMMREGISTERS_H
#define HMMREGISTERS_H

#include <UnisonDiag.h>
#include <StepBusIo.h>
#include <DiagCommonSupport.h>


void HmmModuleWriteRegister(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug = false);
UnsignedS HmmModuleReadRegister(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, BoolS Debug = false);
void HmmMSBWriteRegister(UnsignedS Brick, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug = false);

void HmmModuleHardwareCPLDReset(UnsignedS Brick, UnsignedS Module, BoolS Debug = false); 
/*
AEL:  HmmModuleHardwareCPLDReset will perform a hardware reset of the CPLD of a given Module
		****** For QP modules the PA will be disabled and calibration data erased
*/

void HmmModuleSwitchAndDSAReset(UnsignedS Brick, UnsignedS Module, BoolS Debug = false); 
/*
AEL:  HmmModuleSwitchAndDSAReset will reset all RF switches of a port module CPLD
*/

BoolS DumpModuleRegisters(UnsignedS Brick, UnsignedS Module, BoolS Debug = true);
/*
AEL:  This function will read back all module CPLD control registers
		from a single module
*/

#endif
