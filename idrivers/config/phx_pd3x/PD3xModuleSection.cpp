/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Cohu.  Unless otherwise agreed to in
*   writing by Cohu, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of Cohu.
*   All Rights Reserved.
\*************************************************************************/

#include <math.h>
#include "PD3xModuleSection.h" // 1st include to assure can compile standalone.
#include "PD3xGlobals.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/ModTestSupport.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "core/testerbus/resource/ResourceMemory.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace LTXC;
using namespace LTXC::PHX_PD3x;
using LTXC::Phoenix::CpiRegBus;
using Phoenix::PD3xInstr::PD3xModuleSection;
using Phoenix::PD3xInstr::PD3xTimer;

namespace {
    unsigned const PD3x_FORCEV_DELAY_SETTLING(5000); // 50us*100MHz
    unsigned int const SAMPLE_INT_VAL_DEF(819); // 8.19us user, but 8.18us in hw, not the same as hw default SAMPLE_INT_VAL_RESET of 10us

    const Cosmos::ArrayOfInt zeroArr(64); // Default is initialized to 0
    const unsigned int patStartOffset(145); // Characterized delay needed to align start with other instrument types (1.45us)

    bool waitStatus(Core::RegisterBus &regBus, const std::string &statItem, Core::HwStatus::Condition cmplStat, int timeout) {
        Cosmos::MicroSecDelay lvlDly;
        Core::HwStatus::ItemPtr reset(regBus.getStatusItem(statItem).get());
        Core::HwStatus::TagPtr resetTag = regBus.getTag(10).get();
        if (!Core::TesterBusIf().isSimMode())
            resetTag->append(Core::HwStatus::Event(reset, cmplStat), timeout); 
        lvlDly |= resetTag.get();
        lvlDly.wait();
        return reset->isClear();
    }

    // straight binary conversion from double to unsigned int
    inline unsigned int convertDouble2Int(double fval, double rangeLsb) {
        return static_cast<unsigned int> (static_cast<int>(round(fabs(fval)/rangeLsb)));
    }

    // two's complement conversion from double to unsigned int
    inline unsigned int convertDouble2Int(double val, double lsb, unsigned int usedBits)
    {
        unsigned int hwVal(round(fabs(val)/lsb));
        if (val < 0)
            hwVal = ~hwVal + 1;
        hwVal &= usedBits;
        return hwVal;
    }
}

//-----------------------------------------------------------------------------
PD3xModuleSection::PD3xModuleSection(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus, Core::JTagPort &jport) :
    InstrumentModule(iInfo, UTL_PHX_MODULE_PD3x + rBus.getName(false)),
    _myFpga(iInfo, UTL_PHX_FPGA_NAME_PD3x), // The firmware name ("PD3") is from function specs
    _myBus(rBus)
{
    registerFpga(_myFpga);
  
    // Construct our JTag chain.
    //  This jtag device handle is used to program the FPGA.
    _myFpga.setJTagDevice(*new Core::JTagDevice(jport, getName(), 1, Core::JTagDevice::getControl("XC7K")));
    using namespace PHX_PD3x::SEG1::PD3; // Set to our segment Bus.
    CpiRegBus &mir(static_cast<CpiRegBus &>(_myBus.wrappedBus()));

    // To minimize the test time overhead when waiting the status busy bit, comment out the unuse status bits.
    // If any commented out bit is needed, just uncomment out for that bit

    //_iClockStatus = mir.registerStatusItem("CLOCK_STATUS",  Core::HwStatus::Error, STATUS, STATUS_PLL_ERR, 0, true);
    _iMeasBusy    = mir.registerStatusItem("MEAS_BUSY",     Core::HwStatus::Busy, STATUS, STATUS_MEASURE_BUSY, 0, true);
    _iDacBusy     = mir.registerStatusItem("DAC_BUSY",      Core::HwStatus::Busy, STATUS, STATUS_DAC0_BUSY, 0, true);
    _iCpswBusy    = mir.registerStatusItem("CPSW_BUSY",     Core::HwStatus::Busy, STATUS, STATUS_CPSW_BUSY, 0, true);
    _iChswBusy    = mir.registerStatusItem("CHSW_BUSY",     Core::HwStatus::Busy, STATUS, STATUS_CHSW_BUSY, 0, true);
    _iAdcModeBusy = mir.registerStatusItem("ADC_MODE_BUSY", Core::HwStatus::Busy, STATUS, STATUS_SS_PEND, 0, true);
    _iAdcPdBusy   = mir.registerStatusItem("ADC_PD_BUSY",   Core::HwStatus::Busy, STATUS, STATUS_ADC_PD_BUSY, 0, true);
    //_iCnvStatus   = mir.registerStatusItem("CNV_STATUS",    Core::HwStatus::Busy, STATUS, STATUS_CNV_ERR, 0, true);
    _iPmuSpiBusy  = mir.registerStatusItem("PMU_SPI_BUSY",  Core::HwStatus::Busy, STATUS, STATUS_PMU_SPI_BUSY, 0, true);
    _iPeBusy      = mir.registerStatusItem("PE_BUSY",       Core::HwStatus::Busy, STATUS, STATUS_PE_BUSY, 0, true);
    _iBurstErr    = mir.registerStatusItem("BURST_ERR",     Core::HwStatus::Error, STATUS, STATUS_TGERR | STATUS_PSERR, 0, true);
    _iCpuFlag     = mir.registerStatusItem("CPU_FLAG",      Core::HwStatus::Busy, STATUS, STATUS_CFLG, 0, true);
    //_iPatFlag3    = mir.registerStatusItem("PAT_FLAG3",     Core::HwStatus::Busy, STATUS, STATUS_F3, 0, true);
    //_iPatFlag2    = mir.registerStatusItem("PAT_FLAG2",     Core::HwStatus::Busy, STATUS, STATUS_F2, 0, true);
    //_iPatFlag1    = mir.registerStatusItem("PAT_FLAG1",     Core::HwStatus::Busy, STATUS, STATUS_F1, 0, true);
    //_iPatDone     = mir.registerStatusItem("PAT_DONE",      Core::HwStatus::Busy, STATUS, STATUS_PDONE, 0, true);
    //_iPriming     = mir.registerStatusItem("PAT_PRIMING",   Core::HwStatus::Busy, STATUS, STATUS_INIT_SEQ, 0, true);
    _iKapBusy     = mir.registerStatusItem("KEEP_ALIVE",    Core::HwStatus::Busy, STATUS, STATUS_KAP, 0, true);
    _iPatBusy     = mir.registerStatusItem("PAT_BUSY",      Core::HwStatus::Busy, STATUS, STATUS_BUSY, 0, true);
    _iPatRunEn    = mir.registerStatusItem("PAT_RUN_EN",    Core::HwStatus::Busy, STATUS, STATUS_RUN_EN, 0, true);
    _iDdrInit     = mir.registerStatusItem("DDR_INIT",      Core::HwStatus::Busy, STATUS, STATUS_DDR_INIT, 0, true);
    _iVldBusy     = mir.registerStatusItem("VLD_BUSY",      Core::HwStatus::Busy, VLD_CSR, VLD_CSR_BUSY, 0, true);
    _iVldCrc      = mir.registerStatusItem("VLD_CRC",       Core::HwStatus::Busy, VLD_CSR, VLD_CSR_BAD_CRC32, 0, true);
    _iVldCnt      = mir.registerStatusItem("VLD_CNT",       Core::HwStatus::Busy, VLD_CSR, VLD_CSR_V_CNT_MISMATCH, 0, true);
    _iVldCache    = mir.registerStatusItem("VLD_CACHE",     Core::HwStatus::Busy, VLD_CSR, VLD_CSR_CACHE_ERR, 0, true);
    _iVldSm       = mir.registerStatusItem("VLD_SM",        Core::HwStatus::Busy, VLD_CSR, VLD_CSR_VLD_SM, 0, true);

}

