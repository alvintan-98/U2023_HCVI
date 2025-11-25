/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HSIOInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_hsio/HSIOGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include <boost/lexical_cast.hpp>

#define INSTALL_REGTABLE 1
#include "registers/HSIO.h"
#include "registers/PHX_XADAPTER.h"

using namespace LTXC;
using namespace PHX_HSIO;
using Phoenix::HSIOInstrument;

namespace {
	Phoenix::InstrumentFactory<HSIOInstrument> HSIOInstrumentFac("LTXC_PHX_HSIO" , Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedId("LTXC",UTL_HWTYPE_HSIO,"00.AA", "974-1363");

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFac(Xseries::InstrFactoryItf::findFactory(_adaptedId,true));

  	const XDB::RegisterTable HsioSeg0("Hsio_Seg0", PHX_HSIO::SEG0::installRegTable);
	const XDB::RegisterTable HsioSeg1("Hsio_Seg1", PHX_HSIO::SEG1::installRegTable);

	// Define the HSIO as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _digEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask) {

		std::string suffix = "";

		//Create names HSIOTX1P, HSIOTX1N, HSIORX1P, HSIORX1N, etc........
		int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(idx, slot, maxChns, 0));
		
		suffix += ((idx % 2) == 1) ? 'N' : 'P';
		
		chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (idx / 4) + 1, slot, chDesig, suffix);
		
#if 0
		printf( "\t ###########  idx %3d slot %3d maxChns %4d  instanceUTL %4d :: chnName %-16s suffix %-3s\n", 
				idx, slot, maxChns, instanceUTL, chnName.c_str(), suffix.c_str() );
#endif
		
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}

	enum {
		HSIO_BI_VIRT_SLOT = 0x0E,     // Big Bus register # for Virtual Slot.
		HSIO_BI_RESET     = 0x0F      // Big Bus register # for Reset.
	};
}


static XDB::RegisterTable &HsioHuge()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("Hsio_Huge", PHX_HSIO::HSIO_HUGE::installRegTable);

	return *instance;
}


HSIOInstrument::HSIOInstrument(const Core::InstrumentId &adapterId, Phoenix::InstrumentPciFabric &pci) :
	Instrument(adapterId),
	_myBus(_instrInfo, pci, CPIxRegisterMapper::HSIOHuge, &_bigBus, 0xD),
	_xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus(), _myBus.getHugeXBus())
{
	_myBus.establishXBusSM(_xBus); // Link xBus to adapter before anything else.

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Establish the Instrument Event capabilities.
	_digEvents.registerToLink(_myBus.getEventLink());

	// Update / Install XDB register table(s).
	_myBus.updateXRegTbl(XDB::RegisterTable::nullTable(), false);
	_myBus.updateXRegTbl(HsioHuge(), true);

	// Fill in the JTag umbillical chains and then finalize the Construction.
	_board.constructJtagChain(_myBus.getJTagPort("JTag1"));
	_myBus.finalizeConstruction();
}

HSIOInstrument::~HSIOInstrument()
{
}

const std::string &HSIOInstrument::getInstallDir() const
{
	return HSIOInstrumentFac.findInstallDir();
}

std::string const &HSIOInstrument::getFactoryName() const
{
	return HSIOInstrumentFac.name();
}

void HSIOInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HSIOInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HSIOInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HSIOInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HSIOInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HSIOInstrument::instantiateDrivers()
{
	_board.instantiateDrivers();
}

void HSIOInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int HSIOInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_HSIO;
}

void HSIOInstrument::_powerOnReset(Core::HWContext &hwc)
{
	// The HSIO must be setup for slot 13, from CPIx standpoint for HugeBus access.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBusByName("BigBus")); // Set to bigBus.
	reg.write(HSIO_BI_RESET, 0x4); // BI_PURST - Perform a power on reset
	Cosmos::MicroSecDelay::wait(500000); // HELP, Niraj, Need to confirm. Requires 0.5 sec delay afterwards
}

void HSIOInstrument::_enableHugeSpace(Core::HWContext &hwc)
{
	// The HSIO must be setup for slot 13, from CPIx standpoint for HugeBus access.
	Core::Register &reg(hwc.getRegister());
	reg.setRegisterBus(getRegisterBusByName("BigBus")); // Set to bigBus.
	reg.write(HSIO_BI_VIRT_SLOT, 0x8000);
	reg.setRegisterBus(getRegisterBusByName("HugeBus")); // Set to HugeBus.
 	reg.write(HSIO_HUGE::FX1::BSWMODE, 0x3); // Set BIBB Firmware Mode - Using PEIC internal gain of 1.125 for PPMU FI
}

void HSIOInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	_powerOnReset(hwc);		// Temp. fix to ensure HSIO boards come up in correct state  
	_enableHugeSpace(hwc);		// First access, enable HugeBus access.

	// Fill in our resourceMasks and then establish our bus/resource assignment.
	Cosmos::BitMask hugeMsk;  // The HSIO is on the XSeries huge register bus.
	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big1Msk(Cosmos::BitMask::emptyMask()); // Big1Bus internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // Big2Bus not enabled.

	for (int idx(MAX_RESOURCES_PER_BOARD_HSIO), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		hugeMsk += jdx;

	// Set the Xseries BusSM resource mask incase it is needed.
	_xBus.initBus(big1Msk);

	_myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
	registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HSIOInstrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	Cosmos::BitMask txMsk;
	Cosmos::BitMask rxMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ) {		//	each channel is 4 resources
		tMsk = 0; tMsk += idx + getBaseRsrc(); txMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_PHX_CHDESIG_TX, chnName, tMsk);
		tMsk = 0; tMsk += idx + getBaseRsrc(); txMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_PHX_CHDESIG_TX, chnName, tMsk);
		tMsk = 0; tMsk += idx + getBaseRsrc(); rxMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_PHX_CHDESIG_RX, chnName, tMsk);
		tMsk = 0; tMsk += idx + getBaseRsrc(); rxMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx++, slot, MAX_RESOURCES_PER_BOARD_HSIO, UTL_PHX_CHDESIG_RX, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_HSIO; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO,    tMsk);
	PHXResourceHelper::growResourceGroup(UTL_HWTYPE_HUGEBUS, tMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_TX, txMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_RX, rxMsk);
	PHXResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO_TX, txMsk);
	PHXResourceHelper::growResourceGroup(UTL_HWTYPE_HSIO_RX, rxMsk);
}

void HSIOInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);

	_enableHugeSpace(hwc);		// Assure HugeBus is re-enabled after programming FPGA's.
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

// ---------------------------------------------------------------------------

void HSIOInstrument::selfInit(Core::HWContext &hwc)
{
    // Initialize default setup (e.g., LOLBDLY) for the board based on system type (for DMDx, systemType = 0)
    _board.initDefaultBoardSetup(hwc, 0);
}

// ---------------------------------------------------------------------------
