/*************************************************************************\
* (c) Copyright 2022-2024, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "FPVIModule.h" // assure can compile standalone
#include "config/phx_fpvi/FPVIGlobals.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/testsupport/TestHydrant.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"

using namespace LTXC;
using namespace LTXC::Core::TestSupport;
using namespace LTXC::PHX_FPVI;
using namespace LTXC::PHX_FPVI::SEG1::FPVI;

//-----------------------------------------------------------------------------
FPVIModule::FPVIModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
  InstrumentModule(iInfo, UTL_HWTYPE_FPVI),
  _BI_Fpga(iInfo, getName()+"_BI"),
  _myBus(rBus),
  _cpld1(iInfo, "CPLD1", "CH_CPLD"), _cpld2(iInfo, "CPLD2", "CH_CPLD"),
  _cpld3(iInfo, "CPLD3", "CH_CPLD"), _cpld4(iInfo, "CPLD4", "CH_CPLD"),
  _cpld5(iInfo, "CPLD5", "CH_CPLD"), _cpld6(iInfo, "CPLD6", "CH_CPLD"),
  _cpld7(iInfo, "CPLD7", "CH_CPLD"), _cpld8(iInfo, "CPLD8", "CH_CPLD")
{
  registerFpga(_BI_Fpga);
  _BI_Fpga.setLoadDelay(200000);

  registerFpga(_cpld1);
  registerFpga(_cpld2);
  registerFpga(_cpld3);
  registerFpga(_cpld4);
  registerFpga(_cpld5);
  registerFpga(_cpld6);
  registerFpga(_cpld7);
  registerFpga(_cpld8);

  Phoenix::CpiRegBus& mir(static_cast<Phoenix::CpiRegBus&>(_myBus.wrappedBus()));

  // Create status poller items.
  _iAdcBusy = mir.registerStatusItem("ADC_BUSY"   , Core::HwStatus::Busy, STATUS, STATUS_ADC_BUSY    , 0, true);
  _iAdcBusyCh1 = mir.registerStatusItem("ADC_BUSY_CH1", Core::HwStatus::Busy, STATUS, (1 << 0) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh2 = mir.registerStatusItem("ADC_BUSY_CH2", Core::HwStatus::Busy, STATUS, (1 << 1) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh3 = mir.registerStatusItem("ADC_BUSY_CH3", Core::HwStatus::Busy, STATUS, (1 << 2) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh4 = mir.registerStatusItem("ADC_BUSY_CH4", Core::HwStatus::Busy, STATUS, (1 << 3) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh5 = mir.registerStatusItem("ADC_BUSY_CH5", Core::HwStatus::Busy, STATUS, (1 << 4) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh6 = mir.registerStatusItem("ADC_BUSY_CH6", Core::HwStatus::Busy, STATUS, (1 << 5) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh7 = mir.registerStatusItem("ADC_BUSY_CH7", Core::HwStatus::Busy, STATUS, (1 << 6) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAdcBusyCh8 = mir.registerStatusItem("ADC_BUSY_CH8", Core::HwStatus::Busy, STATUS, (1 << 7) << STATUS_ADC_BUSY_OFFSET, 0, true);
  _iAwgBusy = mir.registerStatusItem("AWG_BUSY"   , Core::HwStatus::Busy, STATUS, STATUS_AWG_CTL_BUSY, 0, true);
  _iChCtlBusy = mir.registerStatusItem("CH_CTL_BUSY", Core::HwStatus::Busy, STATUS, STATUS_CH_CTL_BUSY , 0, true);
  _iRailDacBusy = mir.registerStatusItem("RAIL_DAC_BUSY", Core::HwStatus::Busy, STATUS, STATUS_RAIL_DAC_BUSY, 0 , true);
  _iChanMasterErr = mir.registerStatusItem("CHANMSTR_ERR", Core::HwStatus::Error, STATUS, STATUS_CHANMSTR_ERR, 0, true);
  _iLbPresent = mir.registerStatusItem("LB_PRESENT", Core::HwStatus::Error, BRD_CSR, BRD_CSR_LB_PRESENT, 0, true);
  _iLbPresentErr = mir.registerStatusItem("LB_PRESENT_ERR", Core::HwStatus::Error, BRD_CSR, BRD_CSR_LB_PRESENT_ERR, 0, true);
}

//-----------------------------------------------------------------------------
FPVIModule::~FPVIModule()
{
}

//-----------------------------------------------------------------------------
void FPVIModule::addTestRegisters(RegisterSet &rset) const
{
/* FIFO_SMPL_CNT is a read-only register and fails BusSmash.py
  ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(), ModuleRegRsrcIter::ByModule, getName()));
  rset.insert(RegisterObj(getInstrTypeInfo(), UTL_HWTYPE_FPVI, 0x0000ffff, RegisterObj::DiagOnly,
                          _myBus.getRegisterTable().getReg(DBG_TEST_REG),
                          &_myBus.getRegisterTable().getReg(FIFO_SMPL_CNT), mItr)); // TODO, was BST_CNT
  rset.insert(RegisterObj(getInstrTypeInfo(), UTL_HWTYPE_FPVI, 0x0000ffff, RegisterObj::BasicTest, 
                          _myBus.getRegisterTable().getReg(FIFO_SMPL_CNT), // TODO, was BST_CNT
                          &_myBus.getRegisterTable().getReg(DBG_TEST_REG), mItr));
*/
}

