/*************************************************************************\
* (c) Copyright 2022-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "FPVIInstrument.h" // Assure can compile standalone.
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include <boost/lexical_cast.hpp>
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using namespace LTXC::Phoenix;
using namespace LTXC::PHX_FPVI;

namespace {
  Phoenix::InstrumentFactory<FPVIInstrument> fpviFac(UTL_BOARD_FULLNAME_FPVI);

  // Resource layout:
  Cosmos::BitMask const RsrcsFPVI_HWMAPPED("0-7"); // Seg1 HW/FW BI, 8 channels HWMapped
  Cosmos::BitMask const RsrcsFPVI_DUT_PORT("0-95"); // Mapped to SegBus1, 8 channels, HF/LF, PortsA-AltB
  Cosmos::BitMask const RsrcsFPVI_MTX_PORT("96-127"); // Mapped to MatrixBus.

  const XDB::RegisterTable &fpviSeg0() {
    static XDB::RegisterTable *regs(new XDB::RegisterTable("FpviSeg0", PHX_FPVI::SEG0::installRegTable));
    return *regs;
  }
  const XDB::RegisterTable &fpviSeg1() {
    static XDB::RegisterTable *regs(new XDB::RegisterTable("FpviSeg1", PHX_FPVI::SEG1::installRegTable));
    return *regs;
  }
  const XDB::RegisterTable &fpviSeg2() {
    static XDB::RegisterTable *regs(new XDB::RegisterTable("FpviSeg2", PHX_FPVI::SEG2::installRegTable));
    return *regs;
  }
  const XDB::RegisterTable &fpviMtx() {
    static XDB::RegisterTable *regs(new XDB::RegisterTable("FpviMtx", PHX_FPVI::SPIBUS::installRegTable, true));
    return *regs;
  }

  // Define the FPVI as an actor/generator of events.
  Phoenix::CpiBasicUserEvent::BasicAcc _fpviEvents(Phoenix::CpiBasicUserEvent::ActMask |
                                                   Phoenix::CpiBasicUserEvent::GenMask);

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) { 
    // Get / Register our PowerIta control unit for our instrument type.
    // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).
    static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3);
    return *pwrIta;
  }

  std::string const marketingName(UTL_BOARD_FULLNAME_FPVI);

  // ***** TODO Begin this is to be replaced by FPVISegBusRsrcWriter in U2109 (BOBCAT)
  // code inlined for easy removal
  //------------------------------------------------------------------------------
  // Custom FPVICpiRegBus to replace Phoenix::CpiRegBus/CpiRegMirror to override setResource() API
  //------------------------------------------------------------------------------
  template <class Base>
  class FPVICpiRegBus : public Base {
  public:
    using BASE = Base;

    FPVICpiRegBus(Core::InstrumentInfo const &instInfo, int instId, Phoenix::InstrumentPciFabric &pci, XDB::RegisterTable const &rtbl) :
      Base(instInfo, instId, pci, rtbl) { /* Intentionally left blank */ }
    ~FPVICpiRegBus() { /* Intentionally left blank */ }

    using Base::getSegId;

    // code copied from CpiRegBus::setResource() and CpiRegBus::SegBusRsrcWriter::setResource()
    virtual void setResource(Core::Resource const &rsrc, Core::Register &reg) override {
      if (!rsrc.any())
        reg.setRsrcCode(Base::NoopRsrc & Base::_hwMask);
      else {
        Cosmos::BitMask tmpRsrc(RsrcsFPVI_DUT_PORT); // mask to our resources
        tmpRsrc.shift(Base::_baseMsk.first());
        rsrc.andToMask(tmpRsrc, false); // first access without siteMask
        if (!tmpRsrc.isSingle())
          tmpRsrc &= rsrc.getSiteRsrcs(); // not single, mask to site resources

        if (tmpRsrc.isSingle()) { // directly use individual resource, siteless or sited
          int rval((tmpRsrc.first() - Base::getBaseRsrc()) % RsrcsFPVI_HWMAPPED.numBits());
          reg.setRsrcCode(rval << Base::RsrcShft);
        }
        else if (!tmpRsrc.any())
          reg.setRsrcCode(Base::NoopRsrc & Base::_hwMask); // nothing selected, use noop resource
        else {
          union { // grab 64bit chunks with all channels, then fold
            char itbl[8]; // 8 - 8bit values
            unsigned long long whole; // 1 - 64bit value
          } splitter;
          splitter.whole = tmpRsrc.extract(Base::getBaseRsrc()); // get the first 64-bit resource mask per segment
          unsigned int msk(splitter.itbl[0]);          // Start with _A_HF
          msk |= splitter.itbl[1];                     // Overlay _A_LF
          msk |= splitter.itbl[2];                     // Overlay _B_HF
          msk |= splitter.itbl[3];                     // Overlay _B_LF
          msk |= splitter.itbl[4];                     // Overlay _C_HF
          msk |= splitter.itbl[5];                     // Overlay _C_LF
          msk |= splitter.itbl[6];                     // Overlay _D_HF
          msk |= splitter.itbl[7];                     // Overlay _D_LF
          splitter.whole = tmpRsrc.extract(Base::getBaseRsrc() + 64); // get the next 64-bit resource mask per segment
          msk |= splitter.itbl[0];                     // Overlay _ALTA_HF
          msk |= splitter.itbl[1];                     // Overlay _ALTA_LF
          msk |= splitter.itbl[2];                     // Overlay _ALTB_HF
          msk |= splitter.itbl[3];                     // Overlay _ALTB_LF
          msk &= 0xFF; // max 8 hw resources
          if (msk == 0xFF) {                         // Check if all 8 resources are selected on segment
            reg.setRsrcCode(Base::AllRsrc & Base::_hwMask); // All rsrcs - hardwired selection.
          }
          else { // We have rsrcMask, write it.
            using namespace SEG1::FPVI;
            // Reset pointer and clear RsrcMask.
            reg.setRsrcCode(0);
            reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE);
            reg.write(RSRC_MSK, msk);
            reg.setRsrcCode(Base::RmskRsrc & Base::_hwMask);
          }
        }
      }
    }

    // overloaded as for registration of bus, we want to use on 8 HW resources as compared to all 96 SW resources
    virtual void setupBusInfo(Cosmos::BitMask const &bmask) override {
      if (getSegId() <= 1) { 
        Cosmos::BitMask hwMask(RsrcsFPVI_HWMAPPED);
        hwMask.shift(bmask.first());

        // setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address
        Base::setupBusInfo(hwMask);
        Base::_baseMsk = bmask; // Save/overwrite the _baseMsk with all 96 resources
      }
    }

  private:
    FPVICpiRegBus(FPVICpiRegBus const &) = delete;            // Disallow copies of any kind.
    FPVICpiRegBus &operator=(FPVICpiRegBus const &) = delete; // Disallow copies of any kind.
  };
  typedef FPVICpiRegBus<Phoenix::CpiRegBus> FPVIRegBus;
  typedef FPVICpiRegBus<Phoenix::CpiRegMirror> FPVICpiRegMirror;

  //---------------------------------------------------------
  // BusAccess modules:
  template <typename RegBus>
  class FPVIBusAccess : public CPInativeModule::BusAccess {
  public:
    FPVIBusAccess(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric &pci) :
      instrPci(pci),
      cpiBus0(iInfo, 0, instrPci, fpviSeg0()),
      cpiBus1(iInfo, 1, instrPci, fpviSeg1()),
      cpiBus2(iInfo, 2, instrPci, fpviSeg2()) {
      cpiBuses.push_back(&cpiBus0);
      cpiBuses.push_back(&cpiBus1);
      cpiBuses.push_back(&cpiBus2);
    }
    ~FPVIBusAccess() { /* Intentionally left blank */ }
    Phoenix::InstrumentPciFabric &instrFabric() { return instrPci; }

  private:
    using CPIBus = typename RegBus::BASE;
    Phoenix::InstrumentPciFabric &instrPci;
    CPIBus cpiBus0;
    RegBus cpiBus1;
    RegBus cpiBus2;

    FPVIBusAccess(FPVIBusAccess const &) = delete; // Disallow copies of any kind.
    FPVIBusAccess &operator=(FPVIBusAccess const &) = delete;
  };
  typedef FPVIBusAccess<FPVIRegBus> HwAccess; //  Real HW module
  typedef FPVIBusAccess<FPVICpiRegMirror> MirAccess; // Mirror Simulator Module

  CPInativeModule::BusAccess* determineAccess(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci) {
    // Finalize the PCI info config at the earliest possible time.
    instrPci.finalizeConfig(iInfo);

    if (!Core::TesterBusIf().isSimMode())
        return new HwAccess(iInfo, instrPci);

    // Always return a Mirror Access module if nothing else is available.
    return new MirAccess(iInfo, instrPci);
  }
  // ***** End this is to be replaced by FPVISegBusRsrcWriter in U2109 (BOBCAT)

  class FPVII2cExtraSetup : public Phoenix::CpiI2c::ExtraSetup {
  public:
    FPVII2cExtraSetup() : Phoenix::CpiI2c::ExtraSetup() {}
    ~FPVII2cExtraSetup() {}

    // wait for rsc to complete before new I2C transaction because FPVI rsc uses I2C port0 to access IdEeprom
    // I2C is a single shared resorce per CPI
    void preInit(Core::Register &reg) {
      // caller set RegisterBus prior to calling preInit()
      int timeout(1000); // 1ms(interval) * 1000 = 1 sec (103 relay info * 5ms interval + extra delay)
      do {
        reg.waitForTag(reg.getTag(1000)); // read every 1ms
      } while ((reg.read(SEG1::CPIN::I2C_CSR) & SEG1::CPIN::I2C_CSR_RSC_BUSY)
               && (--timeout > 0));
    }

    // For FPVI, I2C port0 is the only valid port
    // but CPInativeModule::configFinalize() leaves the last used port to port 1.
    // reset port back to port0 to workaround the issue without heavy modification of generic CPInativeModule and CPInxModule
    void disable(Core::Register &reg) {
      // caller set RegisterBus prior to calling preInit()
      reg.write(SEG1::CPIN::I2C_CSR, SEG1::CPIN::I2C_CSR_PORT_WE); // reset port back to port0
    }
  };
  FPVII2cExtraSetup FPVIi2c;
}

