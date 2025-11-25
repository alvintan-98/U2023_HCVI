/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "HCVIInstrument.h" // Assure can compile standalone.
#include "cap/worker/server/CapServer.h"
#include "config/infrastructures/InfrastrucSupport/configuration/PluginFinder.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiDcSyncControl.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiI2c.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegMirror.h"
#include "config/infrastructures/PhxInfrastruc/databus/InstrumentFactory.h"
#include "config/infrastructures/PhxInfrastruc/eventbus/CpiBasicUserEvAction.h"
#include "config/infrastructures/PhxInfrastruc/globals/PhxResourceHelper.h"
#include "config/phx_hcvi/HCVIGlobals.h"
#include "instrument_generic/fpga/JTagFpga.h"
#include "instrument_generic/i2c/I2cTempLM75.h"
#include <boost/lexical_cast.hpp>
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "vi/support/hcvi/config/hcviCalData.h"

#define INSTALL_REGTABLE 1
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#undef INSTALL_REGTABLE

using namespace LTXC;
using namespace LTXC::Phoenix;
using namespace LTXC::PHX_HCVI;

namespace {
  Phoenix::InstrumentFactory<HCVIInstrument> hcviFac(UTL_BOARD_FULLNAME_HCVI);
  Phoenix::InstrumentFactory<HCVIEmul> hcviEmulFac(UTL_BOARD_FULLNAME_HCVI_EMUL, Phoenix::InstrumentPciFabric::SharedPCI);

  const XDB::RegisterTable &hcviSeg1() {
   static XDB::RegisterTable *regs(new XDB::RegisterTable("hcviSeg1", PHX_HCVI::SEG1::installRegTable));
   return *regs;
  }
  const XDB::RegisterTable &hcviSeg2() {
   static XDB::RegisterTable *regs(new XDB::RegisterTable("hcviSeg2", PHX_HCVI::SEG2::installRegTable));
   return *regs;
  }

  // Define the HCVI as an actor/generator of events.
  Phoenix::CpiBasicUserEvent::BasicAcc hcviEvents(Phoenix::CpiBasicUserEvent::ActMask, 2);

  Phoenix::CpiDcSync_Control &getPowerIta(Core::InstrumentTypeInfo &tinfo) { 
    // Get / Register our PowerIta control unit for our instrument type.
    // We use a type 2 setup (400kHz to 780kHz program range with system default of 625kHz).

    // Need to support mixed system with HCVI/HCVIEmul boards. ITA drivers are by InstrType
    if (tinfo.getFactoryName() == hcviFac.name()) { // Compiler will make this thread safe 1-time execution.
      static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3);
      return *pwrIta;
    }
    else { // Compiler will make this thread safe 1-time execution.
      static Phoenix::CpiDcSync_Control *pwrIta = new Phoenix::CpiDcSync_Control(tinfo, 400e3);
      return *pwrIta;
    }
  }

  class HCVICpiSensorMgr : public Core::SensorMgr
    {
    public:
        HCVICpiSensorMgr() : Core::SensorMgr() {}
        ~HCVICpiSensorMgr() {}

        // sensors registration:
        // [0] = Outlet hot air exit
        // [1] = Inlet cold input air
        // [3] = Power
        // [4] = DUT I/O
        void registerSensors(Core::HWContext &hwc, Core::InstrumentBusSM const &bus) {
            if (isRegistered) // caller configFinalize() may be called many times as part of bootTP configuration
                return;

            Core::I2C_Bus &i2cSeg1(bus.getI2cBus("VicI2cSeg1"));
            Core::SensorUptr lsensors[] = {
                Core::SensorUptr(new Core::I2C_LM75TempSensor(0 , "Outlet",  i2cSeg1, 0)), // hot air exit
                Core::SensorUptr(new Core::I2C_LM75TempSensor(1 , "Inlet",   i2cSeg1, 1)), // cold input air
                Core::SensorUptr(new Core::I2C_LM75TempSensor(2 , "Power",   i2cSeg1, 2)), // Power
                Core::SensorUptr(new Core::I2C_LM75TempSensor(3 , "DUT I/O", i2cSeg1, 3)), // DUT I/O
            };
            for (Core::SensorUptr &sensor : lsensors) {
                if (sensor->isAvailable(hwc)) {
                    sensor->init(hwc);
                    emplace(sensor); // takes ownership of Uptr
                }
            }
            finalize();
        }

    private: // disallow copies of any kind.
        HCVICpiSensorMgr(HCVICpiSensorMgr const &) = delete;
        HCVICpiSensorMgr &operator=(HCVICpiSensorMgr const &) = delete;
    };
}