namespace {
  class MeasFifoControl : public BaseHydControlReg {
  public:
    MeasFifoControl(const RegisterObj &rp, const RegisterObj &wp, const RegisterObj &fcsr, const RegisterObj *bcnt) :
      _rdPort(rp), _wrPort(wp), _fifoCsr(fcsr), _burstCnt(bcnt) { }

    unsigned int minAccessSize() const { return 1; } // Lower limit is 1 32bit word.
    unsigned int maxMemSize()    const { return 0x07ff; } // 4k-16bit words (2k- 32bit words);
    bool needsControlledWr(bool) const { return true; } // Needs controlled write.
    bool needsControlledRd(bool) const { return true; } // Needs controlled read.

    void initForTest(Core::Register &reg, unsigned int, bool wflg) const {
      if (wflg)
        _fifoCsr.dataWrite(reg, 0x10); // Reset Fifo for new WriteBlock. Hard-coded for ch1 in section.
    }
    unsigned int getWordAccessCount(Core::Register&, unsigned int, unsigned int wsize) const { 
      return wsize; 
    }

    void doControlledWr(Core::Register &reg, bool dmaReq, const Cosmos::ConstArrayOfInt &wdat) const { 
      for(int i(0); i < wdat.size(); ++i) {
        unsigned int wval(wdat[i]); // Due to 16bit interface, no possibility for DMA on load.
        _wrPort.dataWrite(reg, wval & 0x0000ffff);
        wval >>= 16;
        _wrPort.dataWrite(reg, wval & 0x0000ffff);
      }
    }
    void doControlledRd(Core::Register &reg, bool dmaReq, Cosmos::ArrayOfInt &rdat) const { 
      if (dmaReq) {
        if (_burstCnt) { // TODO For XSeries, include burst count programming for our board.
          unsigned int wsz((rdat.size()*2));
          reg.write(_burstCnt->getAddr(), (wsz & 0x0000ffff)); // Lower
        }
        reg.dmaRead(_rdPort.getAddr(), rdat); // Trigger memory read operation        
      }
      else
        for(int i(0); i < rdat.size(); ++i) {
          unsigned int rval(_rdPort.dataRead(reg) & 0x0000ffff);
          rval |= (_rdPort.dataRead(reg) & 0x0000ffff) << 16;
          rdat[i] = rval;
        }
    }

  private:
    const RegisterObj _rdPort;
    const RegisterObj _wrPort;
    const RegisterObj _fifoCsr;
    const RegisterObj *_burstCnt; // Used on Xseries tester.  Built into interface for DMDx.

    ~MeasFifoControl() { } // Only deletable by destroy method.

    // Disallow copies of any kind.
    MeasFifoControl(const MeasFifoControl&) = delete;
    MeasFifoControl &operator=(const MeasFifoControl&) = delete;
  };
}

