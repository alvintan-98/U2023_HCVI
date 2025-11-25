/*************************************************************************\
* (c) Copyright 2013-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/

#include "GX1BoardSection.h" // 1st include to assure can compile standalone.
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/BusManager.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/ModTestSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "core/testerbus/resource/ResourceMemory.h"
#include "support_lib/gx_config_support/train_support/GX1SpearTraining.h"   // For GX1SpearTraining
#include "support_lib/gx_config_support/config_support/GX1ConfigSupport.h"  // For GX1ConfigSupport::ResetExtPllUnlock()
#include "testerbus/manager/InstanceTable.h"
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1;
using LTXC::Phoenix::CpiRegBus;
using Phoenix::GX1Instr::GX1BrdHwSection;

namespace {
  const Cosmos::ArrayOfInt zeroArr(64); // Default is initialized to 0
  const unsigned int patStartOffset(267); // Characterized delay needed to align start with other instrument types (1.335us)
  bool waitStatus(Core::RegisterBus &regBus, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
    Cosmos::MicroSecDelay lvlDly;
    Core::HwStatus::ItemPtr reset(regBus.getStatusItem(statItem).get());
    Core::HwStatus::TagPtr resetTag = regBus.getTag(10).get();
    resetTag->append(Core::HwStatus::Event(reset, cmplStat), timeout); 
    lvlDly |= resetTag.get();
    lvlDly.wait();
    return reset->isClear();
  }
}

//-----------------------------------------------------------------------------
GX1BrdHwSection::GX1BrdHwSection(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jport) :
  InstrumentModule(iInfo, "STG" + rBus.getName(false)),
  _myFpga(iInfo, "STG"),
  _myBus(rBus)
{
  registerFpga(_myFpga);
  
  // Construct our JTag chain.
  //  This jtag device handle is used to program the FPGA.
  // TODO: Update the FPGA type (XC7K) to match STGPAT
  _myFpga.setJTagDevice(*new Core::JTagDevice(jport, getName(), 1, Core::JTagDevice::getControl("XC7K")));
  using namespace PHX_GX1::SEG1; // Set to our segment Bus.
  CpiRegBus &mir(static_cast<CpiRegBus &>(_myBus.wrappedBus()));
  _iBurstErr = mir.registerStatusItem("BURST_ERR", Core::HwStatus::Error, STG::STATUS,
				      STG::STATUS_PGERR | STG::STATUS_TGERR | STG::STATUS_PSERR | STG::STATUS_SPERR,
				      0, true);

  _iLvlBusy = mir.registerStatusItem("LEVEL_BUSY", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_LVL_BUSY, 0, true);

  _iCapDone = mir.registerStatusItem("CAPTURE_DONE", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_CAP_DONE, 0, true);

  _iCpuFlag = mir.registerStatusItem("CPU_FLAG", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_CFLG, 0, true);

  _iPatFlag3 = mir.registerStatusItem("PAT_FLAG3", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_F3, 0, true);

  _iPatFlag2 = mir.registerStatusItem("PAT_FLAG2", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_F2, 0, true);

  _iPatFlag1 = mir.registerStatusItem("PAT_FLAG1", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_F1, 0, true);

  _iPatDone = mir.registerStatusItem("PAT_DONE", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_PDONE, 0, true);

  _iPriming = mir.registerStatusItem("PAT_PRIMING", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_INIT_SEQ, 0, true);

  _iKapBusy = mir.registerStatusItem("KEEP_ALIVE", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_KAP, 0, true);

  _iPatBusy = mir.registerStatusItem("PAT_BUSY", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_BUSY, 0, true);

  _iPatRunEn = mir.registerStatusItem("PAT_RUN_EN", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_RUN_EN, 0, true);

  _iAdcBusy = mir.registerStatusItem("ADC_BUSY", Core::HwStatus::Busy, STG::STATUS, STG::STATUS_ADC_BUSY, 0, true);

  _iVldBusy = mir.registerStatusItem("VLD_BUSY", Core::HwStatus::Busy, STG::VLD_CSR, STG::VLD_CSR_BUSY, 0, true);

  _iVldCrc = mir.registerStatusItem("VLD_CRC", Core::HwStatus::Busy, STG::VLD_CSR, STG::VLD_CSR_BAD_CRC32, 0, true);

  _iVldCnt = mir.registerStatusItem("VLD_CNT", Core::HwStatus::Busy, STG::VLD_CSR, STG::VLD_CSR_V_CNT_MISMATCH, 0, true);

  _iVldCache = mir.registerStatusItem("VLD_CACHE", Core::HwStatus::Busy, STG::VLD_CSR, STG::VLD_CSR_CACHE_ERR, 0, true);

  _iVldSm = mir.registerStatusItem("VLD_SM", Core::HwStatus::Busy, STG::VLD_CSR, STG::VLD_CSR_VLD_SM, 0, true);

}

GX1BrdHwSection::~GX1BrdHwSection()
{
}

//-----------------------------------------------------------------------
void GX1BrdHwSection::addTestRegisters(Core::TestSupport::RegisterSet & /*rset*/) const
{
  // CPIn inserts FPGA_DIAG automatically.

}