HCVIBase::HCVIBase(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
  Instrument(id),
  cpin(_instrInfo, pci),
  pSection1(),
  pSection2()
{
  registerCore(cpin, cpin.idEeprom(), cpin.instrHistory(), cpin.calDataStore());

  // Establish the Instrument Event capabilities.
  hcviEvents.registerToLink(cpin.getEventLink());

  // Update / Install XDB register table(s).
  cpin.mergeSegRegTbl(1, hcviSeg1());
  cpin.mergeSegRegTbl(2, hcviSeg2());

  // Currently sensors (non-threaded) are registered for all processes, not just cmiServer
  // About the potential race condition, at this time there is no race condition because DCV is not threaded (sequential), (apps) VI APIs are only getting temp via cmiServer cap 
  // thus at any given time sensors are not read simultaneously from all processes;
  // except when TP is running (sensor via cmiServer) and ConfigDisplay.py or ReadSensor.py are also run attached to utlrt (sensor via utlrt).
  // if server mode (program server or EUT no server), set HCVICpiSensorMgr else set NullSensorMgr
  if (Cosmos::CapServer::getServerMode() == Cosmos::CapServer::ShrSysSrv || // Program Server (HUT, FUT)
        Cosmos::CapServer::getServerMode() == Cosmos::CapServer::UtilSrv)     // 0 (EUT)
    cpin.setSensorMgr(new HCVICpiSensorMgr()); // takes ownership of ptr
  else
    cpin.setSensorMgr(new Core::NullSensorMgr); // takes ownership of ptr
}

HCVIBase::~HCVIBase()
{
}

void HCVIBase::getThreadableRsrcTable(Core::InstrumentBase::ThreadableRsrcTable &tTbl)
{
  cpin.getThreadableRsrcTable(tTbl);
}

// Called at program load time, shutdown time, and after every device tested.
// Checks for any instrument errors to record them in the error status mechanism.
bool HCVIBase::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  bool err(cpin.checkAndClearStatus(estat));
  err |= pSection1->checkAndClearStatus(estat);
  err |= pSection2->checkAndClearStatus(estat);
  return err;
}

// calltree from bootTP to selfInit (tailored to HCVI) (* means many similar calls)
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
//    HCVIBase::initialize()*
//     Instrument::initSerial()
//      HCVIBase::selfInit()
//      CPInModule::selfInit()
//      HCVIModule::selfInit()
//      HCVIBase::selfFinalInit()
void HCVIBase::initialize(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // Must do serial initialization for each module / segBus section.
  // Instrument::initSerial(hwc) calls selfInit in order of:
  //  For all selected instruments (SlotRsrcIter str(hwc.getResource())
  //   instr.bus.selfInit(), instr.mod[x].selfInit(), instr.selfInit();
  Instrument::initSerial(hwc);
}