PD3xModuleSection::~PD3xModuleSection()
{
}

//-----------------------------------------------------------------------
void PD3xModuleSection::addTestRegisters(Core::TestSupport::RegisterSet & rset) const
{
    using namespace Core::TestSupport;
    using namespace PHX_PD3x::SEG1::PD3; // Set to PD3 FPGA register space.

    XDB::RegisterInfo const &pinData(_myBus.getRegisterTable().getReg(MEASURE_CNT)); // rsrc="0-319"
    rset.insert(RegisterObj(getInstrTypeInfo(), "FPGA", MEASURE_CNT, RegisterObj::BasicTest,
       pinData, 0, new ModMaskRegRsrcIter(getInstrTypeInfo(), pinData.getRsrcs(),getName())));

    // CPIn inserts FPGA_DIAG automatically.
}

void PD3xModuleSection::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    using namespace PHX_PD3x::SEG1::PD3; // Set to FPGA register space.
    // Use basic per-resource (0-319) Iter 
    TestSupport::SegBusRegRsrcIter *sItr(new TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

    // The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.
    RegisterObj pd3Dat(getInstrTypeInfo(), "PD3", MEMDAT_VAL, RegisterObj::MemoryPort,
        _myBus.getRegisterTable().getReg(MEMDAT), 0, sItr);

    RegisterObj pdigPtr(getInstrTypeInfo(), "PD3", MEMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
        _myBus.getRegisterTable().getReg(MEMDAT_P), 0, sItr);

    HydControlReg pd3Hyd(new BasicMemAddrReg(pdigPtr, MEMDAT_P_ADR));
    hset.insert(TestHydrant("PD3_CAPT", pd3Dat, pd3Hyd));
}

// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
//--------------------------------------------------------------------------
bool PD3xModuleSection::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        using namespace PHX_PD3x::SEG1::CPIN; // Set to Segment1 fpga rev info..
        reg.setRegisterBus(_myBus);
        unsigned int hwr3 = reg.read(PHX_PD3x::SEG1::PD3::STATUS);
        reg.write(FPGA_DIAG, 0xa382);  // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                 (hwr3 != 0xdeadbad1) &&
                 ((dbg1 & 0xffff) == 0xa382) &&
                 ((dbg2 & 0xffff) == 0xdb91));
    }
    if (hwc.isSimMode()) {
        alive = true;
    }
    if (str) *str << getStateString(alive);
    return alive;
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void PD3xModuleSection::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do no redo other than first time.

    // Issue a reset on our external interface, Not the HW / Instrument itself.
    static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(hwc.getRegister());

    if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_myBus);
        using namespace PHX_PD3x::SEG1::CPIN; // Set to our segment Bus.
        unsigned int designRev(reg.read(FPGA_REV));
        unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
        setFpgaDesignRev(_myFpga, designRev, pureRev);
    }
    else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
        _state = ConfigError;
}