void FPVIModule::addTestHydrants(HydrantSet &hset) const
{
  ModuleRegRsrcIter *mItr(new ModuleRegRsrcIter(getInstrTypeInfo(),ModuleRegRsrcIter::ByModule,getName()));

  RegisterObj *bcnt1(0);
  RegisterObj rport1(getInstrTypeInfo(), UTL_HWTYPE_FPVI, 0xffffffff, RegisterObj::BasicTest, 
                     _myBus.getRegisterTable().getReg(FIFO_RD_DATA), 0, mItr);
  RegisterObj wport1(getInstrTypeInfo(), UTL_HWTYPE_FPVI, 0xffffffff, RegisterObj::BasicTest, 
                     _myBus.getRegisterTable().getReg(DBG_CH_FIFO), 0, mItr);
  RegisterObj fcsrL (getInstrTypeInfo(), UTL_HWTYPE_FPVI, 0xffffffff, RegisterObj::BasicTest, 
                     _myBus.getRegisterTable().getReg(CH_CSR), 0, mItr);
  hset.insert(TestHydrant("C1_MFIFO", rport1, new MeasFifoControl(rport1, wport1, fcsrL, bcnt1)));

  Phoenix::TestSupport::SegBusRegRsrcIter *segItr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1,2,3)); // segIds 1/2/3 push_back on each rsrc
  RegisterObj awgRamDat(getInstrTypeInfo(), UTL_HWTYPE_FPVI, AWG_RAMDAT_VAL, RegisterObj::BasicTest, 
                        _myBus.getRegisterTable().getReg(AWG_RAMDAT), 0, segItr);
  RegisterObj awgRamPtr(getInstrTypeInfo(), UTL_HWTYPE_FPVI, AWG_RAMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest, 
                        _myBus.getRegisterTable().getReg(AWG_RAMDAT_P), 0, segItr);
  HydControlReg awgRamHyd(new BasicMemAddrReg(awgRamPtr, AWG_RAMDAT_P_ADR));
  hset.insert(TestHydrant("FPVI_AWG_RAMDAT", awgRamDat, awgRamHyd));
}

//-----------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
// TODO: read/write tests should be implemented if/when dynamic loading is used
bool FPVIModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Instanciated) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    unsigned int sav1 = reg.read(DBG_TEST_REG);
    reg.write(DBG_TEST_REG, 0x1936);
    unsigned int hwr1 = reg.read(FPGA_REV); // QFVI_BDID is no more use in FPVI. Use FPGA_REV as work atound
    unsigned int dbg1 = reg.read(DBG_TEST_REG);
    reg.write(DBG_TEST_REG, 0xa2cf);
    unsigned int hwr2 = reg.read(FPGA_REV);
    unsigned int dbg2 = reg.read(DBG_TEST_REG);
    reg.write(DBG_TEST_REG, sav1);
    alive = ((hwr1 == hwr2) &&
             ((dbg1 & 0xffff) == 0x1936) &&
             ((dbg2 & 0xffff) == 0xa2cf));

    alive |= reg.isSimMode();  // Simulator not functional currently.
    if (!alive && (str != 0))
      *str<<std::hex<<"BI("
          <<sav1<<","
          <<hwr1<<","<<dbg1<<","
          <<hwr2<<","<<dbg2<<") "<<std::dec;
  }
  if (str) *str << getStateString(alive);
  return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs and CPLDs
void FPVIModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do not redo other than first time.

  // In case seg1 (BI) is unresponsive (deadbad1), reset seg1 bus helps to reload BI FW
  Core::Register &reg(hwc.getRegister());
  static_cast<Phoenix::CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);

  std::ostringstream stm;
  if (isAlive(hwc, &stm)) {
    reg.setRegisterBus(_myBus);
    // QFVI_BDEEPROM is no more use in FPVI
    unsigned int revMask(FPGA_REV_MAJOR | FPGA_REV_MINOR | FPGA_REV_REV);

    unsigned int designRev(reg.read(FPGA_REV));
    unsigned int pureRev(designRev & revMask);
    setFpgaDesignRev(_BI_Fpga, designRev, pureRev);

    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking

    Core::Resource allRsrc(_myBus.getRsrcId());
    Core::RsrcItemIter rItr(allRsrc);

    for (int i = 0; !rItr.atEnd() && i < 8 ; ++rItr, ++i) { // TODO: filter 1 source item per channel ((A/B/C/D)*(HF/LF))
      reg.setResource(*rItr);
      //std::cout << "***DBG***: *rItr=" << *rItr << std::endl;
      //std::cout << "***DBG***: rItr.getInstrRelativeId()=" << rItr.getInstrRelativeId() << std::endl;
      reg.setResource(*rItr);
      reg.read(CH_REV);
      unsigned int designRev = (reg.read(CH_REV)) & 0xFF;

      switch (i) {
      case 0: setFpgaDesignRev(_cpld1, designRev, designRev);
        break;
      case 1: setFpgaDesignRev(_cpld2, designRev, designRev);
        break;
      case 2: setFpgaDesignRev(_cpld3, designRev, designRev);
        break;
      case 3: setFpgaDesignRev(_cpld4, designRev, designRev);
        break;
      case 4: setFpgaDesignRev(_cpld5, designRev, designRev);
        break;
      case 5: setFpgaDesignRev(_cpld6, designRev, designRev);
        break;
      case 6: setFpgaDesignRev(_cpld7, designRev, designRev);
        break;
      case 7: setFpgaDesignRev(_cpld8, designRev, designRev);
        break;
      default:
        break;
      }
    }
  }
  else if (_state != NeedsFpga) { // Let NeedsFpga state remain if already set.
    std::cout <<"FPVIModule::configFinalize(): ConfigError: " << stm.str() << std::endl;
    _state = ConfigError;
  }
}

//-----------------------------------------------------------------------
// Initalize the FPVI (may occur multiple times after power-on: ultmon, cmiService, utlrt).
// void UTL_DRIVER_MANAGER::ExchangeInventory()
//  bootTP()
// Step8: Reset the system
//   lcap->setS("Config.Reset", "SystemInitialize")
//    FPVIInstrument::initialize()
//     Instrument::initSerial()
//      FPVIInstrument::selfInit()
//      CPInxModule::selfInit()
//      FPVIModule::selfInit()
//      FPVISmartMatrix::selfInit()
//      FPVIInstrument::selfFinalInit()
void FPVIModule::selfInit(Core::HWContext &hwc)
{
  // reusing legacy testscape QFVI/FPVIx cal objects: no cal object to set here
  selfReset(hwc);
}

namespace {
  unsigned constexpr CH_THR_CTRL_DAC_POWER_UP_USDELAY(12); // 12us on FPVIx
  unsigned constexpr CH_THR_CTRL_DAC_SETTLE_USDELAY(11); // 11us on FPVIx 
  unsigned constexpr CH_THR_CTRL_DAC_SEND_USDELAY(2); // 1.6us on FPVIx
  unsigned constexpr SW_RST_USDELAY(4); // 4us delay of reset on FPVI
}

