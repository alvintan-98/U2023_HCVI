/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RF32_MuxModule.h" // Assure can compile standalone.
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_ModuleSupportBoard.h"
#include "config/infrastructures/XseriesInfrastruc/rf_brick/RF_MonitorSupport.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/hwaccess/HWContext.h"
#include <iomanip>
#include <numeric>

#include "registers/RF32Brick.h" // For module registers.

using namespace LTXC;
using Xseries::RF32_MuxModuleBoard;

//------------------------------------------------------------------------------------------------
RF32_MuxModuleBoard::RF32_MuxModuleBoard(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id)
{
}

RF32_MuxModuleBoard::~RF32_MuxModuleBoard()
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
    using namespace PHX_RF32_BRICK::MUX_ONLY::RFM;
    class MonitorInfo {
        Cosmos::TokenCodeSet _monitorTSet;
        Xseries::RF_MonitorCode _monCode00;
        Xseries::RF_MonitorCode _monCode01;
        Xseries::RF_MonitorCode _monCode02;
        Xseries::RF_MonitorCode _monCode03;
        Xseries::RF_MonitorCode _monCode04;
        Xseries::RF_MonitorCode _monCode05;
        Xseries::RF_MonitorCode _monCode06;
        Xseries::RF_MonitorCode _monCode07;
        Xseries::RF_MonitorCode _monCodeff;

        MonitorInfo():
            //              name         id    tokenSet      desc        mux  channel  scale  offset  detector
            _monCode00( "Det_Vout1",    0x00, _monitorTSet, "Mux A - S1", 0,   0,       1.0 ,   0.0, DET_ENA_DETECT_1 ), // RF_MUX_ANA_DET_RF_VOUT_1
            _monCode01( "Det_Vout2",    0x01, _monitorTSet, "Mux A - S2", 0,   1,       1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_MUX_ANA_DET_RF_VOUT_2
            _monCode02( "Det_Temp1",    0x02, _monitorTSet, "Mux A - S3", 0,   2,     500.0 ,-275.0, DET_ENA_DETECT_1 ), // RF_MUX_ANA_DET_TEMP_1
            _monCode03( "Det_Temp2",    0x03, _monitorTSet, "Mux A - S4", 0,   3,     500.0 ,-275.0, DET_ENA_DETECT_2 ), // RF_MUX_ANA_DET_TEMP_2
            _monCode04( "Mon_3P3B1",    0x04, _monitorTSet, "Mux A - S5", 0,   4,       1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B1_MON
            _monCode05( "Mon_3P3B2",    0x05, _monitorTSet, "Mux A - S6", 0,   5,       1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B2_MON
            _monCode06( "Mon_3P3B3",    0x06, _monitorTSet, "Mux A - S7", 0,   6,       1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B3_MON
            _monCode07( "P10V_LNA",     0x07, _monitorTSet, "Mux A - S8", 0,   7,       0.5 ,   0.0,                0 ), // RF_MUX_ANA_P10V_LNA_MON
            _monCodeff( "ADC_Temp",     0xff, _monitorTSet, "ADC Temp",   0,   8,    1000.0 ,-258.0,                0 )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monitorTSet;
        }
    };

    //--------------------------------------------------------------------------------------------
    void resetMux(Core::HWContext &hwc, RF32_MuxModuleBoard &mod) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
        reg.setOffs(mod.getRegOffset()); // Point to our module.

        // Write all attenuators to max. 
        reg.write(ATTEN, (ATTEN_ATEN1_LE | ATTEN_ATEN2_LE | ATTEN_ATEN3_LE | ATTEN_ATEN4_LE | ATTEN_ATEN5_LE | ATTEN_ATEN6_LE
                          | ATTEN_ATEN_DAT));
        // RF_MUX_ISOLATED
        reg.write(D_IN_MODE, (D_IN_MODE_U11_WE | D_IN_MODE_U12_WE | D_IN_MODE_U15_WE | D_IN_MODE_U16_WE |
                              D_IN_MODE_U11));

        // All ports = PORT_OFF(port) | GAIN_TERM(port);
        reg.write(D_OUT_MODE1, (D_OUT_MODE1_J1_WE | D_OUT_MODE1_U29_WE | D_OUT_MODE1_J2_WE | D_OUT_MODE1_U34_WE |
                                D_OUT_MODE1_U25                        | D_OUT_MODE1_U30)); 
        reg.write(D_OUT_MODE2, (D_OUT_MODE2_J3_WE | D_OUT_MODE2_U39_WE | D_OUT_MODE2_J4_WE | D_OUT_MODE2_U44_WE |
                                D_OUT_MODE2_U35                        | D_OUT_MODE2_U40));

        hwc.usDelay() |= reg.getTag(1000).get();  // Post a 1ms delay.
    }
}

//------------------------------------------------------------------------------------------------
void RF32_MuxModuleBoard::hwProbe(Core::HWContext &hwc) 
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

void RF32_MuxModuleBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredDist); // assure our isDistMod() returns true.

    using namespace PHX_RF32_BRICK::MUX_ONLY::RFM;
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
    reg.write(PWR_ENA, (PWR_ENA_POWER_10V  | PWR_ENA_POWER_10V_WE)); // Mux only has base 10V power-enable.

    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    resetMux(hwc, *this);

    if (debugFlags & 2) {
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

void RF32_MuxModuleBoard::selfInit(Core::HWContext &hwc)
{
    if (!doesExist() || hwc.isSimMode())
        return;

    resetMux(hwc, *this);

    if (debugFlags & 2) {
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
const Cosmos::TokenCodeSet &RF32_MuxModuleBoard::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RF32_MuxModuleBoard::readMonitor(Core::HWContext &hwc, int monId) const
{
    if (!doesExist()) return -200.0;

    using namespace PHX_RF32_BRICK::MUX_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.

    const Cosmos::TokenCode *tInfo = MonitorInfo::get().find(monId);
    const RF_MonitorCode *info = static_cast<const RF_MonitorCode *>(tInfo);
    if (info == 0) {
        std::cout << "Requested monitor " << monId << " is not supported in RF32-MuxModule.";
        return -1e23; 
    }

    // enable detectors if applicable (disables all others)
    if (info->getDetectorBit()) {
        reg.write(DET_ENA, DET_ENA_DETEN_WE | info->getDetectorBit());
        if (!reg.isSimMode())
        { // spr189064 - improve test time of temp sensor readback user API
            std::string monName(info->name()); 
            if (monName.find("Det_Temp") != std::string::npos)
                reg.waitForTag(reg.getTag(5000)); // Wait 5ms.
            else
                reg.waitForTag(reg.getTag(50000)); // Wait 50ms.
        }
    }

    // make measurement
    double result(getMsbBoard().getConfigHelper().readAdcV(hwc, getModNum(), info->getChannel()));

    reg.setRegisterBus(getRegisterBus()); // Reset to our bus 
    reg.setOffs(getRegOffset()); // Point to our module.

    // disable detectors if applicable
    if (info->getDetectorBit())
        reg.write(DET_ENA, DET_ENA_DETEN_WE);

    // scale result by factor defined in table
    result = (result * info->getScale()) + info->getOffset();

    if ((debugFlags & 3) == 3) {
        std::cout << "ReadMuxMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