// ***** TODO Begin this is to be replaced by FPVISegBusRsrcWriter in U2109 (BOBCAT)
FPVIInstrument::CPInxModule::CPInxModule(Core::InstrumentInfo const &iInfo, Phoenix::InstrumentPciFabric &instrPci, std::string const &name, Phoenix::CPInativeModule::BusAccess *const busAccess) :
  CPInativeModule(iInfo, instrPci, name, busAccess),
  _eventLink(iInfo, instrPci, _segBus0, _segBus1, _segBus2),
  _jtagMaster1(iInfo, "Master1", _serialMutexS1),
  _jtagPort1A(_jtagMaster1, 1, "JTag1_0", _segBus1),
  _jtagPort1B(_jtagMaster1, 2, "JTag1_1", _segBus1),
  _serialMutexS2((iInfo.getName()+"_SerialSeg2").c_str()),
  _jtagMaster2(iInfo, "Master2", _serialMutexS2),
  _jtagPort2A(_jtagMaster2, 1, "JTag2_0", _segBus2),
  _jtagPort2B(_jtagMaster2, 2, "JTag2_1", _segBus2)
{
  // single I2C module per CPI: must set for all I2C buses registered in CPInativeModule
  for (auto &i2cBusPtr : getI2cBuses())
    dynamic_cast<Phoenix::CpiI2c *>(i2cBusPtr)->setExtraSetup(&FPVIi2c);

  registerJTagPort(_jtagPort1A);
  registerJTagPort(_jtagPort1B);
  registerJTagPort(_jtagPort2A);
  registerJTagPort(_jtagPort2B);

  //Section of eeprom reserved within InstId-Spare eeprom section for intrument relays cycle count.
  //From CpiIdEEp eeprom space, relay count data starts at address 7730 to 8191.
  Core::Eeprom &eepIdSpare(iInfo.getInstr().getEeprom("InstId-Spare"));
  constexpr int RELAY_CYCLE_COUNT_BYTE_SIZE(416);
  iInfo.getInstr().registerEeprom(*new Core::EepromSection(eepIdSpare, "RelaysCyclesCount", eepIdSpare.getSize()-RELAY_CYCLE_COUNT_BYTE_SIZE, RELAY_CYCLE_COUNT_BYTE_SIZE));

}

