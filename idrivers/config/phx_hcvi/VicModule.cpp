/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "VicModule.h" // assure can compile standalone
#include "HCVIGlobals.h"
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "instrument_generic/jtag/JTagMaster.h"
#include "instrument_generic/testsupport/TestHydrant.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace LTXC::Core::TestSupport;
using namespace LTXC::PHX_HCVI;
using namespace LTXC::PHX_HCVI::SEG1;

namespace {
  // Resource layout:
  Cosmos::BitMask const HW_SEG_RSRCS("0-3"); // 2 channels, Ports A,B HWMapped (1A, 1B, 2A, 2B)

  class HCVI_RsrcWriter : public Phoenix::CpiRegBus::SegBusRsrcWriter {
  public:
    static HCVI_RsrcWriter &get() {
      static HCVI_RsrcWriter *self(new HCVI_RsrcWriter); // Compiler assures 1time thread-safe instantiation.
      return *self;
    }

    HCVI_RsrcWriter           (const HCVI_RsrcWriter&) = delete; // No copies / assignment allowed.
    HCVI_RsrcWriter &operator=(const HCVI_RsrcWriter&) = delete;

    HCVI_RsrcWriter() {}
    ~HCVI_RsrcWriter() {}

    // Due to cpin.initBus doesn't provide segMskHw, so now bmask is the segMskSw
    // The purpose to override setupBusInfo is to provide correct hmask for setHwMask in SegBusRsrcWriter::setupBusInfo
    // But for setBaseMask API which is called in SegBusRsrcWriter::setupBusInfo, it should use segMskHw
    // Hence overwrite setBaseMask as segMskSw after executing SegBusRsrcWriter::setupBusInfo(rbus, hwMask)
    // TODO: if setBaseMask is modified as a virtual function, then just need to override setBaseMask directly, no need to override setupBusInfo
    void setupBusInfo(Phoenix::CpiRegBus &rbus, Cosmos::BitMask const &bmask) override
    {
      Cosmos::BitMask hwMask(HW_SEG_RSRCS);
      hwMask.shift(bmask.first());
      // Setup needs the true Segment HW size to create the PCIe resource modifier added to the mem-mapped register address.
      SegBusRsrcWriter::setupBusInfo(rbus, hwMask);

      setBaseMask(rbus, bmask); // overwrite the _baseMsk with all channel software resources
    }

    // Our worker method.  Need to group A,B,AB resources to the HCVI-FPGA-SegBus resource value 0,1 or both.
    void setResource(const Core::Resource &rsrc, Core::Register &reg, Phoenix::CpiRegBus &rbus) override
    {
      // Something selected to get here. IE. Nulls are handled at parent rbus.
      // TbRelId     SEG1      TbRelId     SEG2
      //     0       VI_1_A        8       VI_3_A 
      //     1       VI_1_B        9       VI_3_B 
      //     4       VI_1_AB      12       VI_3_AB
      //     2       VI_2_A       10       VI_4_A 
      //     3       VI_2_B       11       VI_4_B 
      //     5       VI_2_AB      13       VI_4_AB
      //   6, 7      unused     14,15      unused
      Cosmos::BitMask tmpRsrc(SW_SEG_RSRCS); // mask to our resources
      tmpRsrc.shift(rbus.getBaseRsrc());
      rsrc.andToMask(tmpRsrc, false); // first access without siteMask

      auto handleMultiRsrc = [this, &tmpRsrc, &rbus, &reg]() {
        /* While implementing HHS/HLS port, the following code should be changed as 
            const unsigned int SegMask1AB(0x1000);
            const unsigned int SegMask2AB(0x2000);
            if ((mask & SegMask1AB) == SegMask1AB) mask |= 0b0011; // 1AB = 1A | 1B
            if ((mask & SegMask2AB) == SegMask2AB) mask |= 0b1100; // 2AB = 2A | 2B
            mask |= (mask >> 4) & 0xF; // HHS-port rsrcs.
            mask |= (mask >> 8) & 0xF; // HLS-port rsrcs.
            mask &= 0xF; // only A-port, B-port hw rsrcs.
        */
        unsigned int mask(tmpRsrc.extract(rbus.getBaseRsrc()));
        // AB-port rsrcs.
        const unsigned int SegMask1AB(0x010);
        const unsigned int SegMask2AB(0x020);
        if ((mask & SegMask1AB) == SegMask1AB) mask |= 0b0011; // 1AB = 1A | 1B
        if ((mask & SegMask2AB) == SegMask2AB) mask |= 0b1100; // 2AB = 2A | 2B
        mask &= 0xF; // only A-port, B-port hw rsrcs.
        if (mask == 0xF) // Check if all 4 resources are selected on segment
          setAllRsrcCode(rbus, reg); // All rsrcs - hardwired selection.
        else {
          using namespace LTXC::PHX_HCVI::SEG1::CPIN;
          // Reset pointer and clear RsrcMask.
          reg.setRsrcCode(0);
          reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE); // Reset pointer and clear RsrcMask.
          reg.write(RSRC_MSK, mask);  //  Write new mask.
          setGrpRsrcCode(rbus, reg);
        }
      };

