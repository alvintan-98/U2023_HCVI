/*******************************************************************\
* (c) Copyright 2012-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#include "SampleModule.h" // 1st include to assure can compile standalone.
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

using namespace VENDORX;
using DMDX_INSTR_ABC::RelayModule;

//--------------------------------------------------------------------------
namespace {
	enum {
		EepRawSize = 8192, // 24C64 is default device in AGILE
		ScratchStart =0,   // Put scratch first incase over-written.
		ScratchSize  =256, // Put scratch first incase over-written.
		IdStart = ScratchSize, // Id follows scratch space.
		IdSize  = 512,  // Id is given 512 bytes.
		SpareStart = IdStart + IdSize
	};

	// Make / hard code module name. 
	//  Assure name is unique for instrument.
	//  Best is a 4 to 8 character lenght to be simple.
	std::string determineName(LTXC::Core::I2C_Bus &i2c) {
		return (i2c.name()[i2c.name().size() -1] == '1') ? "LoRelay" : "HiRelay";
	}

	std::string buildI2cNames(const std::string &base) {
		return (base+"A,"+base+"B,"+base+"C,"+base+"D");
	}
}

//--------------------------------------------------------------------------
RelayModule::RelayModule(LTXC::Core::InstrumentInfo &iInfo, LTXC::Core::I2C_Bus &i2c):
	InstrumentModule(iInfo, determineName(i2c)),
	_iBus(i2c),
	_eep(iInfo, getName(), i2c, 0, EepRawSize, 32),
	_idEp(new LTXC::Core::EepromSection(_eep, _eep.getName()+"-Id", IdStart, IdSize)),
	_pca9546a(i2c, 0, LTXC::Core::I2C_Bus::S400k, buildI2cNames(getName())),
	_gpioDevA(_pca9546a.getBus(0), 0x90),
	_gpioDevB(_pca9546a.getBus(1), 0x90),
	_gpioDevC(_pca9546a.getBus(2), 0x90)
{ 
	_idEp.registerId(_modId);
}

RelayModule::~RelayModule()
{
}

LTXC::Core::Eeprom *RelayModule::findEeprom(const std::string &name, std::string *nameList)
{
	LTXC::Cosmos::Token tok(name.c_str()); // Convert to token to make case-insensitive.
	if (tok == "Id") return &_eep;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

bool RelayModule::validId(LTXC::Core::HWContext &hwc)
{
	return _eep.isAvailable(hwc);
}

bool RelayModule::isAlive(LTXC::Core::HWContext &hwc, std::ostream *str) const
{
	bool alive(true); //_eep.isAvailable(hwc));
	alive |= hwc.isSimMode();
	if (str) *str << getStateString(alive);
	return alive;
}

void RelayModule::hwProbe(LTXC::Core::HWContext &hwc)
{
	
	if (!validId(hwc)) _state = NonExistent;
	else if (_state < Configured) {
		_state = Configured;

		// Register our eeprom scratch space for diag/debug usage, spare is for iDriver usage.
		getInstrInfo().getInstr().registerEeprom
			(*new LTXC::Core::EepromSection(_eep, _eep.getName()+"-Scratch", ScratchStart, ScratchSize));
		getInstrInfo().getInstr().registerEeprom
			(*new LTXC::Core::EepromSection(_eep, _eep.getName()+"-Spare", SpareStart, _eep.getSize()-SpareStart));

		// Register our muxExpander bus's for IDriver and debug tool usage.
		getInstrInfo().getInstr().getBus().registerI2cBus(_pca9546a.getBus(0));
		getInstrInfo().getInstr().getBus().registerI2cBus(_pca9546a.getBus(1));
		getInstrInfo().getInstr().getBus().registerI2cBus(_pca9546a.getBus(2));
		//getInstrInfo().getInstr().getBus().registerI2cBus(_pca9546a.getBus(3)); Bus4 not Used
	}
}

void RelayModule::configFinalize(LTXC::Core::HWContext &hwc, LTXC::Core::InstrumentConfig::ConfigMode cmode)
{
	if (!doesExist()) return; // Do not redo if not existent.

	_state = IsAlive;
	if (_idEp.updateInstrId(hwc)) return;

	_state = ConfigError; // Error reading ModuleID.
}

//--------------------------------------------------------------------------