void FPVIInstrument::CPInxModule::finalizeConstruction(Core::JTagDevice* jdev)
{
  if (jdev) _cpiFpga.setJTagDevice(*jdev); // Update our jtag device info.
  _jtagMaster1.configure(); // Then configure JTag (without HW access).
  _jtagMaster2.configure();

  // After all done, establish the Ima EventLink for our slot.
  getPciFabric().registerEventLink(_eventLink);
}

void FPVIInstrument::CPInxModule::validateJTag(Core::HWContext &hwc)
{
  _jtagMaster1.validatePorts(hwc); // Validate jtag chains to allow FPGA setup.
  _jtagMaster2.validatePorts(hwc);
}

void FPVIInstrument::CPInxModule::selfInit(Core::HWContext &hwc)
{
  using namespace SEG0::CPIN;
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_segBus0);
  reg.write(CALBUS, CALBUS_G_WE | CALBUS_LS_WE | CALBUS_HS_WE | CALBUS_LF_WE | CALBUS_HF_WE); // open all cal relays
  hwc.usDelay() |= reg.getTag(2300).get();        // Use a 2.3 ms delay
}

void FPVIInstrument::CPInxModule::displayExtra(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
  if (flgs & Core::ConfigDisplay::Extra) {
    _busAccess->instrFabric().displayConfig(str, true, offs);
    _jtagMaster1.displayConfig(hwc, str, flgs, offs);
    _jtagMaster2.displayConfig(hwc, str, flgs, offs);
  }
}
// ***** End this is to be replaced by FPVISegBusRsrcWriter in U2109 (BOBCAT)