      if (!tmpRsrc.isSingle()) {
        tmpRsrc &= rsrc.getSiteRsrcs(); // Not single, mask to site resources.
      }
      if (tmpRsrc.isSingle()) { // Directly use individual resource, siteless or sited.
        int rval((tmpRsrc.first() - rbus.getBaseRsrc()));
        if (rval & 0x4)
          handleMultiRsrc();
        else
          shiftRsrcCode(rbus, reg, rval);
      }
      else if (!tmpRsrc.any())
        setNoopRsrcCode(rbus, reg); // Nothing selected, use noop resource.
      else
        handleMultiRsrc();
    }

    // For Broadcast, RSRC_MSK must always be used to setup the Broadcast RsrcMem.
    void setForBroadcast(const Cosmos::BitMask &bcstMask, Core::Register &reg, Phoenix::CpiRegBus &rbus) override
    {
      Cosmos::BitMask tmpRsrc(SW_SEG_RSRCS);
      tmpRsrc &= bcstMask;

      unsigned int mask(tmpRsrc.extract(rbus.getBaseRsrc()));
      // AB-port rsrcs.
      const unsigned int SegMask1AB(0x010);
      const unsigned int SegMask2AB(0x020);
      if ((mask & SegMask1AB) == SegMask1AB) mask |= 0b0011; // 1AB = 1A | 1B
      if ((mask & SegMask2AB) == SegMask2AB) mask |= 0b1100; // 2AB = 2A | 2B
      mask &= 0xF; // only A-port, B-port hw rsrcs.

      using namespace LTXC::PHX_HCVI::SEG1::CPIN;
      // Reset pointer and clear RsrcMask.
      reg.setRsrcCode(0);
      reg.write(RSRC_MSK_P, RSRC_MSK_P_CLR | RSRC_MSK_P_ADR_WE); // Reset pointer and clear RsrcMask.
      reg.write(RSRC_MSK, mask);  //  Write new mask.
    }
  };
}

