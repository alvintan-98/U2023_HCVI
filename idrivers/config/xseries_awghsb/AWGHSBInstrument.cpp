/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "AWGHSBInstrument.h" // Assure can compile standalone.
#include "AWGHSBGlobals.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include "support_lib/rf_config/RFConfigManager.h"

#include <algorithm>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/AWGHSB.h"

using namespace LTXC;
using Xseries::HSBInstrument;
using Xseries::AWGHSBInstrument;
using Xseries::SWGHSBInstrument;

namespace {
	Xseries::InstrumentFactory<AWGHSBInstrument> AWGHSBInstrumentFac("LTXC_AWGHSB");
	Xseries::InstrumentFactory<SWGHSBInstrument> SWGHSBInstrumentFac("LTXC_SWGHSB");

    XDB::RegisterTable &AwgBig() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("AWGHSB_Big", XSeries_AWGHSB::BIG::installRegTable, true);
        return *instance;
    }
    // start and end byte address for eeprom switch count in AWGHSB instrument
    const unsigned AWGHSB_EEPROM_SWITCH_COUNT_START = 512;
    const unsigned AWGHSB_EEPROM_SWITCH_COUNT_END = 1144;
}

//---------------------------------------------------------------------------------------------
AWGHSBInstrument::AWGHSBInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	HSBInstrument(id,bigBus,0)
{
}

AWGHSBInstrument::~AWGHSBInstrument()
{
}

const std::string &AWGHSBInstrument::getFactoryName() const
{
	return AWGHSBInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
SWGHSBInstrument::SWGHSBInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus* hugeBus) :
	HSBInstrument(id,bigBus,0)
{
}

SWGHSBInstrument::~SWGHSBInstrument()
{
}

const std::string &SWGHSBInstrument::getFactoryName() const
{
	return SWGHSBInstrumentFac.name();
}

//---------------------------------------------------------------------------------------------
HSBInstrument::HSBInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

    // EEPROM section for storing switch count data
    // Each switch count is stored as an unsigned int (4 bytes)
    // There are 158 switches, so the total size of this section is 158 * 4 bytes = 632 bytes
    // This section starts at SWITCH_COUNT_START memory address of EEPROM, ends at SWITCH_COUNT_END
	registerEeprom(*new Core::EepromSection(*_myBus.findEeprom("Id"), "relayCount", AWGHSB_EEPROM_SWITCH_COUNT_START, AWGHSB_EEPROM_SWITCH_COUNT_END));

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(AwgBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

HSBInstrument::~HSBInstrument()
{
}

const std::string &HSBInstrument::getInstallDir() const
{
	return AWGHSBInstrumentFac.findInstallDir();
}

void HSBInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HSBInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HSBInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HSBInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HSBInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HSBInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef AWGHSB_PLUGIN
    std::string const &testerType("Xseries");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "awghsb",       installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "awghsb_clock", installDir);
#endif
}

void HSBInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------------
int HSBInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_AWGHSB;
}

void HSBInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The AWGHSB is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_AWGHSB), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HSBInstrument::createSpecialGroups()
{
	// generic pin name is always AWG for the Adapterboard
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, fullMsk;
	std::string baseName("Slot"+std::to_string(getSlotId())+".AWG_");
	const char *suffix[4] = { "_AP", "_AN", "_BP", "_BN" };
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_AWGHSB; ++idx) {		//	each channel is 4 resources
		tMsk = 0; tMsk += idx + getBaseRsrc();
		std::string chnName(baseName + std::to_string((idx/4)+1) + suffix[idx%4]);
		rMngr.createResourceGroup(chnName, tMsk);
		fullMsk |= tMsk;
	}
	// Growing the short AWGHSB/SWGHSB name is redundant for the Xseries board, but not for the Phoenix board.
	rMngr.growResourceGroup("AWGHSB", fullMsk); // Our instrument always has AWGHSB capability.
	rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
	rMngr.growResourceGroup("RF_CONTROL_AWG", fullMsk);
	if (isSwg())
		rMngr.growResourceGroup(UTL_HWTYPE_SWGHSB, fullMsk); // Only grow the SWGHSB name for instruments with this capability.

	baseName = getName()+std::to_string(getSlotId())+"_J";
	tMsk = 0; 
	tMsk += getBaseRsrc(); // Create cal port.
	rMngr.createResourceGroup(baseName+"1", tMsk);

	// Coax jconnector assignment:  7=I-System (1AP), 8=Q-System (2AP), 5=I-User (1BP), 6=Q-User (2BP)
	Cosmos::BitMask userCoax;
	unsigned int jconnArray[] = { 7,5,8,6 };
	for(int index(0); index < 4; ++index) {
		tMsk = 0; 
		tMsk += index*2 + getBaseRsrc();
		rMngr.createResourceGroup(baseName+std::to_string(jconnArray[index]), tMsk);
		if (jconnArray[index] <= 6) userCoax += tMsk;
	}
	rMngr.growResourceGroup("RF_USERCOAX", userCoax);

	// Create our rfConfigHelper.  It self registers upon instantiation.
	new RFSystem::RfAwgCalConfigHelper(getInstrInfo(), Cosmos::PooledString(getName().c_str()));
}

void HSBInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
