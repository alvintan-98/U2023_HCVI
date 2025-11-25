/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DPS16Instrument.h" // 1st include to assure can compile standalone.
#include "DPS16BoardCalData.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "utl_support/UTLDMDGlobals.h"

#define INSTALL_REGTABLE 1
#include "registers/DPS16.h"

using namespace LTXC;
using Diamond::DPS16Instrument;

namespace {
	Diamond::InstrumentFactory<DPS16Instrument> DPS16InstrumentFac("LTXC_DMD_DPS16");
}


static XDB::RegisterTable &DPS16Dmd()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPS16_Dmd", DMD_DPS16::DMD::installRegTable);

	return *instance;
}


DPS16Instrument::DPS16Instrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_regAccess(pci, DPS16BIModule::getSimMapper()),
	_BIFpga(_instrInfo, "DPS16_BI"),
	_ICFpga(_instrInfo, "DPS16_IC"),
	_myBus(_instrInfo, pci, _BIFpga, _regAccess.getBus()),
	_board(_instrInfo, _myBus.getInstrBus(), _ICFpga, pci)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

   // Update / Install XDB register table(s).
   _myBus.updateRegTbl(DPS16Dmd());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

DPS16Instrument::~DPS16Instrument()
{
}

const std::string &DPS16Instrument::getInstallDir() const
{
	return DPS16InstrumentFac.findInstallDir();
}

std::string const &DPS16Instrument::getFactoryName() const
{
	return DPS16InstrumentFac.name();
}

void DPS16Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DPS16Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void DPS16Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------
// Initalize the DPS16 (may occur multiple times after power-on).
void DPS16Instrument::selfInit(Core::HWContext &hwc)
{
	selfReset(hwc);

	if (_state >= Configured) {
		// Make sure the cal data object gets constructed before cal expired
		// checking occurs.
		// Don't want to do it unless the instrument is configured and Fpga is loaded.
		try { // catch the exception in case of bad calData reference and output the error message
			DPS16BoardCalData &caldata(DPS16BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
		}
		catch (Cosmos::BaseException &exc) {
			std::cout<<std::endl
				<<"**** Warning: Failed to reference calData."<<std::endl
				<<" Instrument="<<getInstrInfo().getName()
				<<" Slot="<<getInstrInfo().getSlotId()
				<<", error:"<<exc.getErrorData().getDetail()
				<<std::endl;
		}
		Cosmos::BaseException::clearException();
	}
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DPS16Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void DPS16Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DPS16Instrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DPS16Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------------------
int DPS16Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_BOARD_DPS16;
}

void DPS16Instrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask dmdMsk;  // The DPS16 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_DPS16), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DPS16Instrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_DPS16; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
		DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_DPS16, UTL_DMD_CHDESIG_VI, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_DPS16; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_VI, tMsk);
	DMDResourceHelper::growResourceGroup("DPS16", tMsk);
}

void DPS16Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