// Initalize the FPGA (may occur multiple times after power-on).
void PD3xModuleSection::selfInit(Core::HWContext &hwc)
{
    // PE initialization per PD3x register initialization

    using namespace PHX_PD3x::SEG1;
    Core::Resource rsrc(_myBus.getRsrcId());
    Core::Register &reg(hwc.getRegister());
    Core::DmaAccessBuffer dmaBuff(reg);

    reg.setResource(rsrc);

    dmaBuff.setResource(rsrc); // Clear timing memory
    dmaBuff.write(PD3::TG_TIMESET_P, PD3::TG_TIMESET_P_ADR_WE); // Must have address WE on
    dmaBuff.postDmaWrite(PD3::TG_STB, zeroArr); // Clear out strobe marker memory
    dmaBuff.doDma();

    // Program the pre-moon startup delay value.
    // This is needed to align pattern start with DPIN96, MP1x, GX1x
    // This will require characterization using the PAT_START_MCNT register
    // and an oscilloscope, respectively.
    //
    reg.write(PD3::PAT_START_PM, 11);        // pre-moon delay
    reg.write(PD3::PAT_START_INST_T0, patStartOffset | PD3::PAT_START_INST_T0_DAT_WE | PD3::PAT_START_INST_T0_SLT_WE);  // post-moon delay, 10 nsec LSB
    reg.write(PD3::MOON_REF50_CNT, PD3::MOON_REF50_CNT_CVAL_WE | ((1000 / 2) - 1) << PD3::MOON_REF50_CNT_CVAL_OFFSET);  // default Moon period to 1us
    reg.write(PD3::PAT_START_CSR, PD3::PAT_START_CSR_MOON_WE | PD3::PAT_START_CSR_MOON);                                // enable moon alignment
    reg.write(PD3::TG_MASK, PD3::TG_MASK_MSKSTB); // Reset all markers to inhibited
    reg.write(PD3::VGEN_FRAME, 800); // Preset the FRAME_COUNT to 4uS (each tick is 5nS)
    reg.write(PD3::RES_LATENCY_CNT, 0x0014002F | PD3::RES_LATENCY_CNT_CYC_WE | PD3::RES_LATENCY_CNT_DLY_WE); // Mixed Digital resume latency count value (from H/W Engr: 0x0114012F, previously 0x01140142 but recalculated due to synchronization issues between GX1 and PD3x)

    reg.write(CPIN::EVTRG_DLY, ((CPIN::EVTRG_DLY_ENEVA_WE | (0 << CPIN::EVTRG_DLY_ENEVA_OFFSET)) |   // default to disable source event delay feature
                                (CPIN::EVTRG_DLY_SCDLY_WE | (5 << CPIN::EVTRG_DLY_SCDLY_OFFSET))));  // default delay value to 5 for coarse delay for events generated in the segment (@30ns LSB)

    reg.write(PD3::ITRG_CSR_P, (PD3::ITRG_CSR_P_ENEVA_WE | (0 << PD3::ITRG_CSR_P_ENEVA_OFFSET))); // default to disable event alignment mode
    reg.write(PD3::PAT_TRG_DLY, (PD3::PAT_TRG_DLY_DLY_WE | (7 << PD3::PAT_TRG_DLY_DLY_OFFSET)));  // default delay value to 7 to align pattern trigger from vector to pin trigger generated at user time of 0ns

    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK); // set compare mode to MASK

    selfReset(hwc);
}

// build PMU SPI command
int PD3xModuleSection::buildPmuCmd(int rw, int parallel, int regBit, int centBit, int dacFunc, int rsrcAddr)
{
    using namespace LTXC::PHX_PD3x::SEG1::PD3;

    int pmuSPICmd =
        (PE_SPI_CMD_RW_WE   | (rw       << PE_SPI_CMD_RW_OFFSET))     |
        (PE_SPI_CMD_PL_WE   | (parallel << PE_SPI_CMD_PL_OFFSET))     |
        (PE_SPI_CMD_REG_WE  | (regBit   << PE_SPI_CMD_REG_OFFSET))    |
        (PE_SPI_CMD_CENT_WE | (centBit  << PE_SPI_CMD_CENT_OFFSET))   |
        (PE_SPI_CMD_ADDR_WE | (0        << PE_SPI_CMD_ADDR_OFFSET))   |
        (PE_SPI_CMD_DAC_WE  | (dacFunc  << PE_SPI_CMD_DAC_OFFSET))    |
        (PE_SPI_CMD_RA_WE   | (rsrcAddr << PE_SPI_CMD_RA_OFFSET))     ;

    return pmuSPICmd;
}

