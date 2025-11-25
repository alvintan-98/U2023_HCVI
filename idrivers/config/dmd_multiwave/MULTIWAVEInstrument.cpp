/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MULTIWAVEInstrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/DmdRegSimulator.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/DmdInfrastruc/globals/DmdResourceHelper.h"
#include "testerbus/manager/TesterBusIf.h"
#include "utl_support/UTLDMDGlobals.h"
#include "MWaveBlockRegBus.h"

#define INSTALL_REGTABLE 1
#include "XDB/DMD/derived/registers/MultiWave.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Diamond::MULTIWAVEInstrument;

namespace {
	Diamond::InstrumentFactory<MULTIWAVEInstrument> MULTIWAVEInstrumentFac("LTXC_DMD_MULTIWAVE");

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesignation)
			COSMOS_THROW(Cosmos::RuntimeError, "Diamond::MULTIWAVEInstrument::createNumberedResourceGroup ", "chDesignation is NULL");

		std::string suffix("");
		int instanceUTL(Diamond::DMDResourceHelper::system2userChannel(idx, slot, maxChns * 2, 0));
		suffix += (instanceUTL % 2) ? 'N' : 'P';
		chnName = Diamond::DMDResourceHelper::getSlotChannelSyntax(idx / 2 + 1, slot, chDesignation, suffix);
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
#if 0
	printf( "\t ##########  idx %3d slot %3d maxChns %3d instanceUTL %3d :: %s\n", 
			idx, slot, maxChns, instanceUTL, chnName.c_str() );
#endif
	}

	XDB::RegisterTable &MwaveDmd() {
		static XDB::RegisterTable *instance = new XDB::RegisterTable("Mwave_Dmd", DMD_MULTIWAVE::DMD::installRegTable);
		return *instance;
	}
}

MULTIWAVEInstrument::MULTIWAVEInstrument(const Core::InstrumentId &id, Core::PciDevice &pci) :
	Instrument(id),
	_baseBus(Core::TesterBusIf().isSimMode() 
			 ? static_cast<DmdRegisterBus*>(new DmdRegSimulator(pci,MULTIWAVEBIModule::getSimMapper()))
			 : static_cast<DmdRegisterBus*>(new MWaveBlockRegBus(pci))),
	_mwRegBus(_baseBus->registerToBusManager()),
	_BIFpga(_instrInfo, "MULTIWAVE_BI"),
	_myBus(_instrInfo, pci, _BIFpga, _mwRegBus),
	_board(_instrInfo, _myBus.getInstrBus(), pci)
{
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_board);

	// Update / Install XDB register table(s).
	_mwRegBus.updateRegTable(MwaveDmd());

	// After all registration finalize the Construction.
	_myBus.finalizeConstruction();
}

MULTIWAVEInstrument::~MULTIWAVEInstrument()
{
	delete _baseBus;
}

const std::string &MULTIWAVEInstrument::getInstallDir() const
{
	return MULTIWAVEInstrumentFac.findInstallDir();
}

std::string const &MULTIWAVEInstrument::getFactoryName() const
{
	return MULTIWAVEInstrumentFac.name();
}

void MULTIWAVEInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
	_myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool MULTIWAVEInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
	bool err(_myBus.checkAndClearStatus(estat));
	err |= _board.checkAndClearStatus(estat);
	return err;
}

void MULTIWAVEInstrument::initialize(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must initialize individually (serially).
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void MULTIWAVEInstrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Diamond instruments must reset individually (serially).
	Instrument::resetSerial(hwc);
}

// Called at the beginning of every device test.
// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void MULTIWAVEInstrument::fastReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// With serial Initialization required, leave fast Reset to the registered drivers.
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void MULTIWAVEInstrument::instantiateDrivers()
{
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void MULTIWAVEInstrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int MULTIWAVEInstrument::getResourceSpaceSize() const
{
	// System determines alignment rules within and across types.
	return MAX_CHANNELS_PER_BOARD_AWGMW + MAX_CHANNELS_PER_BOARD_DIGMW;
}

void MULTIWAVEInstrument::hwProbe(Core::HWContext &hwc)
{
	Cosmos::BitMask dmdMsk;  // The MULTIWAVE is on the Dmd register bus.
	int jdx(getBaseRsrc());
	for (int idx(MAX_CHANNELS_PER_BOARD_AWGMW); --idx >= 0; ++jdx) dmdMsk += jdx;
	for (int idx(MAX_CHANNELS_PER_BOARD_DIGMW); --idx >= 0; ++jdx) dmdMsk += jdx;
	_myBus.initBus(dmdMsk);
	registerRsrcList(dmdMsk);

	_state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void MULTIWAVEInstrument::createSpecialGroups()
{
	// Create uniquely numbered pre-defined names for resources's.
	//  ** Do the individual Names first so the Resources pick up these names.
	//     Then do the groups.
	Cosmos::BitMask tMsk, taMsk, tdMsk;
	int slot = getSlotId();
	std::string chnName;

	// hw rsrc order 0-7 is AWG_1, DIG_1, AWG_2, ...
	// tb Rsrc order 0-15 is AWG_1_P, AWG_1_N, DIG_1_P, DIG_1_N, AWG_2_P, ...
	// hw rsrc = (tb Rsrc) >> 1
	for (int idx(0), jdx(0); idx < MAX_CHANNELS_PER_BOARD_AWGMW + MAX_CHANNELS_PER_BOARD_DIGMW; ++idx, ++jdx) {
		tMsk = 0; tMsk +=   idx + getBaseRsrc(); taMsk += tMsk;
		createNumberedResourceGroup(jdx, slot, MAX_CHANNELS_PER_BOARD_AWGMW, UTL_DMD_CHDESIG_AWG, chnName, tMsk); // AWG_x_P
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); taMsk += tMsk;
		createNumberedResourceGroup(jdx + 1, slot, MAX_CHANNELS_PER_BOARD_AWGMW, UTL_DMD_CHDESIG_AWG, chnName, tMsk); // AWG_x_N
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); tdMsk += tMsk;
		createNumberedResourceGroup(jdx, slot, MAX_CHANNELS_PER_BOARD_DIGMW, UTL_DMD_CHDESIG_DIG, chnName, tMsk); // DIG_x_P
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); tdMsk += tMsk;
		createNumberedResourceGroup(++jdx, slot, MAX_CHANNELS_PER_BOARD_DIGMW, UTL_DMD_CHDESIG_DIG, chnName, tMsk); // DIG_x_N
	}

	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_AWG, taMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_AWGMW, taMsk);
	DMDResourceHelper::growResourceGroup(slot, UTL_DMD_CHDESIG_DIG, tdMsk);
	DMDResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIGMW, tdMsk);
}

void MULTIWAVEInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
}