FPVIInstrument::FPVIInstrument(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
  Instrument(id),
  cpinx(_instrInfo, pci, "CPInx", determineAccess(_instrInfo, pci)),
  jtagPort1_E2(cpinx.getJTagPort("JTag1_1"), Phoenix::CPInxExtJTagPort::Port_E2, "JTag1_E2"),
  jtagPort1_E3(cpinx.getJTagPort("JTag1_1"), Phoenix::CPInxExtJTagPort::Port_E3, "JTag1_E3"),
  board(_instrInfo, cpinx.getRegisterBus("Seg1")),
  matrix(_instrInfo, cpinx.allocateSpiPort(1), jtagPort1_E2, cpinx.getRegisterBus("Seg1"), fpviMtx()),
  bigBus(cpinx.getRegisterBus("Seg1"))
{
  registerCore(cpinx, cpinx.idEeprom(), cpinx.instrHistory(), cpinx.calDataStore());
  registerModule(board);
  registerModule(matrix);

  cpinx.registerJTagPort(jtagPort1_E2);
  cpinx.registerJTagPort(jtagPort1_E3);

  // Establish the Instrument Event capabilities.
  _fpviEvents.registerToLink(cpinx.getEventLink());
  // Update / Install XDB register table(s).
  cpinx.mergeSegRegTbl(1, fpviSeg1());  // TODO RegTable has 2 sections duplicated. FPVI.xml have revised the duplicated entries
  matrix.finalizeConstruction();

  // For DCV use only:
  // legacy testscape DCV uses BigBus. FPVI provides a SW only BigBus RegisterBus delegating to Seg1 bus.
  // register after matrix finalize so that BigBus is listed last
  cpinx.registerRegBus(bigBus.registerToBusManager());

  Phoenix::CpiRegBus &seg2(static_cast<Phoenix::CpiRegBus &>(cpinx.getRegBuses()[2]->wrappedBus()));
  seg2.setSegBusActive(false); // Nothing connected to Seg2 bus.

  Core::Fpga &fpgaBi(board.getFpga("FPVI_BI"));
  fpgaBi.setJTagDevice(*new Core::JTagDevice(jtagPort1_E2, fpgaBi.getName(), 1, Core::JTagDevice::getControl("XC6S")));
  board.constructJtagChain(jtagPort1_E3);

  cpinx.finalizeConstruction(new Core::JTagDevice(cpinx.getJTagPort("JTag1_0"), cpinx.getName(), 1, cpinx.getJTagDevControl()));
}

FPVIInstrument::~FPVIInstrument()
{
}

std::string const &FPVIInstrument::getInstallDir() const
{
  return fpviFac.findInstallDir();
}

std::string const &FPVIInstrument::getFactoryName() const
{
  return fpviFac.name();
}

std::string const &FPVIInstrument::getMarketingName() const
{
  return marketingName;
}

void FPVIInstrument::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  cpinx.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool FPVIInstrument::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  //  Id matches PCIe barspace / Segment ID.
  //  0x1, Seg0 = Bar0
  //  0x2, Seg1 = Bar1
  //  0x4, Seg2 = Bar2, Not hooked up for FPVI, should be skipped
  int const busMask = 0x1 | 0x2;
  bool err(cpinx.checkAndClearStatus(estat, busMask));
  err |= board.checkAndClearStatus(estat);
  err |= matrix.checkAndClearStatus(estat);
  return err;
}

