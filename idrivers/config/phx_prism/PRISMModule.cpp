/****************************************************************************\
* (c) Copyright 2018-2019, LTX-Credence Corporation                          *
*   This computer program includes Confidential, Proprietary Information and *
*   is a trade secret of LTX-Credence. Unless otherwise agreed to in writing *
*   by LTX-Credence, you have no license to use or exploit this program, and *
*   all use, disclosure, and/or reproduction is prohibited unless authorized *
*   in writing by an officer of LTX-Credence. All Rights Reserved.           *
\****************************************************************************/
#include "PRISMModule.h" // 1st include to assure can compile standalone.
#include "config/phx_prism/PRISMGlobals.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiRegisterBus.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "config/infrastructures/PhxInfrastruc/databus/CpiTestSupport.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PRISM.h"

using namespace LTXC;
using namespace LTXC::PHX_PRISM;

namespace {
    unsigned const SRC_REL_RNG_SEL_DISCONNECT(0x3u); // Disconnect (all switches are open)
    unsigned const SMP_ADR_ADR_HALF(0x04000000); // dig memory half point reserved for 2nd channel (lower half reserved for 1st channel)
}

PRISMModuleSection::PRISMModuleSection(const Core::InstrumentInfo &iInfo, Core::RegisterBus &rBus) :
    InstrumentModule(iInfo, rBus.getName(false)),
    _myFpga(iInfo, UTL_PHX_MODULE_PRISM),
    _myBus(rBus)
{
    registerFpga(_myFpga);

    // Only create poller items if FPGA is alive.
    // Register named poller registers. These are read about once every 500ns.
    // If multiple registers are read, each adds another 500ns to loop time.
    // multiple status checks from 1 register handled in 1 read cycle.
    using namespace PHX_PRISM::SEG1::PRISM;
    Phoenix::CpiRegBus &mir(static_cast<Phoenix::CpiRegBus &>(_myBus.wrappedBus()));
    iSrcBusy       = mir.registerStatusItem("SRC_BUSY",        Core::HwStatus::Busy,  STAT, STAT_SRC_BUSY,         0, true);
    iSrcSeqBusy    = mir.registerStatusItem("SRC_SEQ_BUSY",    Core::HwStatus::Busy,  STAT, STAT_SRC_SPI_BUSY,     0, true);
    iSrcSeqErr     = mir.registerStatusItem("SRC_SEQ_ERR",     Core::HwStatus::Error, STAT, STAT_SRC_SEQ_ERR,      0, true);
    iConnectBusy   = mir.registerStatusItem("CONNECT_BUSY",    Core::HwStatus::Busy,  STAT, STAT_DUT_CON_BUSY,     0, true);
    iSrcAsfUnfOvf  = mir.registerStatusItem("SRC_ASF_UNF_OVF", Core::HwStatus::Error, STAT, STAT_DDS_ASF_UNF_OVF,  0, true);
    iCalUnfOvf     = mir.registerStatusItem("CAL_UNF_OVF",     Core::HwStatus::Error, STAT, STAT_CAL_UNF_OVF,      0, true);
    iDigVcmBusy    = mir.registerStatusItem("DIG_DAC_BUSY",    Core::HwStatus::Busy,  STAT, STAT_DIG_CAL_DAC_BUSY, 0, true);
    iSrcVcmBusy    = mir.registerStatusItem("SRC_DAC_BUSY",    Core::HwStatus::Busy,  STAT, STAT_SRC_CAL_DAC_BUSY, 0, true);
    iDigOverflow   = mir.registerStatusItem("DIG_OVERFLOW",    Core::HwStatus::Error, STAT, STAT_OVR1 | STAT_OVR0, 0, true);
    iDigBusy       = mir.registerStatusItem("DIG_BUSY",        Core::HwStatus::Busy,  STAT, STAT_DSP1_CUR | STAT_DSP0_CUR, 0x0, true);
    iDigDdsBusy    = mir.registerStatusItem("DIG_DDS_BUSY",    Core::HwStatus::Busy,  STAT, STAT_DDS_BUSY, 0, true);
    iClockBusy     = mir.registerStatusItem("CLOCK_BUSY",      Core::HwStatus::Busy,  STAT, STAT_LOCK_HS_ERR | STAT_LOCK_ERR, 0, true);
    iDdrBusy       = mir.registerStatusItem("DDR_BUSY",        Core::HwStatus::Busy,  STAT, STAT_DDR_BUSY,         0, true);
    mir.registerStatusItem("DIG_BUSY0", Core::HwStatus::Busy, STAT, STAT_DSP0_CUR, 0x0, true);
    mir.registerStatusItem("DIG_BUSY1", Core::HwStatus::Busy, STAT, STAT_DSP1_CUR, 0x0, true);
}

