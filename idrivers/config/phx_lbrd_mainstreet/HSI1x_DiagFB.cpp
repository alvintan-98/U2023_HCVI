/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// HSI1x_DiagFB.cpp
//
// Implements the HSI1x Diag FingerBoard
//
// Generated and maintained by comparing with DPS1_TcalFB.cpp

#include "HSI1x_DiagFB.h"
#include "instrument_generic/i2c/I2cGpio.h"             // for GPIO device (supports PCA9501 GPIO section).

using namespace LTXC;

using PHX_HSI1X::HSI1x_DiagFB; 

namespace {
    // This is the singleton registeration factory for this foinger board type.
    // The name must match to the EEPROM of the finger board.
    // Each finfger board (slot) with this name will have HSI1x_DiagFB instanciate by our factory.
	CommonSys::FingerChickletFactory<HSI1x_DiagFB> my_factory("LTXC_PHX_FINGER_HSI1x");
}

HSI1x_DiagFB::HSI1x_DiagFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId)
	: CommonSys::FingerChickletModule(par, name, i2c, devId)
	, _i2c(i2c)
{
}

void HSI1x_DiagFB::selfReset(Core::HWContext& hwc)
{
    Core::I2C_Gpio gpioA(_i2c, 48);	// 48 is the switch address	 		 
    Core::I2C_Gpio gpioB(_i2c, 54);	// 54 is the switch address 
    gpioA.setGpio(hwc, 0x24);       // The setting will make TX6-->RX6; TX11-->RX11; TX23-->RX23; TX27-->RX27       
    gpioB.setGpio(hwc, 0x24);       // The setting will make TX6-->RX6; TX11-->RX11; TX23-->RX23; TX27-->RX27
}