void HCVIBase::selfInit(Core::HWContext &hwc)
{
  if (!isConfigured()) return;
  
  // Initialize the CPIn module.
  cpin.issueLocalReset(hwc);
  // wait for FPGA DLL's to relock
  // - note, when SPR 165865 is fixed, this wait can be removed
  // do not use status poller it may not yet be available after fpga local reset
  Cosmos::MicroSecDelay::wait(5000);

  // Load the Cal Data to the hardware.
  PHX_HCVI::HCVICalData *calData(0);
  try
  { // catch the exception in case of bad calData from file and output the error message (cal data file not found)
    calData = &HCVICalData::HCVICalData::reference(getInstrInfo(), Core::InstrCal::READONLY_CAL);
  }
  catch (Cosmos::BaseException &exc)
  {
    calData = 0;
    std::cout << std::endl
              << "**** Warning: Failed referencing Cal Data." << std::endl
              << " Instrument=" << getInstrInfo().getName()
              << " Slot=" << getInstrInfo().getSlotId()
              << ", error:" << exc.getErrorData().getDetail()
              << std::endl;
  }
  Cosmos::BaseException::clearException();
  if (calData)
  {
    try
    { // catch the exception in case of bad calData from file and output the error message (write data to hw fail)
      calData->writeDataToHw(hwc);
    }
    catch (Cosmos::BaseException &exc)
    {
      std::cout << std::endl
                << "**** Warning: Failed writing Cal Data to hardware." << std::endl
                << " Instrument=" << getInstrInfo().getName()
                << " Slot=" << getInstrInfo().getSlotId()
                << ", error:" << exc.getErrorData().getDetail()
                << std::endl;
    }
    Cosmos::BaseException::clearException();
  }
}

//-----------------------------------------------------------------------
// Reset from any condition.
// If this function needs to be executed at program load time, it should be called at ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP)
// If this function needs to be executed at program unload time, it should be called at ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD)
// If this function needs to be executed when user hits reset button, it should be called at ProcessEvent(UTL_DRIVER_EVENT_RESET_TEST)
// Should run in order 5 ms.
//    HCVIBase::fullReset()
//     Instrument::resetSerial()
//      CPInModule::selfReset()
//      VicModule::selfReset()
//      HCVIBase::selfReset()
void HCVIBase::fullReset(Core::HWContext &hwc)
{
  if (!isConfigured()) return;

  // must do serial reset for each module / segBus section.
  // Instrument::resetSerial(hwc) calls selfReset in order of:
  // instr.bus.selfReset(), instr.mod[x].selfReset(), instr.selfReset();
  Instrument::resetSerial(hwc);
}

//------------------------------------------------------------------
// Currently the property manger instantiates drivers.
// This method is reserved for future use when we re-factor drivers.
// call Board to initialize legacy drivers.
void HCVIBase::instantiateDrivers()
{
  cpin.instantiateDrivers(_instrInfo.accessTypeInfo());

  getPowerIta(_instrInfo.accessTypeInfo()); // Register ITA power driver.

  // directly load associated PhysicalDrivers.
  std::string const &testerType("PHX");
  std::string const &installDir(getInstallDir());
  CommonSys::PluginFinder::loadIDriver(testerType, UTL_DRIVER_NAME_HCVI, installDir);
}

void HCVIBase::identifyUnisonIDrivers()
{
  // Intentionally left blank
}

//------------------------------------------------------------------
int HCVIBase::getResourceSpaceSize() const
{
  return NUM_SEGMENTS_PER_BOARD_HCVI * RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI; // = 2 segments * (2 channel/seg * 3 ports/channel + 2 unused)
}

// This is required to probe the hw configuration, determining any plugin modules and to identify
// the active resources, registering them with the method registerRsrcList(const Cosmos::BitMask&).
// The instrument needs to create any specialized ResourceItems needed, and stuff them into the _instrRsrcs table.
// The instrument will handle creation of generic ResourceItem's for all the active resources, not existing in
// the _instrRsrc table when this method returns. This method is called as part of step4 in the bootTP startup
// sequence.
void HCVIBase::hwProbe(Core::HWContext &hwc)
{
  cpin.validateJTag(hwc);

  // Fill in our resourceMasks and then establish our bus/resource assignment.

  Cosmos::BitMask seg1MskSw;
  seg1MskSw += SW_SEG_RSRCS;
  seg1MskSw.shift(getBaseRsrc()); 

  Cosmos::BitMask seg2MskSw(seg1MskSw);
  seg2MskSw.shift(RESOURCES_SPACE_SIZE_PER_SEGMENT_HCVI); 

  // Set the segment BusSM resource mask
  // No segMskHw for initBus is to keep the cpiBus.setupBusInfo adopt segMskSw as the parameter for bmask
  cpin.initBus(1, seg1MskSw);
  cpin.initBus(2, seg2MskSw);
  registerRsrcList(seg1MskSw + seg2MskSw);

  _state = Instanciated;
}

