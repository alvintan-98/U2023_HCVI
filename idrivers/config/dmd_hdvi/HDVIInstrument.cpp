/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "HDVIInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "utl_support/UTLDMDGlobals.h"

#define INSTALL_REGTABLE 1
#include "registers/HDVI.h"

using namespace LTXC;
using Diamond::HDVIInstrument;

namespace {
	Diamond::InstrumentFactory<HDVIInstrument> HDVIInstrumentFac("LTXC_DMD_HDVI");
}


static XDB::RegisterTable &HDVIDmd()
{
	XDB::RegisterTable *instance = new XDB::RegisterTable("HDVI_Dmd", DMD_HDVI::DMD::installRegTable, true);

	return *instance;
}


HDVIInstrument::HDVIInstrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_regAccess(pci, HDVIBIModule::getSimMapper()),
	_BIFpga(_instrInfo, "HDVI_BI"),
	_ICFpga(_instrInfo, "HDVI_IC"),
	_myBus(_instrInfo, pci, _BIFpga, _regAccess.getBus()),
	_board(_instrInfo, _myBus.getInstrBus(), _ICFpga, pci)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

   // Update / Install XDB register table(s).
   _myBus.updateRegTbl(HDVIDmd());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

HDVIInstrument::~HDVIInstrument()
{
}

const std::string &HDVIInstrument::getInstallDir() const
{
	return HDVIInstrumentFac.findInstallDir();
}

std::string const &HDVIInstrument::getFactoryName() const
{
	return HDVIInstrumentFac.name();
}

void HDVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HDVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{ 
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void HDVIInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void HDVIInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void HDVIInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HDVIInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void HDVIInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int HDVIInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_BOARD_HDVI;
}

void HDVIInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask dmdMsk;  // The HDVI is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_HDVI), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void HDVIInstrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;

	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_HDVI; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_HDVI, UTL_DMD_CHDESIG_VI, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_HDVI; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_VI, tMsk);
	DMDResourceHelper::growResourceGroup("HDVI", tMsk);
}

void HDVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