//-----------------------------------------------------------------------------
VicModule::VicModule(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jportVic, Core::JTagPort *jportFcPtr, Core::JTagFpga *fpga) :
  InstrumentModule(iInfo, "VIC" + rBus.getName(false)),
  myBus(rBus),
  serialBusMutex(""), // Name is useless, the object itself is what is needed
  i2c((fpga) ? new Phoenix::CpiI2c(serialBusMutex, 0, "VicI2c"+ myBus.getName(false), myBus, SEG1::HCVI::I2C_CSR - SEG1::CPIN::I2C_CSR) : nullptr),
  vicFpga(fpga),
  fcFpga1((jportFcPtr) ? new Core::CpldFpga(iInfo, "FC", rBus.getName(false) + "FC1") : nullptr),
  fcFpga2((jportFcPtr) ? new Core::CpldFpga(iInfo, "FC", rBus.getName(false) + "FC2") : nullptr)
{
  using namespace LTXC::PHX_HCVI::SEG1::HCVI;

  if (vicFpga) {
    // The FPGA's will get loaded in the order that they get registered
    registerFpga(*vicFpga);

    // Construct the VIC JTag chain.
    // This jtag device handle is used to program the FPGA.
    // HCVI uses 1 XC7A200T and 4 MAX10 fpgas, HCVI_EMUL uses 2 KU5P fpgas.
    vicFpga->setJTagDevice(*new Core::JTagDevice(jportVic, vicFpga->getName(), 1, (jportFcPtr) ? Core::JTagDevice::getControl("XC7A200T") : Core::JTagDevice::getControl("XCKUxP")));
  }

  if (jportFcPtr) {
    // The FPGA's will get loaded in the order that they get registered
    registerFpga(*fcFpga1);
    registerFpga(*fcFpga2);

    // Construct the FC JTag chain.
    // This jtag device handle is used to program the FPGA.
    int chainIdx(vicFpga ? 0 : 2);
    fcFpga1->setJTagDevice(*new Core::JTagDevice(*jportFcPtr, fcFpga1->getName(), ++chainIdx, Core::JTagDevice::getControl("MAX10")));
    fcFpga2->setJTagDevice(*new Core::JTagDevice(*jportFcPtr, fcFpga2->getName(), ++chainIdx, Core::JTagDevice::getControl("MAX10")));
  }

  Phoenix::CpiRegBus& mir(static_cast<Phoenix::CpiRegBus&>(myBus.wrappedBus()));
  // Assign our resource writer to group our inputs to the real FPGA resource.
  HCVI_RsrcWriter::get().setWriter(mir);

  // Create status poller items.
  _iCaptureBsy = mir.registerStatusItem("CAPTURE_BSY",            Core::HwStatus::Busy,  STATUS, STATUS_CAPTURE_BSY, 0, true);
  _iCaptureBsyCh1 = mir.registerStatusItem("CAPTURE_BSY_CH1",     Core::HwStatus::Busy,  STATUS, (1 << 0) << STATUS_CAPTURE_BSY_OFFSET, 0, true);
  _iCaptureBsyCh2 = mir.registerStatusItem("CAPTURE_BSY_CH2",     Core::HwStatus::Busy,  STATUS, (1 << 1) << STATUS_CAPTURE_BSY_OFFSET, 0, true);
  _iAwgTrErr = mir.registerStatusItem("AWG_TR_ERR",         Core::HwStatus::Error, STATUS, STATUS_AWG_TR_ERR, 0, true);
  _iAwgBusy = mir.registerStatusItem("AWG_BUSY",            Core::HwStatus::Busy,  STATUS, STATUS_AWG_CTL_BUSY, 0, true);
  _iRailDacBusy = mir.registerStatusItem("RAIL_DAC_BUSY",   Core::HwStatus::Busy,  STATUS, STATUS_RAIL_DAC_BUSY, 0 , true);
  _iSysBusy = mir.registerStatusItem("SYS_BUSY",            Core::HwStatus::Error, STATUS, STATUS_SYS_BUSY, 0, true);
  _iLbPresent = mir.registerStatusItem("LB_PRESENT",        Core::HwStatus::Error, BRD_CSR, BRD_CSR_LB_PRESENT, 0, true);
  _iLbPresentErr = mir.registerStatusItem("LB_PRESENT_ERR", Core::HwStatus::Error, BRD_CSR, BRD_CSR_LB_PRESENT_ERR, 0, true);
  }

//-----------------------------------------------------------------------------
VicModule::~VicModule()
{
}

//-----------------------------------------------------------------------
void VicModule::finalizeConstruction()
{
  if (i2c)
    getInstrInfo().getInstr().getBus().registerI2cBus(*i2c);
}

//-----------------------------------------------------------------------------
void VicModule::addTestRegisters(RegisterSet &rset) const
{
}

void VicModule::addTestHydrants(HydrantSet &hset) const
{
  using namespace LTXC::PHX_HCVI::SEG1::HCVI;
  Phoenix::TestSupport::SegBusRegRsrcIter *segItr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1,2)); // segIds 1/2 push_back on each rsrc
  RegisterObj awgRamDat(getInstrTypeInfo(), UTL_HWTYPE_HCVI, AWG_RAMDAT_VAL, RegisterObj::BasicTest, 
                        myBus.getRegisterTable().getReg(AWG_RAMDAT), 0, segItr);
  RegisterObj awgRamPtr(getInstrTypeInfo(), UTL_HWTYPE_HCVI, AWG_RAMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest, 
                        myBus.getRegisterTable().getReg(AWG_RAMDAT_P), 0, segItr);
  HydControlReg awgRamHyd(new BasicMemAddrReg(awgRamPtr, AWG_RAMDAT_P_ADR));
  hset.insert(TestHydrant("HCVI_AWG_RAMDAT", awgRamDat, awgRamHyd));
}

