#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  Phoenix Stackup Adapter
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"        // for HwInterface
#include "config/infrastructures/InfrastrucSupport/loadboard/StackupAdapter.h"

namespace LTXC {
namespace Phoenix {

class StackupAdapter : public CommonSys::StackupAdapter {
public:
	StackupAdapter(const Core::InstrumentInfo&,
		CommonSys::LoadBoard::HwInterface&, 
		const std::string&, int eeId, int eesize);
	~StackupAdapter();

	Core::IdEeprom *findIdEeprom() { return &_idEp; }
	Core::Eeprom *findEeprom(const std::string&, std::string*);

	void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

private:
	int                    _i2cEepAddr;
	Core::I2C_EepromT1     _i2cEep;
	CommonSys::LBEepIdSec *_i2cEepIdSec;
	Core::IdEeprom         _idEp;

	// Disallow copies of any kind.
	StackupAdapter(const StackupAdapter&);
	StackupAdapter &operator=(const StackupAdapter&);
};

} // end namespace Phoenix
} // end namespace LTXC