//-----------------------------------------------------------------------
// Reset from any condition.
// Called at program load time and unload time or if user hits reset button.
//    FPVIInstrument::fullReset()
//     Instrument::resetSerial()
//      CPInxModule::selfReset()
//      FPVIModule::selfReset()
//      FPVIInstrument::selfReset()
void FPVIModule::selfReset(Core::HWContext &hwc)
{
  // reset all registers by BRD_CSR_SW_RST and update the software default value(non-zero value) afterwards.
  // must stall status poller which is polling BI registers.
  Core::Register &reg(hwc.getRegister());
  reg.setResource(hwc.getResource());
  reg.write(SEG1::CPIN::SBUS_CTL, SEG1::CPIN::SBUS_CTL_ST_STP | SEG1::CPIN::SBUS_CTL_ST_STP_WE); // stall status poller
  reg.read(SEG1::CPIN::SBUS_CTL);	// clear the pipe
  reg.write(BRD_CSR, BRD_CSR_SW_RST); // reset BI FPGA and CPLD FPGA.
  Cosmos::MicroSecDelay::wait(SW_RST_USDELAY); // can't wait with waitForTag since BI is not available while resetting
  reg.write(SEG1::CPIN::SBUS_CTL, SEG1::CPIN::SBUS_CTL_ST_STP_WE); // unstall the status poller

  constexpr unsigned CH_GDAC_G_DATA_DEF(0x8000);
  reg.write(CH_GDAC, CH_GDAC_G_DATA & (CH_GDAC_G_DATA_DEF << CH_GDAC_G_DATA_OFFSET));

  // reset transient
  // set AD5752 output range reg to +/-5V for DAC A&B (only need this call once)
  reg.write(CH_TDAC_DATA, 0x3); // +/-5V
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | (CH_THR_CTRL_DAC_REG & (1 << CH_THR_CTRL_DAC_REG_OFFSET)) | // output range reg
                         CH_THR_CTRL_DAC_ADR_WE | (CH_THR_CTRL_DAC_ADR & (4 << CH_THR_CTRL_DAC_ADR_OFFSET))); // both DAC A&B
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  // disable TSD, enable current limit clamp (20mA), CLR for uni/bipolar output value to 0V, enable SDO output for DAC A&B (only need this call once)
  reg.write(CH_TDAC_DATA, 0x4); // dis TSD, ena 20mA CI, CLR for uni/bipolar output to 0V, ena SDO
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | (CH_THR_CTRL_DAC_REG & (3 << CH_THR_CTRL_DAC_REG_OFFSET)) | // control reg
                         CH_THR_CTRL_DAC_ADR_WE | (CH_THR_CTRL_DAC_ADR & (1 << CH_THR_CTRL_DAC_ADR_OFFSET))); // ctrl reg option1 for both DAC A&B (see AD5752 datasheet)
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  // disable high limit DAC code
  reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA & (0x7FFF << CH_TDAC_DATA_TH_DATA_OFFSET)); // code to dis high limit DAC
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | CH_THR_CTRL_DAC_ADR_WE); // DAC A
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  // disable low limit DAC code
  reg.write(CH_TDAC_DATA, CH_TDAC_DATA_TH_DATA & (0x8000 << CH_TDAC_DATA_TH_DATA_OFFSET)); // code to dis low limit DAC
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE |
                         CH_THR_CTRL_DAC_ADR_WE | (CH_THR_CTRL_DAC_ADR & (2 << CH_THR_CTRL_DAC_ADR_OFFSET))); // DAC B
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SEND_USDELAY));
  // set AD5752 power control reg to power-up DAC A&B (only need this call once)
  reg.write(CH_TDAC_DATA, 0x5); // power-up DAC A&B
  reg.write(CH_THR_CTRL, CH_THR_CTRL_DAC_REG_WE | (CH_THR_CTRL_DAC_REG & (2 << CH_THR_CTRL_DAC_REG_OFFSET)) | // power control reg
                         CH_THR_CTRL_DAC_ADR_WE); // N/A
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_POWER_UP_USDELAY)); // powerup delay
  // update outputs for A&B DACs & init to GND
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LDAC | // load/update output DAC A&B
                         CH_THR_CTRL_MUX_WE | (CH_THR_CTRL_MUX & (CH_THR_CTRL_MUX_RESET << CH_THR_CTRL_MUX_OFFSET))); // input mux to GND
  reg.waitForTag(reg.getTag(CH_THR_CTRL_DAC_SETTLE_USDELAY)); // update delay
  reg.write(CH_THR_CTRL, CH_THR_CTRL_LTCH_H | CH_THR_CTRL_LTCH_L); // reset Transient Detect alarms after all DACs are loaded

  constexpr unsigned RLY_LFC_OPEN(0);
  reg.write(RLY, RLY_LFC_WE | (RLY_LFC & (RLY_LFC_OPEN << RLY_LFC_OFFSET))); // open the LFC relay

  Core::HwStatus::TagPtr waitTag(reg.getTag(0));
  waitTag->append(Core::HwStatus::Event(_iRailDacBusy, Core::HwStatus::IsClear), 0);
  reg.waitForTag(waitTag); // Need to wait until rail DAC busy is cleared.

  if (hwc.isSimMode()) {
    reg.write(RLY, RLY_LFC_WE | (RLY_LFC & (RLY_LFC_OPEN << RLY_LFC_OFFSET))
                 | RLY_GC_WE  | (RLY_GC  & (RLY_GC_RESET << RLY_GC_OFFSET))
                 | RLY_LLS_WE | (RLY_LLS & (RLY_LLS_RESET << RLY_LLS_OFFSET)));
    reg.write(RLY_LFC_DELAY, RLY_LFC_DELAY_VAL & (RLY_LFC_DELAY_VAL_RESET << RLY_LFC_DELAY_VAL_OFFSET));
    reg.write(CH_CSR2, CH_CSR2_PULSE_MODE_WE | (CH_CSR2_PULSE_MODE & (CH_CSR2_PULSE_MODE_RESET << CH_CSR2_PULSE_MODE_OFFSET))
                     | CH_CSR2_HS_RLY_WE | (CH_CSR2_HS_RLY & (CH_CSR2_HS_RLY_RESET << CH_CSR2_HS_RLY_OFFSET)));
    reg.write(CH_GATE_OFF, CH_GATE_OFF_G_OFF_IR_WE | (CH_GATE_OFF_G_OFF_IR & (CH_GATE_OFF_G_OFF_IR_RESET << CH_GATE_OFF_G_OFF_IR_OFFSET)));
    reg.write(AWG_END, AWG_END_VAL & (AWG_END_VAL_RESET << AWG_END_VAL_OFFSET));
  }
}