void HCVIBase::fastReset(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

    using namespace PHX_HCVI::SEG0::CPIN;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(cpin.getRegisterBus("Seg0"));
    reg.write(CALBUS, CALBUS_STORE_ALL);
    hwc.usDelay().wait(reg.getTag(50000).get());//Relay Switch Count flush to NVRAM duration. CPinFS mention worst case is 41ms but we want to guard band it 
}

// Create the special Resource Groups for the instrument.
void HCVIBase::createSpecialGroups()
{
  Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
  Cosmos::BitMask tMsk, fullMsk;

  // TbRelId SEG1     TbRelId SEG2
  // 0       VI_1_A    8      VI_3_A 
  // 1       VI_1_B    9      VI_3_B 
  // 4       VI_1_AB  12      VI_3_AB
  // 2       VI_2_A   10      VI_4_A 
  // 3       VI_2_B   11      VI_4_B 
  // 5       VI_2_AB  13      VI_4_AB

  // Create uniquely numbered pre-defined names for resources's.
  //  ** Do the individual Names first so the Resources pick up these names.
  std::string port[] = {"A", "B", "AB"};
  std::string chName;
  for (int seg(0); seg < NUM_SEGMENTS_PER_BOARD_HCVI; ++seg) {  // 2 seg * 2 channels * port A, B, AB
    int idx = seg << 3; // TbRegId in segment
    int segStartChId((seg<<1)+1); // 1-base
    for (int rsrcIdx(0); rsrcIdx < 4; ++rsrcIdx, ++idx) { // 2 channels * port A, B
      tMsk = 0; tMsk += idx + getBaseRsrc();
      fullMsk |= tMsk;
      chName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(segStartChId+(rsrcIdx>>1), getSlotId(), "VI", port[rsrcIdx%2]); // VI_1_A, VI_1_B, VI_2_A, ..., VI_4_A, VI_4_B
      rMgr.createResourceGroup(chName, tMsk);
    }
    for (int rsrcIdx(0); rsrcIdx < NUM_CHANNELS_PER_SEGMENT_HCVI; ++rsrcIdx, ++idx) { // 2 channels * port AB
      tMsk = 0; tMsk += idx + getBaseRsrc();
      fullMsk |= tMsk;
      chName = Phoenix::PHXResourceHelper::getSlotChannelSyntax(segStartChId+rsrcIdx, getSlotId(), "VI", port[2]); // VI_1_AB, VI_2_AB, ..., VI_4_AB
      rMgr.createResourceGroup(chName, tMsk);
    }
  }

  rMgr.growResourceGroup(UTL_HWTYPE_HCVI, fullMsk);

  cpin.assignBusToModule(1, *pSection1);
  cpin.assignBusToModule(2, *pSection2);
}

void HCVIBase::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (!cpin.isAlive(hwc)) _state = ConfigError;
  else Instrument::configFinalize(hwc, cmode);
  if (!isConfigured()) return;

  getPowerIta(_instrInfo.accessTypeInfo()).initSwitcherFreq(hwc);

  Cosmos::BitMask pollerSegments;

  if (pSection1->isConfigured())
    pollerSegments += 1;
  if (pSection2->isConfigured())
    pollerSegments += 2;

  // All our FPGA's are setup, start the statusMirror/Poller.
  cpin.initializeMirror(hwc, pollerSegments);
}