void GX1BrdHwSection::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
  // CPIn provides Remote SegBus LFSR automatically.
  using namespace Core::TestSupport;
  Core::TestSupport::ModuleRegRsrcIter *sItr(new ModuleRegRsrcIter(getInstrTypeInfo(),
								   ModuleRegRsrcIter::By8,getName())); // 8 SPEARS per segment
  using namespace PHX_GX1::SEG1; // Set to FPGA register space.
  // At a minimum include the Spearlet remote Lfsr hydrant.
  RegisterObj lfsrDat(getInstrTypeInfo(), "PE",
                      PE::LFSR_SEED, RegisterObj::MemoryPort,
                      _myBus.getRegisterTable().getReg(PE::LFSR), 0, sItr);
  RegisterObj lfsrCsr(getInstrTypeInfo(), "PE", 0, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
		      _myBus.getRegisterTable().getReg(PE::GLBL_STAT), 0, sItr);
  HydControlReg lfsrHyd(new Phoenix::TestSupport::ModLfsr16HydCtrlReg(lfsrDat, lfsrCsr, 
								      PE::GLBL_STAT_LFSR_ERR));
  hset.insert(TestHydrant("PE_LFSR", lfsrDat, lfsrHyd));
  TestSupport::SegBusRegRsrcIter *segItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(),1,2,3));

  RegisterObj vmemDat(getInstrTypeInfo(), "STGPAT", STG::VMEM_DAT_DAT,
		      RegisterObj::MemoryPort, 
		      _myBus.getRegisterTable().getReg(STG::VMEM_DAT), 0, segItr);
  RegisterObj vmemPtr(getInstrTypeInfo(), "STGPAT", STG::VMEM_DAT_P_ADR,
		      RegisterObj::AddrPointer+RegisterObj::DoNotTest,
		      _myBus.getRegisterTable().getReg(STG::VMEM_DAT_P), 0, segItr);
  HydControlReg vmemHyd(new BasicMemAddrReg(vmemPtr, STG::VMEM_DAT_P_ADR, 0));
  hset.insert(TestHydrant("STGPAT_VMEM", vmemDat, vmemHyd));

}

// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
//--------------------------------------------------------------------------
bool GX1BrdHwSection::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
  bool alive(false);
  if (_state >= Configured) {
    Core::Register &reg(hwc.getRegister());
    using namespace PHX_GX1::SEG1::CPIN; // Set to Segment1 fpga rev info..
    reg.setRegisterBus(_myBus);
    unsigned int hwr3 = reg.read(PHX_GX1::SEG1::STG::STATUS);
    reg.write(FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
    unsigned int hwr1 = reg.read(FPGA_REV);
    unsigned int dbg1 = reg.read(FPGA_DIAG);
    reg.write(FPGA_DIAG, 0xdb91);
    unsigned int hwr2 = reg.read(FPGA_REV);
    unsigned int dbg2 = reg.read(FPGA_DIAG);
    alive = ((hwr1 == hwr2) &&
	 (hwr3 != 0xdeadbad1) && // Add test for register on core. Workaround for SPR 157312
         ((dbg1 & 0xffff) == 0xa382) &&
         ((dbg2 & 0xffff) == 0xdb91));
#if 0
    // TODO: Decide if the STGPAT and SPEAR are alive
#endif /* 0 */
  }
  if (hwc.isSimMode()) {
    alive = true;
  }
  if (str) *str << getStateString(alive);
  return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void GX1BrdHwSection::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::configFinalize begin"));    
  if (_state != Configured) return; // Do no redo other than first time.

  // Issue a reset on our external interface, Not the HW / Instrument itself.
  static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

  if (isAlive(hwc)) {
    _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);
    using namespace PHX_GX1::SEG1; // Set to our segment Bus.
    unsigned int designRev(reg.read(CPIN::FPGA_REV));
    unsigned int pureRev(designRev & (CPIN::FPGA_REV_MAJOR | CPIN::FPGA_REV_MINOR));
    setFpgaDesignRev(_myFpga, designRev, pureRev);
  }
  else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
    _state = ConfigError;
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::configFinalize end"));    
}