//-----------------------------------------------------------------------
bool FPVIModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  if (_iAdcBusy->isClear() &&
      _iAwgBusy->isClear() &&
      _iChCtlBusy->isClear() &&
      _iRailDacBusy->isClear() &&
      _iChanMasterErr->isClear())
    return false;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  std::ostringstream detail;
  detail << "FPVE2ERR: ";
  if (_iAdcBusyCh1->isSet()) detail << " ADC_BUSY_CH1";
  if (_iAdcBusyCh2->isSet()) detail << " ADC_BUSY_CH2";
  if (_iAdcBusyCh3->isSet()) detail << " ADC_BUSY_CH3";
  if (_iAdcBusyCh4->isSet()) detail << " ADC_BUSY_CH4";
  if (_iAdcBusyCh5->isSet()) detail << " ADC_BUSY_CH5";
  if (_iAdcBusyCh6->isSet()) detail << " ADC_BUSY_CH6";
  if (_iAdcBusyCh7->isSet()) detail << " ADC_BUSY_CH7";
  if (_iAdcBusyCh8->isSet()) detail << " ADC_BUSY_CH8";
  if (_iAwgBusy->isSet()) detail << " AWG_CTL_BUSY";
  if (_iChCtlBusy->isSet()) detail << " CH_CTL_BUSY";
  if (_iRailDacBusy->isSet()) detail << " RAIL_DAC_BUSY";
  if (_iChanMasterErr->isSet()) detail << " CHANMSTR_ERR";

  estat.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}

//-----------------------------------------------------------------------------
void FPVIModule::constructJtagChain(Core::JTagPort &chain)
{
  const Core::JTagDevice::DevControl &dCtl(Core::JTagDevice::getControl("MAX2"));
  _cpld3.setJTagDevice(*new Core::JTagDevice(chain, _cpld3.getName(), 1, dCtl));
  _cpld7.setJTagDevice(*new Core::JTagDevice(chain, _cpld7.getName(), 2, dCtl));
  _cpld4.setJTagDevice(*new Core::JTagDevice(chain, _cpld4.getName(), 3, dCtl));
  _cpld8.setJTagDevice(*new Core::JTagDevice(chain, _cpld8.getName(), 4, dCtl));
  _cpld2.setJTagDevice(*new Core::JTagDevice(chain, _cpld2.getName(), 5, dCtl));
  _cpld6.setJTagDevice(*new Core::JTagDevice(chain, _cpld6.getName(), 6, dCtl));
  _cpld5.setJTagDevice(*new Core::JTagDevice(chain, _cpld5.getName(), 7, dCtl));
  _cpld1.setJTagDevice(*new Core::JTagDevice(chain, _cpld1.getName(), 8, dCtl));
  chain.master().setPortIndependentMaxSpeed(chain, 5); // Limit chain to 5MHz without impacting full instrument.
}
