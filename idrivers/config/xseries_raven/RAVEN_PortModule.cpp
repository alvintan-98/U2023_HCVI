/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RAVEN_PortModule.h" // Assure can compile standalone.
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
using Xseries::RAVEN_PortModule;

//------------------------------------------------------------------------------------------------
RAVEN_PortModule::RAVEN_PortModule(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id)
{
}

RAVEN_PortModule::~RAVEN_PortModule()
{
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
namespace {
    int debugFlags(Cosmos::EnvAccess::getInt("UTL_RFConfigDebug",0));

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------
    // Use TokenCodeSet to keep track of the different monitor ID's
    // The integer ID has a direct one-to-one mapping with RF_PORT_MONITOR enum values
    using namespace RAVEN_BRICK::RAVEN_ONLY::RF;
    enum { RAVEN_ANA_ADC, RAVEN_ANA_MUXB, RAVEN_ANA_MUXC,
           LOX2_MonId = 0x06, SrcPA_MonId = 0x08
    };
    class MonitorInfo {
        Cosmos::TokenCodeSet _monitorTSet;
        Xseries::RF_MonitorCode _monCode00; // Order defines printout order for debugFlg2.
        //Xseries::RF_MonitorCode _monCode01;
        //Xseries::RF_MonitorCode _monCode02;
        Xseries::RF_MonitorCode _monCode03;
        Xseries::RF_MonitorCode _monCode04;
        Xseries::RF_MonitorCode _monCode05;
        Xseries::RF_MonitorCode _monCode06;  // Vdd LO Dbl
        Xseries::RF_MonitorCode _monCode07;
        Xseries::RF_MonitorCode _monCode08;  // Vdd SrcPA
        //Xseries::RF_MonitorCode _monCode09;
        Xseries::RF_MonitorCode _monCode10;
        Xseries::RF_MonitorCode _monCode11;
        Xseries::RF_MonitorCode _monCode12;
        Xseries::RF_MonitorCode _monCode13;
        Xseries::RF_MonitorCode _monCode14;
        Xseries::RF_MonitorCode _monCode15;
        Xseries::RF_MonitorCode _monCode16;
        Xseries::RF_MonitorCode _monCode17;
        Xseries::RF_MonitorCode _monCode18;
        Xseries::RF_MonitorCode _monCode19;
        Xseries::RF_MonitorCode _monCode20; // Placed here so temps print together
        Xseries::RF_MonitorCode _monCode21;  // Vdd PA - placed here for Vdd's to print together
        //Xseries::RF_MonitorCode _monCode22;
        Xseries::RF_MonitorCode _monCodeff;

        MonitorInfo():
            //            name         id     tokenSet      desc          mux       channel  scale  offset  detector
            _monCode00( "Det_Vout1",  0x00, _monitorTSet, "Mux A - S1", RAVEN_ANA_ADC,  0,     1.0 ,   0.0, DET_ENA_DETECT_1 ), //.RF_PORT_DET_1
            //_monCode01( "Det_Vout2 NC",  0x01, _monitorTSet, "Mux A - S2", RAVEN_ANA_ADC,  1,     1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_PORT_ANA_DET_RF_VOUT_2
            //_monCode02( "Det_Vout3 NC",  0x02, _monitorTSet, "Mux A - S3", RAVEN_ANA_ADC,  2,     1.0 ,   0.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_RF_VOUT_3
            _monCode03( "Det_Vout4",  0x03, _monitorTSet, "Mux A - S4", RAVEN_ANA_ADC,  3,     1.0 ,   0.0, DET_ENA_DETECT_4 ), //.RF_PORT_DET_4
            _monCode04( "Det_Vout5",  0x04, _monitorTSet, "Mux A - S5", RAVEN_ANA_ADC,  4,     1.0 ,   0.0, DET_ENA_DETECT_5 ), //.RF_PORT_DET_5
            _monCode05( "IFPA1_Mon",  0x05, _monitorTSet, "Mux A - S6", RAVEN_ANA_ADC,  5,     0.05,   0.0,    0  ), //.RF_PORT_IF_AMP1_U88
            _monCode06( "LOX2_Mon",   0x06, _monitorTSet, "Mux A - S7", RAVEN_ANA_ADC,  6,     0.05,   0.0,    0  ), //.RF_PORT_LO_AMP2_U99

            _monCode07( "Det_Temp1",  0x07, _monitorTSet, "Mux B - S1", RAVEN_ANA_MUXB, 0,   500.0 ,-275.0, DET_ENA_DETECT_1 ), // RF_PORT_ANA_DET_TEMP_1
            _monCode08( "SrcPA_Mon",  0x08, _monitorTSet, "Mux B - S2", RAVEN_ANA_MUXB, 1,     0.063,  0.0,    0  ), //.RF_PORT_VDD_AMP2
            //_monCode09( "Det_Temp3 NC",  0x09, _monitorTSet, "Mux B - S3", RAVEN_ANA_MUXB, 2,   500.0 ,-275.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_TEMP_3
            _monCode10( "Det_Temp4",  0x0A, _monitorTSet, "Mux B - S4", RAVEN_ANA_MUXB, 3,   500.0 ,-275.0, DET_ENA_DETECT_4 ), //.RF_PORT_TEMP_4
            _monCode11( "Det_Temp5",  0x0B, _monitorTSet, "Mux B - S5", RAVEN_ANA_MUXB, 4,   500.0 ,-275.0, DET_ENA_DETECT_5 ), //.RF_PORT_TEMP_5
            _monCode12( "LOPA_Mon",   0x0C, _monitorTSet, "Mux B - S6", RAVEN_ANA_MUXB, 5,     0.05,   0.0,    0  ), //.RF_PORT_LO_AMP1_U91
            _monCode13( "IFPA2_Mon",  0x0D, _monitorTSet, "Mux B - S7", RAVEN_ANA_MUXB, 6,     0.05,   0.0,    0  ), //.RF_PORT_IF_AMP2_U89
            //_monCode22( "SpareB8",    0x16, _monitorTSet, "Mux B - S8", RAVEN_ANA_MUXB, 7,     1.0 ,   0.0,    0  ),

            _monCode14( "P2p75V",     0x0E, _monitorTSet, "Mux C - S1", RAVEN_ANA_MUXC, 0,     1.0 ,   0.0,    0  ), //.RF_PORT_P2_7V
            _monCode15( "PV5",        0x0F, _monitorTSet, "Mux C - S2", RAVEN_ANA_MUXC, 1,     2.0 ,   0.0,    0  ), //.RF_PORT_P5V
            _monCode16( "RFPA_Mon",   0x10, _monitorTSet, "Mux C - S3", RAVEN_ANA_MUXC, 2,     0.05,   0.0,    0  ), //.RF_PORT_VDD_U93
            _monCode17( "P3p3V_B2",   0x11, _monitorTSet, "Mux C - S4", RAVEN_ANA_MUXC, 3,     1.0 ,   0.0,    0  ), //.RF_PORT_P3_3V_B2
            _monCode18( "P3p3V_B3",   0x12, _monitorTSet, "Mux C - S5", RAVEN_ANA_MUXC, 4,     1.0 ,   0.0,    0  ), //.RF_PORT_P3_3V_B3
            _monCode19( "P3p3V_B1",   0x13, _monitorTSet, "Mux C - S6", RAVEN_ANA_MUXC, 5,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B4 
            _monCode20( "AnaTmpLNA",  0x14, _monitorTSet, "Mux C - S7", RAVEN_ANA_MUXC, 6,   100.0 , -50.0,    0  ), // RF_PORT_ANA_TEMP_LNA
            _monCode21( "Vdd_IFPA",   0x15, _monitorTSet, "Mux C - S8", RAVEN_ANA_MUXC, 7,     4.0 ,   0.0,    0  ), //.RF_PORT_P7V_IF_AMP1_U88
            _monCodeff( "ADC_Temp",   0xff, _monitorTSet, "ADC Temp",   RAVEN_ANA_ADC,  8,  1000.0 ,-258.0,    0  )
            
        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->_monitorTSet;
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
        reg.write(((id == 1) ? DIGIPOT0 : DIGIPOT1), ((chan == 1 ? 0 : DIGIPOT0_DP0_RDACBIT) | (val & 0xff)));
    }

    enum {
        RAVEN_LO_AMP_DIG_POT_RESET_CODE = 0xBE
    };
    double paTarget(int monId) {
        return monId == SrcPA_MonId ? 220e-3 : 92e-3;
    }
    double paTolerance(int monId) {
        return monId == SrcPA_MonId ? 3e-3 : 2e-3;
    }
    double calcErr(double paPwr, double target) {
        double dif(target - paPwr); 
        if (dif < 0) dif = -dif;
        return dif;
    }
    bool paInSpec(double paPwr, int monId, int rng) {
        return calcErr(paPwr,paTarget(monId)) < (paTolerance(monId) * rng);
    }
        
    void powerDownPA(Core::Register &reg, int dpChan, int pwrEn) {
        setDigiPot(reg, 2, dpChan, 0xFF); // set Vg to minimum to shut off current.
        if (!reg.isSimMode())
            reg.waitForTag(reg.getTag(100000));// 100ms

        reg.write(PWR_ENA, pwrEn<<1);   // turn off pwr
        if (!reg.isSimMode()) 
            reg.waitForTag(reg.getTag(100000));// 100ms
    }
    bool powerUpPA(Core::HWContext &hwc, RAVEN_PortModule &mod, int monId, int dpChan, int pwrEn, int paCal, bool force) {
        double paPwr(mod.readMonitor(hwc, monId));

        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus());
        reg.setOffs(mod.getRegOffset()); // Point to our module.
        int pstat = reg.read(PWR_ENA);
        bool ok = true;
        if (force || !paInSpec(paPwr,monId,3) || !(pstat & pwrEn)) {
            ok = hwc.isSimMode();
            // PA not at expected value.
            // Do PA Startup: Assure we go thru full power-cycle sequence to stop possible damage to PA.
            powerDownPA(reg, dpChan, pwrEn); // Step1.  Make sure pa is powered down

            // step2: turn on pwr
            reg.write(PWR_ENA, (pwrEn | (pwrEn<<1)));
            if (!hwc.isSimMode()) 
                reg.waitForTag(reg.getTag(50000));// 50ms

            double current1(mod.readMonitor(hwc, monId)); // check if current is less than 85mA
            if (current1 < 85e-3) {
                if ((paCal & 0xFF00) == 0x8000) {
                    reg.setRegisterBus(mod.getRegisterBus());
                    reg.setOffs(mod.getRegOffset()); // Repoint to our module.
                    setDigiPot(reg, 2, dpChan, paCal & 0x00FF);
                    ok = true;
                }
            }
            else ok = false;

            if ((debugFlags & 2) || !ok) {
                std::cout << " "<<mod.getIndexName()<<":"<<mod.getName()<<":startUpPA:"
                          <<MonitorInfo::monName(monId)<<"="<<paPwr<<","<<current1;
                if (!ok) std::cout<<" **** Powered Off";
                else {
                    std::cout<<" paCal=0x"<<std::hex<<paCal<<std::dec;
                    reg.setRegisterBus(mod.getRegisterBus());
                    reg.setOffs(mod.getRegOffset()); // Repoint to our module.
                    if (!hwc.isSimMode()) 
                        reg.waitForTag(reg.getTag(100000)); //100ms
                    double finalPwr(mod.readMonitor(hwc, monId));
                    std::cout<<" finalPwr="<<finalPwr;                
                }
                std::cout<<std::endl;
            }
            if (!ok) {
                reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
                reg.setOffs(mod.getRegOffset()); // Point to our module.
                powerDownPA(reg, dpChan, pwrEn); // power down PA if not ok
            }
        }
        return ok;
    }

    int doPaCal(Core::HWContext &hwc, RAVEN_PortModule &mod, int monId, int dpChan, int pwrEn, int priorCal, bool force) {

        double measI(mod.readMonitor(hwc, monId));
        double target(paTarget(monId));
        double tolerance(paTolerance(monId));
        if (debugFlags & 0x1) 
            std::cout<<" "<<mod.getIndexName()<<":"<<mod.getName()<<":calibratePA(paId="<<monId
                     <<" <"<<MonitorInfo::monName(monId)<<">)"
                     <<" currVal="<<Cosmos::AmperageValue(measI)
                     <<" target="<<Cosmos::AmperageValue(target)
                     <<" tolerance="<<Cosmos::AmperageValue(tolerance)
                     <<" priorCal=0x"<<std::hex<<priorCal<<std::dec
                     <<std::endl;

        int currControl(0xff);
        int Vg(currControl);
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus());
        reg.setOffs(mod.getRegOffset()); // Repoint to our module.
        if (force) { // Startup PA.
            powerDownPA(reg, dpChan, pwrEn);
            // step2: turn on pwr
            reg.write(PWR_ENA, (pwrEn | (pwrEn<<1)));
            if (!hwc.isSimMode()) 
                reg.waitForTag(reg.getTag(50000));// 50ms

            measI = mod.readMonitor(hwc, monId);
            if (measI >= 85e-3) 
                return -1;
        }
        else {
            setDigiPot(reg, 2, dpChan, Vg);
            if (!hwc.isSimMode()) {
                reg.waitForTag(reg.getTag(0)); // Wait for register to be written,
                hwc.usDelay().wait(100000); // Use SW delay to wait 100msec for initial value. 
            }
        }

        double last_error(1e9);
        int step(1);
        int tryC(0);
        int limit(60);
        bool done(false);
        while (!done && (tryC++ < limit)) {
            measI = mod.readMonitor(hwc, monId);
            double error(calcErr(measI, target));

            // bail out if the error starts to grow once close to the target
            if ((error < 8*tolerance) && (error > last_error)) {
                currControl -= step;
                done = true;
            }
            else {
                last_error = error;

                // determine the next step
                if (error < (tolerance * 4.0))      // if error up to 2x the tolerance
                    step = (measI > target ? 1 : -1);
                else if (error < (tolerance * 8.0)) // if error is up to 4x the tolerance
                    step = (measI > target ? 2 : -2);
                else // if error above 4x the tolerance
                    step = (measI > target ? 4 : -4);
    
                currControl += step;
            }
            // limit current control
            currControl = (currControl < 0 ? 0 : (currControl > 0xFF ? 0xFF : currControl));

            if (debugFlags & 0x1)
                std::cout<<" "<<mod.getIndexName()<<":"<<mod.getName()<<":PACal-"<<MonitorInfo::monName(monId)
                         <<" Try:"<<tryC<<std::hex<<"= 0x"<<std::setw(2)<<Vg
                         <<" measI="<<Cosmos::AmperageValue(measI)
                         <<" delta="<<Cosmos::AmperageValue(measI - target)
                         <<" newCal=0x"<<std::setw(2)<<currControl
                         <<std::dec<<std::endl;

            Vg = currControl;
            reg.setRegisterBus(mod.getRegisterBus());
            reg.setOffs(mod.getRegOffset()); // Repoint to our module.
            setDigiPot(reg, 2, dpChan, Vg);
            if (!hwc.isSimMode()) {
                reg.waitForTag(reg.getTag(0)); // Wait for register to be written,
                hwc.usDelay().wait(1000000); // Use SW delay to wait 1sec
            }
        }
        if (debugFlags & 0x1)
            std::cout<<" "<<mod.getIndexName()<<":"<<mod.getName()<<":PACal-"<<MonitorInfo::monName(monId)
                 <<" Done: Trys="<<tryC<<std::hex<<" calVal=0x"<<std::setw(2)<<Vg
                 <<" measI="<<Cosmos::AmperageValue(measI)<<" delta="<<Cosmos::AmperageValue(measI - target)
                 <<" priorCal=0x"<<priorCal
                 <<std::dec<<std::endl;

        return (tryC < limit) ? (0x8000|Vg) : 0xffff;
    }


    void resetPort(Core::HWContext &hwc, RAVEN_PortModule &mod) {
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
        reg.setOffs(mod.getRegOffset()); // Point to our module.

        // Write all attenuators to max (DSA1 .. 7).
        reg.write(ATTEN, (ATTEN_ATEN1_LE | ATTEN_ATEN2_LE | ATTEN_ATEN3_LE | ATTEN_ATEN4_LE
                          | ATTEN_ATEN5_LE | ATTEN_ATEN6_LE | ATTEN_ATEN7_LE | ATTEN_ATEN_DAT));

        //SetPortMode(mode=RF_PORT_RCV_MODE_ISOLATED, port=RF_PORT_ALL, dsa4/6=31.5, gain=RF_PORT_GAIN_TERMINATED);
        reg.write(SWITCH_B, (SWITCH_B_SW04 | SWITCH_B_SW04_WE |  // Port1 = RF_PORT_RCV_MODE_ISOLATED
                             SWITCH_B_SW08_WE));                 // Port2 = RF_PORT_RCV_MODE_ISOLATED
        reg.write(SWITCH_C, (SWITCH_C_SW20 |                     // Port1 = RF_PORT_GAIN_TERMINATED
                             SWITCH_C_SW24 | SWITCH_C_SW25 |     // Port2 = RF_PORT_GAIN_TERMINATED
                             SWITCH_C_SWC_3_WE | SWITCH_C_SWC_2_WE));

        //SetPortVector(mode=RF_PORT_RCV_MODE_ISOLATED, port=RF_PORT_ALL, dsa5/7=31.5);
        reg.write(SWITCH_E, (SWITCH_E_SW05_WE |                  // Port1 = RF_PORT_RCV_MODE_ISOLATED
                             SWITCH_E_SW07 | SWITCH_E_SW07_WE)); // Port2 = RF_PORT_RCV_MODE_ISOLATED

        //SetSrcIn(mode=RF_PORT_SRC_MODE_ISOLATED, dsa3=31.5);
        reg.write(SWITCH_A, (SWITCH_A_SWA_1_WE | SWITCH_A_SW10 | SWITCH_A_SWA_0_WE));

        //SetRcvRF(gain=RF_PORT_GAIN_TERMINATED);
        reg.write(SWITCH_C, (SWITCH_C_SW26 | SWITCH_C_SW27 | SWITCH_C_SWC_1_WE));

        //SetRcvIF(dsa2=31.75, filter=RF_PORT_FILTER_ISOLATED); 
        reg.write(SWITCH_H, (SWITCH_H_SWH_0_WE | SWITCH_H_SW14_V1 | SWITCH_H_SW14_V2 | SWITCH_H_SW13_V2));

        hwc.usDelay() |= reg.getTag(1000).get();  // Post a 1ms delay.
    }
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
void RAVEN_PortModule::hwProbe(Core::HWContext &hwc) 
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

void RAVEN_PortModule::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredPort); // assure our isPortMod() returns true.
    
    using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    int pstat(reg.read(PWR_ENA));
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbe "<<getStateString(doesExist())
                 <<" Pstat="<<std::hex<<pstat<<std::dec<<std::endl;

    int expectedPwr(PWR_ENA_PWR1 | PWR_ENA_PWR2 | PWR_ENA_PWR3 | PWR_ENA_PWR4 | PWR_ENA_PWR5 | PWR_ENA_PWR6);
    bool needsPwrUp((pstat & expectedPwr) != expectedPwr);
    if ((pstat & expectedPwr) != expectedPwr) {
        reg.write(REV_RESET, 0x8000); // If we do not have basic power enabled, first issue a FPGA reset.
        reg.waitForTag(reg.getTag(1000)); // Wait 1ms.
    }

    reg.write(PWR_ENA, (PWR_ENA_PWR1 | PWR_ENA_PWR1_WE | // LO Amp Pwr
                        PWR_ENA_PWR2 | PWR_ENA_PWR2_WE | // IF Amp1 Pwr
                        PWR_ENA_PWR4 | PWR_ENA_PWR4_WE | // IF Amp2 Pwr
                        PWR_ENA_PWR5 | PWR_ENA_PWR5_WE)); // VDD Amp1 Pwr

    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    if (needsPwrUp) {
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Repoint to our module after calling readAdc.
        setDigiPot(reg, 2,1, RAVEN_LO_AMP_DIG_POT_RESET_CODE); // power up the LO amplifier
    }

    union {
        unsigned short word[2];
        unsigned char  tbl[4];
    } calVals;
    getFlashMem().read(hwc, 0x000, calVals.tbl, sizeof(calVals.tbl));

    powerUpPA(hwc, *this, LOX2_MonId,  1, PWR_ENA_PWR3, calVals.word[0], needsPwrUp); // Powerup LO doubler: HMC573
    powerUpPA(hwc, *this, SrcPA_MonId, 2, PWR_ENA_PWR6, calVals.word[1], needsPwrUp); // Power up SrcPA amp: HCM1082

    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Repoint to our module
    reg.write(SWITCH_D, SWITCH_D_SW32_WE | SWITCH_D_SW33_WE | SWITCH_D_SW34_WE); // Assure LNA's with active low (0) enables are on.
    reg.write(SWITCH_E, SWITCH_E_SW35_WE);

    resetPort(hwc, *this);

    if (debugFlags & 2) {
        pstat=reg.read(PWR_ENA);
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":configFinalizeEnd Pstat="<<std::hex<<pstat
                 <<" Lo/Src PaCal="<<calVals.word[0]<<"/"<<calVals.word[1]<<std::dec<<std::endl;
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
void RAVEN_PortModule::selfInit(Core::HWContext &hwc)
{
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":selfInit "<<getStateString(doesExist())<<std::endl;

    if (doesExist()) {

        getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

        resetPort(hwc, *this);
    }
    if (debugFlags & 2) {
        using namespace LTXC::RAVEN_BRICK::RAVEN_ONLY::RF;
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
void RAVEN_PortModule::calibratePA(Core::HWContext &hwc, int paId, bool save)
{
    if (!doesExist() || hwc.isSimMode()) return;

    resetPort(hwc, *this);

    int saveDbg(debugFlags);
    debugFlags |= 1;
    Core::Eeprom &flash(getFlashMem());
    // call base class function
    union {
        unsigned int   whole;
        unsigned short word[2];
        unsigned char  tbl[4];
    } newCal, calOrig;
    flash.read(hwc, 0x000, calOrig.tbl, sizeof(calOrig.tbl));
    newCal.word[0] = doPaCal(hwc, *this, LOX2_MonId,  1, PWR_ENA_PWR3, calOrig.word[0], true);
    newCal.word[1] = doPaCal(hwc, *this, SrcPA_MonId, 2, PWR_ENA_PWR6, calOrig.word[1], true);
    debugFlags = saveDbg;
      
    if ((newCal.word[0] != 0xFFFF) && (newCal.word[1] != 0xFFFF)) {
        if (save && (newCal.whole != calOrig.whole)) {
            if ((flash.clear(hwc, 0x000, sizeof(newCal)) == 0) ||
                (!flash.write(hwc, 0x000, newCal.tbl, sizeof(newCal.tbl)))) {
                std::stringstream detail;
                detail<<getIndexName()<<":"<<getName()<<":CalibratePA";
                COSMOS_USER_THROW(Cosmos::HwError, "RAVEN:PortModule Unable to write to flash memory", detail.str());
            }
        }
    }
    else if (debugFlags & 0x1)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<" CalibratePA Error: Code 1: 0x"<<std::hex<<newCal.word[0]
                 <<" Code 2: 0x"<<newCal.word[1]<<std::dec<<std::endl;

}

//------------------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &RAVEN_PortModule::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RAVEN_PortModule::readMonitor(Core::HWContext &hwc, int monId) const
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
        reg.waitForTag(reg.getTag(50000)); // Wait 50ms.
    }

    // Select correct ANA_MUX
    unsigned int muxc((info->getMux()!=RAVEN_ANA_MUXC) ? ANA_MUX_ANAMUX_EN_C : // Mux c not selected assure enable is deactivated.
                      (info->getChannel() << ANA_MUX_ANAMUX_A_C_OFFSET) & ANA_MUX_ANAMUX_A_C);
    unsigned int muxb((info->getMux()!=RAVEN_ANA_MUXB) ? ANA_MUX_ANAMUX_EN_B : // Mux b not selected assure enable is deactivated.
                      (info->getChannel() << ANA_MUX_ANAMUX_A_B_OFFSET) & ANA_MUX_ANAMUX_A_B);
    reg.write(ANA_MUX, ANA_MUX_ANAMUX_C_WE | muxc | ANA_MUX_ANAMUX_B_WE | muxb);

    // make measurement
    double result(getMsbBoard().getConfigHelper().readAdcV(hwc, getModNum(), 
                                                           ((info->getMux()==RAVEN_ANA_ADC) ? info->getChannel() : 7)));

    reg.setRegisterBus(getRegisterBus()); // Reset to our bus 
    reg.setOffs(getRegOffset()); // Point to our module.

    // disable detectors if applicable
    if (info->getDetectorBit())
        reg.write(DET_ENA, DET_ENA_DETEN_WE);

    // scale result by factor defined in table
    result = (result * info->getScale()) + info->getOffset();

    if ((debugFlags & 3) == 3) {
        std::cout << "RAVEN_PortModule::readMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
