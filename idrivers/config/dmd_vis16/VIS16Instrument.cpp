/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "VIS16Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "utl_support/UTLDMDGlobals.h"

#define INSTALL_REGTABLE 1
#include "registers/VIS16.h"

using namespace LTXC;
using Diamond::VIS16Instrument;

namespace {
	Diamond::InstrumentFactory<VIS16Instrument> VIS16InstrumentFac("LTXC_DMD_VIS16");
}


static XDB::RegisterTable &VIS16Dmd()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VIS16_Dmd", DMD_VIS16::DMD::installRegTable);

	return *instance;
}


VIS16Instrument::VIS16Instrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_regAccess(pci, VIS16BIModule::getSimMapper(), DMD_VIS16::DMD::VIS16_IC::IC_REG_TEST /*or on BI reg DMD_VIS16::DMD::VIS16_BI::BI_REG_TEST or IC last chan reg? + DMD_VIS16::DMD::VIS16_IC::VIS_CH_OFFSET * 15*/),
	_BIFpga(_instrInfo, "VIS16_BI"),
	_myBus(_instrInfo, pci, _BIFpga, _regAccess.getBus()),
	_board(_instrInfo, _myBus.getInstrBus(), pci)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateRegTbl(VIS16Dmd());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

VIS16Instrument::~VIS16Instrument()
{
}

const std::string &VIS16Instrument::getInstallDir() const
{
	return VIS16InstrumentFac.findInstallDir();
}

std::string const &VIS16Instrument::getFactoryName() const
{
	return VIS16InstrumentFac.name();
}

void VIS16Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool VIS16Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void VIS16Instrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void VIS16Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void VIS16Instrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void VIS16Instrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

	// directly load associated PhysicalDriver.
	//VIS16InstrumentFac.loadIDriver("vis16");
	//VIS16InstrumentFac.loadIDriver("vis16_tmu");
	CommonSys::PluginFinder::loadIDriver("DMD", "vis16", getInstallDir());
	CommonSys::PluginFinder::loadIDriver("DMD", "vis16_tmu", getInstallDir());
}

void VIS16Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int VIS16Instrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_BOARD_VIS16;
}

void VIS16Instrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask dmdMsk;  // The VIS16 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_VIS16), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void VIS16Instrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk;
	int slot = getSlotId();
	std::string chnName;
#if 0
	std::string suffix("A");
#endif
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_VIS16; ++idx) {
		tMsk = 0; tMsk += idx + getBaseRsrc();
#if 0
		chnName = DMDResourceHelper::getSlotChannelSyntax (idx + 1, slot, UTL_DMD_CHDESIG_VI, suffix);
#else
		chnName = DMDResourceHelper::getSlotChannelSyntax (idx + 1, slot, UTL_DMD_CHDESIG_VI);
#endif
		Core::ResourceManager::Reference().createResourceGroup(chnName, tMsk);
		//	DMDResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_VIS16, UTL_DMD_CHDESIG_VI, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_VIS16; ++idx)
		tMsk += idx + getBaseRsrc();
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_VI, tMsk);
	DMDResourceHelper::growResourceGroup("VIS16", tMsk);
}

void VIS16Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
