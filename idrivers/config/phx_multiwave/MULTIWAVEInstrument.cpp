/*************************************************************************\
* (c) Copyright 2010-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "MULTIWAVEInstrument.h" // 1st include to assure can compile standalone.
#include "MULTIWAVEBlockRegBus.h"
#include "config/dmd_multiwave/MwaveBoardCalData.h"
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxAdaptDInfra/DmdSimRegDirector.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "testerbus/manager/TesterBusIf.h"
#include "utl_support/UTLDMDGlobals.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/MultiWave.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::MULTIWAVEInstrument;

namespace {
	Phoenix::InstrumentFactory<MULTIWAVEInstrument> MULTIWAVEInstrumentFac("LTXC_PHX_MULTIWAVE", Phoenix::InstrumentPciFabric::DAdapter);
	Core::InstrumentId _adaptedId("LTXC","DMD_MULTIWAVE","00.AA","671-7119");

	// Get Diamond instrument factory.  This will load the DLL, resolving all outstanding Diamond symbols.
	Diamond::InstrFactoryItf *_dmdFac(Diamond::InstrFactoryItf::findFactory(_adaptedId,true));

	void createNumberedResourceGroup(int idx, int slot, int maxChns, char const *chDesignation, std::string &chnName, Cosmos::BitMask const &mask) {
		if(!chDesignation)
			COSMOS_THROW(Cosmos::RuntimeError, "Diamond::MULTIWAVEInstrument::createNumberedResourceGroup ", "chDesignation is NULL");

	std::string suffix("");
		int instanceUTL(Phoenix::PHXResourceHelper::system2userChannel(idx, slot, maxChns * 2, 0));
		suffix += (instanceUTL % 2) ? 'N' : 'P';
		chnName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(idx / 2 + 1, slot, chDesignation, suffix);
		Core::ResourceManager::Reference().createResourceGroup(chnName, mask);
#if 0
	printf( "\t ##########  idx %3d slot %3d maxChns %3d instanceUTL %3d :: %s\n", 
			idx, slot, maxChns, instanceUTL, chnName.c_str() );
#endif
	}

	Phoenix::CpiBasicUserEvent::BasicAcc _multiwaveEvents(Phoenix::CpiBasicUserEvent::ActMask|
	                                                      Phoenix::CpiBasicUserEvent::GenMask);

	XDB::RegisterTable &MwaveSeg0() {
	static XDB::RegisterTable *instance = new XDB::RegisterTable("Mwave_Seg0", PHX_MULTIWAVE::SEG0::installRegTable);
		return *instance;
	}

	XDB::RegisterTable &MwaveSeg1() {
		static XDB::RegisterTable *instance = new XDB::RegisterTable("Mwave_Seg1", PHX_MULTIWAVE::SEG1::installRegTable);
		return *instance;
	}

	XDB::RegisterTable &MwaveDmd() {
		static XDB::RegisterTable *instance = new XDB::RegisterTable("Mwave_Dmd", PHX_MULTIWAVE::DMD::installRegTable);
		return *instance;
	}
}

MULTIWAVEInstrument::MULTIWAVEInstrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
	Instrument(id),
	_baseBus(Core::TesterBusIf().isSimMode() 
			 ? static_cast<DmdRegisterDirector*>(new DmdSimRegDirector(pci.getDmdDevice(),Diamond::MULTIWAVEBIModule::getSimMapper()))
			 : static_cast<DmdRegisterDirector*>(new MULTIWAVEBlockRegBus(pci.getDmdDevice()))),
	_mwDmdBus(_baseBus->registerToBusManager()),
	_myBus(_instrInfo, pci, _mwDmdBus),
	_BIFpga(_instrInfo, "MULTIWAVE_BI"),
	_BI(_instrInfo, pci.getDmdDevice(), _BIFpga, _myBus.getDmdBus(), &_brdId),
	_board(_instrInfo, _myBus.getDmdBus(), pci.getDmdDevice(), pci.initAdapterIdEeprom(_BI, _brdId, _adaptedId))
{
	_myBus.establishDBusSM(_BI);
	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_BI);
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateSegRegTbl(0, MwaveSeg0());
	_myBus.updateSegRegTbl(1, MwaveSeg1());
	_myBus.updateDmdRegTbl(MwaveDmd());

	// Set the load assist
	_BIFpga.setLoadPort(_myBus.getLoadPort());

	// Establish the Multiwave Event capabilities.
	_multiwaveEvents.registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chains and then finalize the Construction.
	_BI.constructJtagChain(_myBus.getJTagPort("JTagB0"));
	_board.constructJtagChains(_myBus.getJTagPort("JTagB0"));
	_myBus.finalizeConstruction();
	_BI.finalizeConstruction();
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

	// Must do serial reset for each module / segBus section.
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

void MULTIWAVEInstrument::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);

  if (_state >= Configured) {
    // Make sure the cal data object gets constructed before cal expired
    // checking occurs.
    // Don't want to do it unless the instrument is configured and Fpga is loaded.
    try { // catch the exception in case of bad calData reference and output the error message
      MwaveBoardCalData &caldata(MwaveBoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void MULTIWAVEInstrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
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
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	Cosmos::BitMask dmdMsk;
	int jdx(getBaseRsrc());
	for (int idx(MAX_CHANNELS_PER_BOARD_AWGMW); --idx >= 0; ++jdx) dmdMsk += jdx;
	for (int idx(MAX_CHANNELS_PER_BOARD_DIGMW); --idx >= 0; ++jdx) dmdMsk += jdx;

	// Set the Diamond BusSM resource mask incase it is needed.
	_BI.initBus(dmdMsk);

	_myBus.initBus(seg1Msk, dmdMsk);
	registerRsrcList(seg1Msk + dmdMsk);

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
		createNumberedResourceGroup(jdx, slot, MAX_CHANNELS_PER_BOARD_AWGMW, UTL_PHX_CHDESIG_AWG, chnName, tMsk); // AWG_x_P
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); taMsk += tMsk;
		createNumberedResourceGroup(jdx + 1, slot, MAX_CHANNELS_PER_BOARD_AWGMW, UTL_PHX_CHDESIG_AWG, chnName, tMsk); // AWG_x_N
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); tdMsk += tMsk;
		createNumberedResourceGroup(jdx, slot, MAX_CHANNELS_PER_BOARD_DIGMW, UTL_PHX_CHDESIG_DIG, chnName, tMsk); // DIG_x_P
		tMsk = 0; tMsk += ++idx + getBaseRsrc(); tdMsk += tMsk;
		createNumberedResourceGroup(++jdx, slot, MAX_CHANNELS_PER_BOARD_DIGMW, UTL_PHX_CHDESIG_DIG, chnName, tMsk); // DIG_x_N
	}

	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_AWG, taMsk);
	PHXResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_AWGMW, taMsk);
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_DIG, tdMsk);
	PHXResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DIGMW, tdMsk);

	_myBus.assignDmdBus(_board); // Assign and setup the DmdBus resource mapping to the board.
}

void MULTIWAVEInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if ( !hwc.isSimMode() && !_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}
