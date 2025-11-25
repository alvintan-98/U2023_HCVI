//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019-2020 Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *   WDSP_DIG Sailboat FPGA Module
*/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "SailboatModule.h"

// cosmos
#include "cosmlib/string_util/EnvAccess.h"

// core
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CPInativeModule.h"
#include "instrument_generic/testsupport/RegisterObj.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/jtag/JTagAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "support_lib/wdsp_dig/WDSPSupport.h"

// XDB
#include "registers/WDSP_DIG.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using WDSP_DIG::SailboatModule;

namespace {
  bool waitStatus(Core::RegisterBus &regBus, Core::HwStatus::ItemPtr &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Cosmos::MicroSecDelay lvlDly;
    Core::HwStatus::TagPtr resetTag = regBus.getTag(10).get();
    resetTag->append(Core::HwStatus::Event(statItem, cmplStat), timeout); 
    lvlDly |= resetTag.get();
    lvlDly.wait();
    if (cmplStat == Core::HwStatus::IsClear)
      return statItem->isClear();
    else
      return statItem->isSet();
  }

  unsigned const ddrInitTimeout = 1500000; // 1.5 sec
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule methods
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::SailboatModule
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
SailboatModule::SailboatModule(const Core::InstrumentInfo &instr_info, Core::RegisterBus &reg_bus, Core::RegisterBus &seg1_bus):
  InstrumentModule(instr_info, "WDSP_DIG" + reg_bus.getName(false)),
  _bus(reg_bus),
  _cpiBus(static_cast <Phoenix::CpiRegBus &> (_bus.wrappedBus())),
  _fpga(instr_info, "Sailboat"),
  _flashSpi(_mutex, 1, "FlashSPI"+reg_bus.getName(false), _bus),
  _sbFlash(instr_info, "SbCode"+reg_bus.getName(false), _flashSpi, 0x4000000, 256, 30), // Limit to 30MHz
  _sbLoader(instr_info, seg1_bus),
  _spiFpga(instr_info, "FlashImage", _sbFlash, &_sbLoader, false),
  _adcSpi(_mutex, 0, "AD9689SPI"+reg_bus.getName(false), _bus),
  _rawDgADCBus(instr_info, _adcSpi, reg_bus, "AD9689"+reg_bus.getName(false)),
  _dgADCBus(_rawDgADCBus.registerToBusManager()),
  _dfaBus(_cpiBus),
  _dBus(_dfaBus)
{
  registerFpga(_fpga); // JTagFpga is default version for the standard SW config process.
  getInstrInfo().getInstr().registerEeprom(_sbFlash);

  using namespace WDSP_DIG::SEG1::SAIL;
  _status_dig_ddr_done         = _cpiBus.registerStatusItem("DIG_DDR_INIT_DONE",     Core::HwStatus::Info,  SAIL_STATUS, SAIL_STATUS_DIG_DDR_INIT_DONE,    0, true);
  _status_dig_ddr_bist_busy    = _cpiBus.registerStatusItem("DIG_DDR_BIST_BUSY",     Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_DDR_BIST_BUSY,    0, true);
  _status_dig_freq_cntr_busy   = _cpiBus.registerStatusItem("DIG_CLK_FREQ_BUSY",     Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_CLK_FREQ_BUSY,    0, true);
  _status_dig_spi_busy         = _cpiBus.registerStatusItem("DIG_SPI_BUSY",          Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_SPI_BUSY,         0, true);
  _status_dig_capture_busy     = _cpiBus.registerStatusItem("DIG_CAPTURE_BUSY",      Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_CAPTURE_BUSY,     0, true);
  _status_dig_prbs23_busy      = _cpiBus.registerStatusItem("DIG_PRBS23_BUSY",       Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_PRBS23_BUSY,      0, true);
  _status_dig_capture_ch1_busy = _cpiBus.registerStatusItem("DIG_CAPTURE_CH1_BUSY",  Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_CAPTURE_CH1_BUSY, 0, true);
  _status_dig_capture_ch2_busy = _cpiBus.registerStatusItem("DIG_CAPTURE_CH2_BUSY",  Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_CAPTURE_CH2_BUSY, 0, true);
  _status_dig_jesd_rst_busy    = _cpiBus.registerStatusItem("DIG_JESD_RST_BUSY",     Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_DIG_JESD_RST_BUSY,    0, true);
  _status_switch_busy          = _cpiBus.registerStatusItem("SWITCH_BUSY",           Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_SWITCH_BUSY,          0, true);
  _status_utp_read_busy        = _cpiBus.registerStatusItem("UTP_READ_BUSY",         Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_UTP_READ_BUSY,        0, true);
// FIXME : _status_utp_read_rdy should be registered with last parameter = true rather than false.
//         This change requires wdspdig.cpp ThreadableReader::SegmentReader::doPinCaptureHwMode() to not use Phoenix::CpiStatusPooler and
//         its' method waitAndCheckTimeout() which looks for a transition from high to low. Need to look for transition from low to high.
  _status_utp_read_rdy         = _cpiBus.registerStatusItem("UTP_READ_RDY",          Core::HwStatus::Info,  SAIL_STATUS, SAIL_STATUS_UTP_READ_RDY,         0, false);
  _status_xseg_utp_sync_busy   = _cpiBus.registerStatusItem("XSEG_UTP_SYNC_BUSY",    Core::HwStatus::Busy,  SAIL_STATUS, SAIL_STATUS_XSEG_UTP_SYNC_BUSY,   0, true);
  _rawDgADCBus.finalizeConstruction(_status_dig_spi_busy);
}

SailboatModule::~SailboatModule() {}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::isAlive
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool SailboatModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive = false;
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_bus);
    using namespace WDSP_DIG::SEG1;
    reg.write(SAIL::FPGA_DIAG, 0xa382);
    unsigned int hwr1 = reg.read(SAIL::FPGA_REV);
    unsigned int dbg1 = reg.read(SAIL::FPGA_DIAG);
    reg.write(SAIL::FPGA_DIAG, 0xdb91);
    unsigned int hwr2 = reg.read(SAIL::FPGA_REV);
    unsigned int dbg2 = reg.read(SAIL::FPGA_DIAG);
    alive = ((hwr1 == hwr2) && (dbg1 & 0xFFFF) == 0xA382 && (dbg2 & 0xFFFF) == 0xDB91);
    alive |= hwc.isSimMode();
    if (!alive && str)
      *str << std::hex << hwr1 << "," << dbg1 << "," << hwr2 << "," << dbg2 << std::dec;
  }
  if (str) *str << getStateString(alive);
  return alive;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::checkAndClearStatus
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool SailboatModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &error_status)
{
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  using namespace WDSP_DIG::DFABUS::DFA;
  reg.setRegisterBus(_dBus); // DFA bus error reporting
  unsigned int dfaStat(0);
  dfaStat = reg.read(DFA_LINK_STAT0);
  unsigned int dfaDmaCsr(0);
  dfaDmaCsr = reg.read(DFA_DMA_CSR);
  reg.setRegisterBus(_bus);
  bool ddrInitDone(_status_dig_ddr_done->isSet());
  if ( !ddrInitDone ) {
    ddrInitDone = waitStatus(_bus, _status_dig_ddr_done, Core::HwStatus::IsSet, ddrInitTimeout);
  }
  using namespace WDSP_DIG::SEG1::SAIL;
  unsigned int utp_read_err(reg.read(DIG_UTP_CSR) & DIG_UTP_CSR_UTP_READ_WHILE_IDLE); // Read the raw status

  if (((dfaStat & (DFA_LINK_STAT0_FED | DFA_LINK_STAT0_NFED | DFA_LINK_STAT0_CED)) == 0) &&
      ((dfaDmaCsr & DFA_DMA_CSR_BSY) == 0)    &&
      ddrInitDone                             &&
      _status_dig_ddr_bist_busy->isClear()    &&
      _status_dig_freq_cntr_busy->isClear()   &&
      _status_dig_spi_busy->isClear()         &&
      _status_dig_capture_busy->isClear()     &&
      _status_dig_prbs23_busy->isClear()      &&
      _status_dig_capture_ch1_busy->isClear() &&
      _status_dig_capture_ch2_busy->isClear() &&
      _status_dig_jesd_rst_busy->isClear()    &&
      _status_switch_busy->isClear()          &&
      _status_xseg_utp_sync_busy->isClear()   &&
      _status_utp_read_busy->isClear() && !utp_read_err)
    return false; // Exit if no errs to process

  reg.setRegisterBus(_bus); // write all pins per segment on per pin registers
  unsigned int status(reg.read(SAIL_STATUS)); // Read the raw status

  // Process error status
  std::ostringstream detail;
  detail << "WDSPDIGERR(0x" << std::hex << status << std::dec << "):";
  if (status & SAIL_STATUS_DIG_CAPTURE_BUSY)  {
    detail << " DIG_CAPTURE_BUSY";  
    reg.write(DIG_CONTROL, DIG_CONTROL_CAPTURE_STOP); // Clear the Capture busy
  }
  if (!(status & SAIL_STATUS_DIG_DDR_INIT_DONE)) detail << " DIG_DDR_INIT_DONE";
  if (status & SAIL_STATUS_DIG_CLK_FREQ_BUSY)    detail << " DIG_CLK_FREQ_BUSY";
  if (status & SAIL_STATUS_DIG_DDR_BIST_BUSY)    detail << " DIG_DDR_BIST_BUSY";
  if (status & SAIL_STATUS_DIG_PRBS23_BUSY)      detail << " DIG_PRBS23_BUSY";
  if (status & SAIL_STATUS_DIG_SPI_BUSY)         detail << " DIG_SPI_BUSY";
  if (status & SAIL_STATUS_DIG_CAPTURE_CH1_BUSY) detail << " DIG_CAPTURE_CH1_BUSY";
  if (status & SAIL_STATUS_DIG_CAPTURE_CH2_BUSY) detail << " DIG_CAPTURE_CH2_BUSY";
  if (status & SAIL_STATUS_DIG_JESD_RST_BUSY)    detail << " DIG_JESD_RST_BUSY";
  if (status & SAIL_STATUS_SWITCH_BUSY)          detail << " SWITCH_BUSY";
  if (status & SAIL_STATUS_XSEG_UTP_SYNC_BUSY)   detail << " XSEG_UTP_SYNC_BUSY";

  if (status & (SAIL_STATUS_UTP_READ_BUSY | SAIL_STATUS_UTP_READ_RDY)) {
    if (status & SAIL_STATUS_UTP_READ_BUSY)      detail << " UTP_READ_BUSY";
    if (status & SAIL_STATUS_UTP_READ_RDY)       detail << " UTP_READ_RDY";
    // if the DFA_DMA_CSR_BSY is asserted, we'll kill the DFA DMA activity below using a bigger hammer.
    if ( 0 == (dfaDmaCsr & DFA_DMA_CSR_BSY) ) {
      // the DFA_DMA_CSR_BSY is not asserted, we'll try to stop the UTP readback operation more gracefully here
      reg.write(DIG_UTP_CSR, DIG_UTP_CSR_UTP_READ_STOP); // Clear the UTP readback operation
    }
  }
  if ( utp_read_err ) {
    detail << " UTP_READ_ERR";
    reg.write(DIG_UTP_CSR, utp_read_err); // Clear the UTP read error
  }
  if (dfaStat & (DFA_LINK_STAT0_FED | DFA_LINK_STAT0_NFED | DFA_LINK_STAT0_CED)) {
    if (dfaStat & DFA_LINK_STAT0_FED)
      detail << " DFA: Fatal Error Detected";
    if (dfaStat & DFA_LINK_STAT0_NFED)
      detail << " DFA: Non-Fatal Error Detected";
    if (dfaStat & DFA_LINK_STAT0_CED)
      detail << " DFA: Correctable Error Detected";
    reg.setRegisterBus(_dBus); // DFA bus error reporting
    reg.write(DFA_LINK_STAT0, dfaStat); // Clear out errors
  }
  if ( dfaDmaCsr & DFA_DMA_CSR_BSY ) {
    detail << " DFA_DMA_BSY";
    reg.setRegisterBus(_dBus); // DFA bus error reporting
    reg.write(DFA_CSR, DFA_CSR_DRST); // Clear out errors
  }

  error_status.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::finalizeConstruction
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void SailboatModule::finalizeConstruction(Core::JTagDevice *jdev)
{
  if (jdev) 
    _fpga.setJTagDevice(*jdev);
  getInstrInfo().getInstr().getBus().registerRegBus(_dgADCBus);
  getInstrInfo().getInstr().getBus().registerRegBus(_dfaBus.registerToBusManager());
  // In U5.x add this code to allow spi debug access:
  //getInstrInfo().getInstr().getBus().registerSpiBusForDebugAccess(_adcSpi);
  //getInstrInfo().getInstr().getBus().registerSpiBusForDebugAccess(_flashSpi);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::probeWrapup(Core::HWContext&)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void SailboatModule::probeWrapup(Core::HWContext &hwc) // We exist, check for FlashEeprom access.
{
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_bus);
  using namespace WDSP_DIG::SEG1;
  reg.write(SAIL::FPGA_DIAG, 0xa382);
  if (reg.read(SAIL::FPGA_DIAG) == 0xa382) {
    bool accessOk(false);
    try {
      accessOk = _sbFlash.isAvailable(hwc);
    }
    catch(...) {
      static_cast<Phoenix::CpiRegBus&>(_bus.wrappedBus()).resetExternalInterface(hwc.getRegister());
      accessOk = false;
    }

    if (accessOk || hwc.isSimMode()) {// If we can see the flash device, the loader is valid.
      _sbLoader.validate(_fpga);
      registerFpga(_spiFpga); // Register the Flash programmable image for possible programming.
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::findEeprom(const std::string &name, std::string *nameList)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
Core::Eeprom *SailboatModule::findEeprom(const std::string &name, std::string *nameList)
{
  if (!_sbLoader.isValid()) return 0; // Code flash is not accessable if spi is not valid.

  Cosmos::Token tok(name.c_str());
  if (tok == _sbFlash.getName().c_str()) return &_sbFlash;
  if (nameList && name.empty()) *nameList = _sbFlash.getName();
  return 0; 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::getJTagDevControl
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
const Core::JTagDevice::DevControl &SailboatModule::getJTagDevControl()
{
  return Core::JTagDevice::getControl("XC7K"); // Kintex 7 has same parameters as the XCKU15P, so just use it
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::addTestHydrants
void SailboatModule::addTestRegisters(Core::TestSupport::RegisterSet &rset) const
{
    _rawDgADCBus.addTestRegisters(rset);
}

// SailboatModule::addTestHydrants
void SailboatModule::addTestHydrants(Core::TestSupport::HydrantSet &hydrant_set) const
{
  using namespace Core::TestSupport;
  Phoenix::TestSupport::SegBusRegRsrcIter *rtr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1, 2));

  using namespace WDSP_DIG::SEG1::SAIL; // Set to FPGA register space
  RegisterObj memDat(getInstrTypeInfo(), "DIG_MEMDAT", DIG_MEMDAT, RegisterObj::MemoryPort,
                     _bus.getRegisterTable().getReg(DIG_MEMDAT), 0, rtr);
  RegisterObj memPtr(getInstrTypeInfo(), "DIG_MEMDAT", DIG_MEMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                     _bus.getRegisterTable().getReg(DIG_MEMDAT_P), 0, rtr);
  HydControlReg memHyd(new BasicMemAddrReg(memPtr, DIG_MEMDAT_P_ADR));
  hydrant_set.insert(TestHydrant("DIG_MEM", memDat, memHyd));

  Phoenix::TestSupport::SegBusRegRsrcIter *dfaItr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),6,8));
  using namespace WDSP_DIG::DFABUS::DFA;
  RegisterObj lfsrDat(getInstrTypeInfo(), "DIG", DFA_LFSR_SEED, RegisterObj::MemoryPort,
    _bus.getRegisterTable().getReg(DFA_LFSR), 0, dfaItr);
  RegisterObj lfsrCsr(getInstrTypeInfo(), "DIG", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
    _bus.getRegisterTable().getReg(DFA_CSR), 0, dfaItr);
  HydControlReg lfsrHyd(new Phoenix::TestSupport::CpiLfsrHydCtrlReg(lfsrDat, lfsrCsr, DFA_CSR_LFSR_ERR));
  hydrant_set.insert(TestHydrant("DFA_LFSR", lfsrDat, lfsrHyd));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::SailboatModule
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void SailboatModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode config_mode)
{
  if (_state == Configured) {
    Phoenix::CpiRegBus &cpiRegBus(static_cast<Phoenix::CpiRegBus&>(_bus.wrappedBus()));
    cpiRegBus.getInstrPci().reloadPwrOnState(hwc); // Required after FPGA load to re-program the DFA PCIe config space
    cpiRegBus.resetExternalInterface(hwc.getRegister());
    if (isAlive(hwc)) {
      _state = IsAlive;
      using namespace WDSP_DIG::SEG1::SAIL;
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(_bus);
      unsigned int design_rev(reg.read(FPGA_REV));
      unsigned int pure_rev(design_rev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
      unsigned int flsh_rev;
      setFpgaDesignRev(   _fpga, design_rev, pure_rev);
      CodeSection codeSec(_sbFlash);
      codeSec.read(hwc, 0, (unsigned char *)&flsh_rev, sizeof(flsh_rev)); // Get rev programmed by last update
      if (flsh_rev == 0xFFFFFFFF) // If not programmed, use the FPGA register value
        flsh_rev = design_rev | 0xF0000000;
      setFpgaDesignRev(_spiFpga, flsh_rev, flsh_rev);
    } else if (_state != NeedsFpga) {
      _state = ConfigError;
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::SailboatModule
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void SailboatModule::selfInit(Core::HWContext &hwc)
{
  Core::Resource allRsrc(_bus.getRsrcId());
  if ( hwc.isSimMode() ) {
    Core::Register &reg(hwc.getRegister());
    using namespace WDSP_DIG::SEG1::SAIL;
    reg.setRegisterBus(_bus);

    reg.write(DIG_JESD_CLK_FREQ, DIG_JESD_CLK_FREQ_WINDOW
      | DIG_JESD_CLK_FREQ_WINDOW_WE | (DIG_JESD_CLK_FREQ_WINDOW_RESET << DIG_JESD_CLK_FREQ_WINDOW_OFFSET)
      | DIG_JESD_CLK_FREQ_CNT_OVF); // Reset JESD clock frequency counter back to default
    reg.write(DIG_DDR_BIST_DPTH, DIG_DDR_BIST_DPTH_DEPTH_RESET); // Set DDR BIST DEPTH to reset value 

    // The following registers are per resource (channel)
    reg.setResource(allRsrc); // Talk to all channels

    reg.write(DIG_PRBS23_LEN, DIG_PRBS23_LEN_VAL_RESET); // Set PRBS23 LEN to reset value
    reg.write(DIG_CONTROL, DIG_CONTROL_ARM_DELAY_EN_WE | DIG_CONTROL_ARM_DELAY_EN); // Set DIG_CONTROL_ARM_DELAY_EN  to reset value
    reg.write(SAIL_SWITCH_DEL, SAIL_SWITCH_DEL_VAL_RESET); // Set SAIL_SWITCH_DEL_VAL_RESET to reset value
  }
  WDSPSupport &suppRef(WDSPSupport::reference());
  Core::HWContext::ResourcePusher pusher(hwc, allRsrc); // Use only our segment resources
  suppRef.BuildMod2Mask(hwc, getSlotId()); // Build table for modulo 2 capable instruments
  suppRef.SysrefAlign(hwc); // Align the sysref
}

void SailboatModule::displayExtra(Core::HWContext &hwc, std::ostream &str, 
          Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{
  if (flgs == Core::ConfigDisplay::Id) {
    std::string offs(offsIn);
    str << offs << "Data Fast Access port configuration :" << std::endl;
    str<<offs<<" PortConfig:Active";
    using namespace WDSP_DIG::DFABUS::DFA;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_dBus);
    unsigned int dfaLinkStat0(0);
    dfaLinkStat0 = reg.read(DFA_LINK_STAT0);
    if ((dfaLinkStat0 & DFA_LINK_STAT0_STAT) == DFA_LINK_STAT0_STAT) { // Link active
      str<<offs<<"="<< (1 << ((dfaLinkStat0 & DFA_LINK_STAT0_WIDTH) >> DFA_LINK_STAT0_WIDTH_OFFSET)) << "L";
      str<<":";
      unsigned int linkSpd = (dfaLinkStat0 & DFA_LINK_STAT0_SPEED) >> DFA_LINK_STAT0_SPEED_OFFSET;
      if (linkSpd == 0)
        str<<"2.5G";
      if (linkSpd == 1)
        str<<"5G";
      if (linkSpd == 2)
        str<<"8G";
    }
    str<<offs<<std::endl;
    // Report to the cmiService log file if the new direct trigger is enabled.
    reg.setRegisterBus(_bus);
    using namespace WDSP_DIG::SEG1::SAIL;
    if (reg.read(SAIL_CONTROL) & SAIL_CONTROL_TRG_SYNC_NEW_EN)
        str << offs << " Direct Trigger Enabled" << std::endl;
  }
}

SailboatModule::SBLoadAssist::SBLoadAssist(const Core::InstrumentInfo &instr_info, Core::RegisterBus &cpiBus):
    Core::Fpga::LoadAssist(), _fpga(0), _iInfo(instr_info), _cpiBus(cpiBus)
{
}

SailboatModule::SBLoadAssist::~SBLoadAssist()
{
}

void SailboatModule::SBLoadAssist::triggerLoad(Core::HWContext &hwc)
{
  // Reloading the Sailboat from flash via the CPIn GPIO pin
  if (&_cpiBus == &Core::RegisterBus::getNullBus())
      return;
  Core::Register &cpiReg(hwc.getRegister());
  cpiReg.setRegisterBus(_cpiBus);
  using namespace WDSP_DIG::SEG1::CPIN;
  cpiReg.write(GPIO, GPIO_GPIO3_WE | GPIO_GPIO3_RX | GPIO_GPIO3_WDAT); // Toggle the program pin
  Cosmos::MicroSecDelay::wait(50);
  cpiReg.write(GPIO, GPIO_GPIO3_WE);
  Cosmos::MicroSecDelay::wait(3000000); // Wait 3 seconds for FPGA to load from flash
  Core::Instrument &instr(_iInfo.getInstr());
  for (int seg(1);seg <= 2;seg++) { // Since this is only called for seg2, need to iterate across both segments
      Core::RegisterBus &regBus(instr.getRegisterBusByIndex(seg));
      CodeSection codeSec(instr.getEeprom("SbCode"+regBus.getName(false)));
      static_cast<Phoenix::CpiRegBus&>(regBus.wrappedBus()).resetExternalInterface(cpiReg);
      cpiReg.setRegisterBus(regBus);
      using namespace WDSP_DIG::SEG1::SAIL;
      unsigned int design_rev(cpiReg.read(FPGA_REV));
      codeSec.write(hwc, 0, (unsigned char *)&design_rev, sizeof(design_rev), true, false);
  }
}

//--------------------------------------------------------------------------------------------------------
SailboatModule::SBFlashSpi::SBFlashSpi(Cosmos::Mutex &m, int id, const std::string &n, Core::RegisterBus &b):
  CpiSpi(m,id,n,b)
{
}

SailboatModule::SBFlashSpi::~SBFlashSpi()
{
}

unsigned int SailboatModule::SBFlashSpi::_calcFunc(unsigned int func)
{
  switch (func) {
    case WDSP_DIG::SEG1::CPIN::SPI_CSR:     return WDSP_DIG::SEG1::SAIL::FLASH_SPI_CSR;
    case WDSP_DIG::SEG1::CPIN::SPI_WR:      return WDSP_DIG::SEG1::SAIL::FLASH_SPI_WR;
    case WDSP_DIG::SEG1::CPIN::SPI_RD:      return WDSP_DIG::SEG1::SAIL::FLASH_SPI_RD;
    case WDSP_DIG::SEG1::CPIN::SPI_RD_DMA:  return WDSP_DIG::SEG1::SAIL::FLASH_SPI_RD_DMA;
    default: return func;
  }

  return 0;
}

void SailboatModule::SBFlashSpi::init(Core::HWContext &hwc, int spd, Core::SPI_Bus::SpiMode mode)
{
  CpiSpi::init(hwc, spd, mode); // Standard init spi output.
  if (getId() != 0) { // Then for the Flash interface,
    using namespace WDSP_DIG::SEG1; // Generate 8 clocks without CS to flush-out clock chain.
    hwc.getRegister().write(_calcFunc(CPIN::SPI_WR), (1<<CPIN::SPI_WR_SHFT_CNT_OFFSET));
  }
}

//--------------------------------------------------------------------------------------------------------
SailboatModule::SBAdcSpi::SBAdcSpi(Cosmos::Mutex &m, int id, const std::string &n, Core::RegisterBus &b):
  CpiSpi(m,id,n,b)
{
}

SailboatModule::SBAdcSpi::~SBAdcSpi()
{
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SailboatModule::ADCSPIBus::ADCSPI::_calcFunc
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned int SailboatModule::SBAdcSpi::_calcFunc(unsigned int func)
{
  switch (func) {
    case WDSP_DIG::SEG1::CPIN::SPI_CSR:     return WDSP_DIG::SEG1::SAIL::DIG_SPI_CSR;
    case WDSP_DIG::SEG1::CPIN::SPI_WR:      return WDSP_DIG::SEG1::SAIL::DIG_SPI_WR;
    case WDSP_DIG::SEG1::CPIN::SPI_RD:      return WDSP_DIG::SEG1::SAIL::DIG_SPI_RD;
    case WDSP_DIG::SEG1::CPIN::SPI_RD_DMA:  return WDSP_DIG::SEG1::SAIL::DIG_SPI_RD_DMA;
    default: return func;
  }

  return 0;
}

unsigned int SailboatModule::SBAdcSpi::_calcSpeed(int speed)
{
  if (speed >= 25)
    return 3;
  else if (speed > 12)
    return 2;
  else if (speed > 6)
    return 1;
  return 0;
}