HCVIInstrument::HCVIInstrument(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
  HCVIBase(id, pci),
  jportVic(cpin.getJTagPort("JTag1_1")),
  jportFc(cpin.getJTagPort("JTag2_0"))
{
  pSection1 = std::unique_ptr<VicModule>(std::make_unique<VicModule>(_instrInfo, cpin.getRegisterBus("Seg1"), jportVic, &jportFc, new Core::JTagFpga(_instrInfo, "VIC")));
  pSection2 = std::unique_ptr<VicModule>(std::make_unique<VicModule>(_instrInfo, cpin.getRegisterBus("Seg2"), jportVic, &jportFc));

  registerModule(*pSection1);
  registerModule(*pSection2);

  jportFc.master().setPortIndependentMaxSpeed(jportFc, 5); // Slow down Jtag speed 5MHz to accommodate for the propagation (through isolators) in the daisy chain
  // After all completion of all sections/segments finalize the Construction.
  cpin.finalizeConstruction(new Core::JTagDevice(cpin.getJTagPort("JTag1_0"), "CPIn", 1, cpin.getJTagDevControl())); // Defines the CPIn JTag device.
  pSection1->finalizeConstruction();
  pSection2->finalizeConstruction();
}

HCVIInstrument::~HCVIInstrument()
{
  // Intentionally left blank
}

std::string const &HCVIInstrument::getInstallDir() const
{
  return hcviFac.findInstallDir();
}

std::string const &HCVIInstrument::getFactoryName() const
{
  return hcviFac.name();
}

HCVIEmul::HCVIEmul(Core::InstrumentId const &id, Phoenix::InstrumentPciFabric &pci) :
  HCVIBase(id, pci),
  wdspPci(_instrInfo, &pci)
{
  pSection1 = std::unique_ptr<VicModule>(std::make_unique<VicModule>(_instrInfo, cpin.getRegisterBus("Seg1"), cpin.getJTagPort("JTag2_0"), nullptr, new Core::JTagFpga(_instrInfo, "VIC")));
  pSection2 = std::unique_ptr<VicModule>(std::make_unique<VicModule>(_instrInfo, cpin.getRegisterBus("Seg2"), cpin.getJTagPort("JTag2_1"), nullptr, new Core::JTagFpga(_instrInfo, "VIC")));

  registerModule(wdspPci);
  registerModule(*pSection1);
  registerModule(*pSection2);

  // After all completion of all sections/segments finalize the Construction.
  wdspPci.finalizeConstruction();
  cpin.finalizeConstruction(new Core::JTagDevice(cpin.getJTagPort("JTag1_0"), "CPIn", 1, cpin.getJTagDevControl())); // Defines the CPIn JTag device.
  pSection1->finalizeConstruction();
  pSection2->finalizeConstruction();
}

HCVIEmul::~HCVIEmul()
{
  // Intentionally left blank
}

std::string const &HCVIEmul::getInstallDir() const
{
  return hcviEmulFac.findInstallDir();
}

std::string const &HCVIEmul::getFactoryName() const
{
  return hcviEmulFac.name();
}

bool HCVIEmul::checkAndClearStatus(Core::TesterBus::ErrorStatus& estat)
{
  return wdspPci.checkAndClearStatus(estat) | HCVIBase::checkAndClearStatus(estat);
}

//-----------------------------------------------------------------------------
namespace {
  //Followings are copied from icpi_wdsp/WDSPPciEF.cpp for supporting HCVI Emulation
  enum { 
    PlxCfgEepSize  = 16384,
    PlxCfgStart = 0,
    PlxCfgSize  = (PlxCfgEepSize-2048),
    PlxIdStart  = PlxCfgSize,
    PlxIdSize   = 256,
    PlxSpareStrt= (PlxIdStart+PlxIdSize),
    PlxSpareSize= (PlxCfgEepSize-PlxSpareStrt),
  };
}

HCVIEmul::PciFe::PciFe(const Core::InstrumentInfo &iInfo, Phoenix::InstrumentPciFabric *instFab):
  InstrumentModule(iInfo, "PCIeFrontEnd"),
  _plxSwitch(&instFab->getSlotDevice()),
  _plxEep(iInfo, PlxCfgEepSize, _plxSwitch)
{
  iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PlxConfig", PlxCfgStart, PlxCfgSize));
  iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "PciFE-Id",  PlxIdStart,  PlxIdSize));   
  iInfo.getInstr().registerEeprom(*new Core::EepromSection(_plxEep, "Plx-Spare", PlxSpareStrt,PlxSpareSize));
  _state = Instanciated;
}

