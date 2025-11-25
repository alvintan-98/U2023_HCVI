/*************************************************************************\
* (c) Copyright 2012-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
#include "DIGHRInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/PhxAdaptXInfra/CPIxBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/xseries_dighr/DIGHRGlobals.h"
#include "config/infrastructures/XseriesInfrastruc/databus/InstrumentFactory.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::DIGHRInstrument;

namespace {
	Phoenix::InstrumentFactory<DIGHRInstrument> DIGHRInstrumentFac("LTXC_PHX_DIGHR", Phoenix::InstrumentPciFabric::XAdapter);
	Core::InstrumentId _adaptedIdA("LTXC",UTL_HWTYPE_DIGHR,"A.1", "982-0239-00");

	// Get X-Series instrument factory.  This will load the DLL, resolving all outstanding X-Series symbols.
	Xseries::InstrFactoryItf *_xFacA(Xseries::InstrFactoryItf::findFactory(_adaptedIdA,true));

	// Define the DIGHR as an actor/generator of events.
	Phoenix::CPIxBasicUserEvent::ActionCtr _digEvents(Phoenix::CpiBasicUserEvent::ActMask |
													  Phoenix::CpiBasicUserEvent::GenMask);

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesig, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesig)
			COSMOS_THROW(Cosmos::RuntimeError, "Xseries::createNumberedResourceGroup ", "chDesig is NULL");

		std::string suffix = "";

		int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(idx, slot, maxChns, 0));
		
		suffix += (instanceUTL % 2) ? 'N' : 'P';
		
		chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax( (idx / 2) + 1, slot, chDesig, suffix);
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
	}
}

DIGHRInstrument::DIGHRInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
	Instrument(id),
	_myBus(_instrInfo, pci, CPIxRegisterMapper::BigOnly),
	_xBus(_instrInfo, _myBus.getBigXBus()),
	_board(_instrInfo, _xBus.getBigBus(), pci.initAdapterIdEeprom(_xBus, _brdId, _adaptedIdA))
{
	_myBus.establishXBusSM(_xBus);

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Establish the Instrument Event capabilities.
	_digEvents.registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chain and then finalize the Construction.
	_board.constructJtagChain(_myBus.getJTagPort("JTag1"));
	_myBus.finalizeConstruction();
}

DIGHRInstrument::~DIGHRInstrument()
{
}

const std::string &DIGHRInstrument::getInstallDir() const
{
	return DIGHRInstrumentFac.findInstallDir();
}

std::string const &DIGHRInstrument::getFactoryName() const
{
	return DIGHRInstrumentFac.name();
}

void DIGHRInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DIGHRInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DIGHRInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DIGHRInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DIGHRInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DIGHRInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DIGHRInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DIGHRInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_RESOURCES_PER_BOARD_DIGHR;
}

void DIGHRInstrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateCPIx(hwc); // First validate JTag, this may determine Hw module existence.

	// Fill in our resourceMasks and then establish our bus/resource assignment.
	Cosmos::BitMask big1Msk; // The DIGHR is on the XSeries bigBus register bus.
	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	const Cosmos::BitMask &big2Msk(Cosmos::BitMask::emptyMask()); // BigBus2 not enabled.
	const Cosmos::BitMask &hugeMsk(Cosmos::BitMask::emptyMask()); // HugeBus not enabled.

	for (int idx(MAX_RESOURCES_PER_BOARD_DIGHR), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		big1Msk += jdx;

	// Set the xseries BusSM resource mask incase it is needed.
	_xBus.initBus(big1Msk);

	_myBus.initBus(seg1Msk, big1Msk, big2Msk, hugeMsk);
	registerRsrcList(seg1Msk + big1Msk + big2Msk + hugeMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DIGHRInstrument::createSpecialGroups()
{
	const char *baseName(UTL_HWTYPE_DIGHR);
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DIGHR; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		createNumberedResourceGroup(idx, slot, MAX_RESOURCES_PER_BOARD_DIGHR, UTL_PHX_CHDESIG_DIG, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DIGHR; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_DIG, tMsk);

	_myBus.assignBigXBus(_board); // Assign and setup the BigBus resource mapping to the board.
}

void DIGHRInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}
