/*************************************************************************\
* (c) Copyright 2011-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RD_BRICKPortModuleBoard.h" // Assure can compile standalone.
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
using Xseries::RD_PortModuleBoard;

//------------------------------------------------------------------------------------------------
RD_PortModuleBoard::RD_PortModuleBoard(Xseries::RF_ModuleSupportBoardV2 &msb, const RF_BrickModule::NameSimId &mId, int id):
    RF_BrickModuleV2(msb, mId, id)
{
}

RD_PortModuleBoard::~RD_PortModuleBoard()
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
    using namespace Xseries;
    using namespace LTXC::REDDRAGON_BRICK::PORT_ONLY::RF;
    class MonitorInfo {
        Cosmos::TokenCodeSet rdMonitorTSet;
        RDMonitorCode _monCode00; // Order defines printout order for debugFlg2.
        RDMonitorCode _monCode01;
        RDMonitorCode _monCode03;
        RDMonitorCode _monCode04;
        RDMonitorCode _monCode05;  // SrcPA
        RDMonitorCode _monCode06;  // LO PA
        RDMonitorCode _monCode17;  // RF PA. Placed here so Vdd's all print together

        RDMonitorCode _monCode07;
        RDMonitorCode _monCode08;
        RDMonitorCode _monCode10;
        RDMonitorCode _monCode11;
        RDMonitorCode _monCode20; // Placed here so temps print together
        RDMonitorCode _monCode12;
        RDMonitorCode _monCode13;
        RDMonitorCode _monCode16;

        RDMonitorCode _monCode14;
        RDMonitorCode _monCode15;
        RDMonitorCode _monCode18;
        RDMonitorCode _monCode19;
        RDMonitorCode _monCode21;
        RDMonitorCode _monCode02;
        RDMonitorCode _monCode09;
        RDMonitorCode _monCodeff;

        MonitorInfo():
            //              name             id      tokenSet          desc                   mux       channel  scale  offset  detector
            _monCode00( "Det_Vout1",  0x00, rdMonitorTSet, "Mux A - S1", RDMonitorCode::ANA_ADC,   0,     1.0 ,   0.0, DET_ENA_DETECT_1 ), // RF_PORT_ANA_DET_RF_VOUT_1
            _monCode01( "Det_Vout2",  0x01, rdMonitorTSet, "Mux A - S2", RDMonitorCode::ANA_ADC,   1,     1.0 ,   0.0, DET_ENA_DETECT_2 ), // RF_PORT_ANA_DET_RF_VOUT_2
            _monCode03( "Det_Vout4",  0x03, rdMonitorTSet, "Mux A - S4", RDMonitorCode::ANA_ADC,   3,     1.0 ,   0.0, DET_ENA_DETECT_4 ), // RF_PORT_ANA_DET_RF_VOUT_4
            _monCode04( "Det_Vout5",  0x04, rdMonitorTSet, "Mux A - S5", RDMonitorCode::ANA_ADC,   4,     1.0 ,   0.0, DET_ENA_DETECT_5 ), // RF_PORT_ANA_DET_RF_VOUT_5
            _monCode05( "Vdd_PA",     0x05, rdMonitorTSet, "Mux A - S6", RDMonitorCode::ANA_ADC,   5,     0.10 ,   0.0,    0  ), // RF_PORT_VDD_PA_SIDE_1
            _monCode06( "Vdd_LO",     0x06, rdMonitorTSet, "Mux A - S7", RDMonitorCode::ANA_ADC,   6,     0.05 ,   0.0,    0  ), // RF_PORT_VDD_PA_LO
            _monCode17( "Vdd_RF",     0x11, rdMonitorTSet, "Mux C - S4", RDMonitorCode::ANA_MUX_C, 4,     0.05 ,   0.0,    0  ), // RF_PORT_VDD_PA_I

            _monCode07( "Det_Temp1",  0x07, rdMonitorTSet, "Mux B - S1", RDMonitorCode::ANA_MUX_B, 1,   500.0 ,-275.0, DET_ENA_DETECT_1 ), // RF_PORT_ANA_DET_TEMP_1
            _monCode08( "Det_Temp2",  0x08, rdMonitorTSet, "Mux B - S2", RDMonitorCode::ANA_MUX_B, 2,   500.0 ,-275.0, DET_ENA_DETECT_2 ), // RF_PORT_ANA_DET_TEMP_2
            _monCode10( "Det_Temp4",  0x0A, rdMonitorTSet, "Mux B - S4", RDMonitorCode::ANA_MUX_B, 4,   500.0 ,-275.0, DET_ENA_DETECT_4 ), // RF_PORT_ANA_DET_TEMP_4
            _monCode11( "Det_Temp5",  0x0B, rdMonitorTSet, "Mux B - S5", RDMonitorCode::ANA_MUX_B, 5,   500.0 ,-275.0, DET_ENA_DETECT_5 ), // RF_PORT_ANA_DET_TEMP_5
            _monCode20( "AnaTmpLNA",  0x14, rdMonitorTSet, "Mux C - S7", RDMonitorCode::ANA_MUX_C, 7,   100.0 , -50.0,    0  ), // RF_PORT_ANA_TEMP_LNA
            _monCode12( "P10V_LNA",   0x0C, rdMonitorTSet, "Mux B - S6", RDMonitorCode::ANA_MUX_B, 6,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_LNA_MON
            _monCode13( "P10V_IF",    0x0D, rdMonitorTSet, "Mux B - S7", RDMonitorCode::ANA_MUX_B, 7,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_IF_MON
            _monCode16( "P10V_LO",    0x10, rdMonitorTSet, "Mux C - S3", RDMonitorCode::ANA_MUX_C, 3,     0.5 ,   0.0,    0  ), // RF_PORT_P10V_LO

            _monCode14( "P2p75V",     0x0E, rdMonitorTSet, "Mux C - S1", RDMonitorCode::ANA_MUX_C, 1,     1.0 ,   0.0,    0  ), // RF_PORT_P2_75V_B5
            _monCode15( "PV5",        0x0F, rdMonitorTSet, "Mux C - S2", RDMonitorCode::ANA_MUX_C, 2,     2.0 ,   0.0,    0  ), // RF_PORT_P5V
            _monCode18( "P3p3V_3B",   0x12, rdMonitorTSet, "Mux C - S5", RDMonitorCode::ANA_MUX_C, 5,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B3
            _monCode19( "P3p3V_4B",   0x13, rdMonitorTSet, "Mux C - S6", RDMonitorCode::ANA_MUX_C, 6,     1.0 ,   0.0,    0  ), // RF_PORT_P3_3V_B4
            _monCode21( "PVdd_PA",    0x15, rdMonitorTSet, "Mux C - S8", RDMonitorCode::ANA_MUX_C, 8,     4.0 ,   0.0,    0  ), // RF_PORT_VDD_PA_V
            _monCode02( "Adc3Spare",  0x02, rdMonitorTSet, "Mux A - S3", RDMonitorCode::ANA_ADC,   2,     1.0 ,   0.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_RF_VOUT_3
            _monCode09( "MxB3Spare",  0x09, rdMonitorTSet, "Mux B - S3", RDMonitorCode::ANA_MUX_B, 3,     1.0 ,   0.0, DET_ENA_DETECT_3 ), // RF_PORT_ANA_DET_TEMP_3
            _monCodeff( "ADC_Temp",   0xff, rdMonitorTSet, "ADC Temp",   RDMonitorCode::ANA_ADC,   8,  1000.0 ,-258.0,    0  )

        { /* Intentionally left blank */ }

        ~MonitorInfo() { /* Intentionally left blank */ }
    public:
        static const Cosmos::TokenCodeSet &get() {
            static MonitorInfo *self(new MonitorInfo);
            return self->rdMonitorTSet;
        }
        static const char *monName(int id) {
            const Cosmos::TokenCode *tcode(get().find(id));
            if (tcode) return tcode->name();
            return "unknown";
        }
    };

    //--------------------------------------------------------------------------------------------
    //--------------------------------------------------------------------------------------------
    struct PaPwrDef { // PA Calibration control structure.
        std::string name; // PA name, empty name is end of table.
        const int monId;  // Monitor Id
        const double target;
        const double tolerance;
        const int digipot;
        const int digipotChan;
        const XDB::REG_MASK_TYPE pwrMask;
        const int vctrlCode;

        double calcErr(double val) const {
            double vdif(val - target);
            return vdif < 0 ? -vdif : vdif;
        }
        bool inTolerance(double val, double rng = 1.0) const {
            double vdif(calcErr(val));
            return vdif < (tolerance * rng);
        }
    }
        digiPotPowerTable[] {
            { "LO_PA",  0x06,  65e-3, 2e-3, 2, 1, PWR_ENA_POWER_10V_LO, -1},
            { "MSR_PA", 0x11,  65e-3, 2e-3, 2, 2, PWR_ENA_POWER_4P5V,   -1},
            { "SRC_PA", 0x05, 280e-3, 4e-3, 1, 1, PWR_ENA_POWER_8V,   0xC0},
                { "",  0,0.0,0.0,0,0,0,0 }}; // End of list.

    enum {
        NumPaVals = 0x000003 // Needs to match number of digPotPaData entries.
    };

    //--------------------------------------------------------------------------------------------
    class PaCalUfm { // PA Calibration data storage for FPGA UnifiedFlashMemory save/read
        int _calVals[NumPaVals];
        bool _needToSave;
        bool _validData;

        PaCalUfm(): _needToSave(false), _validData(false) {
            memset(_calVals, 0xff, sizeof(_calVals));
        }
        ~PaCalUfm() { }

    public:
        bool needToSave() const { return _needToSave; }
        bool validData() const { return _validData; }
        int getVal(int idx) const {
            idx %= NumPaVals;
            return _calVals[idx];         
        }
        void setVal(int idx, int val) {
            if (val < 0) return;
            idx %= NumPaVals;
            if (_calVals[idx] != val) {
                _calVals[idx] = val;
                _needToSave = true;
            }
        }
        void readMemory(RD_PortModuleBoard &par, Core::HWContext &hwc) {
            short dataArr[NumPaVals];
            par.getFlashMem().read(hwc, 0, (unsigned char *) &dataArr[0], NumPaVals*sizeof(short));
            bool badData(false);
            for(int i(0); i<NumPaVals && !badData; ++i)
                badData |= ((dataArr[i] & 0xff00) != 0x8000);

            _validData = !badData;
            if (!badData) { // Good, move data into saveSpace.
                for(int i(0); i < NumPaVals; ++i)
                    _calVals[i] = dataArr[i] & 0xff;
            } 
            if (debugFlags & 2) {
                std::cout<<" "<<par.getIndexName()<<":"<<par.getName()
                         <<":UFM PA read image: Valid="<<_validData
                          <<": "<<std::hex<<std::setfill('0');
                for(int i(0), j(0); i < NumPaVals; ++i, ++j)
                    std::cout<<" "<<std::setw(4)<<dataArr[i];
                std::cout<<std::dec<<std::setfill(' ')<<std::endl;
            }
        }
        void saveMemory(RD_PortModuleBoard &par, Core::HWContext &hwc) {
            short dataArr[NumPaVals];
            for(int i(0); i < NumPaVals; ++i) // Copy cal vals into dataArr
                dataArr[i] = _calVals[i] | 0x8000;
            std::cout<<" "<<par.getIndexName()<<":"<<par.getName()
                     <<":UFM PA image: "<<std::hex<<std::setfill('0');
            for(int i(0); i < NumPaVals; ++i) // Copy cal vals into dataArr
                std::cout<<" "<<std::setw(4)<<dataArr[i];
            std::cout<<std::dec<<std::setfill(' ')<<std::endl;
            par.getFlashMem().clear(hwc, 0, 1);
            hwc.usDelay().wait(10000);
            par.getFlashMem().write(hwc, 0, (unsigned char *) &dataArr[0], NumPaVals*sizeof(short));
            _needToSave = false;
            _validData = true;
        }

        static PaCalUfm *get(RD_PortModuleBoard &mod, Core::HWContext &hwc, bool forceRead) {
            typedef std::map<RD_PortModuleBoard*, PaCalUfm*> PaCalMap;
            static Cosmos::Mutex _myMu;
            static PaCalMap* _calMap(new PaCalMap);
            
            Cosmos::Mutex::Lock lock(_myMu);
            PaCalMap::iterator itr(_calMap->insert(PaCalMap::value_type(&mod,0)).first);
            if (!itr->second) {
                itr->second = new PaCalUfm();
                lock.unlock(); // Done with table access.
                itr->second->readMemory(mod, hwc);
            }
            else if (forceRead)
                itr->second->readMemory(mod, hwc);

            return itr->second;
        }
    };

    //--------------------------------------------------------------------------------------------
    //PA power control methods:  setDigiPot, powerDownPa, powerUpPa (includes calbration)
    void setDigiPot(Core::Register &reg, int id, int chan, int val) {
        reg.write(((id == 1) ? DIGIPOT0 : DIGIPOT1), ((chan == 1 ? 0 : DIGIPOT0_DP0_RDACBIT) | (val & 0xff)));
    }

    void powerDownPA(Core::Register &reg, const struct PaPwrDef &pCtl) {
        setDigiPot(reg, pCtl.digipot, pCtl.digipotChan, 0xFF); // Set to min to shut off current.
        if (!reg.isSimMode()) 
            reg.waitForTag(reg.getTag(100000));// 100ms

        if (pCtl.vctrlCode >= 0) { // set Vctrl to mid point (0V, digipot channel 2 to 0x80)
            setDigiPot(reg, pCtl.digipot, 2, 0x80); // it must never exceed Vdd
            if (!reg.isSimMode()) 
                reg.waitForTag(reg.getTag(100000));// 100ms
        }    
        reg.write(PWR_ENA, pCtl.pwrMask << 1); // Toggle powerSupply off.
        if (!reg.isSimMode()) 
            reg.waitForTag(reg.getTag(100000));// 100ms
    }

    int powerUpPA(Core::HWContext &hwc, Xseries::RF_BrickModule &mod, 
                   const struct PaPwrDef &pCtl, int cVal, bool doCal, bool dcvDirect) {

        double paPwr(doCal ? 0.0 : mod.readMonitor(hwc, pCtl.monId));

        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(mod.getRegisterBus());
        reg.setOffs(mod.getRegOffset()); // Point to our module.
        int pstat = reg.read(PWR_ENA);
        if (!pCtl.inTolerance(paPwr,3) || !(pstat&pCtl.pwrMask) || doCal) {
            // Do PA Startup: Assure we go thru full power-cycle sequence to stop possible damage to PA.
            powerDownPA(reg, pCtl); // Step1.  Make sure pa is powered down

            reg.write(PWR_ENA, (pCtl.pwrMask << 1) | pCtl.pwrMask); // Step2. Turn Vdd on
            if (!hwc.isSimMode()) 
                reg.waitForTag(reg.getTag(100000));// 100ms

            double current1(mod.readMonitor(hwc, pCtl.monId)); // check if current is less than 85mA
            double current2(-1e3);
            bool ok = false; // it will probably be around zero since the Vgate is at minimum 
            if (current1 < 85e-3) {
                if (pCtl.vctrlCode >= 0) { // set Vctrl to the code
                    reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
                    reg.setOffs(mod.getRegOffset()); // Point to our module.
                    setDigiPot(reg, pCtl.digipot, 2, pCtl.vctrlCode);
                    if (!hwc.isSimMode()) 
                        reg.waitForTag(reg.getTag(100000)); //100ms
    
                    // read current again
                    current2 = mod.readMonitor(hwc, pCtl.monId);
                    if (current2 < 50e-3) ok = true;
                }
                else ok = true;
            }
            if ((debugFlags & 2) || (!ok)) {
                std::cout << " "<<mod.getIndexName()<<":"<<mod.getName()<<":startUpPA("<<pCtl.name<<"):"
                          <<MonitorInfo::monName(pCtl.monId)<<"="<<paPwr<<","<<current1;
                if (current2 > 0) std::cout<<","<<current2;
                if (!ok) std::cout<<" **** Powered Off";
                else {
                    std::cout<<" CalV=0x"<<std::hex<<cVal<<std::dec;
                    if (doCal) std::cout<<" startingCal sequence.";
                }
                std::cout<<std::endl;
            }
            if (!ok) {
                reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
                reg.setOffs(mod.getRegOffset()); // Point to our module.
                powerDownPA(reg, pCtl); // power down PA if not ok
                
                if (dcvDirect) {
                    std::stringstream detail;
                    detail<<mod.getIndexName()<<":"<<mod.getName()<<":PA("<<pCtl.name<<"):"<<MonitorInfo::monName(pCtl.monId);
                    COSMOS_USER_THROW(Cosmos::HwError, "RedDragon:PortModule Unable to startup PA", detail.str());
                }
                return -1;
            }
        }

        if (doCal) {
            Cosmos::MicroSecDelay cpuDelay;
            double stepDly(1); // 1sec is needed for each cal step for stability.
            int walkDir(-1); // Port PA's all start at max resistance and walk value down.
            int currVal(0xff); // Start at max resistance in DigiPot.
            int stepVal(0x4); // Start in coarse steps.
            bool calErr(false);
            int lastVal(0xff);
            double lastErr(pCtl.target);
            int tryCnt(2);
            while(!calErr) {
                reg.waitForTag(reg.getTag(0)); // Wait for register to be written,
                cpuDelay.wait(stepDly * 1e6); // Wait for power to settle out, use SW-cpuDelay to support more than 250ms max regTagDelay.
                double paPwr(mod.readMonitor(hwc, pCtl.monId));
                double error(pCtl.calcErr(paPwr));
                if ((debugFlags & 2) || dcvDirect) // Always log when called from DCV Environment.
                    std::cout<<"PACal:"<<mod.getIndexName()<<":"<<mod.getName()<<":"
                             <<pCtl.name<<":"<<MonitorInfo::monName(pCtl.monId)
                             <<"="<<paPwr*1e3<<"mA, err="<<error*1e3<<"mA"
                             <<" calVal="<<std::hex<<currVal<<" SSize="<<stepVal<<std::dec
                             <<std::endl;

                if (paPwr > pCtl.target) {// Past target.
                    if (stepVal > 1) { 
                        currVal -= stepVal * walkDir; // Move back by a full current step.
                        stepVal /= 2; // Cut step in half.
                    }
                    else if (--tryCnt > 0) {
                        lastVal = currVal;
                        currVal -= 2 * walkDir; // Move back 2 bits to walk into again.
                    }
                    else {
                        if (lastErr < error) currVal = lastVal;
                        break; // At target, We are done.
                    }
                }
                else lastVal = currVal;
                lastErr = error; // Save for when end of search reached.
                currVal += stepVal * walkDir; // Move to next step.

                if (currVal < 0)    calErr= true, cVal= -1;
                if (currVal > 0xff) calErr= true, cVal= -1;

                reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
                reg.setOffs(mod.getRegOffset()); // Point to our module.
                if (calErr) powerDownPA(reg, pCtl);
                else
                    setDigiPot(reg, pCtl.digipot, pCtl.digipotChan, currVal);
            }
            Cosmos::MicroSecDelay::wait(500000); // Wait 500ms
            std::cout <<" "<<mod.getIndexName()<<":"<<mod.getName()
                      <<":PACal-End("<<pCtl.name<<"):"<<MonitorInfo::monName(pCtl.monId);
            if (calErr) std::cout<<" **** CALError - PA Powered Off ****";
            else 
                std::cout<<"="<<mod.readMonitor(hwc, pCtl.monId)*1e3
                         <<"mA CalV=0x"<<std::hex<<currVal<<" priorVal="<<cVal
                         <<" lastV="<<lastVal<<std::dec<<" lastErr="<<lastErr*1e3;
            std::cout<<std::endl;
            if (!calErr) cVal = currVal;
            else if (dcvDirect) {
                std::stringstream detail;
                detail<<mod.getIndexName()<<":"<<mod.getName()<<":PA("<<pCtl.name<<"):"<<MonitorInfo::monName(pCtl.monId);
                COSMOS_USER_THROW(Cosmos::HwError, "RedDragon:PortModule Unable to calibrate PA", detail.str());
            }
        }
        else if (cVal >= 0) {
            reg.setRegisterBus(mod.getRegisterBus()); // After readMonitor assure regBus is restored.
            reg.setOffs(mod.getRegOffset()); // Point to our module.
            setDigiPot(reg, pCtl.digipot, pCtl.digipotChan, cVal);
            if (debugFlags & 2) {
                Cosmos::MicroSecDelay::wait(200000); // Wait 200ms
                std::cout <<" "<<mod.getIndexName()<<":"<<mod.getName()
                          <<"::powerUpPA("<<pCtl.name<<"):"<<MonitorInfo::monName(pCtl.monId)
                          <<"="<<mod.readMonitor(hwc, pCtl.monId)*1e3
                          <<"mA CalV=0x"<<std::hex<<cVal<<std::dec
                          <<std::endl;
            }
            hwc.usDelay() |= reg.getTag(10000).get(); // Post a 10ms delay.
        }
        return cVal;
    }

    void setDefaultPath(Core::Register &reg) { // Default / dutsafe relay setup.
        for(int x(1); x <= 4; ++x)
            reg.write(ATTEN, (ATTEN_ATEN_LE // Set all DSAs to Max attenuation
                              | ATTEN_ATEN_SEL_WE | ((   x << ATTEN_ATEN_SEL_OFFSET) & ATTEN_ATEN_SEL) 
                              | ATTEN_ATEN_DAT_WE | ((0x7f << ATTEN_ATEN_DAT_OFFSET) & ATTEN_ATEN_DAT)));
                              
        
        reg.write(SWITCH_A, SWITCH_A_SWA_1_WE | SWITCH_A_SW01 | // RF_PORT_SRC_MODE_ISOLATED (DETECTOR)
                  SWITCH_A_SWA_0_WE |SWITCH_A_SW17); // RF_PORT_SRC_NOISE

        unsigned short switchB =
            SWITCH_B_SW04_WE | // Port A RF_PORT_RCV_MODE_ISOLATED
            SWITCH_B_SW08_WE | // Port B RF_PORT_RCV_MODE_ISOLATED
            SWITCH_B_SW02_WE | // Port C RF_PORT_RCV_MODE_ISOLATED
            SWITCH_B_SW09_WE;  // Port D RF_PORT_RCV_MODE_ISOLATED
        reg.write(SWITCH_B, switchB);
        
        unsigned short switchC =
            SWITCH_C_SWC_0_WE | SWITCH_C_SW30 | // Port A Gain TERMINATED
            SWITCH_C_SWC_1_WE | SWITCH_C_SW27 | // Port B Gain TERMINATED
            SWITCH_C_SWC_2_WE | SWITCH_C_SW24 | // Port C Gain TERMINATED
            SWITCH_C_SWC_3_WE | SWITCH_C_SW21;  // Port D Gain TERMINATED
        reg.write(SWITCH_C, switchC);
        
        //SWITCH_E
        unsigned short switchE =
            SWITCH_E_SW07_WE | // Port A RF_PORT_RCV_MODE_ISOLATED
            SWITCH_E_SW05_WE | // Port B RF_PORT_RCV_MODE_ISOLATED
            SWITCH_E_SW37_WE | // Port C RF_PORT_RCV_MODE_ISOLATED
            SWITCH_E_SW35_WE;  // Port D RF_PORT_RCV_MODE_ISOLATED
        reg.write(SWITCH_E, switchE); 
                
        //SWITCH_F 
        unsigned short switchF =
            SWITCH_F_SWF_0_WE | SWITCH_F_SW47 | // GAIN TERMINATED
            SWITCH_F_SWF_3_WE | SWITCH_F_SWF_2_WE | 
            SWITCH_F_SW39_V1 | SWITCH_F_SW39_V2 | SWITCH_F_SW40_V2;  // RF_PORT_DISCRIMINATOR_5GHZ,
        reg.write(SWITCH_F, switchF); 
        
        //P_SWITCH_H
        unsigned short switchH =
            SWITCH_H_SWH_3_WE | SWITCH_H_SWH_1_WE | 
            SWITCH_H_SW56_V2 | SWITCH_H_SW58_V2 | SWITCH_H_SW58_V3 |  // RF_PORT_DIPLEXER_7MHZ
            SWITCH_H_SWH_0_WE | SWITCH_H_SWH_2_WE | 
            SWITCH_H_SW13_V3 | SWITCH_H_SW14_V1 | SWITCH_H_SW14_V2; // RF_RD_FILTER_HP_1000MHZ                              
        reg.write(SWITCH_H, switchH); 
    }
}
//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
void RD_PortModuleBoard::hwProbe(Core::HWContext &hwc) 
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

    using namespace LTXC::REDDRAGON_BRICK::PORT_ONLY::RF;
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    int pstat(reg.read(PWR_ENA));
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbe "<<getStateString(doesExist())
                 <<" Pstat="<<std::hex<<pstat<<std::dec<<std::endl;

    if ((pstat & (PWR_ENA_POWER_10V | PWR_ENA_POWER_10V_IF)) == 0) { 
        reg.write(REV_RESET, 0x8000); // If we do not have basic power enabled, first issue a FPGA reset.
        reg.waitForTag(reg.getTag(1000)); // Wait 1ms.
    }

    getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

    reg.setRegisterBus(getRegisterBus()); // Reset regbus after readAdc.
    reg.setOffs(getRegOffset()); // Point to our module.
    setDefaultPath(reg);

    // Apply base power.
    reg.write(PWR_ENA, (PWR_ENA_POWER_10V_WE    | PWR_ENA_POWER_10V |
                        PWR_ENA_POWER_10V_IF_WE | PWR_ENA_POWER_10V_IF));

    PaCalUfm *paCal(PaCalUfm::get(*this, hwc, true));
    if (paCal->validData()) // If we have good calTable, load/init HW here.
        for(int i(0); !digiPotPowerTable[i].name.empty(); ++i) 
            powerUpPA(hwc, *this, digiPotPowerTable[i], paCal->getVal(i), false, false);

    if (debugFlags & 2) {
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Point to our module.
        pstat=reg.read(PWR_ENA);
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":hwProbeEnd Pstat="<<std::hex<<pstat<<std::dec<<std::endl;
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

void RD_PortModuleBoard::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    RF_BrickModuleV2::configFinalize(hwc, cmode);
    setState(NameSimId::RequiredPort); // assure our isPortMod() returns true.
}