PRISMModuleSection::~PRISMModuleSection()
{
    // Intentionally left empty
}

void PRISMModuleSection::finalizeConstruction(Core::JTagDevice *jtagDevicePtr)
{
    // Register the JTAG devide to module, only if valid
    if (jtagDevicePtr) {
        // Construct our JTag chain.
        //  This jtag device handle is used to program the FPGA.
        _myFpga.setJTagDevice(*jtagDevicePtr);
    }
}

void PRISMModuleSection::addTestRegisters(Core::TestSupport::RegisterSet & /*rset*/) const
{
    using namespace Core::TestSupport;
    // No capture register thus no need to add any extra PRISM register test here
    // The register CPIN::FPGA_DIAG is already covered in CPInativeModule.cpp.
}

void PRISMModuleSection::addTestHydrants(Core::TestSupport::HydrantSet &hset) const
{
    using namespace Core::TestSupport;
    Phoenix::TestSupport::SegBusRegRsrcIter *rtr(new Phoenix::TestSupport::SegBusRegRsrcIter(getInstrTypeInfo(), 1));

    // The Lfsr hydrant CPIN::SBUS_LFSR is already covered in CPInativeModule.cpp.
    using namespace PHX_PRISM::SEG1::PRISM; // Set to FPGA register space.
    RegisterObj proDat(getInstrTypeInfo(), "PROFILE", SRC_TONE_SEQ_DATA, RegisterObj::MemoryPort,
                       _myBus.getRegisterTable().getReg(SRC_TONE_SEQ), 0, rtr);
    RegisterObj proPtr(getInstrTypeInfo(), "PROFILE", SRC_TONE_SEQ_P_ADDR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                       _myBus.getRegisterTable().getReg(SRC_TONE_SEQ_P), 0, rtr);
    HydControlReg proHyd(new BasicMemAddrReg(proPtr, SRC_TONE_SEQ_P_ADDR));
    hset.insert(TestHydrant("PROFILE_TONE", proDat, proHyd));

    RegisterObj memDat(getInstrTypeInfo(), "MEMDAT", MEMDAT_DAT, RegisterObj::MemoryPort,
                       _myBus.getRegisterTable().getReg(MEMDAT), 0, rtr);
    RegisterObj memPtr(getInstrTypeInfo(), "MEMDAT", MEMDAT_P_ADR, RegisterObj::AddrPointer+RegisterObj::DoNotTest,
                       _myBus.getRegisterTable().getReg(MEMDAT_P), 0, rtr);
    HydControlReg memHyd(new BasicMemAddrReg(memPtr, MEMDAT_P_ADR));
    hset.insert(TestHydrant("MEMDAT_CAPT", memDat, memHyd));
}

//--------------------------------------------------------------------------
// Confirms communication to all FPGAs and CPLDs which are dynamically loaded during system startup.
bool PRISMModuleSection::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(false);
    if (_state >= Configured) {
        Core::Register &reg(hwc.getRegister());
        using namespace PHX_PRISM::SEG1::CPIN; // Set to Segment1 fpga rev info..
        reg.setRegisterBus(_myBus);
        reg.write(FPGA_DIAG, 0xa382);         // Try to talk to FPGA fpga regs.
        unsigned int hwr1 = reg.read(FPGA_REV);
        unsigned int dbg1 = reg.read(FPGA_DIAG);
        reg.write(FPGA_DIAG, 0xdb91);
        unsigned int hwr2 = reg.read(FPGA_REV);
        unsigned int dbg2 = reg.read(FPGA_DIAG);
        alive = ((hwr1 == hwr2) &&
                 ((dbg1 & 0xffff) == 0xa382) &&
                 ((dbg2 & 0xffff) == 0xdb91));
    }
    if (str) *str << getStateString(alive);
    return alive || hwc.isSimMode();
}