// calltree from bootTP to selfInit (tailored to FPVI) (* means many similar calls)
// void UTL_DRIVER_MANAGER::ExchangeInventory()
// Step1: Bus detect (now done earlier)
//  testerBusIf.busDetect();
//  bootTP()
// Step2: Instantiate instruments
//   testerBusIf.probeBus(unisonConfigInstrIDs)
// Step3: InstrumentTable config
//   testerBusIf.configBus(Update, unisonConfigInstrIDs)
//   testerBusIf.initBus()
// Step4: Probe instruments
//   instr->probeConfig(context)*
// Step5: Configure ResourceManager
//   rsrcMgr.initialize()
// Step6: Configure instruments
//   instr.hwConfig(context, Update)*
// Step7: register drivers
//   instTable.registerDrivers()
// Step8: Reset the system
//   lcap->setS("Config.Reset", "SystemInitialize")
//    THCTL_Instrument::initialize()
//     Instrument::initSerial()
//      THCTL_Instrument::selfInit()
//       THCTL_Instrument::selfReset()
//        ThctlImaFabric::setClkRefFreq()
//         ThctlImaFabric::_cycleAlign()*  // sync clock
//          CPInEvents::localAlign()*
//           CPInEvents::_segAlign()*
//    FPVIInstrument::initialize()*
//     Instrument::initSerial()
//      FPVIInstrument::selfInit()
//      CPInxModule::selfInit()
//      FPVIModule::selfInit()
//      FPVISmartMatrix::selfInit()
//      FPVIInstrument::selfFinalInit()
void FPVIInstrument::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // Must do serial initialization for each module / segBus section.
  // Instrument::initSerial(hwc) calls selfInit in order of:
  //  For all selected instruments (SlotRsrcIter str(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
  Instrument::initSerial(hwc);
}

// Called at program load time or if user hits reset button.
// e.g. Could reload cal values
// Should run in order 5 ms.
void FPVIInstrument::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // must do serial reset for each module / segBus section.
  // Instrument::resetSerial(hwc) calls selfReset in order of:
  // instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
  Instrument::resetSerial(hwc);
}

// Not called at end of test so that tools can query results.
// Should run in order 10 Us.
void FPVIInstrument::fastReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void FPVIInstrument::instantiateDrivers()
{
  cpinx.instantiateDrivers(_instrInfo.accessTypeInfo());
  //TODO board.instantiateDrivers(_instrInfo.accessTypeInfo()); // QFVIBoard calls UTL_XInit()

  getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

  // directly load associated PhysicalDrivers.
  std::string const &testerType("PHX");
  std::string const &installDir(getInstallDir());
  CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_FPVIMTX, installDir); // load first since vi fpvi depends on it
  CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_FPVI, installDir);
}

void FPVIInstrument::identifyUnisonIDrivers()
{
  // Intentionally left blank
}

