/*************************************************************************\
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "AWGHRInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "xseries_awghr/AWGHRGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::AWGHRInstrument;

namespace {
	Phoenix::InstrumentFactory<AWGHRInstrument> AWGHRInstrumentFac("LTXC_PHX_AWGHR", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedIdA("LTXC",UTL_HWTYPE_AWGHR,"A.1", "982-0239-00");

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

	// Define the AWGHR as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _awgEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesig)
			COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "Channel Designation is NULL");

		std::string suffix = "";

		int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(idx, slot, maxChns, 0));
		suffix += (instanceUTL % 2) ? 'N' : 'P';
		
		chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax( ( idx / 2 ) + 1, slot, chDesig, suffix);
		
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}
}

AWGHRInstrument::AWGHRInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
	Instrument(id),
	_myBus(_instrInfo, pci, CPIxRegisterMapper::BigOnly),
	_xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus(), pci.initAdapterIdEeprom(_xBus, _brdId, _adaptedIdA))
{
	_myBus.establishXBusSM(_xBus);

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Establish the Instrument Event capabilities.
	_awgEvents.registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chain and then finalize the Construction.
	_board.constructJtagChain(_myBus.getJTagPort("JTag1"));
	_myBus.finalizeConstruction();
}

AWGHRInstrument::~AWGHRInstrument()
{
}

const std::string &AWGHRInstrument::getInstallDir() const
{
	return AWGHRInstrumentFac.findInstallDir();
}

std::string const &AWGHRInstrument::getFactoryName() const
{
	return AWGHRInstrumentFac.name();
}

void AWGHRInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool AWGHRInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void AWGHRInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void AWGHRInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void AWGHRInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void AWGHRInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void AWGHRInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int AWGHRInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_AWGHR;
}

void AWGHRInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

    // Fill in our resourceMasks and then establish our bus/resource assignment.
	Cosmos::BitMask big1Msk; // The AWGHR is on the XSeries bigBus register bus.
	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // BigBus2 not enabled.
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	for (int idx(MAX_RESOURCES_PER_BOARD_AWGHR), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		big1Msk += jdx;

	// Set the xseries BusSM resource mask incase it is needed.
	_xBus.initBus(big1Msk);

	_myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
	registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void AWGHRInstrument::createSpecialGroups()
{
	const char *baseName(UTL_HWTYPE_AWGHR);
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_AWGHR; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_AWGHR, UTL_PHX_CHDESIG_AWG, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_AWGHR; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_AWG, tMsk);

	_myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
}

void AWGHRInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}
