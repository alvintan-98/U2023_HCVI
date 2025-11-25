#pragma once
/*************************************************************************\
* (c) Copyright 2017-2017 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *
 *   HSI1x_DiagFB.h
 *   Specialized Instrument-specific HSI1x Fingercard, used only on Mainstreet
 *
 * This selfReset is used to set the selected TX lanes fall through to the designated RX lanes
 * The default lane connections are: TX6  ===> RX6
 *                                   TX11 ===> RX11
 *                                   TX23 ===> RX23
 *                                   TX27 ===> RX27
 *
 * The object is created for each HSI1x slot finger board.
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"   // for FingerChickletModule

namespace LTXC {
namespace PHX_HSI1X {

class HSI1x_DiagFB : public CommonSys::FingerChickletModule
{
	Core::I2C_Bus &_i2c;    // This I2C bus is for slot this HSI1x finger board owns
public:
	HSI1x_DiagFB(CommonSys::LoadBoard &par, const std::string& name, Core::I2C_Bus& i2c, int devId);
	virtual ~HSI1x_DiagFB() {};

	void selfReset(Core::HWContext& hwc);   // This reset is set to pass through mode (TX lanes <--> RX lanes ....

private: // Disallow copies of any kind.
	HSI1x_DiagFB();
	HSI1x_DiagFB(const HSI1x_DiagFB&);
	HSI1x_DiagFB &operator=(const HSI1x_DiagFB&);

}; // end class HSI1x_DaigFB

}; // end namespace PHX_HSI1X
}; // end namespace LTXC