//-----------------------------------------------------------------------
// Confirms communication to all kPGAs which are dynamically loaded during system startup.
bool VicModule::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  // TODO: GX1 and VI100 use if (_state >= Configured), which one is correct?
  if (_state >= Instanciated) {
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(myBus);
    unsigned int sav1 = reg.read(HCVI::DBG_TEST_REG);
    reg.write(HCVI::DBG_TEST_REG, 0x1936);
    unsigned int hwr1 = reg.read(CPIN::FPGA_REV);
    unsigned int dbg1 = reg.read(HCVI::DBG_TEST_REG);
    reg.write(HCVI::DBG_TEST_REG, 0xa2cf);
    unsigned int hwr2 = reg.read(CPIN::FPGA_REV);
    unsigned int dbg2 = reg.read(HCVI::DBG_TEST_REG);
    reg.write(HCVI::DBG_TEST_REG, sav1);
    alive = ((hwr1 == hwr2) &&
             ((dbg1 & 0xffff) == 0x1936) &&
             ((dbg2 & 0xffff) == 0xa2cf));

    alive |= reg.isSimMode();  // Simulator not functional currently.
    if (!alive && (str != 0))
      *str<<std::hex<<"VIC("
          <<sav1<<","
          <<hwr1<<","<<dbg1<<","
          <<hwr2<<","<<dbg2<<") "<<std::dec;
  }
  if (str) *str << getStateString(alive);
  return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
// Also sets the FPGA revisions for all FPGAs
void VicModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  if (_state != Configured) return; // Do not redo other than first time.

  // In case the segments (VI) is unresponsive (deadbad1), reset segments bus helps to reload VIC FW
  Core::Register &reg(hwc.getRegister());
  static_cast<Phoenix::CpiRegBus &>(myBus.wrappedBus()).resetExternalInterface(reg);

  std::ostringstream stm;
  if (isAlive(hwc, &stm)) {
    if (vicFpga) {
      reg.setRegisterBus(myBus);
      unsigned int revMask(CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR | CPIN::FPGA_REV_REV);
      unsigned int designRev(reg.read(CPIN::FPGA_REV));
      unsigned int pureRev(designRev & revMask);
      setFpgaDesignRev(*vicFpga, designRev, pureRev);
    }

    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking

    Core::Resource allRsrc(myBus.getRsrcId());
    Core::RsrcItemIter rItr(allRsrc);

    if (fcFpga1) {
      Core::FpgaList fpgas = {fcFpga1.get(), fcFpga2.get()};
      for (auto &fcfpga : fpgas) {
        reg.setResource(*rItr); // Port A
        unsigned int designRev = (reg.read(HCVI::CH_REV)) & HCVI::CH_REV_REV;
        setFpgaDesignRev(*fcfpga, designRev, designRev);
        ++rItr; // Skip Port B
        ++rItr; // Next Channel
      }
    }
  }
  else if (_state != NeedsFpga) { // Let NeedsFpga state remain if already set.
    std::cout <<"VicModule::configFinalize(): ConfigError: " << stm.str() << std::endl;
    _state = ConfigError;
  }
}

//-----------------------------------------------------------------------
// Initalize the HCVI (may occur multiple times after power-on: ultmon, cmiService, utlrt).
// void UTL_DRIVER_MANAGER::ExchangeInventory()
//  bootTP()
// Step8: Reset the system
//   lcap->setS("Config.Reset", "SystemInitialize")
//    HCVIInstrument::initialize()
//     Instrument::initSerial()
//      HCVIInstrument::selfInit()
//      CPInModule::selfInit()
//      VicModule::selfInit()
//      HCVISmartMatrix::selfInit()
//      HCVIInstrument::selfFinalInit()
void VicModule::selfInit(Core::HWContext &hwc)
{
  selfReset(hwc);
}

