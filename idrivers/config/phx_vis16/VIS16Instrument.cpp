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
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/dmd_vis16/VIS16BoardCalData.h"
#include "UTLDMDGlobals.h"

#define INSTALL_REGTABLE 1
#include "registers/VIS16.h"

using namespace LTXC;
using Phoenix::VIS16Instrument;

namespace {
	Phoenix::InstrumentFactory<VIS16Instrument> VIS16InstrumentFac("LTXC_PHX_VIS16", Phoenix::InstrumentPciFabric::DAdapter);
	Core::InstrumentId _adaptedId("LTXC","DMD_VIS16","00.AA","672-7109");

	// Get Diamond instrument factory.  This will load the DLL, resolving all outstanding Diamond symbols.
	Diamond::InstrFactoryItf *_dmdFac(Diamond::InstrFactoryItf::findFactory(_adaptedId,true));

	// VIS16 only support action request based on events.
	Phoenix::CpiBasicUserEvent::BasicAcc _vis16Events(Phoenix::CpiBasicUserEvent::ActMask);
}


static XDB::RegisterTable &VIS16Seg0()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VIS16_Seg0", PHX_VIS16::SEG0::installRegTable);

	return *instance;
}


static XDB::RegisterTable &VIS16Seg1()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VIS16_Seg1", PHX_VIS16::SEG1::installRegTable);

	return *instance;
}


static XDB::RegisterTable &VIS16Dmd()
{
	static XDB::RegisterTable *instance = new XDB::RegisterTable("VIS16_Dmd", PHX_VIS16::DMD::installRegTable);

	return *instance;
}

VIS16Instrument::VIS16Instrument(const Core::InstrumentId &id, Phoenix::InstrumentPciFabric &pci) :
	Instrument(id),
	_dmdAccess(pci.getDmdDevice(), Diamond::VIS16BIModule::getSimMapper()),
	_myBus(_instrInfo, pci, _dmdAccess.getBus()),
	_BIFpga(_instrInfo, "VIS16_BI"),
	_BI(_instrInfo, pci.getDmdDevice(), _BIFpga, _myBus.getDmdBus(), &_brdId),
	_board(_instrInfo, _myBus.getDmdBus(), pci.getDmdDevice(), pci.initAdapterIdEeprom(_BI, _brdId, _adaptedId))
{
	_myBus.establishDBusSM(_BI);

	registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
	registerModule(_BI);
	registerModule(_board);

	// Update / Install XDB register table(s).
	_myBus.updateSegRegTbl(0, VIS16Seg0());
	_myBus.updateSegRegTbl(1, VIS16Seg1());
	_myBus.updateDmdRegTbl(VIS16Dmd());

	// Set the load assist
	_BIFpga.setLoadPort(_myBus.getLoadPort());

	// Establish the VIS16 Event capabilities.
	_vis16Events.registerToLink(_myBus.getEventLink());

	// Fill in the JTag umbillical chains and then finalize the Construction.
	_BI.constructJtagChain(_myBus.getJTagPort("JTagB0"));
	_board.constructJtagChain(_myBus.getJTagPort("JTagB1"));
	_myBus.finalizeConstruction();
	_BI.finalizeConstruction();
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

	// Must do serial initialization for each module / segBus section.
	Instrument::initSerial(hwc);
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void VIS16Instrument::fullReset(Core::HWContext &hwc)
{
	if (!isConfigured()) return;

	// Must do serial reset for each module / segBus section.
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

void VIS16Instrument::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);

  if (_state >= Configured) {
    // Make sure the cal data object gets constructed before cal expired
    // checking occurs.
    // Don't want to do it unless the instrument is configured and Fpga is loaded.
    try { // catch the exception in case of bad calData reference and output the error message
      VIS16BoardCalData &caldata(VIS16BoardCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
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
void VIS16Instrument::instantiateDrivers()
{
	_myBus.instantiateDrivers(_instrInfo.accessTypeInfo());
	_board.instantiateDrivers(_instrInfo.accessTypeInfo());

	// directly load associated PhysicalDriver.
//	VIS16InstrumentFac.loadIDriver("vis16");
//	VIS16InstrumentFac.loadIDriver("vis16_tmu");
    CommonSys::PluginFinder::loadIDriver("PHX", "vis16", getInstallDir());
	CommonSys::PluginFinder::loadIDriver("PHX", "vis16_tmu", getInstallDir());
}

void VIS16Instrument::identifyUnisonIDrivers()
{
}

//------------------------------------------------------------------
int VIS16Instrument::getResourceSpaceSize() const
{
	return MAX_CHANNELS_PER_BOARD_VIS16;
}

void VIS16Instrument::hwProbe(Core::HWContext &hwc)
{
	_myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

	const Cosmos::BitMask &seg1Msk(Cosmos::BitMask::emptyMask()); // Seg1 internal only.
	Cosmos::BitMask dmdMsk;	// The VIS16 is on the Dmd register bus.
	for (int idx(MAX_CHANNELS_PER_BOARD_VIS16), jdx(getBaseRsrc()); --idx >= 0; ++jdx)
		dmdMsk += jdx;

	// Set the Diamond BusSM resource mask incase it is needed.
	_BI.initBus(dmdMsk);

	_myBus.initBus(seg1Msk, dmdMsk);
	registerRsrcList(seg1Msk + dmdMsk);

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
#if 1
		PHXResourceHelper::createNumberedResourceGroup(idx + 1, slot, MAX_CHANNELS_PER_BOARD_VIS16, UTL_PHX_CHDESIG_VI, chnName, tMsk);
#else
		chnName = PHXResourceHelper::getSlotChannelSyntax (idx + 1, slot, UTL_PHX_CHDESIG_VI, suffix);
#endif
		Core::ResourceManager::Reference().createResourceGroup(chnName, tMsk);
	}

	tMsk = 0;
	for (int idx(0); idx < MAX_CHANNELS_PER_BOARD_VIS16; ++idx)
		tMsk += idx + getBaseRsrc();
	PHXResourceHelper::growResourceGroup(slot, UTL_PHX_CHDESIG_VI, tMsk);
	PHXResourceHelper::growResourceGroup("VIS16", tMsk);

	_myBus.assignDmdBus(_board); // Assign and setup the DmdBus resource mapping to the board.
}

// Handle powerOn reset special to add delay to allow BI/IC flash reload before JTAG probing
void VIS16Instrument::powerOnReset(Core::HWContext &hwc)
{
        hwc.usDelay() |= 3000000;  // Wait until onboard FPGA's reload from flash to avoid getting them in a bad state (3 S)
        _myBus.powerOnReset(hwc);       // Then do normal powerOnReset
}

void VIS16Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
	if (!_myBus.isAlive(hwc)) _state = ConfigError;
	else Instrument::configFinalize(hwc, cmode);
	if (!isConfigured()) return;
	_myBus.initializeMirror(hwc, _board.isConfigured()); // All our FPGA's are setup, start the statusMirror/Poller.
}

void VIS16Instrument::selfFinalReset(Core::HWContext& hwc)
{
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_VIS16::DMD;
    reg.setRegisterBus(getRegisterBusByName("DmdBus")); // For Phx usage, Event bus must be driven lo.  DMD default is tri-state.
    reg.write(VIS16_BI::BI_TRIG_EXT_EN, VIS16_BI::BI_TRIG_EXT_EN_BI_TRIG_EXT_EN_OUT_DRIVER);
}