//------------------------------------------------------------------
int FPVIInstrument::getResourceSpaceSize() const
{
  return NUM_RESOURCES_PER_BOARD_FPVI; // = 8 channels * 2 HF/LF sides * 6 SmartMatrixPorts + 32 matrix resources
}

// This is required to probe the hw configuration, determining any plugin modules and to identify
// the active resources, registering them with the method registerRsrcList(const Cosmos::BitMask&).
// The instrument needs to create any specialized ResourceItems needed, and stuff them into the _instrRsrcs table.
// The instrument will handle creation of generic ResourceItem's for all the active resources, not existing in
// the _instrRsrc table when this method returns. This method is called as part of step4 in the bootTP startup
// sequence.
void FPVIInstrument::hwProbe(Core::HWContext &hwc)
{
  // fill in label for DCV usage of the testscape driver as QFVI
  // done here because hwProbe is called right after businit
  Cosmos::BitMask slot;
  slot += getInstrInfo().getSlotId();
  Core::TesterBus::InstrumentTable::getInstrumentTable().setLabel("PhxWithBigBus", slot);

  cpinx.validateJTag(hwc);

  // Fill in our resourceMasks and then establish our bus/resource assignment.

  Cosmos::BitMask seg1MskSw;
  seg1MskSw += RsrcsFPVI_DUT_PORT;
  seg1MskSw.shift(getBaseRsrc()); // Shift into proper position.

  Cosmos::BitMask seg1MskHw;
  seg1MskHw += RsrcsFPVI_HWMAPPED;
  seg1MskHw.shift(getBaseRsrc()); // Shift into proper position.

  Cosmos::BitMask mtxMsk; // The Matrix is mapped to the Alt path resources.
  mtxMsk = RsrcsFPVI_MTX_PORT;
  mtxMsk.shift(getBaseRsrc()); // Shift into proper position.

  // Set the segment BusSM resource mask
  cpinx.initBus(1, seg1MskSw, seg1MskHw);
  matrix.initBus(mtxMsk); // SPI RegBus needs to define its needed resourceMask.
  registerRsrcList(seg1MskSw + mtxMsk);

  _state = Instanciated;
}

// Create the special Resource Groups for the instrument.
void FPVIInstrument::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk;

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  int numRsrcs(RsrcsFPVI_DUT_PORT.numBits());
  for (int idx(0); idx < numRsrcs; ++idx) {
    tMsk = 0; tMsk += idx + getBaseRsrc();

    char const *const suff[] = { "_HF", "_LF" };
    char const *const port[] = { "_A", "_B", "_C", "_D", "_AltA", "_AltB"};

    int const chanId(FPVI_MatrixDefines::calcChanId(idx));
    int const portId(FPVI_MatrixDefines::calcPortId(idx));
    int const modeId(FPVI_MatrixDefines::calcModeId(idx));

    std::string chnName = "Slot";
    chnName += boost::lexical_cast<std::string>(getSlotId());
    chnName += ".VI_";
    chnName += boost::lexical_cast<std::string>(chanId + 1);
    chnName += port[portId];
    chnName += suff[modeId];
    rMgr.createResourceGroup(chnName, tMsk); // First name is the User AdapterBoard channel ID.
  }

  matrix.createMatrixHwResources(); // The resource creation should be before growResourceGroup to keep it's own resource name not "FPVI".
  tMsk = RsrcsFPVI_DUT_PORT + RsrcsFPVI_MTX_PORT;
  tMsk.shift(getBaseRsrc());
  rMgr.growResourceGroup(UTL_HWTYPE_FPVI, tMsk);

  cpinx.assignBusToModule(1, board); // TODO: new added for CPIn
  updateManagedRsrcs(board.getRsrcId()); // assign BigBus rsrcs as managed rsrcs of instrument
}

void FPVIInstrument::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!cpinx.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;

  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  Cosmos::BitMask pollerSegments;
  if (board.isConfigured())
    pollerSegments += 0x1;

  // All our FPGA's are setup, start the statusMirror/Poller.
  cpinx.initializeMirror(hwc, pollerSegments);
  // Create the map BigBusRegBusDcv::segBusFuncByBigBusFunc after the resource creation
  bigBus.initBigBus2SegBusMap();
}

