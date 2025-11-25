/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RAVEN_SrcMuxModule.h" // Assure can compile standalone.
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_MonitorSupport.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>
#include <numeric>

#include "registers/RAVENBrick.h" // For module registers.

using namespace LTXC;
using Xseries::RAVEN_SrcMuxModule;

//------------------------------------------------------------------------------------------------
RAVEN_SrcMuxModule::RAVEN_SrcMuxModule(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id)
{
}

RAVEN_SrcMuxModule::~RAVEN_SrcMuxModule()
{
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
namespace {
    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    // ADC is AD7949 14 bit 250kSPS 8 channel. 
    // Fpga/Cpld converts register read/write to SPI transfer to ADC device transparently.
    // Use TokenCodeSet to keep track of the different monitor ID's
    // The integer ID has a direct one-to-one mapping with RF_PORT_MONITOR enum values from IDriver/Diag area.
    using namespace RAVEN_BRICK::RAVEN_ONLY::RF;
    class MonitorInfo {
        Cosmos::TokenCodeSet _monitorTSet;
        Xseries::RF_MonitorCode _monCode0b;
        Xseries::RF_MonitorCode _monCode0a;
        Xseries::RF_MonitorCode _monCode02;
        Xseries::RF_MonitorCode _monCode00;
        Xseries::RF_MonitorCode _monCode09;
        //Xseries::RF_MonitorCode _monCode05;
        //Xseries::RF_MonitorCode _monCode06;
        Xseries::RF_MonitorCode _monCode03;
        //Xseries::RF_MonitorCode _monCode07;
        Xseries::RF_MonitorCode _monCodeff;

        MonitorInfo():
            //             name         id    tokenSet      desc       mux  channel  scale  offset  detector
            _monCode0b( "Det1_Vout",   0x0b, _monitorTSet, "Adc - In0", 0,   0,       1.0 ,   0.0, DET_ENA_DETECT_1 ), // ANA_DET_RF_VOUT_1
            _monCode0a( "Vdd_Amp2",    0x0a, _monitorTSet, "Adc - In1", 0,   1,       0.05,   0.0,                0 ), // VDD_AMP2_P11V_MON
            _monCode02( "Det_Temp1",   0x02, _monitorTSet, "Adc - In2", 0,   2,     500.0 ,-275.0, DET_ENA_DETECT_1 ), // ANA_DET_TEMP_1
            _monCode00( "RF_Vout",     0x00, _monitorTSet, "Adc - In3", 0,   3,       1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_VOUT_DET_2
            _monCode09( "Vdd_Amp1",    0x09, _monitorTSet, "Adc - In4", 0,   4,       0.05,   0.0,                0 ), // VDD_AMP1_P11V_MON
            //_monCode05( "Mon_3P3B2",   0x05, _monitorTSet, "Adc - In5", 0,   5,       1.0 ,   0.0,                0 ), // P3.3V_B2_MON
            //_monCode06( "Mon_3P3B3",   0x06, _monitorTSet, "Adc - In6", 0,   6,       1.0 ,   0.0,                0 ), // P3.3V_B3_MON
            _monCode03( "Mux_Temp2",   0x03, _monitorTSet, "Adc - In7", 0,   7,     100.0 , -50.0,                0 ), // TMP36GRT-Temp
            //_monCode07( "Mux_P10V",    0x07, _monitorTSet, "Adc - In0", 0,   0,       0.5 ,   0.0,                0 ), // ?? Legacy driver.
            _monCodeff( "ADC_Temp",    0xff, _monitorTSet, "ADC Temp",  0,   8,    1000.0 ,-258.0,                0 )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monitorTSet;
        }
    };

    //--------------------------------------------------------------------------------------------
    void resetMux(Core::HWContext &hwc, RAVEN_SrcMuxModule &mod) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus());
        reg.setOffs(mod.getRegOffset()); // Point to our module.

        // Write attenuator2 to max. 
        reg.write(ATTEN, (ATTEN_ATEN2_LE | ATTEN_ATEN_DAT));

        // Disable the dector
        reg.write(DET_ENA, DET_ENA_DETEN_WE);

        // Open switch 35, connect input to detector and disable the detector.
        reg.write(SWITCH_E, (SWITCH_E_SW35_WE |
                             SWITCH_E_SW07 | SWITCH_E_SW07_WE | SWITCH_E_SW06 | SWITCH_E_SW06_WE));

        // Tie all outputs to ground
        reg.write(SWITCH_A, (SWITCH_A_SWA_1_WE | SWITCH_A_SW15 
                             | SWITCH_A_SWA_0_WE | SWITCH_A_SW17));

        hwc.usDelay() |= reg.getTag(1000).get();  // Post a 1ms delay.
    }
}

//------------------------------------------------------------------------------------------------
void RAVEN_SrcMuxModule::hwProbe(Core::HWContext &hwc) 
{
    if (hwc.isSimMode() || !isAlive(hwc,0))
        RF_BrickModule::hwProbe(hwc);

    if (!doesExist() || hwc.isSimMode()) {
        if (debugFlags & 2)
            std::cout<<" Slot"<<getSlotId()<<":"<<getName()<<":hwProbe "<<getStateString(doesExist())<<std::endl;
        return;
    }
    _state = Configured;

    bool needsReg(true);
    const Core::Instrument::InstrModList &mList(getInstrInfo().getInstr().getModules());
    for(auto itr(mList.begin()); itr != mList.end(); ++itr)
        if ((*itr) == this) {
            needsReg = false;
            break;
        }
    if (needsReg)
        getInstrInfo().getInstr().registerModule(*this); // And register ourself.
}