//--------------------------------------------------------------------------
// Finalize the config (occurs 1 time object instance).
void PRISMModuleSection::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do no redo other than first time.
    // Issue a reset on our external interface, Not the HW / Instrument itself.
    Core::Register &reg(hwc.getRegister());
    static_cast<Phoenix::CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);

    if (isAlive(hwc)) {
        _state = IsAlive; // Set the FPGA Design rev to allow for SW revision checking.
        reg.setRegisterBus(_myBus);
        using namespace PHX_PRISM::SEG1::CPIN; // Set to our segment Bus.
        unsigned int designRev(reg.read(FPGA_REV));
        unsigned int pureRev(designRev & (FPGA_REV_MAJOR | FPGA_REV_MINOR));
        setFpgaDesignRev(_myFpga, designRev, pureRev);
    }
    else if (_state != NeedsFpga) // Let NeedsFpga state remain if already set.
        _state = ConfigError;
}

//-----------------------------------------------------------------------
// Initalize the FPGA (may occur multiple times after power-on).
void PRISMModuleSection::selfInit(Core::HWContext &hwc)
{
    using namespace PHX_PRISM::SEG1::PRISM;
    Core::Register &reg(hwc.getRegister());
    Phoenix::CpiStatusPooler status(hwc, "SRC_BUSY,SRC_SEQ_BUSY,CONNECT_BUSY,DIG_DAC_BUSY,SRC_DAC_BUSY,DIG_BUSY,DIG_DDS_BUSY,CLOCK_BUSY,DDR_BUSY");

    Core::Resource rsrc(_myBus.getRsrcId()); // all rsrcs of current segment
    Core::Resource rsrcAwg(UTL_PHX_HWTYPE_AWGPRISM);
    rsrcAwg &= rsrc; // ok if all awgprism rsrcs, not faster if mod4
    Core::Resource rsrcDig(UTL_PHX_HWTYPE_DIGPRISM);
    rsrcDig &= rsrc;

    if ("Seg0" == _myBus.getName(false)) { // Do it for seg0 only
        reg.setRegisterBus(_myBus);
        using namespace PHX_PRISM::SEG0::CPIN;
        reg.write(CALBUS, CALBUS_HF_WE | CALBUS_HS_WE | CALBUS_LF_WE | CALBUS_LS_WE); // open all backplane relays
    }

    if ("Seg1" == _myBus.getName(false)) { // Do it for seg1 only
        reg.setRegisterBus(_myBus);
        reg.write(DDSDAT0, (0x99 << DDSDAT0_DAT_OFFSET) & DDSDAT0_DAT); // SDO active, set to 4-wires mode
        reg.write(DDSDAT1, (0x00 << DDSDAT1_DAT_OFFSET) & DDSDAT1_DAT);
        reg.write(DDSINST, DDSINST_INST_WE | ((0x10 << DDSINST_INST_OFFSET) & DDSINST_INST));
        reg.write(RST, RST_SRC_DDS_PWD_WE); // power up awg dds

        using namespace PHX_PRISM::SEG1::CPIN;
        unsigned safeStateGPIO = (GPIO_GPIO1_WE | GPIO_GPIO2_WE) | // open gpio1 and gpio2
                                 (GPIO_GPIO3_WE | GPIO_GPIO3_WDAT | GPIO_GPIO3_RX) | // close gpio3 (LF)
                                 (GPIO_GPIO4_WE | GPIO_GPIO4_WDAT | GPIO_GPIO4_RX) | // close gpio4 (HF)
                                 (GPIO_GPIO5_WE | GPIO_GPIO5_WDAT | GPIO_GPIO5_RX);  // close gpio5 (GND)
        reg.write(GPIO, safeStateGPIO); // short gpio relays (only seg 1 because these are per-board)
    }

    reg.setResource(rsrcAwg);
    reg.write(RST, RST_SRC_DDS_PWD_WE); // power up awg dds

    // disable triggers, disarm, disable tone seq
    // no need to clear status/error bits as they are cleared at start time
    reg.write(SRC_CSR, (SRC_CSR_BP_NEXT_EN_WE | ((SRC_CSR_BP_NEXT_EN_RESET << SRC_CSR_BP_NEXT_EN_OFFSET) & SRC_CSR_BP_NEXT_EN) |
                        SRC_CSR_BP_START_EN_WE | ((SRC_CSR_BP_START_EN_RESET << SRC_CSR_BP_START_EN_OFFSET) & SRC_CSR_BP_START_EN) |
                        SRC_CSR_ARM_WE | ((SRC_CSR_ARM_RESET << SRC_CSR_ARM_OFFSET) & SRC_CSR_ARM) |
                        SRC_CSR_TONE_EN_WE | ((SRC_CSR_TONE_EN_RESET << SRC_CSR_TONE_EN_OFFSET) & SRC_CSR_TONE_EN)));
    reg.write(SRC_TONE_SEQ_CTRL, (SRC_TONE_SEQ_CTRL_NUM_STEPS_WE | ((SRC_TONE_SEQ_CTRL_NUM_STEPS_RESET << SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET) & SRC_TONE_SEQ_CTRL_NUM_STEPS) |
                                  SRC_TONE_SEQ_CTRL_STRT_ADDR_WE | ((SRC_TONE_SEQ_CTRL_STRT_ADDR_RESET << SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET) & SRC_TONE_SEQ_CTRL_STRT_ADDR)));
    reg.write(SRC_VOS_DAC_REF, (SRC_VOS_DAC_REF_VAL_RESET << SRC_VOS_DAC_REF_VAL_OFFSET) & SRC_VOS_DAC_REF_VAL);
    reg.write(SRC_VCM_DAC_REF1, (SRC_VCM_DAC_REF1_VAL_RESET << SRC_VCM_DAC_REF1_VAL_OFFSET) & SRC_VCM_DAC_REF1_VAL);
    reg.write(SRC_VCM_DAC_REF2, (SRC_VCM_DAC_REF2_VAL_RESET << SRC_VCM_DAC_REF2_VAL_OFFSET) & SRC_VCM_DAC_REF2_VAL);
    reg.write(SRC_REL, SRC_REL_RNG_SEL_WE | ((SRC_REL_RNG_SEL_DISCONNECT << SRC_REL_RNG_SEL_OFFSET) & SRC_REL_RNG_SEL));

    reg.setResource(rsrcDig);
    reg.write(RST, RST_DSP_CLK_ENA_WE | RST_DSP_CLK_ENA);
    reg.write(CPU, (CPU_START_TRG_WE | ((CPU_START_TRG_RESET << CPU_START_TRG_OFFSET) & CPU_START_TRG) |
                    CPU_TRG_WE | ((0x02 << CPU_TRG_OFFSET) & CPU_TRG))); // stop dig
    reg.write(HBDIG_P2, HBDIG_P2_HBP_WE); // disable PAx AC+ features
    reg.write(UTP_TRIG, UTP_TRIG_ENA_WE); // disable utp sync

    reg.write(GLBLMODE, (GLBLMODE_PRND_UTP_OFF_WE | GLBLMODE_PRND_UTP_OFF |   // disable pseudo random generator for UTP
                         GLBLMODE_PRND_DEYE_OFF_WE | GLBLMODE_PRND_DEYE_OFF | // disable pseudo random generator
                         GLBLMODE_DEC_PWR_WE | // just reset envelope power decimation stage
                         GLBLMODE_ADCLS_PWD_WE | GLBLMODE_ADCLS_PWD | // power down both ADC LS
                                           // no need to init ADC400 (hardwired in fpga)
                         GLBLMODE_DEC_WE | // just reset decimation stage, this is used, DSPDAT_CSR_DECIM is not used
                         GLBLMODE_CPLX_WE)); // real mode (not complex)
    reg.write(ADCHSCSR, ADCHSCSR_RST_WE); // ADCHS needs to be reset / powered up
    reg.write(DSPDAT_CSR, (DSPDAT_CSR_DECIM_WE | // reset decimation stage, this is not used, GLBLMODE_DEC is used instead
                           DSPDAT_CSR_DDC_ENA_WE | // disable ddc
                           DSPDAT_CSR_FILT_ENA_WE | // disable FIR
                           DSPDAT_CSR_MEM_CMPL_WE | // capture in real (not complex)
                           DSPDAT_CSR_LPRB_WE | // disable low precision
                           DSPDAT_CSR_DIVBY_WE | ((DSPDAT_CSR_DIVBY_RESET << DSPDAT_CSR_DIVBY_OFFSET) & DSPDAT_CSR_DIVBY)));
    reg.write(EVENT, (EVENT_MB_MODE_WE  | ((1 << EVENT_MB_MODE_OFFSET) & EVENT_MB_MODE) |  // Enable MB_MODE, per Rev 0.61. This might change to default to 1 in future FS revision.
                      EVENT_STOP_EN_WE  | EVENT_STOP_SEL_WE |
                      EVENT_ARM_EN_WE   | EVENT_ARM_SEL_WE |
                      EVENT_START_EN_WE | EVENT_START_SEL_WE)); // disable events

    reg.write(REL_CHN, (REL_CHN_FLTR_BP_300_BYP_WE | REL_CHN_FLTR_BYP_OUT |
                        REL_CHN_FLTR_BP_120_BYP_WE | REL_CHN_FLTR_BYP_IN | // TODO is this correct for default (bypass or default LPF)?
                        REL_CHN_ADC_SEL_WE | REL_CHN_ADC_400 |
                        REL_CHN_COAX_IFCD_WE |
                        REL_CHN_COAX_IFAB_WE));
    reg.write(TUNE_H, (TUNE_H_DATH_RESET << TUNE_H_DATH_OFFSET) & TUNE_H_DATH);
    reg.write(TUNE_L, (TUNE_L_DATL_RESET << TUNE_L_DATL_OFFSET) & TUNE_L_DATL);
    reg.write(DIG_VCM_DAC_REF1, (DIG_VCM_DAC_REF1_VAL_RESET << DIG_VCM_DAC_REF1_VAL_OFFSET) & DIG_VCM_DAC_REF1_VAL);
    reg.write(DIG_VCM_DAC_REF2, (DIG_VCM_DAC_REF2_VAL_RESET << DIG_VCM_DAC_REF2_VAL_OFFSET) & DIG_VCM_DAC_REF2_VAL);
    reg.write(DIG_REL, (DIG_REL_VCM_BAL_WE | ((DIG_REL_VCM_BAL_RESET << DIG_REL_VCM_BAL_OFFSET) & DIG_REL_VCM_BAL) |
                        DIG_REL_TERM_WE | ((DIG_REL_TERM_RESET << DIG_REL_TERM_OFFSET) & DIG_REL_TERM) | // def = 50 Ohm
                        DIG_REL_GAIN_CTL_WE | ((DIG_REL_GAIN_CTL_RESET << DIG_REL_GAIN_CTL_OFFSET) & DIG_REL_GAIN_CTL)));

    // initialize sample address to 0 for 1st channel, midpoint for 2nd channel
    reg.write(SMP_ADR, (SMP_ADR_ADR_RESET << SMP_ADR_ADR_OFFSET) & SMP_ADR_ADR);
    Core::Resource rsrcDig2(PRISM_DIG_CHAN2_RESOURCE_GROUP);
    rsrcDig2 &= rsrcDig;
    reg.setResource(rsrcDig2);
    reg.write(SMP_ADR, (SMP_ADR_ADR_HALF << SMP_ADR_ADR_OFFSET) & SMP_ADR_ADR);

    // Put all rsrc to DUT_safe_mode
    reg.setResource(rsrc); //TODO filter to dsp rsrcs?
    reg.write(CAL_REL, (CAL_REL_CAL_LO_WE | CAL_REL_CAL_LO) | (CAL_REL_CAL_HI_WE | CAL_REL_CAL_HI)); // close cal relays
    reg.write(DUT_CONNECT, DUT_CONNECT_DUT_CON_WE | ((DUT_CONNECT_DUT_CON_RESET << DUT_CONNECT_DUT_CON_OFFSET) & DUT_CONNECT_DUT_CON));
    reg.write(VCM_CONNECT, VCM_CONNECT_VCM_ALT_WE | ((VCM_CONNECT_VCM_ALT_RESET << VCM_CONNECT_VCM_ALT_OFFSET) & VCM_CONNECT_VCM_ALT) |
              VCM_CONNECT_VCM_CON_WE | ((VCM_CONNECT_VCM_CON_RESET << VCM_CONNECT_VCM_CON_OFFSET) & VCM_CONNECT_VCM_CON));

    // Reset Segbus Interface to attach to FPGA, Issue a reset on our external interface, Not the HW / Instrument itself.
    //static_cast<CpiRegBus &>(_myBus.wrappedBus()).resetExternalInterface(reg);

    status.append(reg, 100000);
    selfReset(hwc);
}

