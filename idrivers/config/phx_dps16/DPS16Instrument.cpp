/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DPS16Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/DmdInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "UTLDMDGlobals.h"
#include "config/dmd_dps16/DPS16BoardCalData.h"

#define INSTALL_REGTABLE 1
#include "registers/DPS16.h"

using namespace LTXC;
using Phoenix::DPS16Instrument;

namespace {
	Phoenix::InstrumentFactory<DPS16Instrument> DPS16InstrumentFac("LTXC_PHX_DPS16", Phoenix::InstrumentPciFabric::DAdapter);
	Core::InstrumentId _adaptedId("LTXC","DMD_DPS16","00.AA","672-5454");

	// Get Diamond instrument factory.  This will load the DLL, resolving all outstanding Diamond symbols.
	Diamond::InstrFactoryItf *_dmdFac(Diamond::InstrFactoryItf::findFactory(_adaptedId,true));

	// DPS16 only support action request based on events.
	Phoenix::CpiBasicUserEvent::BasicAcc _dps16Events(Phoenix::CpiBasicUserEvent::ActMask);
}


static XDB::RegisterTable &DPS16Seg0()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DAdapter_Seg0", PHX_DPS16::SEG0::installRegTable);

	return *instance;
}


static XDB::RegisterTable &DPS16Seg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DAdapter_Seg1", PHX_DPS16::SEG1::installRegTable);

	return *instance;
}


static XDB::RegisterTable &DPS16Dmd()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("DPS16_Dmd", PHX_DPS16::DMD::installRegTable);

	return *instance;
}



DPS16Instrument::DPS16Instrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
	Instrument(id),
	_dmdAccess(pci.getDmdDevice(), Diamond::DPS16BIModule::getSimMapper()),
	_myBus(_instrInfo, pci, _dmdAccess.getBus()),
	_BIFpga(_instrInfo, "DPS16_BI"),
	_ICFpga(_instrInfo, "DPS16_IC", Core::Fpga::eraseType),
	_BI(_instrInfo, pci.getDmdDevice(), _BIFpga, _myBus.getDmdBus(), &_brdId),
	_board(_instrInfo, _myBus.getDmdBus(), _ICFpga, pci.getDmdDevice(), pci.initAdapterIdEeprom(_BI, _brdId, _adaptedId))
{
	_myBus.establishDBusSM(_BI);

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_BI);
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateSegRegTbl(0, DPS16Seg0());
	_myBus.updateSegRegTbl(1, DPS16Seg1());
	_myBus.updateDmdRegTbl(DPS16Dmd());

	// Set the load assist
	_BIFpga.setLoadPort(_myBus.getLoadPort());
	_ICFpga.setLoadPort(_myBus.getLoadPort());

	setAttribute("FpgaReload", "NotDutSafe");

	// Establish the DPS16 Event capabilities.
	_dps16Events.registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chains and then finalize the Construction.
	_BI.constructJtagChain(_myBus.getJTagPort("JTagB0"));
	_board.constructJtagChain(_myBus.getJTagPort("JTagB1"));
	_myBus.finalizeConstruction();
	_BI.finalizeConstruction();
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

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DPS16Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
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

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void DPS16Instrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());
}

void DPS16Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int DPS16Instrument::getResourceSpaceSize() const
{
	return MAX_CHANNELS_PER_BOARD_DPS16;
}

void DPS16Instrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	Cosmos::BitMask dmdMsk;	// The DPS16 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_DPS16), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;

	// Set the Diamond BusSM resource mask incase it is needed.
	_BI.initBus(dmdMsk);

	_myBus.initBus(seg1Msk, dmdMsk);
	registerRsrcList(seg1Msk + dmdMsk);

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
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_DPS16, UTL_PHX_CHDESIG_VI, chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_DPS16; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_VI, tMsk);
	PHXResourceHelper::growResourceGroup(UTL_DMD_HWTYPE_DPS16, tMsk);

	_myBus.assignDmdBus(_board); // Assign and setup the DmdBus resource mapping to the board.
}

void DPS16Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}