HCVIEmul::PciFe::~PciFe()
{
  // Intentionally left blank
}

void HCVIEmul::PciFe::finalizeConstruction()
{
  Core::InstrumentBusSM &busSM(getInstrInfo().getInstr().getBus());
  _plxSwitch.setRegisterBusName("Plx8724");
  Core::RegisterBus &plxBus(_plxSwitch.getRegisterBus());
  busSM.registerRegBus(plxBus);
}

bool HCVIEmul::PciFe::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  if (!hwc.isSimMode() && !_plxSwitch.hasDevice()) {
    if (str) *str << getStateString(false);
    return false;
  }
  return getInstrInfo().getInstr().getBus().isAlive(hwc, str);
}

void HCVIEmul::PciFe::configFinalize(Core::HWContext &hwc, Core::InstrumentModule::ConfigMode)
{
  if (_state == Configured) 
    _state = isAlive(hwc) ? IsAlive : ConfigError;
}

// Initalize the WDSP (may occur multiple times after power-on).
void HCVIEmul::PciFe::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);
}

// Reset from any condition.
void HCVIEmul::PciFe::selfReset(Core::HWContext &hwc)
{
}

bool HCVIEmul::PciFe::checkAndClearStatus(Core::TesterBus::ErrorStatus &eStat)
{
  const std::map<int, std::string> portErrorTable = {
    {0,  "CPU"},  // Check the CPU upstream port0 / Lane0
    {2,  "Cpi"},  // Check the CpiLink: Port2
    {9,  "Link"}, // Seg1 DFA link: Port9
    {10, "Link"}  // Seg2 DFA link: Port10
  };

  Core::Plx8724::PortDataTable switchErrs;
  std::string estr;
  bool err = false;
  int stat = 0;

  // Collect error status from PLX switch
  _plxSwitch.hasError(0, &switchErrs, true);

  for (auto& switchErrsItr : switchErrs) {
    stat = switchErrsItr.second;
    if (!stat) continue;

    switchErrsItr.second = 0;		// Clear out err since we are handling it.
    _plxSwitch.getPci().getConfigSpace().createMsg(estr, (Core::PciDevice::ErrorMask)stat, true);

    std::ostringstream msg;
    auto tableItr = portErrorTable.find(switchErrsItr.first);

    if (tableItr != portErrorTable.end()) { // Check known ports
      msg << "PciFe[" << switchErrsItr.first << "]:" << tableItr->second << "-PciErrs=" << estr;
    } 
    else { // Grab any remaining unknown port errors
      msg << "PciFe[" << switchErrsItr.first << "]:UNKNOWN-PciErrs=" << estr;
    }
    eStat.insertError(getSlotId(), stat, msg.str());
    estr.clear();
    err = true;
  }

  return err;
}

void HCVIEmul::PciFe::displayConfig(Core::HWContext &hwc, std::ostream &str, Core::ConfigDisplay::Flags flgs, const std::string &offs) const
{
  int mFlgs = flgs;

  if (mFlgs & Core::ConfigDisplay::Config) {
    str<<offs<<*this;
    str<<"  ";
    isAlive(hwc, &str);
    str<<std::endl;
  }
  if (mFlgs & Core::ConfigDisplay::Extra) {
    bool doRaw (mFlgs & Core::ConfigDisplay::Raw);
    _plxSwitch.displayConfig(str, doRaw, offs);
    // CpiFabric extra handled by BusSM module.
  }
  else if (mFlgs & Core::ConfigDisplay::Errors) {
    std::string estr;
    if (_plxSwitch.hasError(&estr)) { str<<offs<<_plxSwitch<<", Errs:"<<estr<<std::endl; estr=""; }
  }
}