//--------------------------------------------------------------------------
void PRISMModuleSection::selfReset(Core::HWContext &hwc)
{
    // Intentionally left empty
}

//--------------------------------------------------------------------------
bool PRISMModuleSection::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    if (iSrcBusy->isClear()       &&
        iSrcSeqBusy->isClear()    &&
        iSrcSeqErr->isClear()     &&
        iConnectBusy->isClear()   &&
        iSrcAsfUnfOvf->isClear()  &&
        iCalUnfOvf->isClear()     &&
        iDigVcmBusy->isClear()    &&
        iSrcVcmBusy->isClear()    &&
        iDigOverflow->isClear()   &&
        iDigBusy->isClear()       &&
        iDigDdsBusy->isClear()    &&
        iClockBusy->isClear()     &&
        iDdrBusy->isClear())
        return false; // Exit if no errs to process

    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    if (reg.isSimMode()) return false;

    reg.setRegisterBus(_myBus); // write all pins per segment on per pin registers

    using namespace PHX_PRISM::SEG1::PRISM;
    unsigned int status(reg.read(STAT)); // Read the raw status

    // Process error status
    std::ostringstream detail;
    detail << _myBus.getName(false) << ": PRISMERR(0x" << std::hex << status << std::dec << "):";
    // Try to clear Items that can be cleared
    if (status & STAT_SRC_SEQ_ERR) {
        detail << " FTW";
        reg.write(SRC_CSR, SRC_CSR_DDS_FREQ_OVR); // Clear the current DDS FTW overrange error status
    }
    if (status & STAT_DDS_ASF_UNF_OVF) {
        detail << " DDS_ASF_UNF_OVF";
        reg.write(SRC_CSR, SRC_CSR_DDS_ASF_CAL_UNF_OVF); // clear ASF underflow/overflow
    }
    if (status & STAT_CAL_UNF_OVF) {
        detail << " CAL_UNF_OVF";
        reg.write(CAL_CSR, CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF | CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF | // clear SRC underflow/overflow
                           CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF | CAL_CSR_DIG_ADC_COR_UNF_OVF);     // clear DIG underflow/overflow
    }
    if (status & (STAT_OVR0 | STAT_OVR1)) {
        detail << " DIG_OVERFLOW";
        reg.write(DSP_CSR, DSP_CSR_OVR); // clear DIG overrange flag
    }
    if (status & STAT_SRC_BUSY)         detail << " SRC";
    if (status & STAT_SRC_SPI_BUSY)     detail << " SRC_SPI";
    if (status & STAT_DUT_CON_BUSY)     detail << " DUT_CON";
    if (status & STAT_DIG_CAL_DAC_BUSY) detail << " DIG_CAL_DAC";
    if (status & STAT_SRC_CAL_DAC_BUSY) detail << " SRC_CAL_DAC";
    if (status & STAT_LOCK_HS_ERR)      detail << " DIG_HS_CLOCK";
    if (status & STAT_LOCK_ERR)         detail << " 100MHz_CLOCK";
    if (status & STAT_DDR_BUSY)         detail << " DDR";

    estat.insertError(getSlotId(), 0x40000010, detail.str());

    return true;
}

//--------------------------------------------------------------------------
