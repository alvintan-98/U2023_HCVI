/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// FingerChickletModule.cpp
//
//   Implementation for Phoenix Fingercards and shared Phoenix/Xseries Chicklets
//   Base class for:
//     CommonSys::Chicklet (in config/infrastructures/InfrastrucSupport/loadboard)
//     Phoenix::FingerChickletModule (in phx_lbrd_mainstreet)
//
#include "config/infrastructures/InfrastrucSupport/loadboard/FingerChickletModule.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "cosmos/cosmlib/silo/Silo.h"
#include "core/testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace CommonSys;
using CommonSys::LoadBoard;
using CommonSys::FingerChickletModule;

//-----------------------------------------------------------------------------
namespace {

	Core::InstrumentId   const _nullInstrId;
	static int debug_enable(1);

}

//-----------------------------------------------------------------------------

FingerChickletModule::FingerChickletModule(CommonSys::LoadBoard &parent, const std::string &name, 
								 Core::I2C_Bus &i2c, int devId):
	InstrumentModule(parent.getInstrInfo(), name),
	_i2c(&i2c),
	_parent(parent),
	// chipId should be only bits 1-6 of the Pca9501 device ID:  bit 0 is the
	// R/W bit, and bit 7 is the EEPROM / IO port select bit.
	_pca9501(parent.getInstrInfo(), getName()+"Id", i2c, (devId & 0x7E)/2)
{
	Core::EepromSection *eepSection = new Core::EepromSection(_pca9501, "Id", 0, 256);
	if ( !getName().substr(0,8).compare("Chicklet")) {
		// Chicklets use a Chicklet-specific variation of the Xseries eeprom format
		_modIep = new Xseries::ChickletTranslator(eepSection, _nullInstrId);
	}
	else {
		_modIep = new Core::IdEeprom(eepSection);
	}
	_modIep->registerId(_modId);
	_state = Configured;
}

FingerChickletModule::~FingerChickletModule()
{
    delete _modIep;
}

Core::Eeprom *FingerChickletModule::findEeprom(const std::string &name, std::string *nameList)
{
	Cosmos::Token tok(name.c_str());
	if (tok == "Id") return &_pca9501;
	if (nameList && name.empty()) *nameList = "Id";
	return 0; 
}

bool FingerChickletModule::validId(Core::HWContext &hwc)
{
  return _parent.applyPowerAndReset(hwc, false);
}

void FingerChickletModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (_state <= ConfigError) return; // Do not redo if not existent first time.
	if (_pca9501.isAvailable(hwc)) {
		_state = IsAlive;
		if (_modIep->updateInstrId(hwc)) return;
	}
	_state = ConfigError; // No Eeprom or err updating ID, is an error for a MezzanineModule
}

// This function is called for a named Fingerboard/Chicklet,
// to see if a specialized Instrument driver exists.
// If so, return a pointer to its FingerChickletFactoryItf
// It is modeled after LoadBoardHandler::findLoadBoardFactory().
CommonSys::FingerChickletFactoryItf *FingerChickletModule::findFingerChickletFactory(
	const Core::InstrumentId &FCId)
{
	CommonSys::PluginFinder plugins(Cosmos::PooledString(Core::TesterBusIf().getSystemConfiguratorName().c_str()));

	Cosmos::PooledString drvrName(FCId.getSystemDriverName().c_str());
	FingerChickletFactoryItf *factory 
		(dynamic_cast<FingerChickletFactoryItf*>(FingerChickletFactoryItf::getSilo().find(drvrName)));
	// Try loading plugin if factory not already available.
	if (!factory || factory->pluginPath().empty()) {
		std::string idName(FCId.getSystemDriverName());
		if (FCId.getSystemDriverName() != FCId.getFullName()) 
			idName += ", Id="+FCId.getFullName();
		try {
			if (plugins.find(drvrName, true)) {
				if (debug_enable) {
					std::cout << "     Found FingerChicklet driver     : " << FCId << std::endl;
				}
				// Loaded instrument plugin, try finding instrument instance again
				factory = dynamic_cast<FingerChickletFactoryItf*>(FingerChickletFactoryItf::getSilo().find(drvrName));
			}
		}
		catch (Cosmos::BaseException &e) { 
			std::cout<<"***FingerChickletModule: Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.getErrorData().getDetail()<<std::endl;
		}
		catch (std::exception &e) { 
			std::cout<<"***FingerChickletModule: Std::Exception detected loading factory "
					 <<idName<<std::endl<<"   "<<e.what()<<std::endl;
		}
		catch (...) { 
			std::cout<<"***FingerChickletModule: Unknown-Exception detected loading factory "
					 <<idName<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
	return factory;
}  // findFingerChickletFactory()

//-----------------------------------------------------------------------------

FingerChickletFactoryItf::FingerChickletFactoryItf(const Cosmos::PooledString &name):
	SiloFactoryInterface(name, getSilo()), _strName(name.cString())
{
}

FingerChickletFactoryItf::~FingerChickletFactoryItf()
{
}

Cosmos::Silo &FingerChickletFactoryItf::getSilo() {
	return Cosmos::Silo::Manager::getSilo(Cosmos::PooledString("FingerChickletFactory"));
}

//-----------------------------------------------------------------------------
