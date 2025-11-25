/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIGHSBInstrument.h" // Assure can compile standalone.
#include "DIGHSBGlobals.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/XseriesInfrastruc/globals/XSeriesResourceHelper.h"

#include "support_lib/rf_config/RFConfigManager.h"

#include <algorithm>

#include <boost/lexical_cast.hpp>

// lc-comp/core/testerbus
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "registers/DIGHSB.h"

using namespace LTXC;
using Xseries::DIGHSBInstrument;
using Xseries::XSResourceHelper;

namespace {
	Xseries::InstrumentFactory<DIGHSBInstrument> DIGHSBInstrumentFac("LTXC_DIGHSB");
}


static XDB::RegisterTable &DigBig()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DIGHSB_Big", XSeries_DIGHSB::BIG::installRegTable, true);

	return *instance;
}


DIGHSBInstrument::DIGHSBInstrument(const Core::InstrumentId &id, Core::RegisterBus &bigBus, Core::RegisterBus*) :
	Instrument(id),
    // This is a big bus-only instrument.  Ignore the passed-in huge bus arg, if any.
	_myBus(_instrInfo, bigBus, 0),
	_board(_instrInfo, _myBus.getBigBus())
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(DigBig());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

DIGHSBInstrument::~DIGHSBInstrument()
{
}

const std::string &DIGHSBInstrument::getInstallDir() const
{
	return DIGHSBInstrumentFac.findInstallDir();
}

const std::string &DIGHSBInstrument::getFactoryName() const
{
	return DIGHSBInstrumentFac.name();
}

void DIGHSBInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DIGHSBInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DIGHSBInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DIGHSBInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// XSeries BigBus instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DIGHSBInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//---------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DIGHSBInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef DIGHSB_PLUGIN
    std::string const &testerType("Xseries");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "dighsb", installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "dighsb_clock", installDir);
#endif
}

void DIGHSBInstrument::identifyUnisonIDrivers()
{
}

//---------------------------------------------------------------------------
int DIGHSBInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_DIGHSB;
}

void DIGHSBInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask xMsk; // The DIGHSB is on the XSeries register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_DIGHSB), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		xMsk += jdx;
	_myBus.initBus(xMsk);
	registerRsrcList(xMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DIGHSBInstrument::createSpecialGroups()
{
	const char *systemTypeName( LTXC::Core::TesterBusIf().getSystemTypeName().c_str() );
	// generic pin name is always DIG for the Adapterboard
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
    Core::ResourceManager &rMngr(Core::ResourceManager::Reference());
	Cosmos::BitMask tMsk, fullMsk;
    std::string baseName("Slot"+std::to_string(getSlotId())+".DIG_");
    const char *suffix[4] = { "_AP", "_AN", "_BP", "_BN" };
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DIGHSB; ++idx) {		//	each channel is 4 resources
		tMsk = 0; tMsk += idx + getBaseRsrc();
        std::string chnName(baseName + std::to_string((idx/4)+1) + suffix[idx%4]);
        rMngr.createResourceGroup(chnName, tMsk);
        fullMsk |= tMsk;
	}
    baseName.pop_back();
	rMngr.growResourceGroup(baseName, fullMsk); // Not sure who uses this but support it anyway.
	rMngr.growResourceGroup("DIGHSB", fullMsk);
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_DIG", fullMsk);

	baseName = "DIGHSB"+std::to_string(getSlotId())+"_J";
	tMsk = 0; 
	tMsk += getBaseRsrc(); // Create cal port.
	rMngr.createResourceGroup(baseName+"1", tMsk);

	baseName = "DIGHSB"+std::to_string(getSlotId())+"_J";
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
    new RFSystem::HwConfigTable::InstrHelper(getInstrInfo(), Cosmos::PooledString("DIG"));
}

void DIGHSBInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