// Initalize the FPGA (may occur multiple times after power-on).
void GX1BrdHwSection::selfInit(Core::HWContext &hwc)
{
  // STG and PE initialization per GX1 register initialization doc dated 05/13/2014

  using namespace PHX_GX1::SEG1;
  Core::Resource rsrc(_myBus.getRsrcId());
  Core::Register &reg(hwc.getRegister());
  Core::DmaAccessBuffer dmaBuff(reg);

  reg.setResource(rsrc);
  std::string sectionName(getName());
  if (!sectionName.compare("STGSeg1")) {
    reg.write(STG::RLYCTRL0, STG::RLYCTRL0_DIRTY);
    reg.write(STG::RLYCTRL1, STG::RLYCTRL1_DIRTY);
  }

  reg.setResource(rsrc); // Clear SPEAR testbench memory
  reg.write(PE::TESTMEM_P, 0);
  reg.postDmaWrite(PE::TESTMEM_D, zeroArr);
  waitStatus(rsrc.getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);
  reg.write(PE::TESTMEM_P, 0);
  reg.postDmaWrite(PE::TESTMEM_I, zeroArr);
  waitStatus(rsrc.getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);
  reg.write(PE::TESTMEM_P, 0);
  reg.postDmaWrite(PE::TESTMEM_S, zeroArr);
  waitStatus(rsrc.getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);

  dmaBuff.setResource(rsrc); // Clear timing memory
  dmaBuff.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE); // Clear timeset memory, must have address WE on
  dmaBuff.postDmaWrite(STG::TG_DRV, zeroArr); // Clear out drive marker memory
  dmaBuff.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE); // Must have address WE on
  dmaBuff.postDmaWrite(STG::TG_IOE, zeroArr); // Clear out IOE marker memory
  dmaBuff.write(STG::TG_TIMESET_P, STG::TG_TIMESET_P_ADR_WE); // Must have address WE on
  dmaBuff.postDmaWrite(STG::TG_STB, zeroArr); // Clear out strobe marker memory
  dmaBuff.doDma();

  // TODO:  Program the pre-moon startup delay value.  This
  // is needed to align pattern start with DPIN96 and MP1 consistently.
  // This will require characterization using the PAT_START_MCNT register
  // and an oscilloscope, respectively.
  //
  //reg.write(PAT_START_PM, 0);        // pre-moon delay
  reg.write(STG::PAT_START_INST_T0, patStartOffset | STG::PAT_START_INST_T0_DAT_WE);   // post-moon delay, 5 nsec LSB
  reg.write(STG::TG_MASK, STG::TG_MASK_MSKDRV | STG::TG_MASK_MSKIOE | STG::TG_MASK_MSKSTB); // Reset all markers to inhibited
  reg.write(PE::TGFMT, PE::TGFMT_SDAT_WE | PE::TGFMT_SIOE_WE); // Preset Driver to off and low
  reg.write(STG::TG_PEFMT, STG::TG_PEFMT_SDAT_WE | STG::TG_PEFMT_SIOE_WE); // Preset Driver to off and low (in STGPAT cache as well)
  reg.write(STG::DRVR_MODE, STG::DRVR_MODE_SLEW_WE | STG::DRVR_MODE_SLEW | STG::DRVR_MODE_LEV_WE 
	    | STG::DRVR_MODE_SS_CAL_ENA_WE | STG::DRVR_MODE_SS_CAL_ENA // This is needed for backward compatibility. Fpga 1_4_109 and beyond requires this bit enabled.
	    | (1 << STG::DRVR_MODE_LEV_OFFSET)); // Put in HS mode by default
  reg.write(STG::PMU_VCH_REF, 0xEF); // Sets voltage clamp at max voltage, +5.6V
  reg.write(STG::PMU_VCL_REF, 0x1BC); // Sets voltage clamp at min voltage level, -1.6V
  reg.write(PE::PMU_FV_ICLMP, 0x140); // Sets hysteresis on PMU clamp to 0 (which actually is 2 in the Spear register)
  reg.write(PE::PMU_FI_VCH, 0x5FF); // Sets voltage clamp at max voltage level, Enable V and I clamp.
  reg.write(PE::PMU_FI_VCL, 0x500); // Sets voltage clamp at min voltage level, Enable V and I clamp.
  reg.write(PE::PMU_IRNG, 0x8FC8); // Change from 0x8FC4 in Alpha to 0x8FC8 in Beta
  reg.write(STG::TG_PMU_IRNG, 0x8FC8); // Change from 0x8FC4 in Alpha to 0x8FC8 in Beta
  reg.write(PE::PMU_CFG, PE::PMU_CFG_CON_COMP_RSEN_WE | PE::PMU_CFG_CON_COMP_RSEN); // fixed setting for PMU compensation
  reg.write(STG::TG_PMU_CFG, STG::TG_PMU_CFG_CON_COMP_RSEN_WE | STG::TG_PMU_CFG_CON_COMP_RSEN); // fixed setting for PMU compensation
  reg.write(STG::DUT_CONNECT, (STG::DUT_CONNECT_SAFE_EN_WE | STG::DUT_CONNECT_SAFE_EN)); // Place all instrument resources into DutSafe mode
  reg.write(STG::DRH_REF, 0x3070);  // Set to 0V
  reg.write(STG::DRL_REF, 0x3070); // Set to 0V
  reg.write(STG::VTERM_REF, 0x3070); // Set to 0V
  reg.write(STG::CMPH_TH_REF, 0x41BD); // Set to 0.5V
  reg.write(STG::CMPL_TH_REF, 0x41BD); // Set to 0.5V
  reg.write(STG::PMU_FV_REF, 0x3070); // Set to 0V
  reg.write(STG::PMU_FI_REF, 0x0); // Sets nominal FI in Spear, ~0uA on 200uA range (FI_REF is 2's comp)

  // NOTE: DAC_CTRL is removed, as its loaded by CalTable loading and we do NOT want to overwrite its value as part of selfInit()
  // reg.write(PE::DAC_CTRL, 0x5544); // Change from 0xAA88 in Alpha to 0x5544 in Beta.
  reg.write(PE::DAC_PWRCTL, 0x4AAA); // Change from 0x7FFF in Alpha to 0x4AA in Beta to turn all the DACs off
  reg.write(PE::PWRCTL, 0xEC94); // Change from 0xE8F8 in Alpha to 0xEC94 in Beta to HS mode and verniers ON and compare/driver/PMU power down
  reg.write(STG::DRVR_PWRCTL, 0x3444D484); // As specified in reset condition in specification

  reg.write(STG::VGEN_FRAME, 800); // Preset the FRAME_COUNT to 4uS (each tick is 5nS)
  reg.write(STG::RES_LATENCY_CNT, 0x00140042 | STG::RES_LATENCY_CNT_CYC_WE | STG::RES_LATENCY_CNT_DLY_WE); // Mixed Digital resume latency count value (from H/W Engr: 0x01140142)

  reg.write(STG::PAT_SEL_CFG, 0x3); // Enable period dash all the time

  reg.write(CPIN::EVTRG_DLY, ((CPIN::EVTRG_DLY_ENEVA_WE | (0 << CPIN::EVTRG_DLY_ENEVA_OFFSET)) |   // default to disable source event delay feature
                              (CPIN::EVTRG_DLY_SCDLY_WE | (5 << CPIN::EVTRG_DLY_SCDLY_OFFSET))));  // default delay value to 5 for coarse delay for events generated in the segment (@30ns LSB)
  reg.write(CPIN::ITRG_CSR_P, (CPIN::ITRG_CSR_P_ENEVA_WE | (0 << CPIN::ITRG_CSR_P_ENEVA_OFFSET))); // default to disable event alignment mode
  reg.write(STG::PAT_TRG_DLY, (STG::PAT_TRG_DLY_DLY_WE | (7 << STG::PAT_TRG_DLY_DLY_OFFSET)));     // default delay value to 7 to align pattern trigger from vector to pin trigger generated at user time of 0ns

  selfReset(hwc);
}

