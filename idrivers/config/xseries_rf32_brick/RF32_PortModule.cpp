/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RF32_PortModule.h" // Assure can compile standalone.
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
using Xseries::RF32_PortModuleBoard;

//------------------------------------------------------------------------------------------------
RF32_PortModuleBoard::RF32_PortModuleBoard(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id), _modVar(0)
{
}

RF32_PortModuleBoard::~RF32_PortModuleBoard()
{
}

bool RF32_PortModuleBoard::isVar30() const
{
    return _modVar >= 30;
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
namespace {
    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------
    // Use TokenCodeSet to keep track of the different monitor ID's
    // The integer ID has a direct one-to-one mapping with RF_PORT_MONITOR enum values
    using namespace PHX_RF32_BRICK::PORT_ONLY::RFM;
    enum { RF32_ANA_ADC, RF32_ANA_MUXB, RF32_ANA_MUXC,
           SrcPA_ID = 0x05, LoPA_ID  = 0x06
    };
    class MonitorInfo {
        Cosmos::TokenCodeSet _monitorTSet;
        Xseries::RF_MonitorCode _monCode00; // Order defines printout order for debugFlg2.
        Xseries::RF_MonitorCode _monCode01;
        Xseries::RF_MonitorCode _monCode02;
        Xseries::RF_MonitorCode _monCode03;
        Xseries::RF_MonitorCode _monCode04;
        Xseries::RF_MonitorCode _monCode05;  // Vdd SrcPA
        Xseries::RF_MonitorCode _monCode06;  // Vdd LO PA
        Xseries::RF_MonitorCode _monCode21;  // Vdd PA - placed here for Vdd's to print together

        Xseries::RF_MonitorCode _monCode07;
        Xseries::RF_MonitorCode _monCode08;
        Xseries::RF_MonitorCode _monCode09;
        Xseries::RF_MonitorCode _monCode10;
        Xseries::RF_MonitorCode _monCode11;
        Xseries::RF_MonitorCode _monCode20; // Placed here so temps print together
        Xseries::RF_MonitorCode _monCode12;
        Xseries::RF_MonitorCode _monCode13;
        Xseries::RF_MonitorCode _monCode16;

        Xseries::RF_MonitorCode _monCode14;
        Xseries::RF_MonitorCode _monCode15;
        Xseries::RF_MonitorCode _monCode17;
        Xseries::RF_MonitorCode _monCode18;
        Xseries::RF_MonitorCode _monCode19;
        //Xseries::RF_MonitorCode _monCode22;
        Xseries::RF_MonitorCode _monCodeff;

        MonitorInfo():
            //            name         id     tokenSet      desc          mux       channel  scale  offset  detector
            _monCode00( "Det_Vout1",  0x00, _monitorTSet, "Mux A - S1", RF32_ANA_ADC,  0,     1.0 ,   0.0, DET_ENA_DETECT_1 ), // RF_PORT_ANA_DET_RF_VOUT_1
            _monCode01( "Det_Vout2",  0x01, _monitorTSet, "Mux A - S2", RF32_ANA_ADC,  1,     1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_PORT_ANA_DET_RF_VOUT_2
            _monCode02( "Det_Vout3",  0x02, _monitorTSet, "Mux A - S3", RF32_ANA_ADC,  2,     1.0 ,   0.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_RF_VOUT_3
            _monCode03( "Det_Vout4",  0x03, _monitorTSet, "Mux A - S4", RF32_ANA_ADC,  3,     1.0 ,   0.0, DET_ENA_DETECT_4 ), // RF_PORT_ANA_DET_RF_VOUT_4
            _monCode04( "Det_Vout5",  0x04, _monitorTSet, "Mux A - S5", RF32_ANA_ADC,  4,     1.0 ,   0.0, DET_ENA_DETECT_5 ), // RF_PORT_ANA_DET_RF_VOUT_5

            _monCode07( "Det_Temp1",  0x07, _monitorTSet, "Mux B - S1", RF32_ANA_MUXB, 0,   500.0 ,-275.0, DET_ENA_DETECT_1 ), // RF_PORT_ANA_DET_TEMP_1
            _monCode08( "Det_Temp2",  0x08, _monitorTSet, "Mux B - S2", RF32_ANA_MUXB, 1,   500.0 ,-275.0, DET_ENA_DETECT_2 ), // RF_PORT_ANA_DET_TEMP_2
            _monCode09( "Det_Temp3",  0x09, _monitorTSet, "Mux B - S3", RF32_ANA_MUXB, 2,   500.0 ,-275.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_TEMP_3
            _monCode10( "Det_Temp4",  0x0A, _monitorTSet, "Mux B - S4", RF32_ANA_MUXB, 3,   500.0 ,-275.0, DET_ENA_DETECT_4 ), // RF_PORT_ANA_DET_TEMP_4
            _monCode11( "Det_Temp5",  0x0B, _monitorTSet, "Mux B - S5", RF32_ANA_MUXB, 4,   500.0 ,-275.0, DET_ENA_DETECT_5 ), // RF_PORT_ANA_DET_TEMP_5
            _monCode20( "AnaTmpLNA",  0x14, _monitorTSet, "Mux C - S7", RF32_ANA_MUXC, 6,   100.0 , -50.0,    0  ), // RF_PORT_ANA_TEMP_LNA

            _monCode05( "SrcPA_Mon",  0x05, _monitorTSet, "Mux A - S6", RF32_ANA_ADC,  5,     0.05,   0.0,    0  ), // RF_PORT_VDD_PA_I
            _monCode06( "LOPA_Mon",   0x06, _monitorTSet, "Mux A - S7", RF32_ANA_ADC,  6,     0.05,   0.0,    0  ), // RF_PORT_VDD_LO
            _monCode12( "P10LNA_Mon", 0x0C, _monitorTSet, "Mux B - S6", RF32_ANA_MUXB, 5,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_LNA
            _monCode13( "P10IF_Mon",  0x0D, _monitorTSet, "Mux B - S7", RF32_ANA_MUXB, 6,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_IF
            _monCode16( "P10LO_Mon",  0x10, _monitorTSet, "Mux C - S3", RF32_ANA_MUXC, 2,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_LO

            _monCode14( "P2p75V",     0x0E, _monitorTSet, "Mux C - S1", RF32_ANA_MUXC, 0,     1.0 ,   0.0,    0  ), // RF_PORT_P2_75V_B5
            _monCode15( "PV5",        0x0F, _monitorTSet, "Mux C - S2", RF32_ANA_MUXC, 1,     2.0 ,   0.0,    0  ), // RF_PORT_P5V
            _monCode17( "P3p3V_2B",   0x11, _monitorTSet, "Mux C - S4", RF32_ANA_MUXC, 3,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B2
            _monCode18( "P3p3V_3B",   0x12, _monitorTSet, "Mux C - S5", RF32_ANA_MUXC, 4,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B3
            _monCode19( "P3p3V_4B",   0x13, _monitorTSet, "Mux C - S6", RF32_ANA_MUXC, 5,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B4 
            _monCode21( "Vdd_PA",     0x15, _monitorTSet, "Mux C - S8", RF32_ANA_MUXC, 7,     4.0 ,   0.0,    0  ), // RF_PORT_VDD_PA_V
        //_monCode22( "SpareB8",    0x16, _monitorTSet, "Mux B - S8", RF32_ANA_MUXB, 7,     1.0 ,   0.0,    0  ),
            _monCodeff( "ADC_Temp",   0xff, _monitorTSet, "ADC Temp",   RF32_ANA_ADC,  8,  1000.0 ,-258.0,    0  )
            
        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monitorTSet;
        }
        static const Xseries::RF_MonitorCode *findMonitor(int monId, bool var30) {
            if ((monId == SrcPA_ID) && var30) {
                static Cosmos::TokenCodeSet tmpTSet; // RF_PORT_VDD_PA_I (variation 30).
                static Xseries::RF_MonitorCode var30_SrcMon("SrcPA_Mon", 0x05, tmpTSet, "Mux A - S6", RF32_ANA_ADC, 5, 0.10, 0.0, 0);
                return &var30_SrcMon;
            }
            return static_cast<const Xseries::RF_MonitorCode*>(get().find(monId));
        }
        static const char *monName(int id) {
            const Cosmos::TokenCode *tcode(get().find(id));
            if (tcode) return tcode->name();
            return "unknown";
        }
    };
    //--------------------------------------------------------------------------------------------
    //PA power control methods:  setDigiPot, powerDownPa, powerUpPa (includes calbration)
    void setDigiPot(Core::Register &reg, int id, int chan, unsigned val) {
        reg.write(((id == 1) ? P_DIGIPOT0 : P_DIGIPOT1), ((chan == 1 ? 0 : P_DIGIPOT0_DP0_RDACBIT) | (val & 0xff)));
    }

    bool srcPA_InSpec(double paPwr, int rng) {
        double exp(150e-3);
        double dif(exp - paPwr);
        if (dif < 0) dif = -dif;
        return dif < (60e-3 * rng);
    }
        
    void powerDownSrcPA(Core::Register &reg) {
        // set Vg to -2V (digipot 1 channel 1 to 0xFF)
        setDigiPot(reg, 1,1, 0xFF);
        if (!reg.isSimMode())
            reg.waitForTag(reg.getTag(100000));// 100ms

        // set Vctrl to 0V (digipot 1 channel 2 to 0x80)
        setDigiPot(reg, 1,2, 0x80);
        if (!reg.isSimMode()) 
            reg.waitForTag(reg.getTag(100000));// 100ms

        // turn off 8V
        reg.write(PWR_ENA, PWR_ENA_POWER_8V_WE);
        if (!reg.isSimMode()) 
            reg.waitForTag(reg.getTag(100000));// 100ms
    }

    enum {
        RF32_PA_CODE_MAX_GAIN_V02      = 0xFF,  // default digiPot(1,2) PA code (max gain)
        RF32_PA_CODE_MAX_GAIN_V30      = 0xDB,
        RF32_LO_AMP_DIG_POT_RESET_CODE = 0x39
    };
    bool powerUpSrcPA(Core::HWContext &hwc, RF32_PortModuleBoard &mod, int paCal, bool doCal) {

        double paPwr(mod.readMonitor(hwc, SrcPA_ID));
            
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus());
        reg.setOffs(mod.getRegOffset()); // Point to our module.
        int pstat = reg.read(PWR_ENA);
        bool ok = hwc.isSimMode();
        if (doCal || !srcPA_InSpec(paPwr,3) || !(pstat & PWR_ENA_POWER_8V)) {
            // SrcPA not at expected value.
            // Do PA Startup: Assure we go thru full power-cycle sequence to stop possible damage to PA.
            powerDownSrcPA(reg); // Step1.  Make sure pa is powered down

            // step2: turn on 8V
            reg.write(PWR_ENA, PWR_ENA_POWER_8V_WE | PWR_ENA_POWER_8V);
            if (!hwc.isSimMode()) 
                reg.waitForTag(reg.getTag(50000));// 50ms

            double current1(mod.readMonitor(hwc, SrcPA_ID)); // check if current is less than 50mA
            double current2(-1e3); // it will probably be around zero since the Vgate is at minimum 
            if (current1 < 50e-3) {
                reg.setRegisterBus(mod.getRegisterBus());
                reg.setOffs(mod.getRegOffset()); // Repoint to our module.
                setDigiPot(reg, 1, 2, mod.isVar30() ? RF32_PA_CODE_MAX_GAIN_V30 : RF32_PA_CODE_MAX_GAIN_V02);
                if (!hwc.isSimMode()) 
                    reg.waitForTag(reg.getTag(50000)); //50ms
    
                current2 = mod.readMonitor(hwc, SrcPA_ID); // read current again
                if (current2 < 50e-3) {
                    if ((paCal & 0xFF00) == 0x8000) { // if good calfactor, set Vg (digipot 1 channel 1)
                        reg.setRegisterBus(mod.getRegisterBus());
                        reg.setOffs(mod.getRegOffset()); // Repoint to our module.
                        setDigiPot(reg, 1, 1, paCal & 0x00ff);
                        ok = true;
                    }
                    else ok = doCal;
                }
            }
            if ((debugFlags & 2) || !ok) {
                std::cout << " "<<mod.getIndexName()<<":"<<mod.getName()<<":startUpSrcPA:"
                          <<MonitorInfo::monName(SrcPA_ID)<<"="<<paPwr<<","<<current1;
                if (current2 > 0) std::cout<<","<<current2;
                if (!ok) std::cout<<" **** Powered Off";
                else {
                    std::cout<<" paCal=0x"<<std::hex<<paCal<<std::dec;
                    reg.setRegisterBus(mod.getRegisterBus());
                    reg.setOffs(mod.getRegOffset()); // Repoint to our module.
                    if (!hwc.isSimMode()) 
                        reg.waitForTag(reg.getTag(100000)); //100ms
                    double finalPwr(mod.readMonitor(hwc, SrcPA_ID));
                    std::cout<<" finalPwr="<<finalPwr;                
                }
                std::cout<<std::endl;
            }
            if (!ok) {
                reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
                reg.setOffs(mod.getRegOffset()); // Point to our module.
                powerDownSrcPA(reg); // power down PA if not ok
            }
        }
        return ok;
    }

    void resetPort(Core::HWContext &hwc, RF32_PortModuleBoard &mod) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
        reg.setOffs(mod.getRegOffset()); // Point to our module.

        // Write all attenuators to max (DSA1 .. 7).
        reg.write(ATTEN, (ATTEN_ATEN1_LE | ATTEN_ATEN2_LE | ATTEN_ATEN3_LE | ATTEN_ATEN4_LE
                          | ATTEN_ATEN5_LE | ATTEN_ATEN6_LE | ATTEN_ATEN7_LE | ATTEN_ATEN_DAT));

        // All ports = DUT terminated via Rcv path. SetPortMode(RF_PORT_RCV_MODE_ISOLATED);
        reg.write(P_SRC_PORT, 0x00aa); // Port1=U31 Bit0 off.  All ports the same.
        // Rcvr = gnd via U42;         SetPortVector(RF_PORT_RCV_MODE_ISOLATED);
        reg.write(P_VECTOR, 0xeeee);   // Port1=U32/39 Bit2 on.  All ports the  same.
        // Rcvr = Dut terminated;      SetPortGain(RF_PORT_GAIN_TERMINATED);
        reg.write(P_LNA1,   0xeeee);   // Port1=U43/42/40 Bits(2,1) on.  All ports the same.

        //SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, RF32_DSA_MAX_ATTENUATION, RF_PORT_SRC_NOISE);
        //: SetSrcGain(RF_PORT_SRC_NOISE); SetSrcNoise(false); SetSrcMode(RF_PORT_SRC_MODE_ISOLATED);
        reg.write(P_SRC_IN, P_SRC_IN_SRCIN0_WE | 0x2 | P_SRC_IN_SRCIN1_WE | 0x50 | P_SRC_IN_NOISE_ON_WE);
        //: SetSrcPA(0x00);
        setDigiPot(reg, 1, 2, mod.isVar30() ? RF32_PA_CODE_MAX_GAIN_V30 : RF32_PA_CODE_MAX_GAIN_V02);
  
        //SetRcvRF(RF_PORT_GAIN_TERMINATED, RF_PORT_DISCRIMINATOR_3_2GHZ, RF_PORT_GAIN_TERMINATED);
        //: SetRcvRFGain1(RF_PORT_GAIN_TERMINATED); SetRcvRFDiscriminator(RF_PORT_DISCRIMINATOR_3_2GHZ); SetRcvRFGain2(RF_PORT_GAIN_TERMINATED); 
        reg.write(P_RF1, P_RF1_RF0_WE | 0x3 | P_RF1_RF1_WE | 0x30 | P_RF1_RF2_WE | 0x300 | P_RF1_RF3_WE);

        // SetRcvLO(true, true);
        //: SetRcvLOTerminated(true); SetRcvLOLowFrequency(true);
        reg.write(P_RF2, P_RF2_U120_WE | P_RF2_RF2_WE);

        // SetRcvIF(RF_PORT_DIPLEXER_7MHZ, RF32_DSA_MAX_ATTENUATION, RF_PORT_FILTER_BP_1MHZ);
        //: SetRcvDiplexer(RF_PORT_DIPLEXER_7MHZ); SetRcvFilter(RF_PORT_FILTER_BP_1MHZ);
        reg.write(P_IF, P_IF_IF3_WE | P_IF_IF1_WE | 0x140 | P_IF_IF2_WE | 0x400 | P_IF_IF0_WE); 

        //-------------------------
        // Final setup from the end of RF32IDriver PortModule reset method.
        reg.write(P_SRC_PORT, (P_SRC_PORT_U25U30U119_WE | P_SRC_PORT_U25 | P_SRC_PORT_U30));          // select source port 4
        reg.write(P_LNA2, (P_LNA2_U54_WE | P_LNA2_U54 | P_LNA2_U55_WE | P_LNA2_U55 | P_LNA2_U13_WE)); // select measure port 1
        reg.write(P_IF,   (P_IF_IF2_WE | P_IF_U93 | P_IF_IF0_WE | P_IF_U95_V1)); // isolate filters (hack)

        hwc.usDelay() |= reg.getTag(1000).get();  // Post a 1ms delay.
    }
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
void RF32_PortModuleBoard::hwProbe(Core::HWContext &hwc) 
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

void RF32_PortModuleBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredPort); // assure our isPortMod() returns true.
    _modVar = atoi(getId().variationId().c_str()); // Id is valid after configFinalize from the RF_BrickModule.
    
    using namespace LTXC::PHX_RF32_BRICK::PORT_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    int pstat(reg.read(PWR_ENA));
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbe "<<getStateString(doesExist())
                 <<" Pstat="<<std::hex<<pstat<<std::dec<<std::endl;

    if ((pstat & (PWR_ENA_POWER_10V | PWR_ENA_POWER_4P5V | PWR_ENA_POWER_10V_IF | PWR_ENA_POWER_10V_LO))
        != (PWR_ENA_POWER_10V | PWR_ENA_POWER_4P5V | PWR_ENA_POWER_10V_IF | PWR_ENA_POWER_10V_LO)) {
        reg.write(REV_RESET, 0x8000); // If we do not have basic power enabled, first issue a FPGA reset.
        reg.waitForTag(reg.getTag(1000)); // Wait 1ms.
    }

    // Apply base 10V power.
    reg.write(PWR_ENA, (PWR_ENA_POWER_10V_WE    | PWR_ENA_POWER_10V));
    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Repoint to our module after calling readAdc.

    // Enable other base power supplies.
    reg.write(PWR_ENA, (PWR_ENA_POWER_4P5V_WE | PWR_ENA_POWER_10V_IF_WE | PWR_ENA_POWER_10V_LO_WE |
                        PWR_ENA_POWER_4P5V    | PWR_ENA_POWER_10V_IF    | PWR_ENA_POWER_10V_LO));
    
    union {
        unsigned short word;
        unsigned char  tbl[2];
    } paCal, loCal;
    getFlashMem().read(hwc, 0x000, paCal.tbl, sizeof(paCal.tbl));
    getFlashMem().read(hwc, 0x200, loCal.tbl, sizeof(loCal.tbl)); // Rem eeprom address is in bytes. 

    powerUpSrcPA(hwc, *this, paCal.word, false);

    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Repoint to our module after calling powerUpSrcPA
    setDigiPot(reg, 2, 1, (loCal.word & 0xFF00) == 0x8000 ? loCal.word & 0x00ff : RF32_LO_AMP_DIG_POT_RESET_CODE);

    resetPort(hwc, *this);

    if (debugFlags & 2) {
        pstat=reg.read(PWR_ENA);
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":configFinalizeEnd Pstat="<<std::hex<<pstat
                 <<" Pa/LoCal="<<paCal.word<<"/"<<loCal.word<<std::dec<<std::endl;
        int mCnt(1);
        const char *sep("  ");
        std::stringstream sstr; // Use an independent stream to keep other debug conditions from messing up the output.
        for(auto tcode : getMonitorIds().orderTable()) {
            sstr<<sep<<tcode->c_str()<<"="<<readMonitor(hwc,tcode->code());
            sep = (++mCnt < 8) ? ", " : (mCnt = 0, "\n  ");
        }
        std::cout<<sstr.str()<<std::endl;
    }
}

//------------------------------------------------------------------------------------------------------
void RF32_PortModuleBoard::selfInit(Core::HWContext &hwc)
{
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":selfInit "<<getStateString(doesExist())<<std::endl;

    if (doesExist()) {

        getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

        resetPort(hwc, *this);
    }
    if (debugFlags & 2) {
        using namespace LTXC::PHX_RF32_BRICK::PORT_ONLY::RFM;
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
            sep = (++mCnt < 8) ? ", " : (mCnt = 0, "\n  ");
        }
        std::cout<<sstr.str()<<std::endl;
    }
}

//------------------------------------------------------------------------------------------------------
void RF32_PortModuleBoard::calibratePA(Core::HWContext &hwc, int paId, bool save)
{
    if (!doesExist() || hwc.isSimMode()) return;

    int saveDbg(debugFlags);
    debugFlags |= 1;
    bool srcPA(paId == 0);
    int monId = (srcPA ? SrcPA_ID : LoPA_ID);
    std::string monName(MonitorInfo::monName(monId));
    int digPot = (srcPA ? 1 : 2);
    const double targetI   = (srcPA ? (isVar30() ? 280e-3 : 180e-3) : 90e-3);
    const double tolerance = ((srcPA && isVar30()) ? 4e-3 : 2e-3);
    unsigned short priorCal;
    getFlashMem().read(hwc, (srcPA ? 0x000 : 0x100)*2, (unsigned char*)&priorCal, sizeof(priorCal));

    short currentControl = (srcPA ? 0xFF : 0xC0);
    unsigned short Vg = currentControl;

    if (debugFlags & 0x1) 
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":calibratePA(paId="<<paId
                 <<" <"<<monName<<"> , save="<<save<<")"
                 <<" target="<<Cosmos::AmperageValue(targetI)<<" tolerance="<<Cosmos::AmperageValue(tolerance)
                 <<" priorCal=0x"<<std::hex<<priorCal<<std::dec
                 <<std::endl;

    resetPort(hwc, *this); // Assure set to default path.

    Core::Register &reg(hwc.getRegister());
    if (srcPA) { // SrcPA
        if (!powerUpSrcPA(hwc, *this, (0x8000 | Vg), true)) {
            debugFlags = saveDbg;
			return;
        }
	}
	else { // LO-PA
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Repoint to our module
        setDigiPot(reg, 2, 1, Vg);
        hwc.usDelay().wait(100000); // wait 100ms
    }

    // adjust Vg
	bool done = false;
    int tryC(0), limit(60);
    double measI(0), lastDiff(0);
    while(tryC++ < limit) {
        measI = readMonitor(hwc, monId);
        double diff  = measI - targetI;
        if (diff < 0) diff = -diff;
        if ((tryC > 1) && (diff < tolerance)) { // if within tolerance we are done
			if (!done) { // Do final value adjust based on last measure.
				if (measI < targetI) {
					lastDiff = diff;
					currentControl -= 1;
				}
				else {
					if ((lastDiff != 0.0) && (diff < lastDiff))
						break;
					else {
                        lastDiff = diff;
						currentControl += 1;
						done = true;
					}
					break;
				}
			}
			else
				break;
		}
		else if (diff < (tolerance * 4.0)) // if error up to 2x the tolerance
			currentControl += (measI > targetI ? 1 : -1);
		else if (diff < (tolerance * 8.0)) // if error is up to 4x the tolerance
			currentControl += (measI > targetI ? 2 : -2);
		else // if error above 4x the tolerance
			currentControl += (measI > targetI ? 4 : -4);

        // limit current control
        currentControl = (currentControl < 0 ? 0 : (currentControl > 0xFF ? 0xFF : currentControl));

        if (debugFlags & 0x1)
            std::cout<<" "<<getIndexName()<<":"<<getName()<<":PACal-"<<monName
                     <<" Try:"<<tryC<<std::hex<<"= 0x"<<std::setw(2)<<Vg
                     <<" measI"<<Cosmos::AmperageValue(measI)<<" delta="<<Cosmos::AmperageValue(measI - targetI)
                     <<" newCal=0x"<<std::setw(2)<<currentControl
                     <<std::dec<<std::endl;

        // set vg to calculated voltage  (digipot 1/2 channel 1)
        Vg = currentControl;
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Repoint to our module after calling readMonitor.
        setDigiPot(reg, (srcPA ? 1 : 2), 1, Vg);
        hwc.usDelay().wait(1000000); // wait 1s
    }

    if (debugFlags & 0x1)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":PACal-"<<monName
                 <<" Done: Trys="<<tryC<<std::hex<<" calVal=0x"<<std::setw(2)<<Vg
                 <<" measI"<<Cosmos::AmperageValue(measI)<<" delta="<<Cosmos::AmperageValue(measI - targetI)
                 <<" priorCal=0x"<<priorCal
                 <<std::dec<<std::endl;
    debugFlags = saveDbg;

    if (save && (tryC < limit)) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Eeprom &flashMem(getFlashMem());

        // write cal factor
        unsigned short cf = (0x8000 | Vg);
        if ((flashMem.clear(hwc, (srcPA ? 0x000 : 0x100)*2, 2) == 0) ||
            (!flashMem.write(hwc, (srcPA ? 0x000 : 0x100)*2, (unsigned char*) &cf, 2))) {
            std::stringstream detail;
            detail<<getIndexName()<<":"<<getName()<<":PACal("<<monName<<")";
            COSMOS_USER_THROW(Cosmos::HwError, "RF32:PortModule Unable to write to flash memory", detail.str());
        }
	}
}

//------------------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &RF32_PortModuleBoard::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RF32_PortModuleBoard::readMonitor(Core::HWContext &hwc, int monId) const
{
    if (!doesExist()) return -200.0;

    const RF_MonitorCode *info = MonitorInfo::findMonitor(monId, isVar30());
    if (info == 0) {
        std::cout << "Requested monitor " << monId << " is not supported in RF32.";
        return -1e23; 
    }

    using namespace LTXC::PHX_RF32_BRICK::PORT_ONLY::RFM;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.

    // enable detectors if applicable (disables all others)
    if (info->getDetectorBit()) {
        reg.write(DET_ENA, DET_ENA_DETEN_WE | info->getDetectorBit());
        if (!reg.isSimMode()) { // spr189064 - reduce wait before temp sensor readback only (which is only thru muxB && detector bit set)
            if (info->getMux() == RF32_ANA_MUXB)
                reg.waitForTag(reg.getTag(5000)); // Wait 5ms.
            else
                reg.waitForTag(reg.getTag(50000)); // Wait 50ms.
        }
    }

    // Select correct ANA_MUX
    unsigned int muxc((info->getMux()!=RF32_ANA_MUXC) ? P_ANA_MUX_ANAMUX_EN_C : // Mux c not selected assure enable is deactivated.
                      (info->getChannel() << P_ANA_MUX_ANAMUX_A_C_OFFSET) & P_ANA_MUX_ANAMUX_A_C);
    unsigned int muxb((info->getMux()!=RF32_ANA_MUXB) ? P_ANA_MUX_ANAMUX_EN_B : // Mux b not selected assure enable is deactivated.
                      (info->getChannel() << P_ANA_MUX_ANAMUX_A_B_OFFSET) & P_ANA_MUX_ANAMUX_A_B);
    reg.write(P_ANA_MUX, P_ANA_MUX_ANAMUX_C_WE | muxc | P_ANA_MUX_ANAMUX_B_WE | muxb);

    // make measurement
    double result(getMsbBoard().getConfigHelper().readAdcV(hwc, getModNum(), 
                                                           ((info->getMux()==RF32_ANA_ADC) ? info->getChannel() : 7)));

    reg.setRegisterBus(getRegisterBus()); // Reset to our bus 
    reg.setOffs(getRegOffset()); // Point to our module.

    // disable detectors if applicable
    if (info->getDetectorBit())
        reg.write(DET_ENA, DET_ENA_DETEN_WE);

    // scale result by factor defined in table
    result = (result * info->getScale()) + info->getOffset();

    if ((debugFlags & 3) == 3) {
        std::cout << "RF32_PortModuleBoard::readMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