//-----------------------------------------------------------------------
// Reset from any condition.
// Called at program load time and unload time or if user hits reset button.
//    HCVIInstrument::fullReset()
//     Instrument::resetSerial()
//      CPInModule::selfReset()
//      VicModule::selfReset()
//      HCVIInstrument::selfReset()
void VicModule::selfReset(Core::HWContext &hwc)
{
  // reset all registers and update the software default value(non-zero value) by calling cpin.issueLocalReset(hwc) in HCVIBase::selfInit
  using namespace LTXC::PHX_HCVI::SEG1::HCVI;
  Core::Register &reg(hwc.getRegister());
  Core::Resource allRsrc(myBus.getRsrcId());
  // The following registers are per resource
  reg.setResource(allRsrc);

  reg.write(BRD_CSR, BRD_CSR_PER_SAMPLE_WE | (BRD_CSR_PER_SAMPLE & (1 << BRD_CSR_PER_SAMPLE_OFFSET)));
#if 1 // TODO: Required to run with the temporary use of FPVI Powerbox. Remove once HCVI Powerbox is available.
  reg.write(BRD_CSR, BRD_CSR_IE_WE | BRD_CSR_IE); // Ignore Errors - load board present error, cable error and PS IRQ error don’t affect relays controlled by the FPGA.
#endif

  if (hwc.isSimMode()) {
    reg.write(RLY, RLY_HHS_WE | (RLY_HHS & (RLY_HHS_RESET << RLY_HHS_OFFSET))
                  | RLY_LHS_WE | (RLY_LHS & (RLY_LHS_RESET << RLY_LHS_OFFSET))
                  | RLY_HFC_WE | (RLY_HFC & (RLY_HFC_RESET << RLY_HFC_OFFSET))
                  | RLY_LFC_WE | (RLY_LFC & (RLY_LFC_RESET << RLY_LFC_OFFSET))
                  | RLY_GC_WE  | (RLY_GC  & (RLY_GC_RESET  << RLY_GC_OFFSET ))
                  | RLY_RHS1_WE| (RLY_RHS1& (RLY_RHS1_RESET<< RLY_RHS1_OFFSET))
                  | RLY_RLS1_WE| (RLY_RLS1& (RLY_RLS1_RESET<< RLY_RLS1_OFFSET))
                  | RLY_FH1_WE | (RLY_FH1 & (RLY_FH1_RESET << RLY_FH1_OFFSET))
                  | RLY_FL1_WE | (RLY_FL1 & (RLY_FL1_RESET << RLY_FL1_OFFSET)));
    reg.write(RLY_LFC_DELAY, RLY_LFC_DELAY_VAL & (RLY_LFC_DELAY_VAL_RESET << RLY_LFC_DELAY_VAL_OFFSET));
    reg.write(CH_CSR2, CH_CSR2_PULSE_MODE_WE | (CH_CSR2_PULSE_MODE & (CH_CSR2_PULSE_MODE_RESET << CH_CSR2_PULSE_MODE_OFFSET))
                      | CH_CSR2_LLS_WE        | (CH_CSR2_LLS & (CH_CSR2_LLS_RESET << CH_CSR2_LLS_OFFSET))
                      | CH_CSR2_HS_RLY_WE     | (CH_CSR2_HS_RLY & (CH_CSR2_HS_RLY_RESET << CH_CSR2_HS_RLY_OFFSET)));
    reg.write(AWG_END, AWG_END_VAL & (AWG_END_VAL_RESET << AWG_END_VAL_OFFSET));
  }
}

//-----------------------------------------------------------------------
bool VicModule::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  if (_iCaptureBsy->isClear() &&
      _iAwgTrErr->isClear() &&
      _iAwgBusy->isClear() &&
      _iRailDacBusy->isClear() &&
      _iSysBusy->isClear())
    return false;

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  std::ostringstream detail;
  detail << "HCVIErr: ";
  if (_iCaptureBsyCh1->isSet())    detail << " CAPTURE_BSY_CH1";
  if (_iCaptureBsyCh2->isSet())    detail << " CAPTURE_BSY_CH2";
  if (_iAwgTrErr->isSet())      detail << " AWG_TR_ERR";
  if (_iAwgBusy->isSet())       detail << " AWG_BUSY";
  if (_iRailDacBusy->isSet())   detail << " RAIL_DAC_BUSY";
  if (_iSysBusy->isSet())       detail << " SYS_BUSY";

  estat.insertError(getSlotId(), 0x40000010, detail.str());
  return true;
}
