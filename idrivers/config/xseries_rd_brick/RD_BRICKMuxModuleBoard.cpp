/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RD_BRICKMuxModuleBoard.h" // Assure can compile standalone.
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/string_util/EnvAccess.h"
#include "cosmlib/time/CpuTickTime.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/hwaccess/HWContext.h"
#include "RD_BRICKMonitorSupport.h"
#include "RD_BRICKGlobals.h"
#include <iomanip>
#include <numeric>

#include "registers/REDDRAGON_BRICK.h" // For module registers.

using namespace LTXC;
using Xseries::RD_MuxModuleBoard;

//------------------------------------------------------------------------------------------------
RD_MuxModuleBoard::RD_MuxModuleBoard(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id)
{
}

RD_MuxModuleBoard::~RD_MuxModuleBoard()
{
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
namespace {
    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    void setDefaultPath(Core::Register &reg) {
        using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
        for(int x(1); x <= 4; ++x)
            reg.write(ATTEN, (ATTEN_ATEN_LE // Set all DSAs to Max attenuation
                              | ATTEN_ATEN_SEL_WE | ((   x << ATTEN_ATEN_SEL_OFFSET) & ATTEN_ATEN_SEL) 
                              | ATTEN_ATEN_DAT_WE | ((0x7f << ATTEN_ATEN_DAT_OFFSET) & ATTEN_ATEN_DAT)));
                              
        reg.write(D_OUT_MODE1, D_OUT_MODE1_SW129_WE | D_OUT_MODE1_SW134_WE | // Disconnect RF_PORT_1 and RF_PORT_2
                  D_OUT_MODE1_J1_WE | D_OUT_MODE1_SW126 | D_OUT_MODE1_J2_WE | D_OUT_MODE1_SW131); // Terminate RF_PORT_1 and RF_PORT_2
        reg.write(D_OUT_MODE2, D_OUT_MODE2_SW139_WE | D_OUT_MODE2_SW144_WE | // Disconnect RF_PORT_3 and RF_PORT_4
                  D_OUT_MODE2_J3_WE | D_OUT_MODE2_SW136 | D_OUT_MODE2_J4_WE | D_OUT_MODE2_SW141); // Terminate RF_PORT_3 and RF_PORT_4
    }

    const unsigned short REDDRAGON_LO_AMP_DIG_POT_RESET_CODE = 0xBE;
    void setDigiPot(Core::Register &reg, int id, int chan, int val) {
        using namespace REDDRAGON_BRICK::PORT_ONLY::RF;
        reg.write(((id == 1) ? DIGIPOT0 : DIGIPOT1), ((chan == 1 ? 0 : DIGIPOT0_DP0_RDACBIT) | (val & 0xff)));
    }

    // ADC is AD7949 14 bit 250kSPS 8 channel. 
    // Fpga/Cpld converts register read/write to SPI transfer to ADC device transparently.

    using namespace Xseries;
    using namespace REDDRAGON_BRICK::MUX_ONLY::RF;
    // Use TokenCodeSet to keep track of the different monitor ID's
    // The integer ID has a direct one-to-one mapping with RF_PORT_MONITOR enum values
    class MonitorInfo {
        Cosmos::TokenCodeSet rdMonitorTSet;
        RDMonitorCode _monCode00;
        RDMonitorCode _monCode01;
        RDMonitorCode _monCode02;
        RDMonitorCode _monCode03;
        RDMonitorCode _monCode04;
        RDMonitorCode _monCode05;
        RDMonitorCode _monCode06;
        RDMonitorCode _monCode07;
        RDMonitorCode _monCodeff;

        MonitorInfo():
            //              name         id      tokenSet          desc                mux       channel  scale  offset  detector
            _monCode00( "Det_Vout1",    0x00, rdMonitorTSet, "Mux A - S1", RDMonitorCode::ANA_ADC,   0,     1.0 ,   0.0, DET_ENA_DETECT_1 ), // RF_MUX_ANA_DET_RF_VOUT_1
            _monCode01( "Det_Vout2",    0x01, rdMonitorTSet, "Mux A - S2", RDMonitorCode::ANA_ADC,   1,     1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_MUX_ANA_DET_RF_VOUT_2
            _monCode02( "Det_Temp1",    0x02, rdMonitorTSet, "Mux A - S3", RDMonitorCode::ANA_ADC,   2,   500.0 ,-275.0, DET_ENA_DETECT_1 ), // RF_MUX_ANA_DET_TEMP_1
            _monCode03( "Det_Temp2",    0x03, rdMonitorTSet, "Mux A - S4", RDMonitorCode::ANA_ADC,   3,   500.0 ,-275.0, DET_ENA_DETECT_2 ), // RF_MUX_ANA_DET_TEMP_2
            _monCode04( "Mon_3P3B1",    0x04, rdMonitorTSet, "Mux A - S5", RDMonitorCode::ANA_ADC,   4,     1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B1_MON
            _monCode05( "Mon_3P3B2",    0x05, rdMonitorTSet, "Mux A - S6", RDMonitorCode::ANA_ADC,   5,     1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B2_MON
            _monCode06( "Mon_3P3B3",    0x06, rdMonitorTSet, "Mux A - S7", RDMonitorCode::ANA_ADC,   6,     1.0 ,   0.0,                0 ), // RF_MUX_P3.3V_B3_MON
            _monCode07( "P10V_LNA",     0x07, rdMonitorTSet, "Mux A - S8", RDMonitorCode::ANA_ADC,   7,     0.5 ,   0.0,                0 ), // RF_MUX_ANA_P10V_LNA_MON
            _monCodeff( "ADC_Temp",     0xff, rdMonitorTSet, "ADC Temp",   RDMonitorCode::ANA_ADC,   8,  1000.0 ,-258.0,                0 )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->rdMonitorTSet;
        }
    };
}

const Cosmos::TokenCodeSet &RD_MuxModuleBoard::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RD_MuxModuleBoard::readMonitor(Core::HWContext &hwc, int monId) const
{
    if (!doesExist()) return -200.0;

    using namespace LTXC::REDDRAGON_BRICK::MUX_ONLY::RF;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.

    const Cosmos::TokenCode *tInfo = MonitorInfo::get().find(monId);
    const RDMonitorCode *info = static_cast<const RDMonitorCode *>(tInfo);
    if (info == 0) {
        std::cout << "Requested monitor " << monId << " is not supported in RedDragon.";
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
        std::cout << "ReadPortMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}
//------------------------------------------------------------------------------------------------
void RD_MuxModuleBoard::hwProbe(Core::HWContext &hwc) 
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

    using namespace LTXC::REDDRAGON_BRICK::MUX_ONLY::RF;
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

    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    reg.write(PWR_ENA, (PWR_ENA_POWER_10V  | PWR_ENA_POWER_10V_WE  | PWR_ENA_POWER_8V     | PWR_ENA_POWER_8V_WE | 
                        PWR_ENA_POWER_4P5V | PWR_ENA_POWER_4P5V_WE | PWR_ENA_POWER_10V_IF | PWR_ENA_POWER_10V_IF_WE | 
                        PWR_ENA_POWER_10V_LO | PWR_ENA_POWER_10V_LO_WE));
    setDigiPot(reg, 2, 1, REDDRAGON_LO_AMP_DIG_POT_RESET_CODE);
    setDefaultPath(reg); 

    if (debugFlags & 2) {
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Point to our module.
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

void RD_MuxModuleBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredDist); // assure our isDistMod() returns true.
}

void RD_MuxModuleBoard::selfInit(Core::HWContext &hwc)
{
    if (!doesExist() || hwc.isSimMode())
        return;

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
//------------------------------------------------------------------------------------------------