// Reset from any condition.
void PD3xModuleSection::selfReset(Core::HWContext &hwc)
{
    if (!hwc.isSimMode()) {
        // Need to wait 2 sec after all slots are done with switching compliance mode. Since configFinalize()
        // is called per slot, we cannot tell what is the last PD3x slot. We need to start the timer there.
        // When seftReset() of the first slot is called, we need to calculate the elapse time by calling
        // PD3xTimer::elapseTime(). If the elapseTime is bigger than 2 sec, we don't need to wait; otherwise,
        // need to wait for this amount (2 sec - elapseTime). Then we need to reset the timer to 0 sec
        // so that we don't need to wait in the next call of selfReset for the next PD3x slots.
        long const elapseTime(static_cast<long> (PD3xTimer::Reference().elapseTime() * 1e6));
        long const complianceModeSwitchingDelay(COMPLIANCE_MODE_SWITCHING_DELAY - elapseTime);
        PD3xTimer::Reference().resetTimer();
#if 0
        // keep this code for debug purpose
        long const resetElapseTime(static_cast<long> (PD3xTimer::Reference().elapseTime() * 1e6));
        long const resetRemainTime(COMPLIANCE_MODE_SWITCHING_DELAY - resetElapseTime);
        std::cout << "selfReset(): complianceModeSwitchingDelay=" << complianceModeSwitchingDelay << " us"
            << ", elapseTime=" << elapseTime
            << ", resetElapseTime=" << resetElapseTime
            << ", resetRemainTime=" << resetRemainTime
            << std::endl;
#endif
        if (complianceModeSwitchingDelay > 0)
            hwc.usDelay().wait(complianceModeSwitchingDelay);
    }

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(_myBus);

    // Bus error on this segment?
    if (!hwc.isSimMode()) {
        // disable status poller within this context
        CpiRegBus::PollerPriorityPusher pollerPriPusher1(reg, static_cast<CpiRegBus&>(_myBus.wrappedBus()), (unsigned int) 0);

        using namespace PHX_PD3x::SEG1::CPIN;
        unsigned int busStat = reg.read(SBUS_STAT);
        if (busStat & SBUS_STAT_SB_OFF) {
            reg.write(SBUS_CTL, SBUS_CTL_RST);
            Cosmos::MicroSecDelay::wait(100); // Need to wait before we can access any registers
        }
    }

    // reset PE/PMU related registers
    {
        // accessing per pin registers so use setResource vs. setRegisterBus
        using namespace PHX_PD3x::SEG1::PD3;
        Core::Resource rsrc(_myBus.getRsrcId());
        reg.setResource(rsrc); // Talk to all channels

        // initialize connection 
        reg.write(PE_DUT_CONNECT,
            PE_DUT_CONNECT_PMU_EN_WE |
            PE_DUT_CONNECT_DCL_LOAD_WE |
            PE_DUT_CONNECT_PMU_CONNECT_WE |
            PE_DUT_CONNECT_DCL_CONNECT_WE);
        reg.write(PE_CSR, PE_CSR_SCK_DIS_WE | // 0 is for disable the SPI clock to the pmu device for normal operation
            PE_CSR_PE_CAL_INH_WE |            // 0 is for calibration enabled
            (PE_CSR_PE_DEV_WE | (1 << PE_CSR_PE_DEV_OFFSET))); // TODO: rewrite when FS is updated to remove Triton
        // FW requires to poll for PE_BUSY after writing PE_CSR since it is a global register
        waitStatus(rsrc.getRegisterBus(), "PE_BUSY", Core::HwStatus::IsClear, 10000);

        // set MI mode
        reg.write(PE_DUT_CONNECT,
            PE_DUT_CONNECT_MEASURE_WE | ((0 << PE_DUT_CONNECT_MEASURE_OFFSET) & PE_DUT_CONNECT_MEASURE));
        // set vrange to 12.5V and Irange to 4mA
        reg.write(PE_RNG,
            PE_RNG_MV_LV_RNG_WE | ((0 << PE_RNG_MV_LV_RNG_OFFSET) & PE_RNG_MV_LV_RNG) |
            PE_RNG_MI_WE | ((3 << PE_RNG_MI_OFFSET) & PE_RNG_MI));
        // set rload to 0 or 252K Ohms
        reg.write(PE_RLOAD, 0x0);

        // set RLOADI_REF to 2mA (good current clamp value for known rload application)
        reg.write(PE_RLOADI_REF, convertDouble2Int(2e-3, PE_RLOADI_REF_VAL_LSB));

        // change ICLAMP_REF default to 2mA (reduce power consumption)
        reg.write(PE_ICLAMP_REF, convertDouble2Int(2e-3, PE_ICLAMP_REF_VAL_LSB));

        // set isink to a minimum default value (-10uA)
        reg.write(PE_ISINK_REF, convertDouble2Int(-10e-6, PE_ISINK_REF_VAL_LSB));
        // set isource to a minimum default value (10uA)
        reg.write(PE_ISOURCE_REF, convertDouble2Int(10e-6, PE_ISOURCE_REF_VAL_LSB));
        // set vref to 0V
        reg.write(PE_VREF_REF, 0x0);
        // set vclampHi to 12.5V
        reg.write(PE_VCH_REF, convertDouble2Int(12.5, PE_VCH_REF_VAL_LSB, PE_VCH_REF_VAL));
        // set vclampLo to -12.5V
        reg.write(PE_VCL_REF, convertDouble2Int(-12.5, PE_VCL_REF_VAL_LSB, PE_VCL_REF_VAL));
        // set iforce to a minimum default value (10uA)
        reg.write(PE_FI_REF, convertDouble2Int(10e-6, PE_FI_REF_VAL_LSB, PE_FI_REF_VAL));
        // set vforce to 0V
        reg.write(PE_FV_REF, 0x0);
        // disconnect PMU and set FV mode
        reg.write(PE_DUT_CONNECT,
            PE_DUT_CONNECT_PMU_CONNECT_WE | ((0 << PE_DUT_CONNECT_PMU_CONNECT_OFFSET) & PE_DUT_CONNECT_PMU_CONNECT) |
            PE_DUT_CONNECT_PMU_EN_WE | ((1 << PE_DUT_CONNECT_PMU_EN_OFFSET) & PE_DUT_CONNECT_PMU_EN));
        // set the PE_CMP_VOH to -12.5V
        reg.write(PE_CMP_VOH_REF, convertDouble2Int(-12.5, PE_CMP_VOH_REF_VAL_LSB, PE_CMP_VOH_REF_VAL));
        // set the PE_CMP_VOL to -12.5V
        reg.write(PE_CMP_VOL_REF, convertDouble2Int(-12.5, PE_CMP_VOL_REF_VAL_LSB, PE_CMP_VOL_REF_VAL));
        // set the PE_ISRC_COEFF_THRSH
        reg.write(PE_ISRC_COEFF_THRSH, convertDouble2Int(30e-6, PE_ISRC_COEFF_THRSH_VAL_LSB));
        // set the PE_ISNK_COEFF_THRSH
        reg.write(PE_ISNK_COEFF_THRSH, convertDouble2Int(30e-6, PE_ISNK_COEFF_THRSH_VAL_LSB));
    }

    // reset ADC and DAC
    {
        // accessing global registers only so use setRegisterBus vs. setResource
        using namespace PHX_PD3x::SEG1::PD3;
        Core::Resource rsrc(_myBus.getRsrcId());
        reg.setResource(rsrc); // Talk to all channels

        reg.write(MEASURE_CSR, MEASURE_CSR_CONVERT_EN_WE); // stop conversion
        waitStatus(rsrc.getRegisterBus(), "ADC_PD_BUSY", Core::HwStatus::IsClear, 10000);

        reg.write(MEASURE_CSR, MEASURE_CSR_ADC_RESET);
        waitStatus(rsrc.getRegisterBus(), "ADC_PD_BUSY", Core::HwStatus::IsClear, 10000);
        reg.write(RDSIZE_ALT,
            RDSIZE_ALT_ENABLE_WE | RDSIZE_ALT_ENABLE |
            RDSIZE_ALT_VAL_WE | 1 << RDSIZE_ALT_VAL_OFFSET);
        reg.write(ADC_CFG,
            ADC_CFG_SSCH8_WE | ADC_CFG_SSCH8 | ADC_CFG_SSCH7_WE | ADC_CFG_SSCH7 |
            ADC_CFG_SSCH6_WE | ADC_CFG_SSCH6 | ADC_CFG_SSCH5_WE | ADC_CFG_SSCH5 |
            ADC_CFG_SSCH4_WE | ADC_CFG_SSCH4 | ADC_CFG_SSCH3_WE | ADC_CFG_SSCH3 |
            ADC_CFG_SSCH2_WE | ADC_CFG_SSCH2 | ADC_CFG_SSCH1_WE | ADC_CFG_SSCH1);
        waitStatus(rsrc.getRegisterBus(), "ADC_MODE_BUSY", Core::HwStatus::IsClear, 10000);
        reg.write(MEASURE_CSR, MEASURE_CSR_CONVERT_EN_WE | MEASURE_CSR_CONVERT_EN); // start continuous conversion
        reg.write(MEASURE_CSR, MEASURE_CSR_ADC_CH_MODE_WE); // default to the 80 channel mode
        reg.write(CNV_RESYNC_INT, 750); // 1.5 x the default sample interval (500)
        // sync/trigger
        reg.write(MEASURE_CSR, MEASURE_CSR_HWTRIG_EN_WE);
        // Enable Event Aligment Mode: 0 - legacy mode
        reg.write(PHX_PD3x::SEG1::PD3::ITRG_CSR_P, PHX_PD3x::SEG1::PD3::ITRG_CSR_P_ENEVA_WE);

        reg.write(TRIG_DLY, TRIG_DLY_EN_WE);
        reg.write(TRIG_SIZE, (TRIG_SIZE_VAL_RESET << TRIG_SIZE_VAL_OFFSET) & TRIG_SIZE_VAL);
        reg.write(MEASURE_SIZE, (MEASURE_SIZE_VAL_RESET << MEASURE_SIZE_VAL_OFFSET) & MEASURE_SIZE_VAL);
        reg.write(AVG_SIZE, (AVG_SIZE_VAL_RESET << AVG_SIZE_VAL_OFFSET) & AVG_SIZE_VAL);
        reg.write(SAMPLE_INT, SAMPLE_INT_VAL_WE | ((SAMPLE_INT_VAL_DEF << SAMPLE_INT_VAL_OFFSET) & SAMPLE_INT_VAL)); // default low sample rate (8.19 usec)
        reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);

        // DAC_CSR should be using defaults at power up thus no need to adjust
        reg.write(DAC0_STIME, (PD3x_FORCEV_DELAY_SETTLING << DAC0_STIME_VAL_OFFSET) & DAC0_STIME_VAL);

        // 15.6us (0x618) Mt. Evans RevB, 31.2us (0xC30) for Mt Evans RevA (not used), and 15.6us (0x618) for Triton
        reg.write(PE_STIME_GND_DGS, PE_STIME_GND_DGS_DACU_WE | ((0x618 << PE_STIME_GND_DGS_DACU_OFFSET) & PE_STIME_GND_DGS_DACU));

        // Initialize PE_ISRC_STIME, PE_ISNK_STIME, and PE_FV0_STIME
        int const addrSize(5);
        // values for PE_ISRC_STIME (max 2550us)
        double const isrcThresholds[addrSize] = { 1.0,     1.0,    1.0,    1.0,    1.0    };
        double const isrcGteqs     [addrSize] = { 1500e-6, 180e-6, 80e-6,  80e-6,  80e-6  };
        double const isrcLts       [addrSize] = { 750e-6,  90e-6,  40e-6,  40e-6,  40e-6  };
        // values for PE_ISNK_STIME (max 2550us)
        double const isnkThresholds[addrSize] = { 1.0,     1.0,    1.0,    1.0,    1.0    };
        double const isnkGteqs     [addrSize] = { 1500e-6, 180e-6, 80e-6,  80e-6,  80e-6  };
        double const isnkLts       [addrSize] = { 750e-6,  90e-6,  40e-6,  40e-6,  40e-6  };
        // values for PE_FV0_STIME (max 2550us)
        double const fv0Thresholds [addrSize] = { 1.0,     1.0,    1.0,    1.0,    1.0    };
        double const fv0Gteqs      [addrSize] = { 1500e-6, 180e-6, 80e-6,  80e-6,  80e-6  };
        double const fv0Lts        [addrSize] = { 750e-6,  90e-6,  40e-6,  40e-6,  40e-6  };
        for (int idx(0); idx < addrSize; ++idx) {
            unsigned int isrcThresholdHw(round(isrcThresholds[idx]/PE_ISRC_STIME_THRESHOLD_LSB));
            unsigned int isrcGteqHw(round(isrcGteqs[idx]/PE_ISRC_STIME_GTEQ_LSB));
            unsigned int isrcLtHw(round(isrcLts[idx]/PE_ISRC_STIME_LT_LSB));
            reg.write(PE_ISRC_STIME_P, idx);
            reg.write(PE_ISRC_STIME,
                ((isrcThresholdHw << PE_ISRC_STIME_THRESHOLD_OFFSET) & PE_ISRC_STIME_THRESHOLD) |
                ((isrcGteqHw      << PE_ISRC_STIME_GTEQ_OFFSET)      & PE_ISRC_STIME_GTEQ)      |
                ((isrcLtHw        << PE_ISRC_STIME_LT_OFFSET)        & PE_ISRC_STIME_LT));
            unsigned int isnkThresholdHw(round(isnkThresholds[idx]/PE_ISNK_STIME_THRESHOLD_LSB));
            unsigned int isnkGteqHw(round(isnkGteqs[idx]/PE_ISNK_STIME_GTEQ_LSB));
            unsigned int isnkLtHw(round(isnkLts[idx]/PE_ISNK_STIME_LT_LSB));
            reg.write(PE_ISNK_STIME_P, idx);
            reg.write(PE_ISNK_STIME,
                ((isnkThresholdHw << PE_ISNK_STIME_THRESHOLD_OFFSET) & PE_ISNK_STIME_THRESHOLD) |
                ((isnkGteqHw      << PE_ISNK_STIME_GTEQ_OFFSET)      & PE_ISNK_STIME_GTEQ)      |
                ((isnkLtHw        << PE_ISNK_STIME_LT_OFFSET)        & PE_ISNK_STIME_LT));
            unsigned int fv0ThresholdHw(round(fv0Thresholds[idx]/PE_FV0_STIME_THRESHOLD_LSB));
            unsigned int fv0GteqHw(round(fv0Gteqs[idx]/PE_FV0_STIME_GTEQ_LSB));
            unsigned int fv0LtHw(round(fv0Lts[idx]/PE_FV0_STIME_LT_LSB));
            reg.write(PE_FV0_STIME_P, idx);
            reg.write(PE_FV0_STIME,
                ((fv0ThresholdHw << PE_FV0_STIME_THRESHOLD_OFFSET) & PE_FV0_STIME_THRESHOLD) |
                ((fv0GteqHw      << PE_FV0_STIME_GTEQ_OFFSET)      & PE_FV0_STIME_GTEQ)      |
                ((fv0LtHw        << PE_FV0_STIME_LT_OFFSET)        & PE_FV0_STIME_LT));
        }
    }

    // reset switches related registers
    {
        // accessing per pin registers so use setResource vs. setRegisterBus
        using namespace PHX_PD3x::SEG1::PD3;
        reg.setResource(_myBus.getRsrcId()); // Talk to all channels
        reg.write(CPSW_ST0,
            CPSW_ST0_GND_SENSE4_WE     | CPSW_ST0_GND_SENSE3_WE | CPSW_ST0_GND_SENSE2_WE | CPSW_ST0_GND_SENSE1_WE |
            CPSW_ST0_CAL_SENSE4_WE     | CPSW_ST0_CAL_SENSE3_WE | CPSW_ST0_CAL_SENSE2_WE | CPSW_ST0_CAL_SENSE1_WE |
            CPSW_ST0_BD_CAL_MON_REF_WE | CPSW_ST0_BD_CAL_MON_WE | CPSW_ST0_CAL_HS_TIE_WE | CPSW_ST0_CDAC_TIE_WE   |
            CPSW_ST0_GS4_TIE_WE        | CPSW_ST0_GS3_TIE_WE    | CPSW_ST0_GS2_TIE_WE    | CPSW_ST0_GS1_TIE_WE);
        reg.write(CPSW_ST1,
            CPSW_ST1_953KS_WE | CPSW_ST1_200KS_WE | CPSW_ST1_47K5S_WE | CPSW_ST1_10K2S_WE |
            CPSW_ST1_2K37S_WE | CPSW_ST1_499RS_WE | CPSW_ST1_100RS_WE | CPSW_ST1_24R9S_WE |
            CPSW_ST1_953KF_WE | CPSW_ST1_200KF_WE | CPSW_ST1_47K5F_WE | CPSW_ST1_10K2F_WE |
            CPSW_ST1_2K37F_WE | CPSW_ST1_499RF_WE | CPSW_ST1_100RF_WE | CPSW_ST1_24R9F_WE);
        reg.write(CPSW_ST2,
            CPSW_ST2_CDAC4_CF4_WE | CPSW_ST2_CDAC3_CF3_WE | CPSW_ST2_CDAC2_CF2_WE | CPSW_ST2_CDAC1_CF1_WE |
            CPSW_ST2_CDAC4_HS_WE  | CPSW_ST2_CDAC3_HS_WE  | CPSW_ST2_CDAC2_HS_WE  | CPSW_ST2_CDAC1_HS_WE  |
            CPSW_ST2_CX_39_WE     | CPSW_ST2_CX_38_WE     | CPSW_ST2_K_F3_WE      | CPSW_ST2_K_F2_WE      |
            CPSW_ST2_K_F1_WE      | CPSW_ST2_K_F0_WE      | CPSW_ST2_R_2P5V_WE    | CPSW_ST2_R_0V_WE);
        reg.write(CPSW_ST3,
            CPSW_ST3_GND_LS_WE | CPSW_ST3_R_COM_LS_WE | CPSW_ST3_CDAC_HS_WE | CPSW_ST3_CDAC_HR_WE |
            CPSW_ST3_CX_51_WE  | CPSW_ST3_CX_50_WE    | CPSW_ST3_CX_49_WE   | CPSW_ST3_CX_48_WE);
        reg.write(CHSW_STATE, CHSW_STATE_K_ADC_WE | CHSW_STATE_K_PMU_WE);
        reg.write(ADCREF_SW, ADCREF_SW_HRNG_WE | ADCREF_SW_GND_DGS_WE);
        reg.write(CPSW_CSR, CPSW_CSR_PROG);
        reg.write(CHSW_CSR, CHSW_CSR_PROG);
    }

    {
        // accessing per pin registers so use setResource vs. setRegisterBus
        using namespace PHX_PD3x::SEG1::PD3;
        Core::Resource rsrc(_myBus.getRsrcId());
        reg.setResource(rsrc); // Talk to all channels

        // Set Iload adjustment factor.
        int const ilAdjCmd(buildPmuCmd(1, 1, 1, 0, 0, 1));
        int const IL_ADJ_WE(1 << 6);
        int const IL_ADJ(0x5); // 0.8 from nominal
        int const IL_ADJ_OFFSET(3);
        int const cmdDataIlAdj(IL_ADJ_WE | (IL_ADJ << IL_ADJ_OFFSET));
        reg.write(PE_SPI_WDAT, cmdDataIlAdj);
        reg.write(PE_SPI_CMD, ilAdjCmd);
        waitStatus(rsrc.getRegisterBus(), "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        // In short term for Mt Evans, initialize compensation to "on=1" on the bp-Cap-en bit all the time.
        // don't care on Triton since it doesn't exist
        int const bpCapEnCmd(buildPmuCmd(1, 1, 1, 0, 0, 0));
        int const BP_CAP_EN_WE(1 << 15);
        int const BP_CAP_EN(0x1);
        int const BP_CAP_EN_OFFSET(14);
        int const cmdData(BP_CAP_EN_WE | (BP_CAP_EN << BP_CAP_EN_OFFSET));
        reg.write(PE_SPI_WDAT, cmdData);
        reg.write(PE_SPI_CMD, bpCapEnCmd);
        waitStatus(rsrc.getRegisterBus(), "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        // Set a default Vmid to 1V for 12.5 compliance mode.
        int const vmidCmd(buildPmuCmd(1, 1, 1, 1, 0, 2));
        int const VMID_WE(1 << 4);
        int const VMID_MODE1(0x1);
        int const VMID_OFFSET(0);
        int const cmdDataVmid(VMID_WE | (VMID_MODE1 << VMID_OFFSET));
        reg.write(PE_SPI_WDAT, cmdDataVmid);
        reg.write(PE_SPI_CMD, vmidCmd);
        waitStatus(rsrc.getRegisterBus(), "PMU_SPI_BUSY", Core::HwStatus::IsClear, 10000);

        // wait 10 ms for ADC to stabilize
        reg.waitForTag(reg.getTag(10000));
    }
}

//-----------------------------------------------------------------------
// Returns true is an error was detected
bool PD3xModuleSection::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    if (reg.isSimMode()) return false;

    reg.setRegisterBus(_myBus);

    // Process error status
    std::ostringstream detail;

    // Look for Busy vs. Error
    using namespace PHX_PD3x::SEG1::PD3;
    unsigned int status(reg.read(STATUS)); // Read the raw status
    unsigned int bitfields(STATUS_CNV_ERR | STATUS_TRIG_ERR | STATUS_PLL_ERR | STATUS_BIST_ERR | STATUS_TGERR | STATUS_PSERR);
    bool retVal(false);

    if (status & bitfields) {
        detail << getName() << " (";
        detail << " BRDERR(0x" << std::hex << status << std::dec << "):" << std::endl;
        if ( (status & STATUS_CNV_ERR)) {
            detail << "           CNV_ERR" << std::endl;
            reg.write(MEASURE_CSR, MEASURE_CSR_CNV_ERR);
        }
        if ( (status & STATUS_TRIG_ERR)) {
            detail << "           TRIG_ERR" << std::endl;
            reg.write(MEASURE_CSR, MEASURE_CSR_TRIG_ERR);
        }
        if ( (status & STATUS_PLL_ERR)) {
            detail << "           PLL_ERR"  << std::endl;
            reg.write(STATUS, STATUS_PLL_ERR);
        }
        if ( (status & STATUS_BIST_ERR)) detail << "           BIST_ERR" << std::endl;
        if ( (status & STATUS_TGERR)) {
            detail << "           TGERR (";
            unsigned int tg_status(reg.read(TG_CSR)); // Read the TG error status
            if (tg_status & TG_CSR_SAW_ERR) detail << " SAW_ERR";
            if (tg_status & TG_CSR_SERR)    detail << " TGSTB_ERR";
            if (tg_status & TG_CSR_TSUERR)  detail << " TSUERR";
            detail << " )" << std::endl;
            reg.write(TG_CSR, TG_CSR_SAW_ERR | TG_CSR_SERR | TG_CSR_TSUERR); // Clear the TG error status
        }
        if ( (status & STATUS_PSERR)) {
            detail << "           PSERR (";
            unsigned int vgen_status(reg.read(VGEN_CSR)); // Read the VGEN error status
            if (vgen_status & VGEN_CSR_ADR_ERR)   detail << " ADR_ERR";
            if (vgen_status & VGEN_CSR_CACHE_ERR) detail << " CACHE_ERR";
            if (vgen_status & VGEN_CSR_FRM_ERR)   detail << " FRM_ERR";
            if (vgen_status & VGEN_CSR_JSR_ERR)   detail << " JSR_ERR";
            if (vgen_status & VGEN_CSR_RET_ERR)   detail << " RET_ERR";
            if (vgen_status & VGEN_CSR_LPH_ERR)   detail << " LPH_ERR";
            if (vgen_status & VGEN_CSR_LPT_ERR)   detail << " LPT_ERR";
            if (vgen_status & VGEN_CSR_SEQ_ERR)   detail << " SEQ_ERR";
            if (vgen_status & VGEN_CSR_MTCH_ERR)  detail << " MTCH_ERR";
            if (vgen_status & VGEN_CSR_FRMTO_ERR) detail << " FRMTO_ERR";
            detail << " )" << std::endl;
            // Clear the VGEN error status
            reg.write(VGEN_CSR, VGEN_CSR_ADR_ERR | VGEN_CSR_CACHE_ERR | VGEN_CSR_FRM_ERR | VGEN_CSR_JSR_ERR | VGEN_CSR_RET_ERR | VGEN_CSR_LPH_ERR | VGEN_CSR_LPT_ERR | VGEN_CSR_SEQ_ERR | VGEN_CSR_MTCH_ERR | VGEN_CSR_FRMTO_ERR);
        }
        estat.insertError(getSlotId(), 0x40000010, detail.str());

        retVal = true;
    }
    return retVal;
}

// PD3xTimer utility

PD3xTimer::PD3xTimer()
{
    resetTimer();
}

// Static method for access to manager.
PD3xTimer &PD3xTimer::Reference() 
{
    static PD3xTimer *self(new PD3xTimer); // Compiler assure thread-safe one-time creation.
    return *self;
}

void PD3xTimer::startTimer()
{
    gettimeofday(&m_startTime, NULL);
}

// elapse time is in seconds
double PD3xTimer::elapseTime() const
{
    timeval stopTime;
    gettimeofday(&stopTime, NULL);
    double elapsedTime;
    elapsedTime = (double)( stopTime.tv_sec - m_startTime.tv_sec ) +
        ( (double)( stopTime.tv_usec - m_startTime.tv_usec ) * 1e-6 ); // us to sec
    return elapsedTime;
}

void PD3xTimer::resetTimer()
{
    m_startTime.tv_sec = 0;
    m_startTime.tv_usec = 0;
}