//------------------------------------------------------------------------------------------------------
void RD_PortModuleBoard::selfInit(Core::HWContext &hwc)
{
    if (debugFlags & 2)
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":selfInit "<<getStateString(doesExist())<<std::endl;

    if (doesExist()) {

        getMsbBoard().getConfigHelper().readAdc(hwc, getModNum(), 8); // Issue dummy Adc read (ADC_Temp) to assure ADC is initialized.

        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getRegisterBus());
        reg.setOffs(getRegOffset()); // Point to our module.
        setDefaultPath(reg);

        PaCalUfm *paCal(PaCalUfm::get(*this, hwc, false));
        bool needsCal(!paCal->validData() && !hwc.isSimMode());
        needsCal |= (debugFlags & 8);
        if (needsCal) {
            std::cout<<" "<<getIndexName()<<":"<<getName()<<":selfInit performing Cal:"<<std::endl;
            for(int i(0); !digiPotPowerTable[i].name.empty(); ++i) 
                paCal->setVal(i, powerUpPA(hwc, *this, digiPotPowerTable[i], paCal->getVal(i), true, false)); 

            if (paCal->needToSave())
                paCal->saveMemory(*this, hwc);
        }
    }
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
            sep = (++mCnt < 8) ? ", " : (mCnt = 0, "\n  ");
        }
        std::cout<<sstr.str()<<std::endl;
    }
}

