/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "AWGHSBInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_awghsb/AWGHSBGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include "support_lib/rf_config/RFConfigManager.h"

#define INSTALL_REGTABLE 1
#include "registers/AWGHSB.h"

using namespace LTXC;
using Phoenix::HSBInstrument;
using Phoenix::AWGHSBInstrument;
using Phoenix::SWGHSBInstrument;

namespace {
	Phoenix::InstrumentFactory<AWGHSBInstrument> AWGHSBInstrumentFac("LTXC_PHX_AWGHSB", Phoenix::InstrumentPciFabric::XAdapter);
	Phoenix::InstrumentFactory<SWGHSBInstrument> SWGHSBInstrumentFac("LTXC_PHX_SWGHSB", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedIdA("LTXC",UTL_HWTYPE_AWGHSB,"00.AA", "982-1005");
	Core::InstrumentId _adaptedIdS("LTXC",UTL_HWTYPE_SWGHSB,"00.AA", "982-1157");

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

	enum { HSB_RST = 0x22,  HSB_RST_SET1 = 1, HSB_RST_SET3 = 3, HSB_RST_SET7 = 7 };

	// Define the HSB as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _hsbEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

    XDB::RegisterTable &AwgBig() {
        static XDB::RegisterTable *instance = new XDB::RegisterTable("AwgHsb_Big", PHX_AWGHSB::BIG::installRegTable, true);
        return *instance;
    }
    
    // start and end byte address for eeprom switch count in AWGHSB instrument
    const unsigned AWGHSB_EEPROM_SWITCH_COUNT_START = 512;
    const unsigned AWGHSB_EEPROM_SWITCH_COUNT_END = 1144;
}

//----------------------------------------------------------------------------------------------
AWGHSBInstrument::AWGHSBInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci)
	: HSBInstrument(adapterId, pci, _adaptedIdA)
{
}

AWGHSBInstrument::~AWGHSBInstrument()
{
}

std::string const &AWGHSBInstrument::getFactoryName() const
{
	return AWGHSBInstrumentFac.name();
}

//----------------------------------------------------------------------------------------------
SWGHSBInstrument::SWGHSBInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci)
	: HSBInstrument(adapterId, pci, _adaptedIdS)
{
}

SWGHSBInstrument::~SWGHSBInstrument()
{
}

std::string const &SWGHSBInstrument::getFactoryName() const
{
	return SWGHSBInstrumentFac.name();
}

//----------------------------------------------------------------------------------------------
HSBInstrument::HSBInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci, const Core::InstrumentId &baseId)
	: Instrument(adapterId)
	, _myBus(_instrInfo, pci, CPIxRegisterMapper::BigOnly, &_bigBus)
	, _xBus(_instrInfo, _myBus.getBigXBus())
	, _board(_instrInfo, _xBus.getBigBus(), pci.initAdapterIdEeprom(_xBus, _brdId, baseId))
{
	_myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Establish the Instrument Event capabilities.
	_hsbEvents.registerToLink(_myBus.getEventLink());

	// Update / Install XDB register table(s).
	_myBus.updateXRegTbl(AwgBig());

	// Fill in the JTag umbillical chain and then finalize the Construction.
	_board.constructJtagChain(_myBus.getJTagPort("JTag1"));

    // EEPROM section for storing switch count data
    // Each switch count is stored as an unsigned int (4 bytes)
    // There are 158 switches, so the total size of this section is 158 * 4 bytes = 632 bytes
    // This section starts at SWITCH_COUNT_START memory address of EEPROM, ends at SWITCH_COUNT_END
	registerEeprom(*new Core::EepromSection(*_myBus.findEeprom("Id"), "relayCount", AWGHSB_EEPROM_SWITCH_COUNT_START, AWGHSB_EEPROM_SWITCH_COUNT_END));


	_myBus.finalizeConstruction();
}

HSBInstrument::~HSBInstrument()
{
}

const std::string &HSBInstrument::getInstallDir() const
{
	return AWGHSBInstrumentFac.findInstallDir();
}

//----------------------------------------------------------------------------------------------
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

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HSBInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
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

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HSBInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

#ifdef AWGHSB_PLUGIN
    // directly load associated PhysicalDrivers.
    std::string const &testerType("PHX");
    std::string const &installDir(getInstallDir());
    CommonSys::PluginFinder::loadIDriver(testerType, "awghsb",       installDir);
    CommonSys::PluginFinder::loadIDriver(testerType, "awghsb_clock", installDir);
#endif
}

void HSBInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int HSBInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_AWGHSB;
}

void HSBInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	// Fill in our resourceMasks and then establish our bus/resource assignment.
	Cosmos::BitMask big1Msk;
	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	// The AWGHSB is on the XSeries Big register bus.
	for (int idx(MAX_RESOURCES_PER_BOARD_AWGHSB), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		big1Msk += jdx;

	// Set the Xseries BusSM resource mask incase it is needed.
	_xBus.initBus(big1Msk);

	_myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
	registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HSBInstrument::createSpecialGroups()
{
	// generic pin name is always AWG for the Adapterboard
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
	rMngr.growResourceGroup("PHX_AWGHSB", fullMsk); // Our instrument always has AWGHSB capability.
	rMngr.growResourceGroup("AWGHSB", fullMsk); // Our instrument always has AWGHSB capability.
    rMngr.growResourceGroup("RF_CONTROLABLE", fullMsk);
    rMngr.growResourceGroup("RF_CONTROL_AWG", fullMsk);
    if (isSwg())
        rMngr.growResourceGroup(UTL_HWTYPE_SWGHSB, fullMsk); // Only grow the SWGHSB name for instruments with this capability.

    baseName = getName().substr(4); // Knock off leading PHX_
	baseName += std::to_string(getSlotId())+"_J";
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

	_myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.

    // Create our rfConfigHelper.  It self registers upon instantiation.
    new RFSystem::RfAwgCalConfigHelper(getInstrInfo(), Cosmos::PooledString(getName().substr(4).c_str()));
}

void HSBInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

void HSBInstrument::powerOnReset(Core::HWContext &hwc)
{
	_myBus.powerOnReset(hwc);

	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(_myBus.getBigXBus());
	int rval(reg.read(HSB_RST));
	reg.write(HSB_RST, 0);
	reg.read(HSB_RST);			// PowerOnReset time, status poller is not active.
	hwc.usDelay().wait(800);
	reg.write(HSB_RST, HSB_RST_SET1);
	reg.read(HSB_RST);
	hwc.usDelay().wait(800);
	if (rval & 0x6) {
		reg.write(HSB_RST, HSB_RST_SET7);
		reg.read(HSB_RST);
	}
}

//---------------------------------------------------
