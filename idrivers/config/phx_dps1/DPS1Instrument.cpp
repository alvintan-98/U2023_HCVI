/*************************************************************************\
* (c) Copyright 2015-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "DPS1Instrument.h" // 1st include to assure can compile standalone.
#include "DPS1CalData.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "XDB/Phoenix/derived/registers/PHX_DPS1.h"
#include "boost/lexical_cast.hpp"

using namespace LTXC;
using Phoenix::DPS1Instrument;

//#define DPS1_TRACE_INIT_RESET

namespace {
  // = the number of resources used by the board rounded up to an integral multiple of 32.
  int const MAX_RESOURCES_SPACE_PER_BOARD_DPS1(((MAX_RESOURCES_PER_BOARD_DPS1 << 1) + 31) & ~0x1F);

  Phoenix::InstrumentFactory<DPS1Instrument> DPS1_Fac("LTXC_PHX_DPS1x");

  // DPS1 only support action request based on events.
  Phoenix::CpiBasicUserEvent::BasicAcc dps1Events(Phoenix::CpiBasicUserEvent::ActMask);

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) {
    // Get / Register our PowerIta control unit for our instrument type.
    // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
    static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3); // Compiler will make this thread safe 1-time execution.
    return *pwrIta;
  }

  class CbitResourceItem : public Core::ResourceItem
  {
  public:
    CbitResourceItem(int rnum, Core::InstrumentInfo const &info, Core::RegisterBus &bus) :
      Core::ResourceItem(rnum, info, bus) {
    }

    ~CbitResourceItem() {}

    int getInstrRelativeId() const {
      int relId(Core::ResourceItem::getInstrRelativeId());
      if (relId != -1)
        relId %= MAX_RESOURCES_PER_BOARD_DPS1;
      return relId;
    }

  private: // Disallow copies of any kind.
    CbitResourceItem(CbitResourceItem const &) = delete;
    CbitResourceItem &operator=(CbitResourceItem const &) = delete;
  };
}

//----------------------------------------------------------------------------
DPS1Instrument::DPS1Instrument(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci):
  Instrument(id),
  myBus(_instrInfo, pci),
  board(_instrInfo, myBus.getRegisterBus("Seg1"), myBus.getJTagPort("JTag1_1"))
{
  registerCore(myBus, myBus.idEeprom(), myBus.instrHistory(), myBus.calDataStore());
  registerModule(board);

  // Establish the Instrument Event capabilities.
  dps1Events.registerToLink(myBus.getEventLink());

  // Setup our SegBus segments.
  // *** Disabling bus when not used eliminates Status error due to no connection status.
  static_cast<CpiRegBus &>(myBus.getRegisterBus("Seg2").wrappedBus()).setSegBusActive(false);

  // After all completion of all sections/segments finalize the Construction.
  myBus.finalizeConstruction // Includes definition of the CPIn JTag device.
    (new Core::JTagDevice(myBus.getJTagPort("JTag1_0"), "CPIn", 1, myBus.getJTagDevControl()));
}

DPS1Instrument::~DPS1Instrument()
{
}

std::string const &DPS1Instrument::getInstallDir() const
{
  return DPS1_Fac.findInstallDir();
}

std::string const &DPS1Instrument::getFactoryName() const
{
  return DPS1_Fac.name();
}

void DPS1Instrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  myBus.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool DPS1Instrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(myBus.checkAndClearStatus(estat));
  err |= board.checkAndClearStatus(estat);
  return err;
}

void DPS1Instrument::initialize(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Instrument::initialize(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
  if (!isConfigured()) return;

  // DPS1Instrument must do serial initialization for each module / segBus section.
  Instrument::initSerial(hwc);
  // Calls selfInit in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
}

// Called at program load time and unload time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void DPS1Instrument::fullReset(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Instrument::fullReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
  if (!isConfigured()) return;

  // DPS1Instrument must do serial reset for each module / segBus section.
  Instrument::resetSerial(hwc);
  // Calls selfReset in order of:
  //  For all selected instruments  (SlotRsrcIter sitr(hwc.getResource())
  //   instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
}

//------------------------------------------------------------------

void DPS1Instrument::instantiateDrivers()
{
  myBus.instantiateDrivers(_instrInfo.accessTypeInfo());

  getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

  // directly load associated PhysicalDrivers.
  std::string const &testerType("PHX");
  std::string const &installDir(getInstallDir());
  CommonSys::PluginFinder::loadIDriver(testerType, "dps1", installDir);
  CommonSys::PluginFinder::loadIDriver(testerType, "cbit_dps1", installDir);
}

void DPS1Instrument::identifyUnisonIDrivers()
{
  //*** TODO register Physical Driver type names to Unison.
}

//------------------------------------------------------------------
int DPS1Instrument::getResourceSpaceSize() const
{
  // System determines alignment rules within and across types.
  // Include max count possible for instrument including internal resources if any.
  return MAX_RESOURCES_SPACE_PER_BOARD_DPS1;
}

void DPS1Instrument::hwProbe(Core::HWContext &hwc)
{
  // Assure switchers are set before any serious activity occurs.
  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  myBus.validateJTag(hwc); // First validate JTag, this may determine Hw module existence.

  Cosmos::BitMask seg1MskHw, seg1MskSw, seg1MskSwCbit;

  // Allocate all channel resources's as they all exist when the DPS1Instrument instrument exists.
  int jdx(getBaseRsrc());
  for (int idx(MAX_RESOURCES_PER_BOARD_DPS1); --idx >= 0; ++jdx)
    seg1MskHw += jdx;
  seg1MskSwCbit = seg1MskHw;
  seg1MskSwCbit.shift(MAX_RESOURCES_PER_BOARD_DPS1);
  seg1MskSw += seg1MskSwCbit; // cbit
  seg1MskSw += seg1MskHw; // vi
  // Let the bus and base-class know what resources we need.
  myBus.initBus(0, Cosmos::BitMask::emptyMask());
  myBus.initBus(1, seg1MskSw, seg1MskHw);
  myBus.initBus(2, Cosmos::BitMask::emptyMask());

  // We have specialized Cbit ResourceItems, we create them here and let the base Class create the VI ResourceItems.
  for (Cosmos::BitMask::iterator nItr(seg1MskSwCbit.begin()); !nItr.atEnd(); ++nItr)
    _instrRsrcs.push_back(new CbitResourceItem(*nItr, _instrInfo, getBus().getAssignedRegBus(*nItr)));

  registerRsrcList(seg1MskSw);

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void DPS1Instrument::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk;

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  std::string slotName("Slot");
  slotName += boost::lexical_cast<std::string>(getSlotId());

  int const base(getBaseRsrc());
  std::string const viBase(slotName + ".VI_");
  std::string const cbitBase(slotName + ".CBIT_");
  for (int idx(0); idx < MAX_RESOURCES_PER_BOARD_DPS1; ++idx) { // Process all user VI and CBIT resources
    tMsk = 0; tMsk += base + idx;
    rMgr.createResourceGroup(viBase+boost::lexical_cast<std::string>(idx+1), tMsk);
    tMsk.shift(MAX_RESOURCES_PER_BOARD_DPS1);
    rMgr.createResourceGroup(cbitBase+boost::lexical_cast<std::string>(idx+1), tMsk);
  }

  tMsk = "0-15";
  tMsk.shift(base); // Shift into proper position.
  rMgr.growResourceGroup(UTL_PHX_HWTYPE_DPS1, tMsk);
  tMsk.shift(MAX_RESOURCES_PER_BOARD_DPS1);
  rMgr.growResourceGroup(UTL_PHX_HWTYPE_DPS1CBIT, tMsk);

  board.setRsrcList(myBus.getSegBusMask(1));
}

void DPS1Instrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!myBus.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;

  // Assure switchers are set before any serious activity occurs.
  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  // All our FPGA's are setup, start the statusMirror/Poller.
  Cosmos::BitMask pollerSegments;
  if (board.isConfigured()) pollerSegments += 1; // We only have seg1 active.
  myBus.initializeMirror(hwc, pollerSegments);
}

// Init instrument.
void DPS1Instrument::selfInit(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Instrument::selfInit(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
  // At instrument level runs last to perform any initialization needed.
  //  Initialization clears persistent information, requiring TestProgram reload.

  if ( !isConfigured() ) // Don't want to do it unless the instrument is configured and Fpga is loaded.
      return;

  Core::Register &reg(hwc.getRegister());
  using namespace PHX_DPS1::SEG1::HHOG;

  // Reset the HH IC fpga
  myBus.issueLocalReset(hwc);
  // wait 5ms to allow FPGA DLL's to relock
  // - note, when SPR 165865 is fixed, this wait can be removed
  Cosmos::MicroSecDelay::wait(5000);

//  if (_state >= Configured ) {
    // Make sure the cal data object gets constructed before cal expired
    // checking occurs.
    DPS1::DPS1CalData *calData(0);
    try { // catch the exception in case of bad calData reference and output the error message
      calData = &(DPS1::DPS1CalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL));
    }
    catch (Cosmos::BaseException &exc) {
      calData = 0;
      std::cout<<std::endl
        <<"**** Warning: Failed to reference calData."<<std::endl
        <<" Instrument="<<getInstrInfo().getName()
        <<" Slot="<<getInstrInfo().getSlotId()
        <<", error:"<<exc.getErrorData().getDetail()
        <<std::endl;
    }
    Cosmos::BaseException::clearException();

    if (calData) {
      try { // catch the exception in case of bad calData from file and output the error message
        calData->writeDataToHw(hwc);
      }
      catch (Cosmos::BaseException &exc) {
        std::cout<<std::endl
          <<"**** Warning: Failed writing calData to hardware."<<std::endl
          <<" Instrument="<<getInstrInfo().getName()
          <<" Slot="<<getInstrInfo().getSlotId()
          <<", error:"<<exc.getErrorData().getDetail()
          <<std::endl;
      }
      Cosmos::BaseException::clearException();
    }
//  }

  // N.B. Doing the EXT_RST before the cal data is loaded causes the over current flag to be latched
  // such that attempts to clear it during the DPS1Board::selfReset() does not succeed
  //reg.write(EXT_RST, EXT_RST_C33_RST);
  // FPGA 1.1.14 performs the EXT_RST_C33_RST as part of the local reset actions performed above in reset of the HH IC fpga
}

// Reset from any condition.
void DPS1Instrument::selfReset(Core::HWContext &hwc)
{
#ifdef DPS1_TRACE_INIT_RESET
  std::cout<<"DPS1Instrument::selfReset(Slot "<<getSlotId()<<"), _state="<<_state<<" Configured="<<Configured<<std::endl;
#endif
  // TODO: selfReset()
  // Determine whether any actions currently in DPS1Board::selfReset() need to be done here
  // Determine whether any additional actions belong here
}

