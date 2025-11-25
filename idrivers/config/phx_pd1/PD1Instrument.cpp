/*************************************************************************\
* (c) Copyright 2014-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "PD1Instrument.h" // 1st include to assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "PD1CalData.h"

// Include PDIG register definitions.
#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#undef INSTALL_REGTABLE

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Phoenix::PDBase;
using Phoenix::PD1Instrument;
using Phoenix::PD2Instrument;

namespace {
  enum { ALT_PMU_IN1 = 320,
         ALT_PMU_IN2 = 321,
         MAX_RESOURCES_SPACE_PER_BOARD_PD1 = 352 // Rounded from 322 to 352 (32bit alignment).
  };

  Phoenix::InstrumentFactory<PD1Instrument> PD1_Fac("LTXC_PHX_PD1x");
  Phoenix::InstrumentFactory<PD2Instrument> PD2_Fac("LTXC_PHX_PD2x");

  // PD1 only support action request based on events.
  Phoenix::CpiBasicUserEvent::BasicAcc pd1Events(Phoenix::CpiBasicUserEvent::ActMask);

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
    // Get / Register our PowerIta control unit for our instrument type.
    // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
    static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
    return *pwrIta;
  }
}


static XDB::RegisterTable &pdigReg()
{
  static XDB::RegisterTable *instance = new XDB::RegisterTable("PDIG_Seg1", PHX_PD1::SEG1::PDIG::installRegTable);

  return *instance;
}


//----------------------------------------------------------------------------
PDBase::PDBase(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci, const char * boardName):
  Instrument(id),
  _myBus(_instrInfo, pci),
  _board(_instrInfo, _myBus.getRegisterBus("Seg1"), _myBus.getJTagPort("JTag1_1"), boardName)
{
  registerCore(_myBus, _myBus.idEeprom(), _myBus.instrHistory(), _myBus.calDataStore());
  registerModule(_board);

  _myBus.mergeSegRegTbl(1, pdigReg());	// PDIG registers only on Seg1, others are CPIn internals.

  // Establish the Instrument Event capabilities.
  pd1Events.registerToLink(_myBus.getEventLink());

  // Setup our SegBus segments.
  // *** Disabling bus when not used eliminates Status error due to no connection status.
  static_cast<CpiRegBus &>(_myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

  // After all completion of all sections/segments finalize the Construction.
  _myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
    (new Core::JTagDevice(_myBus.getJTagPort("JTag1_0"), "CPIn", 1, _myBus.getJTagDevControl()));
}

PDBase::~PDBase()
{
}

void PDBase::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  _myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool PDBase::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(_myBus.checkAndClearStatus(estat));
  err |= _board.checkAndClearStatus(estat);
  return err;
}

void PDBase::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // PDBase must do serial initialization for each module / segBus section.
  Instrument::initSerial(hwc);
  // Calls selfInit in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void PDBase::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // PDBase must do serial reset for each module / segBus section.
  Instrument::resetSerial(hwc);
  // Calls selfReset in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
}

//------------------------------------------------------------------
// Instantiate common drivers for PD1/PD2.  
void PDBase::instantiateDrivers()
{
  _myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

  getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.
}

void PDBase::identifyUnisonIDrivers()
{
  //*** TODO register Physical Driver type names to Unison.
}

//------------------------------------------------------------------
int PDBase::getResourceSpaceSize() const
{
  // System determines alignment rules within and across types.
  //  Include max count possible for instrument including internal resources if any.
  return MAX_RESOURCES_SPACE_PER_BOARD_PD1;
}

void PDBase::hwProbe(Core::HWContext &hwc)
{
  // Assure switchers are set before any serious activity occurs.
  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  _myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

  Cosmos::BitMask seg1Msk;  // It only contains 1 base resource the others are SW handled.

  // Allocate all channel resources's as they all exist when the PDBase instrument exists.
  int jdx(getBaseRsrc());
  for (int idx(MAX_RESOURCES_PER_BOARD_PD1); --idx >= 0; ++jdx)
    seg1Msk += jdx;

  // Let the bus and base-class know the what resources we need.
  _myBus.initBus(0, Cosmos::BitMask::emptyMask());
  _myBus.initBus(1, seg1Msk);
  _myBus.initBus(2, Cosmos::BitMask::emptyMask());
  //  We have no specialized ResourceItems, so let the baseClass create them.
  registerRsrcList(seg1Msk);

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void PDBase::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk;

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  std::string slotName = "Slot";
  slotName += boost::lexical_cast<std::string>(getSlotId());
  std::string viBase = slotName + ".VI_";
  for (int idx(0); idx < MAX_VI_CHANNELS_PER_BOARD_PD1; ++idx) { // Process user resources.
    tMsk = 0; tMsk += idx + getBaseRsrc(); // First name is the User AdapterBoard channel ID.
    rMgr.createResourceGroup(viBase+boost::lexical_cast<std::string>(idx+1), tMsk);
  }
  tMsk = 0; tMsk += ALT_PMU_IN1 + getBaseRsrc(); // Name the PMU alt path inputs.
  rMgr.createResourceGroup(slotName+".ALT_PIN_IN1", tMsk);
  tMsk = 0; tMsk += ALT_PMU_IN2 + getBaseRsrc(); // Name the PMU alt path inputs.
  rMgr.createResourceGroup(slotName+".ALT_PIN_IN2", tMsk);

  tMsk = 0; tMsk += ALT_PMU_IN1 + getBaseRsrc(); // Name the PMU alt path inputs.
  rMgr.createResourceGroup(slotName+".ALT_PIN_IN1", tMsk);
  tMsk = 0; tMsk += ALT_PMU_IN2 + getBaseRsrc(); // Name the PMU alt path inputs.
  rMgr.createResourceGroup(slotName+".ALT_PIN_IN2", tMsk);

  tMsk = "0-319";
  tMsk.shift(getBaseRsrc()); // Shift into proper position.
  if (getFactoryName().compare("LTXC_PHX_PD1x") == 0)
    rMgr.growResourceGroup(UTL_PHX_HWTYPE_PD1, tMsk);
  else if (getFactoryName().compare("LTXC_PHX_PD2x") == 0)
    rMgr.growResourceGroup(UTL_PHX_HWTYPE_PD2, tMsk);
  tMsk = "320,321";
  tMsk.shift(getBaseRsrc()); // Shift into proper position.
  rMgr.growResourceGroup("PD_ALT_PATHS", tMsk);

  tMsk = "0,8..319";
  tMsk.shift(getBaseRsrc()); // Shift into proper position.
  rMgr.growResourceGroup("PD_ADC", tMsk);

  // fail resources: resource 0 indicates fail for ch0..31; resource 32 for ch 32..63..
  tMsk = "0,32..288";
  tMsk.shift(getBaseRsrc()); // Shift into proper position.
  rMgr.growResourceGroup("PD_FAIL_CH", tMsk);

  tMsk = "0-3,8-11,16-19,24-27,32-35,40-43,48-51,56-59,64-67,72-75,80-83,88-91,96-99,104-107,112-115,120-123,128-131,136-139,144-147,152-155,160-163,168-171,176-179,184-187,192-195,200-203,208-211,216-219,224-227,232-235,240-243,248-251,256-259,264-267,272-275,280-283,288-291,296-299,304-307,312-315";
  tMsk.shift(getBaseRsrc()); // Shift into proper position.
  rMgr.growResourceGroup("PD_PIN_MODE_160", tMsk);

  _board.setRsrcList(_myBus.getSegBusMask(1));
}

void PDBase::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!_myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;

  // Assure switchers are set before any serious activity occurs.
  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  // All our FPGA's are setup, start the statusMirror/Poller.
  Cosmos::BitMask pollerSegments;
  if (_board.isConfigured()) pollerSegments += 1; // We only have seg1 active.
  _myBus.initializeMirror(hwc, pollerSegments);
}

// Init instrument.
void PDBase::selfInit(Core::HWContext &hwc)
{
  if (_state >= Configured) {
    // Make sure the cal data object has been instantiated before cal expired
    // checking occurs.
    using namespace PD;
    try { // catch the exception in case of bad calData reference and output the error message
      PDCalData &caldata(PDCalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
      // No hardware cal to load.
    }
    catch (Cosmos::BaseException &exc) {
      std::cout<<std::endl
        <<"**** Warning: Failled to reference calData."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();
  }
}

// Reset from any condition.
void PDBase::selfReset(Core::HWContext &hwc)
{
}

PD1Instrument::PD1Instrument(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
    PDBase(id, pci, "PD1")
{
}

PD1Instrument::~PD1Instrument()
{
    // Intentionally left blank
}

std::string const &PD1Instrument::getInstallDir() const
{
  return PD1_Fac.findInstallDir();
}

std::string const &PD1Instrument::getFactoryName() const
{
  return PD1_Fac.name();
}

void PD1Instrument::instantiateDrivers()
{
  PDBase::instantiateDrivers(); // Instantiate common drivers
  CommonSys::PluginFinder::loadIDriver("PHX", "pd1", getInstallDir());
}

void PD1Instrument::powerOnReset(Core::HWContext &hwc)
{
    Core::Instrument::powerOnReset(hwc);
    const int usTimeout = 100000;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus.getRegisterBus("Seg1")); // Talk to all channels
    using namespace PHX_PD1::SEG1::PDIG;
    reg.write(CPSW_ST0,
            CPSW_ST0_VCOM3_BD_CAL_HS_WE | CPSW_ST0_VCOM3_BD_CAL_HS | CPSW_ST0_VCOM2_BD_CAL_HS_WE | CPSW_ST0_VCOM2_BD_CAL_HS |
            CPSW_ST0_VCOM1_BD_CAL_HS_WE | CPSW_ST0_VCOM1_BD_CAL_HS | CPSW_ST0_VCOM0_BD_CAL_HS_WE | CPSW_ST0_VCOM0_BD_CAL_HS);
    reg.write(CPSW_ST1, CPSW_ST1_VREF25_BD_CAL_HS_WE | CPSW_ST1_VREF25_BD_CAL_HS);
    reg.write(CPSW_CSR, CPSW_CSR_PROG);
    Core::HwStatus::TagPtr switchTag;
    switchTag = reg.getTag(100);
    switchTag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), usTimeout); // timeout after 1s
    reg.waitForTag(switchTag);    
    reg.write(CPSW_ST0,
            CPSW_ST0_VCOM3_BD_CAL_HS_WE | CPSW_ST0_VCOM2_BD_CAL_HS_WE | CPSW_ST0_VCOM1_BD_CAL_HS_WE | CPSW_ST0_VCOM0_BD_CAL_HS_WE);
    reg.write(CPSW_ST1, CPSW_ST1_VREF25_BD_CAL_HS_WE);
    reg.write(CPSW_CSR, CPSW_CSR_PROG);
    switchTag = reg.getTag(200);
    switchTag->append(Core::HwStatus::Event(reg.getStatusItem("SWITCH_BUSY"), Core::HwStatus::IsClear), usTimeout); // timeout after 1s
    reg.waitForTag(switchTag);
}


PD2Instrument::PD2Instrument(const Core::InstrumentId &id, InstrumentPciFabric &pci) :
    PDBase(id, pci, "PD2"),
    _mezzMod(_instrInfo, _myBus.getI2cBus("CpiB1"))
{
  registerModule(_mezzMod);
}

PD2Instrument::~PD2Instrument()
{
    // Intentionally left blank
}

std::string const &PD2Instrument::getInstallDir() const
{
  return PD2_Fac.findInstallDir();
}

std::string const &PD2Instrument::getFactoryName() const
{
  return PD2_Fac.name();
}

void PD2Instrument::instantiateDrivers()
{
  PDBase::instantiateDrivers(); // Instantiate common drivers
  CommonSys::PluginFinder::loadIDriver("PHX", "pd2", getInstallDir());
}

void PD2Instrument::powerOnReset(Core::HWContext &hwc)
{
    Core::Instrument::powerOnReset(hwc);
}
