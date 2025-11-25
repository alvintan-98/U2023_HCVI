#ifndef RF32REGISTERS_H
#define RF32REGISTERS_H

#include <UnisonDiag.h>
#include "StepBusIo.h"
#include "DiagCommonSupport.h"
       // slot = cage x 32  +  slot
       // slot = 7 x 32 + 6 = 230

void RF32ModuleWriteRegister(UnsignedS Brick, UnsignedS Module, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug = false);

void RF32MSBWriteRegister(UnsignedS Brick, UnsignedS AddressOffset, UnsignedS Data, BoolS Debug = false);

void RF32ModuleHardwareCPLDReset(UnsignedS Brick, UnsignedS Module, BoolS Debug = false); 
/*
AEL:  RF32ModuleHardwareCPLDReset will perform a hardware reset of the CPLD of a given Module
		****** For QP modules the PA will be disabled and calibration data erased
*/

void RF32QuadPortModuleSwitchAndDSAReset(UnsignedS Brick, UnsignedS Module, BoolS Debug = false); 
/*
AEL:  RF32QuadPortModuleSwitchAndDSAReset will reset all RF switches of a port module CPLD
*/

BoolS ReadModuleRegisters(UnsignedS Brick, UnsignedS Module, BoolS Debug = true);
/*
AEL:  This function will read back all module CPLD control registers
		from a single module
*/

#endif