// Reset from any condition.
void GX1BrdHwSection::selfReset(Core::HWContext &hwc)
{
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::selfReset begin"));    
  using namespace PHX_GX1::SEG1::CPIN;

  // Skip calling testProgUnload function in the normal fullReset
  // Execute the testProgUnload function during the test program unload
  if (Core::TesterBus::BusManager::getInstance().getTBusState() & Core::TesterBus::TestProgUnload) {
    testProgUnload(hwc);
    return; // skip calling initDDS and Spear training during the test program unload
  }
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(_myBus);

  // Parent (GX1Base) has already sent CKR_RST_LCL_RST.
  // This is probably redundant.

  // Bus error on this segment?
  unsigned int busStat = reg.read(SBUS_STAT);
  if (busStat & SBUS_STAT_SB_OFF) {
    reg.write(SBUS_CTL, SBUS_CTL_RST);
    Cosmos::MicroSecDelay::wait(100); // Need to wait before we can access any registers
  }

  if (!hwc.isSimMode()) {
    std::string sectionName(getName());
    if (!sectionName.compare("STGSeg1")) {
      initDDS(hwc);                              // Initialize the DDS clock only on Segment1
      GX1ConfigSupport::ResetExtPllUnlock(hwc);  // will reset and train on all three segments
    }
  }
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::selfReset end"));    
}

