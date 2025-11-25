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
 *  Xseries Stackup Adapter
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "LBEepSec.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"        // for HwInterface
#include "config/infrastructures/InfrastrucSupport/loadboard/StackupAdapter.h"

namespace LTXC {
namespace Xseries {

class StackupAdapter : public CommonSys::StackupAdapter {
public:
	StackupAdapter(const Core::InstrumentInfo&,
		CommonSys::LoadBoard::HwInterface&, 
		const std::string& moduleName,
		Core::I2C_Bus &,
		int eesize);
	~StackupAdapter();

	Core::IdEeprom *findIdEeprom() { return &_idTrans; }
	Core::Eeprom *findEeprom(const std::string&, std::string*);

	void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

private:
	Core::I2C_Bus         &_i2c;
	int                    _i2cEepAddr;
	Core::I2C_EepromT0     _i2cEep;
	Xseries::LBEepIdSec   *_i2cEepIdSec;
	XseriesIdTranslator     _idTrans;

	// Disallow copies of any kind.
	StackupAdapter(const StackupAdapter&);
	StackupAdapter &operator=(const StackupAdapter&);
};

} // end namespace Xseries
} // end namespace LTXC