//------------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------------
void RD_PortModuleBoard::calibratePA(Core::HWContext &hwc, int paId, bool save)
{
    if (!doesExist() || hwc.isSimMode()) return;

    if (debugFlags & 0x1) 
        std::cout<<" "<<getIndexName()<<":"<<getName()<<":calibratePA(paId="<<paId<< ", save=" << save << std::endl;

    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getRegisterBus());
    reg.setOffs(getRegOffset()); // Point to our module.
    setDefaultPath(reg); 
    
    PaCalUfm *paCal(PaCalUfm::get(*this, hwc, true));
    for(int i(0); !digiPotPowerTable[i].name.empty(); ++i) 
        if ((paId < 0) || (digiPotPowerTable[i].monId == paId)) { // Force datalog when run from this API.
            paCal->setVal(i, powerUpPA(hwc, *this, digiPotPowerTable[i], paCal->getVal(i), true, true));
            if (paId >= 0) break;
        }
    if (save && paCal->needToSave())
        paCal->saveMemory(*this, hwc);
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
const Cosmos::TokenCodeSet &RD_PortModuleBoard::getMonitorIds() const
{
    return MonitorInfo::get();
}

double RD_PortModuleBoard::readMonitor(Core::HWContext &hwc, int monId) const
{
    if (!doesExist()) return -200.0;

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
        { // spr189064 - reduce wait before temp sensor readback only (which is only thru muxB && detector bit set)
            if (info->getMux() == RDMonitorCode::ANA_MUX_B)
                reg.waitForTag(reg.getTag(5000)); // Wait 5ms.
            else
                reg.waitForTag(reg.getTag(50000)); // Wait 50ms.
        }
    }

    // Select correct ANA_MUX
    unsigned int muxc((info->getMux()!=RDMonitorCode::ANA_MUX_C) ? ANA_MUX_ANAMUX_EN_C : // Mux c not selected assure enable is deactivated.
                      ((info->getChannel()-1) << ANA_MUX_ANAMUX_A_C_OFFSET) & ANA_MUX_ANAMUX_A_C);
    unsigned int muxb((info->getMux()!=RDMonitorCode::ANA_MUX_B) ? ANA_MUX_ANAMUX_EN_B : // Mux b not selected assure enable is deactivated.
                      ((info->getChannel()-1) << ANA_MUX_ANAMUX_A_B_OFFSET) & ANA_MUX_ANAMUX_A_B);
    reg.write(ANA_MUX, ANA_MUX_ANAMUX_C_WE | muxc | ANA_MUX_ANAMUX_B_WE | muxb);

    // make measurement
    double result(getMsbBoard().getConfigHelper().readAdcV(hwc, getModNum(), 
                                                           ((info->getMux()==RDMonitorCode::ANA_ADC) ? info->getChannel() : 7)));

    reg.setRegisterBus(getRegisterBus()); // Reset to our bus 
    reg.setOffs(getRegOffset()); // Point to our module.

    // disable detectors if applicable
    if (info->getDetectorBit())
        reg.write(DET_ENA, DET_ENA_DETEN_WE);

    // scale result by factor defined in table
    result = (result * info->getScale()) + info->getOffset();

    if ((debugFlags & 3) == 3) {
        std::cout << "RD_PortModuleBoard::readMonitor (0x" << std::hex << info->code() << std::dec << "): " << info->name() << ", " << info->description()
                  << " [Mux code = " << info->getMux() << ", channel = " << info->getChannel() << ", scale factor = " << info->getScale()
                  << ", offset = " << info->getOffset() << ", detector = " << info->getDetectorBit() << "]" 
                  << " == " << result << std::endl;
    }

    return result;
}

//------------------------------------------------------------------------------------------------
//------------------------------------------------------------------------------------------------