// Program the hardware sequence during the test program unload.
void GX1BrdHwSection::testProgUnload(Core::HWContext &hwc)
{
  using namespace PHX_GX1::SEG1;

  Core::Register &reg(hwc.getRegister());
  Core::Resource rsrc(_myBus.getRsrcId());
  reg.setResource(rsrc);

  // flush relay control registers to hardware
  std::string sectionName(getName());
  if (!sectionName.compare("STGSeg1")) {
    reg.write(STG::RLYCTRL0, STG::RLYCTRL0_DIRTY);
    reg.write(STG::RLYCTRL1, STG::RLYCTRL1_DIRTY);
  }

  reg.write(STG::TG_MASK, STG::TG_MASK_MSKDRV | STG::TG_MASK_MSKIOE | STG::TG_MASK_MSKSTB); // Reset all markers to inhibited
  reg.write(PE::TGFMT, PE::TGFMT_SDAT_WE | PE::TGFMT_SIOE_WE); // Preset Driver to off and low
  reg.write(STG::TG_PEFMT, STG::TG_PEFMT_SDAT_WE | STG::TG_PEFMT_SIOE_WE); // Preset Driver to off and low (in STGPAT cache as well)
  reg.write(STG::DRVR_MODE, STG::DRVR_MODE_SLEW_WE | STG::DRVR_MODE_SLEW | STG::DRVR_MODE_LEV_WE 
	    | STG::DRVR_MODE_SS_CAL_ENA_WE | STG::DRVR_MODE_SS_CAL_ENA // This is needed for backward compatibility. Fpga 1_4_109 and beyond requires this bit enabled.
	    | (1 << STG::DRVR_MODE_LEV_OFFSET)); // Put in HS mode by default

  reg.write(STG::PMU_VCH_REF, 0xEF); // Sets voltage clamp at max voltage, +5.6V
  reg.write(STG::PMU_VCL_REF, 0x1BC); // Sets voltage clamp at min voltage level, -1.6V
  reg.write(PE::PMU_FV_ICLMP, 0x140); // Sets hysteresis on PMU clamp to 0 (which actually is 2 in the Spear register)
  reg.write(PE::PMU_FI_VCH, 0x5FF); // Sets voltage clamp at max voltage level, Enable V and I clamp.
  reg.write(PE::PMU_FI_VCL, 0x500); // Sets voltage clamp at min voltage level, Enable V and I clamp.
  reg.write(PE::PMU_IRNG, 0x8FC8); // Change from 0x8FC4 in Alpha to 0x8FC8 in Beta
  reg.write(STG::TG_PMU_IRNG, 0x8FC8); // Change from 0x8FC4 in Alpha to 0x8FC8 in Beta
  reg.write(PE::PMU_CFG, PE::PMU_CFG_CON_COMP_RSEN_WE | PE::PMU_CFG_CON_COMP_RSEN); // fixed setting for PMU compensation
  reg.write(STG::TG_PMU_CFG, STG::TG_PMU_CFG_CON_COMP_RSEN_WE | STG::TG_PMU_CFG_CON_COMP_RSEN); // fixed setting for PMU compensation
  reg.write(STG::TG_PMU_CFG, STG::TG_PMU_CFG_FI_FV_WE);// FV(0)

  reg.write(STG::DRH_REF, 0x3070);  // Set to 0V
  reg.write(STG::DRL_REF, 0x3070); // Set to 0V
  reg.write(STG::VTERM_REF, 0x3070); // Set to 0V
  reg.write(STG::CMPH_TH_REF, 0x41BD); // Set to 0.5V
  reg.write(STG::CMPL_TH_REF, 0x41BD); // Set to 0.5V
  reg.write(STG::PMU_FV_REF, 0x3070); // Set to 0V
  reg.write(STG::PMU_FI_REF, 0x0); // Sets nominal FI in Spear, ~0uA on 200uA range (FI_REF is 2's comp)

  reg.write(PE::DAC_PWRCTL, 0x4AAA); // Change from 0x7FFF in Alpha to 0x4AA in Beta to turn all the DACs off
  reg.write(PE::PWRCTL, 0xEC94); // Change from 0xE8F8 in Alpha to 0xEC94 in Beta to HS mode and verniers ON and compare/driver/PMU power down
  reg.write(STG::DRVR_PWRCTL, 0x3444D484); // As specified in reset condition in specification

  waitStatus(rsrc.getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);
  reg.write(STG::DUT_CONNECT,
    STG::DUT_CONNECT_PMU_CON_WE | STG::DUT_CONNECT_DCL_CON_WE | // disconnect PMU and DCL
    STG::DUT_CONNECT_SAFE_EN_WE | STG::DUT_CONNECT_SAFE_EN); // Place all instrument resources into DutSafe mode
  waitStatus(rsrc.getRegisterBus(), "LEVEL_BUSY", Core::HwStatus::IsClear, 10000);
}