void RAVEN_SrcMuxModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredDist); // assure our isDistMod() returns true.

    using namespace RAVEN_BRICK::RAVEN_ONLY::RF;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    int pstat(reg.read(PWR_ENA));
    if (pstat == 0) {
        if (debugFlags & 2)
            std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbe fpgaReset "<<getStateString(doesExist())
                     <<" Pstat="<<std::hex<<pstat<<std::dec<<std::endl;
        reg.write(REV_RESET, 0x8000); // If we do not have basic power enabled, first issue a FPGA reset.
        reg.waitForTag(reg.getTag(1000)); // Wait 1ms.
    }
    reg.write(PWR_ENA, (PWR_ENA_PWR1  | PWR_ENA_PWR1_WE   // SrcMux only has PwrAmp 1&2 enable.
                        | PWR_ENA_PWR2  | PWR_ENA_PWR2_WE)); 

    // No digiPots / programmable PA's exist on SrcMux

    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    resetMux(hwc, *this);

    if (debugFlags & 2) {
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Repoint to our module.
        pstat=reg.read(PWR_ENA);
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbe Pstat="<<std::hex<<pstat<<std::dec<<std::endl;
        int mCnt(1);
        const char *sep("  ");
        std::stringstream sstr; // Use an independent stream to keep other debug conditions from messing up the output.
        for(auto tcode : getMonitorIds().orderTable()) {
            sstr<<sep<<tcode->c_str()<<"="<<readMonitor(hwc,tcode->code());
            sep = (++mCnt < 5) ? ", " : (mCnt = 0, "\n  ");
        }
        std::cout<<sstr.str()<<std::endl;
    }
}

void RAVEN_SrcMuxModule::selfInit(Core::HWContext &hwc)
{
    if (!doesExist() || hwc.isSimMode())
        return;

    resetMux(hwc, *this);

    if (debugFlags & 2) {
        using namespace RAVEN_BRICK::RAVEN_ONLY::RF;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Point to our module.
        int pstat=reg.read(PWR_ENA);
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":selfInit "<<doesExist()
                 <<" Pstat="<<std::hex<<pstat<<std::dec<<std::endl;
        int mCnt(1);
        const char *sep("  ");
        std::stringstream sstr; // Use an independent stream to keep other debug conditions from messing up the output.
        for(auto tcode : getMonitorIds().orderTable()) {
            sstr<<sep<<tcode->c_str()<<"="<<readMonitor(hwc,tcode->code());
            sep = (++mCnt < 5) ? ", " : (mCnt = 0, "\n  ");
        }
        std::cout<<sstr.str()<<std::endl;
    }
}

//------------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &RAVEN_SrcMuxModule::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RAVEN_SrcMuxModule::readMonitor(Core::HWContext &hwc, int monId) const
{
    if (!doesExist()) return -200.0;

    using namespace RAVEN_BRICK::RAVEN_ONLY::RF;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.

    if (monId == 1) monId = 0; // Raven driver maps monId1(RF_MUX_DETECTOR_2) to monId0(RF_MUX_DETECTOR_1)
    const Cosmos::TokenCode *tInfo = MonitorInfo::get().find(monId);
    const RF_MonitorCode *info = static_cast<const RF_MonitorCode *>(tInfo);
    if (info == 0) {
        std::cout << "Requested monitor " << monId << " is not supported in RAVEN-MuxModule.";
        return -1e23; 
    }

    // enable detectors if applicable (disables all others)
    if (info->getDetectorBit()) {
        reg.write(DET_ENA, DET_ENA_DETEN_WE | info->getDetectorBit());
        if (info->getDetectorBit() == DET_ENA_DETECT_2) 
            reg.write(SWITCH_E, SWITCH_E_SW07_WE | SWITCH_E_SW06_WE);
        if (!reg.isSimMode())
            reg.waitForTag(reg.getTag(50000)); // Wait 50ms.
    }

    // make measurement
    double result(getMsbBoard().getConfigHelper().readAdcV(hwc, getModNum(), info->getChannel()));

    reg.setRegisterBus(getRegisterBus()); // Reset to our bus 
    reg.setOffs(getRegOffset()); // Point to our module.

    // disable detectors if applicable
    if (info->getDetectorBit()) {
        reg.write(DET_ENA, DET_ENA_DETEN_WE);
        if (info->getDetectorBit() == DET_ENA_DETECT_2) 
            reg.write(SWITCH_E, SWITCH_E_SW07 | SWITCH_E_SW07_WE | SWITCH_E_SW06 | SWITCH_E_SW06_WE);
    }

    // scale result by factor defined in table
    result = (result * info->getScale()) + info->getOffset();

    if ((debugFlags & 3) == 3) {
        std::cout << "RavenSrcMuxMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