//-----------------------------------------------------------------------
// Returns true is an error was detected
bool GX1BrdHwSection::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::checkAndClearStatus begin"));    
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  if (reg.isSimMode()) return false;

  reg.setRegisterBus(_myBus);

  // Process error status
  std::ostringstream detail;

  // Read the FPGA_DIAG register 3 times to see whether FPGA is loaded / working (lower 4 bits increments on each read)
  // If the FPGA is not working, no need to do any more error check / training / processing
  unsigned int fpga_diag_N0_r1 = reg.read(SEG1::CPIN::FPGA_DIAG) & SEG1::CPIN::FPGA_DIAG_N0;
  unsigned int fpga_diag_N0_r2 = reg.read(SEG1::CPIN::FPGA_DIAG) & SEG1::CPIN::FPGA_DIAG_N0;
  unsigned int fpga_diag_N0_r3 = reg.read(SEG1::CPIN::FPGA_DIAG) & SEG1::CPIN::FPGA_DIAG_N0;
  if ((fpga_diag_N0_r2 != ((fpga_diag_N0_r1 + 1) & SEG1::CPIN::FPGA_DIAG_N0)) || (fpga_diag_N0_r3 != ((fpga_diag_N0_r2 + 1) & SEG1::CPIN::FPGA_DIAG_N0))) {
    detail << getName() << " - Failed to read consecutive FPGA_DIAG. Fpga appears to be not loaded correctly.";
    estat.insertError(getSlotId(), 0x40000000, detail.str()); // see testerbus/manager/TesterItf.h for the correct error.
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::checkAndClearStatus early-return-1 end"));    
    return true;
  }

  using namespace PHX_GX1::SEG1::STG;
  unsigned int status(reg.read(STATUS)); // Read the raw status
  unsigned int bitfields(STATUS_PGERR | STATUS_TGERR | STATUS_PSERR | STATUS_SPERR);
  const int numSpearsPerSegment = 8;
  const int numResourcesPerSpear = 8;
  const int maxErrors = 5;
  bool retVal(false);

  if (status & bitfields) {
    detail << getName() << " (";
    detail << " BRDERR(0x" << std::hex << status << std::dec << "):" << std::endl;
    if ( (status & STATUS_PGERR)) detail << "           PGERR" << std::endl;
    if ( (status & STATUS_TGERR)) {
        detail << "           TGERR (";
        unsigned int tg_status(reg.read(TG_CSR)); // Read the TG error status
        if (tg_status & TG_CSR_SAW_ERR) detail << " SAW_ERR";
        if (tg_status & TG_CSR_SERR)    detail << " TGSTB_ERR";
        if (tg_status & TG_CSR_IERR)    detail << " TGIOE_ERR";
        if (tg_status & TG_CSR_DERR)    detail << " TGDRV_ERR";
        detail << " )" << std::endl;
        reg.write(TG_CSR, TG_CSR_SAW_ERR | TG_CSR_SERR | TG_CSR_IERR | TG_CSR_DERR); // Clear the TG error status
    }
    if ( (status & STATUS_PSERR)) {
        detail << "           PSERR (";
        unsigned int vgen_status(reg.read(VGEN_CSR)); // Read the VGEN error status
        if (vgen_status & VGEN_CSR_ADR_ERR) detail << " ADR_ERR";
        if (vgen_status & VGEN_CSR_CACHE_ERR) detail << " CACHE_ERR";
        if (vgen_status & VGEN_CSR_FRM_ERR) detail << " FRM_ERR";
        if (vgen_status & VGEN_CSR_JSR_ERR) detail << " JSR_ERR";
        if (vgen_status & VGEN_CSR_RET_ERR) detail << " RET_ERR";
        if (vgen_status & VGEN_CSR_LPH_ERR) detail << " LPH_ERR";
        if (vgen_status & VGEN_CSR_LPT_ERR) detail << " LPT_ERR";
        if (vgen_status & VGEN_CSR_SEQ_ERR) detail << " SEQ_ERR";
        if (vgen_status & VGEN_CSR_MTCH_ERR) detail << " MTCH_ERR";
        if (vgen_status & VGEN_CSR_DSP_ERR) detail << " DSP_ERR";
        if (vgen_status & VGEN_CSR_FRMTO_ERR) detail << " FRMTO_ERR";
        detail << " )" << std::endl;
        reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR | VGEN_CSR_CACHE_ERR | VGEN_CSR_FRM_ERR | VGEN_CSR_JSR_ERR | VGEN_CSR_RET_ERR | VGEN_CSR_LPH_ERR | VGEN_CSR_LPT_ERR | VGEN_CSR_SEQ_ERR | VGEN_CSR_MTCH_ERR | VGEN_CSR_DSP_ERR | VGEN_CSR_FRMTO_ERR); // Clear the VGEN error status
    }
    if ( (status & STATUS_SPERR)) detail << "           SPERR" << std::endl;
   
    estat.insertError(getSlotId(), 0x40000010, detail.str());

    // TODO: Need to issue local reset to segment.
    retVal = true;
  }

  
  Core::TesterBus::InstanceTable& it = Core::TesterBus::InstanceTable::Reference();
  bool instancing = it.isActive();
  
  std::string sectionName(getName());
  bool seg1 = !sectionName.compare("STGSeg1");
  if (seg1 == false && instancing == false) {
    Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::checkAndClearStatus early-return-2 end"));    
    return retVal;
  }

  
  // the following code reads the EXTPLL_CSR to see if training needs to be done
  // again. This register only exists on segment 1. If this is run on a program in
  // Instancing mode, the Instances might be not on segment 1 but the board may have a lock
  // error that will cause training to have to be done on the board, If we are not
  // segment1, we need to change to segment 1 to check for the error.
  std::string regBusName = getName();
  if (seg1 == false && instancing) {
      // set to segment 1 so we can check for a sync error
      LTXC::Core::RegisterBus &regBus(getInstrInfo().getInstr().getRegisterBusByIndex(1));
      regBusName = regBus.getName();
      reg.setRegisterBus(regBus);
  }
      

  // Re-lock the 400MHz PLL.
  hwc.usDelay().wait();

  // Confirm 400MHz PLL has not lost lock
  unsigned int pll_csr = reg.read(EXTPLL_CSR); 
  unsigned int pll_expected = EXTPLL_CSR_LOCK;
  // Is the PLL locked now?
  // Has it lost lock recently?
  unsigned int lock_mask = (EXTPLL_CSR_LOCK|EXTPLL_CSR_UNLOCK);
  unsigned int lock_bits = (pll_csr & lock_mask);
  bool pll_err = (lock_bits != pll_expected);
  retVal |= pll_err;

  if (pll_err) {
    // Process error status
    std::ostringstream detailExtPll;
    detailExtPll << "EXTPLL_CSR(0x" << std::hex << pll_csr << std::dec << "):";
    if ( (pll_csr & EXTPLL_CSR_LOCK) != EXTPLL_CSR_LOCK) detailExtPll << " LOCK"; // Lock bit should be 1
    if ( (pll_csr & EXTPLL_CSR_UNLOCK) == EXTPLL_CSR_UNLOCK) detailExtPll << " UNLOCK";// unLock bit should be 0
    estat.insertError(getSlotId(), 0x40000000, detailExtPll.str()); // see testerbus/manager/TesterItf.h for the correct error.

    // Clear the unlock bit and Sync to get into lock state again
    Core::Resource rsrc(_myBus.getRsrcId());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    // Reset the External PLL for all this GX1Board.
    GX1ConfigSupport::ResetExtPllUnlock(hwc); // reset and train the GX boards (all three segments) for the slots identified by hwc.
  }
  Cosmos::AutoLog::setGlobalTag(Cosmos::PooledString("GX1BrdHwSection::checkAndClearStatus end"));    
  return retVal;
}

void GX1BrdHwSection::displayExtra(Core::HWContext& context, std::ostream &str, 
				   Core::ConfigDisplay::Flags flgs, const std::string &offsIn) const
{

  Core::Register &reg(context.getRegister());
  const Core::Resource &rsrc(getRsrcId());
  using namespace PHX_GX1::SEG1::PE;
  int spearCount(0);
  std::map<int,Cosmos::BitMask> spearRevMap;
  for (Core::RsrcItemIter itemIter(rsrc);!itemIter.atEnd();itemIter+=8,spearCount++) { // Get SPEAR HW rev ID
    reg.setResource(*itemIter);
    unsigned int tmpDevRev = reg.read(DEV_REV);
    if (tmpDevRev)
      spearRevMap[tmpDevRev] += spearCount;
  }
  InstrumentModule::displayExtra(context, str, flgs, offsIn);

  if ((int) flgs & Core::ConfigDisplay::Id) {
    for (std::map<int,Cosmos::BitMask>::iterator mIter(spearRevMap.begin());mIter != spearRevMap.end();mIter++) {
      str << "  SPEAR devID: " << std::hex << "0x" << mIter->first << std::dec << " SPEARS " << mIter->second << std::endl;
    }
  }
}
