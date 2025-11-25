/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <string>
#include <iostream>
#include <math.h>        // pow

                         
#include <bits/stdc++.h> // log
#include "thor_driver/ThorDCVAuto/thordcvauto.h"
#include "thor_driver/Support/HPRF_AppSupport.h" // for HPRF_AppSupport
#include "thor_driver/Support/HPRF_HWSupport.h"  // for HPRF_HWSupport
#include "genericDlog.h"

#include "DiagCommonSupport.h"            // for WriteSVArray
#include "UDSDiagSupport.h"  //For UDS Diag Support Lib
// FIXME U2023 rebase issue - this include path is used by this file in the adriver, but does not work from /vobs/source/plugins/rf_options/thor/diag
// #include "../../../../../../../sys/include/UnisonPlugin.h"
namespace UTL::Plugin {
    std::vector<std::string> GetDiagnosticTaskPaths(const std::string& instrument); 
}

#include "dev/UTLFocusFrequencySupport.h"


#include "thor_driver/Support/thordlog.h"
#include "Source/IDrivers/Multipliers.h"  // should be last


using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace HPRF_APPSUPPORT; // for HPRF_AppSupport
using namespace HPRF_HWSUPPORT;  // for HPRF_HWSupport


namespace {

    typedef struct {
        unsigned long freqLow;
        unsigned long freqHigh;
        double limitLow;   // limits in dB
        double limitHigh;
    } limitStruct;
    double attenuator = 40.0;
    int refLevel = 15;

    enum tid {
        RESERVED = 0,
        TID_SCALAR_TRX,
        TID_SCALAR_RX,
        TID_SCALAR_HPRF_LP,
        TID_SCALAR_HPRF_HP,
        TID_SCALAR_HPRF_PIN,
        TID_SCALAR_HPRF_H2,
        TID_SCALAR_HPRF_H3,
        TID_MAG_E00,
        TID_MAG_E11,
        TID_MAG_E10E01,
        TID_HPRF_MAG_E00,
        TID_HPRF_MAG_E11,
        TID_HPRF_MAG_E10E01,
        TID_HPRF_TRX_MAG_E30,
        TID_HPRF_TRX_MAG_E03,
        TID_HPRF_TRX_MAG_E22,
        TID_HPRF_TRX_MAG_E10E32,
        TID_HPRF_TRX_MAG_E11,
        TID_HPRF_TRX_MAG_E23E01,
        TID_TRX_HPRF_MAG_E30,
        TID_TRX_HPRF_MAG_E03,
        TID_TRX_HPRF_MAG_E22,
        TID_TRX_HPRF_MAG_E10E32,
        TID_TRX_HPRF_MAG_E11,
        TID_TRX_HPRF_MAG_E23E01,
        TID_CHK_HPRF_TRX_LP,
        TID_CHK_HPRF_TRX_HP,
        TID_CHK_HPRF_TRX_PIN,
        TID_CHK_HPRF_TRX_H2,
        TID_CHK_HPRF_TRX_H3,
        TID_CHK_TRX_RX,
        TID_CHK_HPRF_RX,
        TID_CHK_HPRF_H2,
        TID_CHK_HPRF_H3,
        TID_HPRF_MAG_SHORT,
        TID_HPRF_PHASE_SHORT,
        TID_HPRF_MAG_OPEN,
        TID_HPRF_PHASE_OPEN,
        TID_HPRF_MAG_LOAD,
        TID_HPRF_PHASE_LOAD,
        TID_TRX_MAG_SHORT,
        TID_TRX_PHASE_SHORT,
        TID_TRX_MAG_OPEN,
        TID_TRX_PHASE_OPEN,
        TID_TRX_MAG_LOAD,
        TID_TRX_PHASE_LOAD,
        TID_HPRF_TRX_ISO_S11,
        TID_HPRF_TRX_ISO_S21,
        TID_HPRF_TRX_ISO_S12,
        TID_HPRF_TRX_ISO_S22,
        TID_TRX_HPRF_ISO_S11,
        TID_TRX_HPRF_ISO_S21,
        TID_TRX_HPRF_ISO_S12,
        TID_TRX_HPRF_ISO_S22,
        TID_HPRF_TRX_THRU_MAG_S11,
        TID_HPRF_TRX_THRU_MAG_S21,
        TID_HPRF_TRX_THRU_MAG_S12,
        TID_HPRF_TRX_THRU_MAG_S22,
        TID_TRX_HPRF_THRU_MAG_S11,
        TID_TRX_HPRF_THRU_MAG_S21,
        TID_TRX_HPRF_THRU_MAG_S12,
        TID_TRX_HPRF_THRU_MAG_S22,
        TID_HPRF_TRX_THRU_PHASE_S11,
        TID_HPRF_TRX_THRU_PHASE_S21,
        TID_HPRF_TRX_THRU_PHASE_S12,
        TID_HPRF_TRX_THRU_PHASE_S22,
        TID_TRX_HPRF_THRU_PHASE_S11,
        TID_TRX_HPRF_THRU_PHASE_S21,
        TID_TRX_HPRF_THRU_PHASE_S12,
        TID_TRX_HPRF_THRU_PHASE_S22,
        TID_MEAS_A_PATH,
        TID_MEAS_A_RX,
        TID_MEAS_B_B,
        TID_SCALAR_HPRF_HP_LEVEL,
        TID_SCALAR_CAL_HPRF_HP_LEVEL,
        TID_SCALAR_CAL_HPRF_HP_PIN_LEVEL,

        TID_SCALAR_TRXHP,

        TID_SCALAR_CAL_HPRF_HP_PIN_DIFFERENCE,
    };
    // Calculate a test ID number appropriate for the current test.
    // The algorithm allows for up to 1000 distinct frequencies.
    int getTestId(int test, int freqIdx) {
        int id = (test * 1000) + freqIdx;
        return id;
    }

    std::string GetThorPortName(const ThorPortS &hprfPort)
    {
        switch (hprfPort) {
            case HPRF1: return "HPRF1";
            case HPRF2: return "HPRF2";
            case HPRF3: return "HPRF3";
            case HPRF4: return "HPRF4";
            case RX1:   return "RX1";
            case RX2:   return "RX2";
            case RX3:   return "RX3";
            case RX4:   return "RX4";
            case RX5:   return "RX5";
            case RX6:   return "RX6";
            case RX7:   return "RX7";
            case RX8:   return "RX8";
            case RX9:   return "RX9";
            case RX10:  return "RX10";
            case RX11:  return "RX11";
            case RX12:  return "RX12";
            case RX13:  return "RX13";
            case RX14:  return "RX14";
            case RX15:  return "RX15";
            case RX16:  return "RX16";
            case TRX1:  return "TRX1";
            case TRX2:  return "TRX2";
            case TRX3:  return "TRX3";
            case TRX4:  return "TRX4";
        }
        return "Unknown";
    }

    // Note: The calibration requires to make sure 15000 (15dBm) is part of the calibration level
    unsigned int hpStartLevel = 1000; 
    unsigned int hpStopLevel = 47000;  
    unsigned int hpStepLevel = 100;

    ThorDCVAuto::TestPins enclosureTestPins[HPRF_HWSupport::MAX_RACKS * HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK] = {
        // Rack 1
        {"THOR_ENABLE_NA", "Slot228_RF_1",  "Slot228_RF_17", "Slot228_RF_3",  "Slot228_RF_19"}, // 0
        {"THOR_ENABLE_NA", "Slot228_RF_5",  "Slot228_RF_21", "Slot228_RF_7",  "Slot228_RF_23"}, // 1
        {"THOR_ENABLE_NA", "Slot228_RF_11", "Slot228_RF_27", "Slot228_RF_9",  "Slot228_RF_25"}, // 2
        {"THOR_ENABLE_NA", "Slot228_RF_15", "Slot228_RF_31", "Slot228_RF_13", "Slot228_RF_29"}, // 3
        // Rack 2 
        {"THOR_ENABLE_NA", "Slot229_RF_26", "Slot229_RF_18", "Slot229_RF_28", "Slot229_RF_20"}, // 4
        {"THOR_ENABLE_NA", "Slot229_RF_30", "Slot229_RF_22", "Slot229_RF_32", "Slot229_RF_24"}, // 5
        {"THOR_ENABLE_NA", "Slot229_RF_12", "Slot229_RF_4",  "Slot229_RF_10", "Slot229_RF_2" }, // 6
        {"THOR_ENABLE_NA", "Slot229_RF_16", "Slot229_RF_8",  "Slot229_RF_14", "Slot229_RF_6" }  // 7
    };
}

using namespace RFS;

ThorDCVAuto *ThorDCVAuto::getInstance()
{
    static ThorDCVAuto *instance = 0;
    if (instance == 0)
        instance = new ThorDCVAuto();
    return instance;
}

ThorDCVAuto::ThorDCVAuto() :
    SOLTMATH(*SoltMath::getInstance()),
    THORRF(*ThorRF::getInstance()),
    //ThorLb(*LB_THOR::getInstance()),
    //DIOMANAGER(*DIO_MANAGER::getInstance()),
    //THORAUTOADAPTER(*ThorAutoAdapter::getInstance()),
    thorDCVAutoVersion("20200729"), // TODO: need to update for a new revision of ThorDCVAuto
    firstResetSwCounterSmc(false),
    enableResetSwCounterSmc(false)
{
    ThorLb              = new LB_THOR();
    DIOMANAGER          = new DIO_MANAGER();
    THORAUTOCONNECTIONS = new THOR_CAL_CONNECTIONS();
    // path for the THOR_CALCFG.csv from the install package
    installThorCfgPath = getenv("CUSTOMER_DIR");
    installThorCfgPath += "/plugins/diagnostics/tasks/thor";
    
}

ThorDCVAuto::~ThorDCVAuto()
{
    delete ThorLb;              ThorLb = NULL;
    delete DIOMANAGER;          DIOMANAGER = NULL;
    delete THORAUTOCONNECTIONS; THORAUTOCONNECTIONS = NULL;
}

StringS ThorDCVAuto::getThorDCVAutoVersion() const
{
    return thorDCVAutoVersion;
}

IntS ThorDCVAuto::OpenCommunication(const SITE& site) const
{
    if (SYS.TesterSimulated())
            return 1;
    // Communicate with RF Autocal
    RF_AUTOCAL_STATUS rfAutoCalStatus = LB_MAIN::Open();
    
    if (rfAutoCalStatus != RF_AUTOCAL_OK) {
        std::cout << "Autocal is not detected. Operation is terminated!" << std::endl;
        return 0;
    }
    LB_MAIN::LB().DIO().Close();
    DIOMANAGER->AssignDios(2);
    
    std::cout << "RF32AUTOCAL Info Loaded From File" << std::endl;
    
    if (DIOMANAGER->GetThorInterConnect() == "NODEVICE")
    {
     //std::cout << "Thor Autocal Adapter Not Present. Operation is terminated!" << std::endl;
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " Autocal Adapter Not Present. Operation is terminated!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, site, UTL_VOID);
        return 0;
    }
    if (DIOMANAGER->GetAutoCalHandle() == "NODEVICE")
    {
     //std::cout << "RF Autocal is Not Present. Operation is terminated!" << std::endl;
        ERR.ReportError(ERR_GENERIC_CRITICAL, "RF Autocal is Not Present. Operation is terminated!", UTL_VOID, site, UTL_VOID);

        return 0;
    }
    if (DIOMANAGER->GetAutoCalHandle() == DIOMANAGER->GetThorInterConnect())
    {
        //std::cout << "Autocal Boards are not properly assigned. Operation is terminated!" << std::endl;
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Autocal Boards are not properly assigned. Operation is terminated!", UTL_VOID, site, UTL_VOID);
        return 0;
    }
    if (!SYS.TesterSimulated()){
        LB_MAIN::LB().DIO().ConnectDevice(DIOMANAGER->GetAutoCalHandle());
        ThorLb->DIO().ConnectDevice(DIOMANAGER->GetThorInterConnect());
    
        ThorLb->Connect();
    
        THORAUTOCONNECTIONS->Connect(ThorLb);
    }
    //RFAutoCalStatusS rfAutoCalStatus = RF.OpenAutoCalLoadBoard(true);
    //if (rfAutoCalStatus != RF_AUTOCAL_OK) {
    //    std::cout << "Autocal is not detected. Operation is terminated!" << std::endl;
    //    return 0;
    //} else {
    //    // Get RF Autocal type
    //    RFAutoCalTypeS type = RF.GetAutoCalLoadBoardType();
    //    if (type != RF_AUTOCAL_32) {
    //        std::cout << "Incorrect RF Autocal detected. Operation is terminated!" << std::endl;
    //        return 0;
    //    }
    
    //    // Zero out RF32 Autocal Power Meter
    //    RF.ZeroAutoCalLoadBoardPowerMeters();
    //}
    
    // Communicate with ThorRF Adapter
    //THORDIO.Open();
    
    return 1;
}

IntS ThorDCVAuto::CloseCommunication() const
{
    // Close Communication with RF Autocal
    RF.CloseAutoCalLoadBoard(true);
    
    // Close Communication with ThorRF Adapter
    // ????
    if (!SYS.TesterSimulated())
        ThorLb->Close();
    
    return 1;
}

BoolM ThorDCVAuto::Initialize(BoolS loadCalFiles)
{
    THORRF.loadCalfiles = loadCalFiles;
    return (THORRF.Initialize());
}

void ThorDCVAuto::PrintDatalogHeader() const
{
    if (THORRF.getOperationMode() == AppMode) {
        // called from Application
        DLOG.Text("Tester: " + SYS.GetTesterName());
        DLOG.Text("Unison Version: " + SYS.GetTesterOS());
        DLOG.Text("Thor Driver Version: " + THORRF.getThorDriverVersion());
        DLOG.Text("Thor DCV Version: " + thorDCVAutoVersion);
        DLOG.Text("Thor TIB S/N: " + THORRF.thorTIBSerialNumber);
        for (SiteIter siteIter = THORRF.thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            DLOG.Text("Thor " + THORRF.getSiteText(siteIter.GetText()) + " S/N: " + THORRF.thorSerialNumber[currSite]);
            DLOG.Text("Relay Counter Status:");
            DLOG.Text("Recommended PM Interval: " + THORRF.relayWarningCount);
            DLOG.Text("SW1 Count: " + THORRF.sw1Count[currSite]);
            DLOG.Text("SW2 Count: " + THORRF.sw2Count[currSite]);
            DLOG.Text("SW3 Count: " + THORRF.sw3Count[currSite]);
        }
    } else {
        // called from DCV SMC+
        ThorDlog::Text("Tester: " + SYS.GetTesterName());
        ThorDlog::Text("Unison Version: " + SYS.GetTesterOS());
        ThorDlog::Text("Thor Driver Version: " + THORRF.getThorDriverVersion());
        ThorDlog::Text("Thor DCV Version: " + thorDCVAutoVersion);
        ThorDlog::Text("Thor TIB S/N: " + THORRF.thorTIBSerialNumber);
        for (SiteIter siteIter = THORRF.thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            ThorDlog::Text("Thor " + THORRF.getSiteText(siteIter.GetText()) + " S/N: " + THORRF.thorSerialNumber[currSite]);
            ThorDlog::Text("Relay Counter Status:");
            ThorDlog::Text("Recommended PM Interval: " + THORRF.relayWarningCount);
            ThorDlog::Text("SW1 Count: " + THORRF.sw1Count[currSite]);
            ThorDlog::Text("SW2 Count: " + THORRF.sw2Count[currSite]);
            ThorDlog::Text("SW3 Count: " + THORRF.sw3Count[currSite]);
        }
    }
}

BoolS ThorDCVAuto::BailOut(const StringS &userMessage) const
{
    BoolS userResponse = ThorDCVAuto::PromptYesNo(userMessage);
    if (!userResponse) {
        return false;
    }
    
    return true;
}

ThorPortS ThorDCVAuto::GetThorPort(const ThorPortTypeS &portType, const UnsignedS &portIndex) const
{
    ThorPortS thorPort;
    switch (portType) {
        case HPRF:
            switch (portIndex) {
                case 0:
                    thorPort = HPRF1;
                    break;
                case 1:
                    thorPort = HPRF2;
                    break;
                case 2:
                    thorPort = HPRF3;
                    break;
                case 3:
                    thorPort = HPRF4;
                    break;
            }
            break;
        case RX:
            switch (portIndex) {
                case 0:
                    thorPort = RX1;
                    break;
                case 1:
                    thorPort = RX2;
                    break;
                case 2:
                    thorPort = RX3;
                    break;
                case 3:
                    thorPort = RX4;
                    break;
                case 4:
                    thorPort = RX5;
                    break;
                case 5:
                    thorPort = RX6;
                    break;
                case 6:
                    thorPort = RX7;
                    break;
                case 7:
                    thorPort = RX8;
                    break;
                case 8:
                    thorPort = RX9;
                    break;
                case 9:
                    thorPort = RX10;
                    break;
                case 10:
                    thorPort = RX11;
                    break;
                case 11:
                    thorPort = RX12;
                    break;
                case 12:
                    thorPort = RX13;
                    break;
                case 13:
                    thorPort = RX14;
                    break;
                case 14:
                    thorPort = RX15;
                    break;
                case 15:
                    thorPort = RX16;
                    break;
            }
            break;
        case TRX:
            switch (portIndex) {
                case 0:
                    thorPort = TRX1;
                    break;
                case 1:
                    thorPort = TRX2;
                    break;
                case 2:
                    thorPort = TRX3;
                    break;
                case 3:
                    thorPort = TRX4;
                    break;
            }
            break;
    }
    return thorPort;
}

BoolS ThorDCVAuto::HighPowerSafetyCheck(const ThorPortS &hprfPort) const
{
    BoolS safeConnection = false;
    FloatS rfFreq = 900 MHz, sourceLevel = 10.0, measPower = -100.0;
    (THORRF.HighPowerPath).Clear();
    THORRF.SetThorPortPath(hprfPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SetSource(THORRF.Src_LP, sourceLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.Prepare();
    TIME.Wait(10 ms);
    bool highPower = false;
    bool calibratedMeasurement = false;
    if (!SYS.TesterSimulated()) {
        measPower = THORAUTOCONNECTIONS->ReadPower(hprfPort, (double)rfFreq, (double)sourceLevel-40.0, highPower, calibratedMeasurement);
    }
    // std::cout << "Calibrated Power Level " << measPower << std::endl;
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    if ((measPower > -40) && (measPower < -25))
        safeConnection = true;

    if (! safeConnection)
        std::cout << "ThorDCVAuto::HighPowerSafetyCheck() - Failed for Port: " << GetThorPortName(hprfPort) << std::endl;
    return safeConnection;
}

TMResultM ThorDCVAuto::HPRF_TRXCheck(const ThorPortS &hprfPort, const ThorPortS &trxPort) const
{






    UnsignedS const hprfPortIndex(THORRF.GetPortIndex(hprfPort));
    UnsignedS const trxPortIndex(THORRF.GetPortIndex(trxPort));

    TMResultM result(TM_NOTEST);
    FloatS rfFreq = 900 MHz, lowPowerLevel = 0 dBm, highPowerLevel = -40 dBm, resBW = 1 KHz, measHarmonics, harmonicsLevel = -3 dBm;
    FloatM measPower = lowPowerLevel;
    int freqIndex = 0;  // representing rfFReq == 900 MHz
    UnsignedS average = 10;

    if (!SYS.TesterSimulated())
        THORAUTOCONNECTIONS->ConnectPorts(hprfPort, trxPort);
        

    // Test #1: Low Power Path
    // Set Path
    THORRF.SetThorPortPath(trxPort);
    (THORRF.HighPowerPath).Clear();
    THORRF.SetThorPortPath(hprfPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SelectSetup("Measure_Meas_B");
    RF.SetSource(THORRF.Src_LP, lowPowerLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_B, RF_SCALAR, lowPowerLevel, rfFreq, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_B);
    RF.Wait(THORRF.Meas_B);
    RF.ReadPower(THORRF.Meas_B, measPower, measPower);
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);   
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_LP, freqIndex), THORRF.Src_LP + THORRF.Meas_B, measPower, lowPowerLevel-10 dB, lowPowerLevel, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " Low Power Path", "FAIL"));
        
    // Test #2: High Power Path
    // Set Path
    THORRF.HighPowerPath = THORRF.ECBIT_2;
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Src_HP");
    RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_B, RF_SCALAR, highPowerLevel+60 dB, rfFreq, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_B);
    RF.Wait(THORRF.Meas_B);
    RF.ReadPower(THORRF.Meas_B, measPower, measPower);
    // Power Down
    RF.SetSource(THORRF.Src_HP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_HP, freqIndex), THORRF.Src_HP + THORRF.Meas_B, measPower, highPowerLevel+30 dB, highPowerLevel+60 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " High Power Path", "FAIL"));
        
    // Test #3: PIN Path
    // Set Path
    THORRF.MeasurementPath = THORRF.ECBIT_21;
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Measure_Meas_A");
    RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, highPowerLevel+20 dB, rfFreq, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    if (SYS.TesterSimulated()) {
        measPower = -40 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Src_HP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_PIN, freqIndex), THORRF.Src_HP + THORRF.Meas_A, measPower, highPowerLevel-10 dB, highPowerLevel+10 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " PIN Path", "FAIL"));
    
    
    if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectLowPowerPathToMeter(hprfPort);
    // Test #4: H2 Path
    // Set Path
    (THORRF.MeasurementPath).Erase();
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Meas_A");
    RF.SetSource(THORRF.Meas_A, lowPowerLevel, rfFreq*2);
    TIME.Wait(3 ms);
    //RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, lowPowerLevel+6 dB, rfFreq*2, resBW, average);
    RF.Prepare();
    //RF.StartMeasure(THORRF.Meas_A);
    //RF.Wait(THORRF.Meas_A);
    //RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    measHarmonics = SYS.TesterSimulated() ? 0.0 : THORAUTOCONNECTIONS->ReadPower(hprfPort, (double)(rfFreq*2), (double)harmonicsLevel, true);
    if (SYS.TesterSimulated()) {
        measPower = -16 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_H2, freqIndex), THORRF.Meas_B + THORRF.Meas_A, measHarmonics, lowPowerLevel-26 dB, lowPowerLevel-6 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " H2 Path", "FAIL"));
    
    // Test #5: H3 Path
    // Set Path
    THORRF.MeasurementPath = THORRF.ECBIT_22;
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SetSource(THORRF.Meas_A, lowPowerLevel, rfFreq*3);
    TIME.Wait(3 ms);
    //RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, lowPowerLevel+6 dB, rfFreq*3, resBW, average);
    RF.Prepare();
    //RF.StartMeasure(THORRF.Meas_A);
    //RF.Wait(THORRF.Meas_A);
    //RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    measHarmonics = SYS.TesterSimulated() ? 0.0 : THORAUTOCONNECTIONS->ReadPower(hprfPort, (double)(rfFreq*3), (double)harmonicsLevel, true);
    if (SYS.TesterSimulated()) {
        measPower = -16 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_H3, freqIndex), THORRF.Meas_B + THORRF.Meas_A, measHarmonics, lowPowerLevel-26 dB, lowPowerLevel-6 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " H3 Path", "FAIL"));
    return result;
}

TMResultM ThorDCVAuto::HPRF_RXCheck(const ThorPortS &hprfPort, const ThorPortS &rxPort) const
{
    UnsignedS const hprfPortIndex(THORRF.GetPortIndex(hprfPort));
    UnsignedS const rxPortIndex(THORRF.GetPortIndex(rxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower, measPin, measH2, measH3;
    FloatS rfFreq = 900 MHz, sourceLevel = 0 dBm, highPowerLevel = -10 dBm, resBW = 1 KHz;
    int freqIndex = 0;
    UnsignedS average = 10;

    if (!SYS.TesterSimulated())
        THORAUTOCONNECTIONS->ConnectPorts(hprfPort, rxPort);
    
    // Test Scalar Path
    // Set Path
    (THORRF.HighPowerPath).Clear();
    THORRF.MeasurementPath = THORRF.ECBIT_21 + THORRF.ECBIT_22;
    THORRF.SetThorPortPath(hprfPort);
    THORRF.SetThorPortPath(rxPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetSource(THORRF.Src_LP, sourceLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel - 20 dB, rfFreq, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    if (SYS.TesterSimulated()) {
        measPower = -35 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_RX, freqIndex), THORRF.Src_LP + THORRF.Meas_A, measPower, sourceLevel-40 dB, sourceLevel-30 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-RX" + (rxPortIndex+1) + " Path", "FAIL"));

    if ((hprfPortIndex == 0) && (rxPortIndex ==0)){ // Test harmonics HPRF1 and RX1 only
    
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(hprfPort);
        
        BoolS safeConnection = HighPowerSafetyCheck(hprfPort); //only source high power if thor adapter 40 dB attenuated path is safely connected
        FloatS powerSensor = 0.0;
        if(safeConnection)
        {
            // Test 2nd Harmonics
            // Set Path
            THORRF.HighPowerPath = THORRF.ECBIT_2;
            (THORRF.MeasurementPath).Erase();
            THORRF.UpdateThorPath();
            TIME.Wait(10 ms);
            // Source and Measure
            RF.SelectSetup("Source_Src_HP");
            RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            powerSensor = THORAUTOCONNECTIONS->ReadPower(hprfPort, (double)rfFreq, 10.0);
            RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, -50 dBm, rfFreq*2, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_A);
            RF.Wait(THORRF.Meas_A);   
            RF.ReadPower(THORRF.Meas_A, measH2, measH2);
            if (SYS.TesterSimulated()) {
                measH2 = -100 dBm;
            }
            // Power Down
            RF.SetSource(THORRF.Src_HP, -100 dBm, rfFreq);
            TIME.Wait(3 ms);  
            // Datalog        
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_H2, freqIndex), THORRF.Src_HP + THORRF.Meas_A, measH2 - powerSensor , UTL_VOID, -100.0, "dBc", \
                "HPRF" + (hprfPortIndex+1) + " 2ndHarmonics", "FAIL"));
                

            // Test 3rd Harmonics
            // Set Path
            THORRF.MeasurementPath = THORRF.ECBIT_22;
            THORRF.UpdateThorPath();
            TIME.Wait(10 ms);
            // Source and Measure
            RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            powerSensor = THORAUTOCONNECTIONS->ReadPower(hprfPort, (double)rfFreq,10.0);
            RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, -50 dBm, rfFreq*3, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_A);
            RF.Wait(THORRF.Meas_A);
            RF.ReadPower(THORRF.Meas_A, measH3, measH3);
            FloatM1D timeDomainH3(4096);
            RF.ReadTimeDomain(THORRF.Meas_A, RF_DATA_CALIBRATED, timeDomainH3, timeDomainH3);
            if (SYS.TesterSimulated()) {
                measH3 = -100 dBm;
            }
            // Power Down
            RF.SetSource(THORRF.Src_HP, -100 dBm, rfFreq);
            TIME.Wait(3 ms);
            // Datalog
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_H3, freqIndex), THORRF.Src_HP + THORRF.Meas_A, measH3 - powerSensor, UTL_VOID, -100.0, "dBc", \
                "HPRF" + (hprfPortIndex+1) + " 3rdHarmonics", "FAIL"));
        }
    }
    
    return result;
}

StringS ThorDCVAuto::StripWhiteSpace(const StringS &inString) const
{
    const char *charInString = inString;
    std::string basicInString = charInString;
    basicInString.erase(remove_if(basicInString.begin(), basicInString.end(), ::isspace), basicInString.end());
    charInString = basicInString.c_str();
    return charInString;
}

StringS1D ThorDCVAuto::Tokenize(const StringS &inString, boost::char_separator<char> sep) const
{
    StringS1D tokenList(1, "");
    std::vector<std::string> stringVec;
    const char *charLine = inString;
    std::string stringLine = charLine;
    boost::trim(stringLine);
    boost::tokenizer<boost::char_separator<char>> tok(stringLine, sep);
    for (boost::tokenizer<boost::char_separator<char>>::iterator beg = tok.begin(); beg != tok.end(); ++beg) {
        stringVec.push_back(*beg);
    }
    tokenList.Resize(stringVec.size());
    for (UnsignedS tokenIndex = 0; tokenIndex < stringVec.size(); ++tokenIndex) {
        tokenList[tokenIndex] = (stringVec[tokenIndex]).c_str();
    }
    
    return tokenList;
}

BoolS ThorDCVAuto::ReadConfigFile(const BoolS &debug)
{
    StringS configFile = THORRF.getCalFileBasePath() + "THOR_CALCFG.csv";

    IO.ClearError();
    if (!IO.Exist(configFile)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "File " + configFile + " does not exist!", IO.GetErrorNumber(), NO_SITES, UTL_VOID);
        return false;
    }
    
    IntS fileHandle = IO.Open(configFile, "r");
    if (fileHandle == 0) {
        IntS errorNum = IO.GetErrorNumber();
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + configFile +";" + IO.GetErrorText(errorNum), errorNum, NO_SITES, UTL_VOID);
        IO.Close(fileHandle);
        return false;
    } else {
        StringS readLine;
        StringS1D stringList;
        IntS readReturn = IO.ReadLine(fileHandle, readLine);
        do {
            StringS currString, calType, port1Read, port2Read;
            unsigned long freq;
            if (readLine.Find("//") < 0) { // Ignore comment line
                boost::char_separator<char> sepComma(","), sepTab("\t");
                stringList = Tokenize(readLine, sepComma);
                calType = StripWhiteSpace(stringList[0]);
                if (calType != "SCALAR" && calType != "VECTOR") {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calibration type invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                    IO.Close(fileHandle);
                    return false;
                }
                port1Read = StripWhiteSpace(stringList[1]);
                port2Read = StripWhiteSpace(stringList[2]);
                freq = strtoul(StripWhiteSpace(stringList[3]), NULL, 0);
                if (find(calFreqList.begin(), calFreqList.end(), freq) == calFreqList.end()) {
                    calFreqList.push_back(freq);
                }
            }
            UnsignedS portOne, portTwo;
            if (calType == "SCALAR") {
                if (port1Read.Find("HPRF") == 0) { // HPRF Port
                    port1Read.Erase(0, 4);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 4) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                    if (find(hprfScalarCalList[portOne-1].begin(), hprfScalarCalList[portOne-1].end(), freq) == hprfScalarCalList[portOne-1].end()) {
                        (hprfScalarCalList[portOne-1]).push_back(freq);
                    }
                } else if (port1Read.Find("RX") == 0) { // RX Port
                    port1Read.Erase(0, 2);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 16) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                    if (find(rxScalarCalList[portOne-1].begin(), rxScalarCalList[portOne-1].end(), freq) == rxScalarCalList[portOne-1].end()) {
                        (rxScalarCalList[portOne-1]).push_back(freq);
                    }
                } else if (port1Read.Find("TRX") == 0) { // TRX Port
                    port1Read.Erase(0, 3);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 4) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                    if (find(trxScalarCalList[portOne-1].begin(), trxScalarCalList[portOne-1].end(), freq) == trxScalarCalList[portOne-1].end()) {
                        (trxScalarCalList[portOne-1]).push_back(freq);
                    }
                } else if (port1Read == "ALL") { // All Ports
                    for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                        if (portIndex < 4) {
                            if (find(hprfScalarCalList[portIndex].begin(), hprfScalarCalList[portIndex].end(), freq) == hprfScalarCalList[portIndex].end()) {
                                (hprfScalarCalList[portIndex]).push_back(freq);
                            }
                            if (find(trxScalarCalList[portIndex].begin(), trxScalarCalList[portIndex].end(), freq) == trxScalarCalList[portIndex].end()) {
                                (trxScalarCalList[portIndex]).push_back(freq);
                            }
                        }
                        if (find(rxScalarCalList[portIndex].begin(), rxScalarCalList[portIndex].end(), freq) == rxScalarCalList[portIndex].end()) {
                            (rxScalarCalList[portIndex]).push_back(freq);
                        }
                    }
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid port! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                    IO.Close(fileHandle);
                    return false;
                }
            } else if (calType == "VECTOR") {
                if (port1Read.Find("HPRF") == 0) { // HPRF Port
                    port1Read.Erase(0, 4);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 4) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                    if (port2Read == "") {
                        if (find(hprfOnePortCalList[portOne-1].begin(), hprfOnePortCalList[portOne-1].end(), freq) == hprfOnePortCalList[portOne-1].end()) {
                            (hprfOnePortCalList[portOne-1]).push_back(freq);
                        }
                    } else {
                        if (port2Read.Find("HPRF") >= 0) {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Cannot perform two ports vector calibration across HPRF ports! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        } else if (port2Read.Find("TRX") >= 0) {
                            port2Read.Erase(0, 3);
                            portTwo = CONV.StringToUnsigned(port2Read); 
                            if (portTwo < 1 || portTwo > 4) {
                                ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                                IO.Close(fileHandle);
                                return false;
                            }
                            if (portTwo != portOne) {
                                ERR.ReportError(ERR_GENERIC_CRITICAL, "Port pair not supported with autocal! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                                IO.Close(fileHandle);
                                return false;
                            }
                            if (find(hprfTrxTwoPortsCalList[portOne-1][portTwo-1].begin(), hprfTrxTwoPortsCalList[portOne-1][portTwo-1].end(), freq) == \
                                hprfTrxTwoPortsCalList[portOne-1][portTwo-1].end()) {
                                (hprfTrxTwoPortsCalList[portOne-1][portTwo-1]).push_back(freq);
                            }
                        } else if (port2Read.Find("RX") >= 0) {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Cannot perform vector calibration on RX ports! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        } else {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid port! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        }
                    }
                } else if (port1Read.Find("RX") == 0) { // RX Port
                    port1Read.Erase(0, 2);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 16) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                } else if (port1Read.Find("TRX") == 0) { // TRX Port
                    port1Read.Erase(0, 3);
                    portOne = CONV.StringToUnsigned(port1Read);
                    if (portOne < 1 || portOne > 4) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                    if (port2Read == "") {
                        if (find(trxOnePortCalList[portOne-1].begin(), trxOnePortCalList[portOne-1].end(), freq) == trxOnePortCalList[portOne-1].end()) {
                            (trxOnePortCalList[portOne-1]).push_back(freq);
                        }
                    } else {
                        if (port2Read.Find("HPRF") >= 0) {
                            port2Read.Erase(0, 4);
                            portTwo = CONV.StringToUnsigned(port2Read); 
                            if (portTwo < 1 || portTwo > 4) {
                                ERR.ReportError(ERR_GENERIC_CRITICAL, "Port Number invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                                IO.Close(fileHandle);
                                return false;
                            }
                            if (find(trxHprfTwoPortsCalList[portOne-1][portTwo-1].begin(), trxHprfTwoPortsCalList[portOne-1][portTwo-1].end(), freq) == \
                                trxHprfTwoPortsCalList[portOne-1][portTwo-1].end()) {
                                (trxHprfTwoPortsCalList[portOne-1][portTwo-1]).push_back(freq);
                            }
                        } else if (port2Read.Find("RX") >= 0) {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Cannot perform vector calibration on RX ports! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        } else if (port2Read.Find("TRX") >= 0) {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Cannot perform two ports vector calibration across TRX ports! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        } else {
                            ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid port! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                            IO.Close(fileHandle);
                            return false;
                        }
                    }
                } else if (port1Read == "ALL") { // All Ports
                    if (port2Read == "") { // One Port
                        for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                            if (find(hprfOnePortCalList[portIndex].begin(), hprfOnePortCalList[portIndex].end(), freq) == hprfOnePortCalList[portIndex].end()) {
                                (hprfOnePortCalList[portIndex]).push_back(freq);
                            }
                            if (find(trxOnePortCalList[portIndex].begin(), trxOnePortCalList[portIndex].end(), freq) == trxOnePortCalList[portIndex].end()) {
                                (trxOnePortCalList[portIndex]).push_back(freq);
                            }
                        }
                    } else if (port2Read == "ALL") { 
                        for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
                            for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
                                if (find(hprfTrxTwoPortsCalList[port1Index][port2Index].begin(), hprfTrxTwoPortsCalList[port1Index][port2Index].end(), freq) == \
                                    hprfTrxTwoPortsCalList[port1Index][port2Index].end()) {
                                    (hprfTrxTwoPortsCalList[port1Index][port2Index]).push_back(freq);
                                }
                                if (find(trxHprfTwoPortsCalList[port1Index][port2Index].begin(), trxHprfTwoPortsCalList[port1Index][port2Index].end(), freq) == \
                                    trxHprfTwoPortsCalList[port1Index][port2Index].end()) {
                                    (trxHprfTwoPortsCalList[port1Index][port2Index]).push_back(freq);
                                }
                            }
                        }
                    } else {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Port 2 invalid! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                        IO.Close(fileHandle);
                        return false;
                    }
                }
            }
            readReturn = IO.ReadLine(fileHandle, readLine);
        } while (readReturn >= 0);
    }
    IO.Close(fileHandle);
    
    // Force One Port Calibration when Two Ports Vector Calibration is requested
    for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
        for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
            if ((hprfTrxTwoPortsCalList[port1Index][port2Index]).size() != 0) {
                for (RFFreqList::iterator it = hprfTrxTwoPortsCalList[port1Index][port2Index].begin(); it != hprfTrxTwoPortsCalList[port1Index][port2Index].end(); ++it) {
                    if (find(hprfOnePortCalList[port1Index].begin(), hprfOnePortCalList[port1Index].end(), *it) == hprfOnePortCalList[port1Index].end()) { // Frequency not found in HPRF One Port Vector List
                        hprfOnePortCalList[port1Index].push_back(*it);
                    }
                    if (find(trxOnePortCalList[port2Index].begin(), trxOnePortCalList[port2Index].end(), *it) == trxOnePortCalList[port2Index].end()) { // Frequency not found in TRX One Port Vector List
                        trxOnePortCalList[port2Index].push_back(*it);
                    }
                }
            }
            if ((trxHprfTwoPortsCalList[port1Index][port2Index]).size() != 0) {
                for (RFFreqList::iterator it = trxHprfTwoPortsCalList[port1Index][port2Index].begin(); it != trxHprfTwoPortsCalList[port1Index][port2Index].end(); ++it) {
                    if (find(trxOnePortCalList[port1Index].begin(), trxOnePortCalList[port1Index].end(), *it) == trxOnePortCalList[port1Index].end()) { // Frequency not found in TRX One Port Vector List
                        trxOnePortCalList[port1Index].push_back(*it);
                    }
                    if (find(hprfOnePortCalList[port2Index].begin(), hprfOnePortCalList[port2Index].end(), *it) == hprfOnePortCalList[port2Index].end()) { // Frequency not found in HPRF One Port Vector List
                        hprfOnePortCalList[port2Index].push_back(*it);
                    }
                }
            }
        }
    }
    
    // Force Scalar Calibration when vector calibration is requested
    for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
        // HPRF
        if (hprfOnePortCalList[port1Index].size() != 0) {
            for (RFFreqList::iterator it = hprfOnePortCalList[port1Index].begin(); it != hprfOnePortCalList[port1Index].end(); ++it) {
                if (find(hprfScalarCalList[port1Index].begin(), hprfScalarCalList[port1Index].end(), *it) == hprfScalarCalList[port1Index].end()) { // Frequency not found in HPRF Scalar list
                     hprfScalarCalList[port1Index].push_back(*it);
                }
            }
        }
        
        // TRX
        if (trxOnePortCalList[port1Index].size() != 0) {
            for (RFFreqList::iterator it = trxOnePortCalList[port1Index].begin(); it != trxOnePortCalList[port1Index].end(); ++it) {
                if (find(trxScalarCalList[port1Index].begin(), trxScalarCalList[port1Index].end(), *it) == trxScalarCalList[port1Index].end()) { // Frequency not found in TRX Scalar list
                     trxScalarCalList[port1Index].push_back(*it);
                }
            }
        }
        
        for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
            // HPRF-TRX
            if (hprfTrxTwoPortsCalList[port1Index][port2Index].size() != 0) {
                for (RFFreqList::iterator it = hprfTrxTwoPortsCalList[port1Index][port2Index].begin(); it != hprfTrxTwoPortsCalList[port1Index][port2Index].end(); ++it) {
                    if (find(hprfScalarCalList[port1Index].begin(), hprfScalarCalList[port1Index].end(), *it) == hprfScalarCalList[port1Index].end()) { // Frequency not found in HPRF Port list
                         hprfScalarCalList[port1Index].push_back(*it);
                    }    
                }
            }
            
            // TRX-HPRF
            if (trxHprfTwoPortsCalList[port1Index][port2Index].size() != 0) {
                for (RFFreqList::iterator it = trxHprfTwoPortsCalList[port1Index][port2Index].begin(); it != trxHprfTwoPortsCalList[port1Index][port2Index].end(); ++it) {
                    if (find(trxScalarCalList[port1Index].begin(), trxScalarCalList[port1Index].end(), *it) == trxScalarCalList[port1Index].end()) { // Frequency not found in TRX Port list
                         trxScalarCalList[port1Index].push_back(*it);
                    }    
                }
            }
        }
    }
    
    // Force HPRF1 Calibration when RX scalar calibration is requested.
    for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
        if (rxScalarCalList[portIndex].size() != 0) {
            for (RFFreqList::iterator it = calFreqList.begin(); it != calFreqList.end(); ++it) {
                if (find(hprfScalarCalList[0].begin(), hprfScalarCalList[0].end(), *it) == hprfScalarCalList[0].end()) { // Frequency not found in HPRF1 list
                     hprfScalarCalList[0].push_back(*it);
                }
            }
        }
    }
    
    // Force TRX1 H2 and H3 Calibration when HPRF calibration is 900MHz
    unsigned long rfFreqUnsigned;
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        if (hprfScalarCalList[portIndex].size() != 0) {
            for (RFFreqList::iterator it = hprfScalarCalList[portIndex].begin(); it != hprfScalarCalList[portIndex].end(); ++it) {
                if (*it == 900000000) {
                    // H2
                    rfFreqUnsigned = 2 * (*it);
                    if (find(trxScalarCalList[0].begin(), trxScalarCalList[0].end(), rfFreqUnsigned) == trxScalarCalList[0].end()) { // Frequency not found in TRX1 list
                        trxScalarCalList[0].push_back(rfFreqUnsigned);
                    }
                    // H3
                    rfFreqUnsigned = 3 * (*it);
                    if (find(trxScalarCalList[0].begin(), trxScalarCalList[0].end(), rfFreqUnsigned) == trxScalarCalList[0].end()) { // Frequency not found in TRX1 list
                        trxScalarCalList[0].push_back(rfFreqUnsigned);
                    }
                }
            }
        }
    }

    // Force TRX1 Calibration at all case
    for (RFFreqList::iterator it = calFreqList.begin(); it != calFreqList.end(); ++it) {
        if (find(trxScalarCalList[0].begin(), trxScalarCalList[0].end(), *it) == trxScalarCalList[0].end()) { // Frequency not found in TRX1 list
            trxScalarCalList[0].push_back(*it);
        }
    }

    // Print Out Requested Calibration
    if (debug) {
        ThorPortS thorPort1, thorPort2;
        for (UnsignedS port1Index = 0; port1Index < 16; ++port1Index) {
            if (port1Index < 4) {
                for (RFFreqList::iterator it = (hprfScalarCalList[port1Index]).begin(); it != (hprfScalarCalList[port1Index]).end(); ++it) {
                    thorPort1 = GetThorPort(HPRF, port1Index);
                    std::cout << "Scalar " << thorPort1 << " Freq = " << *it << std::endl;
                }
                for (RFFreqList::iterator it = (trxScalarCalList[port1Index]).begin(); it != (trxScalarCalList[port1Index]).end(); ++it) {
                    thorPort1 = GetThorPort(TRX, port1Index);
                    std::cout << "Scalar " << thorPort1 << " Freq = " << *it << std::endl;
                }
                for (RFFreqList::iterator it = (hprfOnePortCalList[port1Index]).begin(); it != (hprfOnePortCalList[port1Index]).end(); ++it) {
                    thorPort1 = GetThorPort(HPRF, port1Index);
                    std::cout << "One Port Vector " << thorPort1 << " Freq = " << *it << std::endl;
                }
                for (RFFreqList::iterator it = (trxOnePortCalList[port1Index]).begin(); it != (trxOnePortCalList[port1Index]).end(); ++it) {
                    thorPort1 = GetThorPort(TRX, port1Index);
                    std::cout << "One Port Vector " << thorPort1 << " Freq = " << *it << std::endl;
                }
                for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
                    for (RFFreqList::iterator it = (hprfTrxTwoPortsCalList[port1Index][port2Index]).begin(); it != (hprfTrxTwoPortsCalList[port1Index][port2Index]).end(); ++it) {
                        thorPort1 = GetThorPort(HPRF, port1Index);
                        thorPort2 = GetThorPort(TRX, port2Index);
                        std::cout << "Two Ports Vector " << thorPort1 << "-" << thorPort2 << " Freq = " << *it << std::endl;
                    }
                    for (RFFreqList::iterator it = (trxHprfTwoPortsCalList[port1Index][port2Index]).begin(); it != (trxHprfTwoPortsCalList[port1Index][port2Index]).end(); ++it) {
                        thorPort1 = GetThorPort(TRX, port1Index);
                        thorPort2 = GetThorPort(HPRF, port2Index);
                        std::cout << "Two Ports Vector " << thorPort1 << "-" << thorPort2 << " Freq = " << *it << std::endl;
                    }
                }
            }
            for (RFFreqList::iterator it = (rxScalarCalList[port1Index]).begin(); it != (rxScalarCalList[port1Index]).end(); ++it) {
                thorPort1 = GetThorPort(RX, port1Index);
                std::cout << "Scalar " << thorPort1 << " Freq = " << *it << std::endl;
            }
        }
    }
    
    return true;
}

void ThorDCVAuto::ScalarSourceCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    FloatS lowPowerLevel = -0.0 dBm, highPowerLevel = -40 dBm, meterPowLevel = -40.0, measPower, loss, rfFreq;
    unsigned long rfFreqUnsigned;
 
    // HPRF
    if (thorPortType == HPRF) {
    
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectLowPowerPathToMeter(thorPort);
        
        // Low Power Path
        // Set Path
        THORRF.HighPowerPath.Clear();
        THORRF.SetThorPortPath(thorPort);
        THORRF.UpdateThorPath();
        TIME.Wait(10 ms);
        // Select RF Setup
        RF.SelectSetup("Source_Src_LP");

        // Source & Measure through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            RF.SetSource(THORRF.Src_LP, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq, (double)lowPowerLevel, true);
            }
            loss = lowPowerLevel - measPower; // Adjust with RF32Autocal and Thor Adapter Loss
            (THORRF.HPRFCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.HPRFCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
        
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(thorPort);
        
        
        BoolS safeConnection = HighPowerSafetyCheck(thorPort); //only source high power if thor adapter 40 dB attenuated path is safely connected
        // High Power Path
        // Set Path
        if(safeConnection)
        {
            THORRF.HighPowerPath = THORRF.ECBIT_2;
            THORRF.MeasurementPath = THORRF.ECBIT_21;
            THORRF.SetThorPortPath(thorPort);
            THORRF.UpdateThorPath();
            TIME.Wait(10 ms);
            // Select RF Setup
            RF.SelectSetup("Source_Src_HP");
            RF.SelectSetup("Measure_Meas_A");
            // Prepare Pulsing
            FloatS pulseWidth = 100 ms;
            FloatS sampleRate = 10 MHz;
            UnsignedS loopCount = pulseWidth*sampleRate/THORRF.ARRAY_SIZE;
            RF.ConnectAWG(THORRF.Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SelectWaveform("CWPulse_Src_HP", THORRF.Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount("CWPulse_Src_HP", loopCount, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformSampleRate("CWPulse_Src_HP", sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency("CWPulse_Src_HP", 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            // Source & Measure  through frequencies
            FloatM measPIN, lossPIN;
            for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
                rfFreq = 1.0 * rfFreqUnsigned;
                // Check Frequency
                if (rfFreqUnsigned == 900000000) {
                    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, highPowerLevel + 14 dB, rfFreq, 1 KHz); 
                    RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
                    RF.Prepare();
                    RF.StartAWG(THORRF.Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
                    TIME.Wait(3 ms);
                    RF.StartMeasure(THORRF.Meas_A);
                    RF.Wait(THORRF.Meas_A);
                    if (!SYS.TesterSimulated()) {
                        measPower = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq,(double)(-15.0));
                    }
                    RF.ReadPower(THORRF.Meas_A, measPIN, measPIN);
                    lossPIN = measPower - measPIN; // Adjust with RF32 Autocal and Thor Adapter Loss
                    if (SYS.TesterSimulated()) {
                        lossPIN = 50 dB;
                    }
                    (THORRF.HPRFPINCalfactor[thorPortIndex][rfFreqUnsigned]).loss = lossPIN;
                    (THORRF.HPRFPINCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;  

                    //HP Level Cal
                    //SourceLevel loop is in dB*1000 = (mdB)
                    for (unsigned int thorSourceLevel = hpStartLevel; thorSourceLevel <= hpStopLevel; thorSourceLevel += hpStepLevel){
                        double rf32SrcLevel = thorSourceLevel/1000.0 - attenuator;            
                        RF.SetSource(THORRF.Src_HP, rf32SrcLevel, rfFreq);
                        if (!SYS.TesterSimulated())
                            measPower = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq,(double)(rf32SrcLevel));
                        else
                            measPower = rf32SrcLevel;
                        //Calculate 
                        loss = measPower;           
                        // std::cout<<"Source Cal. RF32 Level: " <<rf32SrcLevel<<"\tThor Level: " << thorSourceLevel/1000.0  <<"\tMeas Power: "<< measPower   <<"\tCF: " << loss  << std::endl;
                        (THORRF.HPRFPACalfactor[thorPortIndex][thorSourceLevel]).loss = loss;
                        (THORRF.HPRFPACalfactor[thorPortIndex][thorSourceLevel]).exist = true;
                    }//For Source Level
                    //Set Source off
                    RF.SetSource(THORRF.Src_HP, -100, 1e9);
                    //set legacy cal factor. 
                    // std::cout<< "Ref Level: "<< refLevel <<"\tCalFactor: " <<  (THORRF.HPRFPACalfactor[thorPortIndex][refLevel*1000]).loss <<std::endl;
                    (THORRF.HPRFPACalfactor[thorPortIndex][rfFreqUnsigned]).loss = (double)refLevel - attenuator - (THORRF.HPRFPACalfactor[thorPortIndex][refLevel*1000]).loss;   
                    (THORRF.HPRFPACalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
                }//If freq == 900000000
            }//freq Index
            RF.DisableModulation(THORRF.Src_HP);
        }
    } else if (thorPortType == TRX) {
    
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(thorPort);

        // Set Path
        THORRF.SetThorPortPath(thorPort);
        THORRF.UpdateThorPath();
        TIME.Wait(10 ms);
            
        // Select RF Setup
        RF.SelectSetup("Source_Meas_B");
            
        // Source & Measure through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < (trxScalarCalList[thorPortIndex]).size(); ++freqIndex) 
        {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            RF.SetSource(THORRF.Meas_B, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq, (double)lowPowerLevel);
            }

            loss = lowPowerLevel - measPower; // Adjust with RF32 Autocal and Thor Adapter Loss
            (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
        RF.Terminate(THORRF.Meas_B);
    }
}

void ThorDCVAuto::ScalarMeasureCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    FloatS rfFreq, resBW = 1 KHz;
    UnsignedS average = 10;
    FloatM measPower, sourceLevel = 0 dBm, loss;
    FloatS sourceLevelS = 0, measPowerS;
    unsigned long rfFreqUnsigned;
    
    // HPRF
    if (thorPortType == HPRF) {
    
        ThorPortS trxPort;
        if (thorPortIndex == 0)
            trxPort = TRX1;
        else if (thorPortIndex == 1)
            trxPort = TRX2;
        else if (thorPortIndex == 2)
            trxPort = TRX3;
        else if (thorPortIndex == 3)
            trxPort = TRX4;
        
        //commented out for switch testing
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectLowPowerPathToMeter(thorPort);
            //THORAUTOCONNECTIONS->ConnectPorts(trxPort, thorPort);
        
        // Select RF Setup
        RF.SelectSetup("Source_Meas_A");
        //RF.SelectSetup("Measure_Meas_A");
        
        // Set Path
        THORRF.HighPowerPath = THORRF.ECBIT_2;
        THORRF.SetThorPortPath(thorPort);
        THORRF.SetThorPortPath(trxPort);
        TIME.Wait(10 ms);
        
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            // H2
            // Set Path
            
            // Source and Measure
            rfFreqUnsigned = 2 * (hprfScalarCalList[thorPortIndex][freqIndex]);
            rfFreq = 1.0 * rfFreqUnsigned;
            // Check Frequency       
            if (rfFreqUnsigned == 1800000000) {
            //commented out for switch testing
                //if (((THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).exist).AnyEqual(false)) {
                //    ERR.ReportError(ERR_GENERIC_CRITICAL, "TRX1 H2 Calfactor does not exist! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                //    return;
               // }
               
                (THORRF.MeasurementPath).Erase();
                THORRF.UpdateThorPath();
                TIME.Wait(10 ms);
                
                //commented out for switch testing
                //RF.SetSource(THORRF.Meas_B, sourceLevel + (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).loss, rfFreq);
                RF.SetSource(THORRF.Meas_A, sourceLevel, rfFreq);
                TIME.Wait(10 ms);
                //RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel , rfFreq, resBW, average);
                RF.Prepare();
                
                measPowerS = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq, (double)sourceLevelS, true);
                //RF.StartMeasure(THORRF.Meas_A);
                //RF.Wait(THORRF.Meas_A);
                //RF.ReadPower(THORRF.Meas_A, measPower, measPower);
                RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);
                loss = sourceLevelS - measPowerS;
                //std::cout << "Harm 2 Source Level " << sourceLevelS  << " meas power " << measPowerS << std::endl;
                if (SYS.TesterSimulated()) {
                    loss = 11 dB;
                }
                (THORRF.HPRFH2Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).loss = loss;
                (THORRF.HPRFH2Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).exist = true;
            }

            // H3
            // Set Path
            
            // Source and Measure
            rfFreqUnsigned = 3 * (hprfScalarCalList[thorPortIndex][freqIndex]);
            rfFreq = 1.0 * rfFreqUnsigned;
            // Check Frequency
            if (rfFreqUnsigned == 2700000000) {
            //commented out for switch testing
               // if (((THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).exist).AnyEqual(false)) {
               //     ERR.ReportError(ERR_GENERIC_CRITICAL, "TRX1 H3 Calfactor does not exist! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                //    return;
               // }
                
                THORRF.MeasurementPath = THORRF.ECBIT_22;
                THORRF.UpdateThorPath(false, true);
                TIME.Wait(10 ms);

                //commented out for switch testing
                //RF.SetSource(THORRF.Meas_B, sourceLevel + (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).loss, rfFreq);
                RF.SetSource(THORRF.Meas_A, sourceLevel, rfFreq);
                
                
                //RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel , rfFreq, resBW, average);
                RF.Prepare();
                
                measPowerS = SYS.TesterSimulated() ? 0.0 : THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq, (double)sourceLevelS, true);
                //RF.StartMeasure(THORRF.Meas_A);
                //RF.Wait(THORRF.Meas_A);
                //system("xmessage -buttons OK Press okay when ready\n");
                //RF.ReadPower(THORRF.Meas_A, measPower, measPower);
                //FloatM1D timeDomain(4096), timeDomainSim(4096);
                //RF.ReadTimeDomain(THORRF.Meas_A, RF_DATA_RAW, timeDomain, timeDomainSim);
                RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);
                //commented out for switch testing
                loss = sourceLevelS - measPowerS;
                //std::cout << "Harm 3 Source Level " << sourceLevelS << " meas power " << measPowerS << " Frequency " << rfFreq << std::endl;
                if (SYS.TesterSimulated()) {
                    loss = 11 dB;
                }
                (THORRF.HPRFH3Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).loss = loss;
                (THORRF.HPRFH3Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).exist = true;
                /*
                StringS filePath = "/u/lzakrajs/" + CONV.UnsignedToString(thorPortIndex) + "_3rdHarmonics_path.txt";
               std::ofstream myfile;
               myfile.open(std::string(filePath));
                for(int i = 0; i < timeDomain.GetSize(); ++i)
                {
                    myfile << timeDomain[SITE_1][i] << "," << std::endl;
                    }
                    myfile.close();
                    */
            }
        }
        RF.Terminate(THORRF.Meas_A);
    } else if (thorPortType == RX) {   
        
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(HPRF1, thorPort);
    
        // Select RF Setup
        RF.SelectSetup("Source_Src_LP");
        RF.SelectSetup("Measure_Meas_A");
            
        // Set Path
        (THORRF.HighPowerPath).Clear();
        THORRF.MeasurementPath = THORRF.ECBIT_21 + THORRF.ECBIT_22;
        THORRF.SetThorPortPath(thorPort);
        THORRF.SetThorPortPath(HPRF1);
        THORRF.UpdateThorPath();
        TIME.Wait(10 ms);
            
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (rxScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            rfFreqUnsigned = rxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            if (((THORRF.HPRFCalfactor[0][rfFreqUnsigned]).exist).AnyEqual(false)) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "HPRF1 Calfactor does not exist! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                return;
            }
            RF.SetSource(THORRF.Src_LP, sourceLevel + (THORRF.HPRFCalfactor[0][rfFreqUnsigned]).loss, rfFreq);
            TIME.Wait(10 ms);
            RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel-25 dB, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_A);
            RF.Wait(THORRF.Meas_A);
            RF.ReadPower(THORRF.Meas_A, measPower, measPower);
            RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
            
            if (SYS.TesterSimulated()) {
                loss = 35 dB;
            }else
                loss = sourceLevel - measPower + THORAUTOCONNECTIONS->GetPathLoss(HPRF1, thorPort, rfFreq);
                
            (THORRF.RXCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.RXCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
        RF.Terminate(THORRF.Src_LP);
    }
}

SParamList ThorDCVAuto::ReadSParamFile(const StringS &fileName)
{
    SParamList sParamList;
    FloatS1D sParam(2);
    IO.ClearError();
    if (!IO.Exist(fileName)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "File " + fileName + " does not exist!", IO.GetErrorNumber(), NO_SITES, UTL_VOID);
        return sParamList;
    }
    
    IntS fileHandle = IO.Open(fileName, "r");
    if (fileHandle == 0) {
        IntS errorNum = IO.GetErrorNumber();
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + fileName +";" + IO.GetErrorText(errorNum), errorNum, NO_SITES, UTL_VOID);
        IO.Close(fileHandle);
        return sParamList;
    } else {
        StringS readLine;
        unsigned long rfFreqUnsigned;
        StringS1D stringList;
        IntS readReturn = IO.ReadLine(fileHandle, readLine);
        do {
            if ((readLine.Find("#") < 0) && (readLine.Find("!") < 0) && (readLine.Find("//") < 0)) { // Ignore comment line
                // Tokenize string
                boost::char_separator<char> sep(" ");
                stringList = Tokenize(readLine, sep);
                
                // Frequency
                rfFreqUnsigned = strtoul(stringList[0], NULL, 0);
                
                // S11 (One Port S1P)
                sParam[0] = CONV.StringToFloat(stringList[1]);
                sParam[1] = CONV.StringToFloat(stringList[2]);
                
                // S21 S12 S22 (Two Ports S2P)
                if (stringList.GetSize() > 3) {
                    sParam.Resize(8);
                    sParam[2] = CONV.StringToFloat(stringList[3]);
                    sParam[3] = CONV.StringToFloat(stringList[4]);
                    sParam[4] = CONV.StringToFloat(stringList[5]);
                    sParam[5] = CONV.StringToFloat(stringList[6]);
                    sParam[6] = CONV.StringToFloat(stringList[7]);
                    sParam[7] = CONV.StringToFloat(stringList[8]);
                }
                
                // Put into SParamList
                sParamList[rfFreqUnsigned] = sParam;
            }
                            
            // Read next line
            readReturn = IO.ReadLine(fileHandle, readLine);
        } while (readReturn >= 0);
    }
    
    IO.Close(fileHandle);
    
    return sParamList;
}

void ThorDCVAuto::OnePortVectorCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned numFreq;
    unsigned long rfFreqUnsigned; 

    // Set Path
    THORRF.HighPowerPath.Clear();
    THORRF.SetThorPortPath(thorPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    
    // Measure One Port Vector
    FloatM1D shortMeas(2, 0.0), openMeas(2, 0.0), loadMeas(2, 0.0), shortMeasSim(2, 0.0), openMeasSim(2, 0.0), loadMeasSim(2, 0.0);
    shortMeas.SetValue(0, -1.0);
    openMeas.SetValue(0, 1.0);
    shortMeasSim.SetValue(0, -1.0);
    openMeasSim.SetValue(0, 1.0);
    
    if (thorPortType == HPRF) {   // HPRF
        RF.SelectSetup("OnePort_Src_LP");
        numFreq = (hprfOnePortCalList[thorPortIndex]).size();
        FloatM2D shortMeasList(numFreq, 2), openMeasList(numFreq, 2), loadMeasList(numFreq, 2);

        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_SHORT);
        TIME.Wait(10 ms);
        
        // Measure Short
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, shortMeas, shortMeas);
            //std::cout << "HPRF Short vector measure = " << shortMeas << " Frequency = " << rfFreq << std::endl;
            shortMeasList.SetValue(freqIndex, shortMeas); 
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_OPEN);
        TIME.Wait(10 ms);
        // Measure Open
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, openMeas, openMeas);
            //std::cout << "HPRF Open vector measure = " << openMeas << " Frequency = " << rfFreq << std::endl;
            openMeasList.SetValue(freqIndex, openMeas);
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_50OHM);
        TIME.Wait(10 ms);
        // Measure Load
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, loadMeas, loadMeas);
            //std::cout << "HPRF Load vector measure = " << loadMeas << " Frequency = " << rfFreq << std::endl;
            loadMeasList.SetValue(freqIndex, loadMeas);
        }
        
        // Calculate One Port Error Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            FloatS1D shortCoef(2), openCoef(2), loadCoef(2);
            if (!SYS.TesterSimulated()){
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_SHORT, rfFreq, shortCoef);
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_OPEN, rfFreq, openCoef);
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_50OHM, rfFreq, loadCoef);
            }
            //std::cout << "HPRF Frequency: " << rfFreq << " Short: " << shortCoef << " Open: " << openCoef << " Load: " << loadCoef << std::endl;
            (THORRF.HPRFOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).onePortErrorTerms = SOLTMATH.CalculateOnePortErrorTerms(shortCoef, \
                openCoef, loadCoef, shortMeasList[freqIndex], openMeasList[freqIndex], loadMeasList[freqIndex]);
            (THORRF.HPRFOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
    }  else if (thorPortType == TRX) {    // TRX
        RF.SelectSetup("OnePort_Meas_B");
        numFreq = (trxOnePortCalList[thorPortIndex]).size();   
        FloatM2D shortMeasList(numFreq, 2), openMeasList(numFreq, 2), loadMeasList(numFreq, 2);
        FloatS1D shortCoefTest(2), openCoefTest(2), loadCoefTest(2);
            //std::cout << "thor Port " << thorPort << std::endl;
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_SHORT);
        TIME.Wait(10 ms);
        // Measure Short
        
        //std::cout << "short " << thorPort << std::endl;
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, shortMeas, shortMeasSim);
            //std::cout << "TRX Short vector measure = " << shortMeas << " Frequency = " << rfFreq << std::endl;
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_SHORT, rfFreq, shortCoefTest);
            //std::cout << shortCoefTest[0] << "," << shortCoefTest[1] << std::endl;
            shortMeasList.SetValue(freqIndex, shortMeas);
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_OPEN);
        TIME.Wait(10 ms);
        // Measure Open
        //std::cout << "open " << thorPort << std::endl;
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, openMeas, openMeasSim);
            //std::cout << "TRX Open vector measure = " << openMeas << " Frequency = " << rfFreq << std::endl;
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_OPEN, rfFreq, openCoefTest);
            //std::cout << openCoefTest[0] << "," << openCoefTest[1] << std::endl;
            openMeasList.SetValue(freqIndex, openMeas);
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_50OHM);
        TIME.Wait(10 ms);
        // Measure Load
        //std::cout << "load " << thorPort << std::endl;
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, loadMeas, loadMeasSim);
            //std::cout << "TRX Load vector measure = " << loadMeas << " Frequency = " << rfFreq << std::endl;
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_50OHM, rfFreq, loadCoefTest);
            //std::cout << loadCoefTest[0] << "," << loadCoefTest[1] << std::endl;
            loadMeasList.SetValue(freqIndex, loadMeas);
        }

        // Calculate One Port Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            FloatS1D shortCoef(2), openCoef(2), loadCoef(2);
            //std::cout << "Short calfactor:" << std::endl;
            if (!SYS.TesterSimulated()){
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_SHORT, rfFreq, shortCoef);
            //std::cout << "Open calfactor:" << std::endl;
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_OPEN, rfFreq, openCoef);
            //std::cout << "Load calfactor:" << std::endl;
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_50OHM, rfFreq, loadCoef);
            }
            //std::cout << "Frequency: " << rfFreq << " Short: " << shortCoef << " Open: " << openCoef << " Load: " << loadCoef << std::endl;
            (THORRF.TRXOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).onePortErrorTerms = SOLTMATH.CalculateOnePortErrorTerms(shortCoef, \
                openCoef, loadCoef, shortMeasList[freqIndex], openMeasList[freqIndex], loadMeasList[freqIndex]);
            (THORRF.TRXOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
    }
}

void ThorDCVAuto::TwoPortsVectorCalibration(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
{
    ThorPortTypeS const thorPort1Type(THORRF.GetPortType(thorPort1));
    UnsignedS const thorPort1Index(THORRF.GetPortIndex(thorPort1));
    ThorPortTypeS const thorPort2Type(THORRF.GetPortType(thorPort2));
    UnsignedS const thorPort2Index(THORRF.GetPortIndex(thorPort2));

    FloatS powerLevel = 0 dBm, resBW = 1 KHz, rfFreq;
    FloatM1D sParamIsolationRaw(8), sParamThrough(8);
    unsigned numFreq, average = 10;
    unsigned long rfFreqUnsigned;

    // Set Path
    THORRF.HighPowerPath.Clear();
    THORRF.SetThorPortPath(thorPort1);
    THORRF.SetThorPortPath(thorPort2);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    
    // Perform Two Ports Measurements
    if (thorPort1Type == HPRF && thorPort2Type == TRX) {     // HPRF-TRX
        numFreq = (hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D leakage21List(numFreq, 2), leakage12List(numFreq, 2), sParamThroughList(numFreq, 8);
        
        switch(ActiveSites.GetLargestSite()) {
            case SITE_1:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1");
                break;
            case SITE_2:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2");
                break;
            case SITE_3:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3");
                break;
            case SITE_4:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site4");
                break;   
            case SITE_5:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site5");
                break;
            case SITE_6:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site6");
                break;
            case SITE_7:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site7");
                break;
            case SITE_8:
                RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site8");
                break;   
            default:
                break;
        }
        
        if (!SYS.TesterSimulated())
        {
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort1, RF_AUTOCAL_50OHM);
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort2, RF_AUTOCAL_50OHM);
        }
        
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            RF.SetMeasure2PortVector(THORRF.Src_LP, THORRF.Meas_B, powerLevel + (THORRF.HPRFCalfactor[thorPort1Index][freqIndex]).loss, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP + THORRF.Meas_B);
            RF.Wait(THORRF.Src_LP + THORRF.Meas_B);
            RF.Read2PortVector(THORRF.Src_LP, THORRF.Meas_B, RF_VECTOR_CARTESIAN, sParamIsolationRaw, sParamIsolationRaw);
            leakage21List.SetValue(freqIndex, 0, sParamIsolationRaw[2]);
            leakage21List.SetValue(freqIndex, 1, sParamIsolationRaw[3]);
            leakage12List.SetValue(freqIndex, 0, sParamIsolationRaw[4]);
            leakage12List.SetValue(freqIndex, 1, sParamIsolationRaw[5]);
            /*
            std::cout << "Leakage at Freq " << rfFreq << " S11: " << sParamIsolationRaw[0] << "," << sParamIsolationRaw[1] << std::endl;
            std::cout << " S21: " << sParamIsolationRaw[2] << "," << sParamIsolationRaw[3] << std::endl;
            std::cout << " S12: " << sParamIsolationRaw[4] << "," << sParamIsolationRaw[5] << std::endl;
            std::cout << " S22: " << sParamIsolationRaw[6] << "," << sParamIsolationRaw[7] << std::endl;
            */
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(thorPort1, thorPort2);
        
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            RF.SetMeasure2PortVector(THORRF.Src_LP, THORRF.Meas_B, powerLevel + (THORRF.HPRFCalfactor[thorPort1Index][freqIndex]).loss, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP + THORRF.Meas_B);
            RF.Wait(THORRF.Src_LP + THORRF.Meas_B);
            RF.Read2PortVector(THORRF.Src_LP, THORRF.Meas_B, RF_VECTOR_CARTESIAN, sParamThrough, sParamThrough);
            /*
            std::cout << "Through at Freq " << rfFreq << " S11: " << sParamThrough[0] << "," << sParamThrough[1] << std::endl;
            std::cout << " S21: " << sParamThrough[2] << "," << sParamThrough[3] << std::endl;
            std::cout << " S12: " << sParamThrough[4] << "," << sParamThrough[5] << std::endl;
            std::cout << " S22: " << sParamThrough[6] << "," << sParamThrough[7] << std::endl;
            */
            sParamThroughList.SetValue(freqIndex, sParamThrough);
            
        }
        
        // Calculate Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            FloatS1D thruCoefficients(8);
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetThruCoef(thorPort1, thorPort2, rfFreq, thruCoefficients);
            (THORRF.HPRF_TRX_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).twoPortsErrorTerms = \
                SOLTMATH.CalculateTwoPortsErrorTerms(shortReflCoefList[rfFreqUnsigned], openReflCoefList[rfFreqUnsigned], thruCoefficients, \
                leakage21List[freqIndex], leakage12List[freqIndex], sParamThroughList[freqIndex], \
                (THORRF.HPRFOnePortCalfactor[thorPort1Index][rfFreqUnsigned]).onePortErrorTerms, \
                (THORRF.TRXOnePortCalfactor[thorPort2Index][rfFreqUnsigned]).onePortErrorTerms);
            (THORRF.HPRF_TRX_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).exist = true;
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {     // TRX-HPRF
        numFreq = (trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D leakage21List(numFreq, 2), leakage12List(numFreq, 2), sParamThroughList(numFreq, 8);
        
        switch(ActiveSites.GetLargestSite()) {
            case SITE_1:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1");
                break;
            case SITE_2:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2");
                break;
            case SITE_3:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3");
                break;
            case SITE_4:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site4");
                break;   
            case SITE_5:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site5");
                break;
            case SITE_6:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site6");
                break;
            case SITE_7:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site7");
                break;
            case SITE_8:
                RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site8");
                break;   
            default:
                break;
        }




        if (!SYS.TesterSimulated())
        {
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort1, RF_AUTOCAL_50OHM);
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort2, RF_AUTOCAL_50OHM);
        }
        
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            RF.SetMeasure2PortVector(THORRF.Meas_B, THORRF.Src_LP, powerLevel + (THORRF.TRXCalfactor[thorPort1Index][freqIndex]).loss, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B + THORRF.Src_LP);
            RF.Wait(THORRF.Meas_B + THORRF.Src_LP);
            RF.Read2PortVector(THORRF.Meas_B, THORRF.Src_LP, RF_VECTOR_CARTESIAN, sParamIsolationRaw, sParamIsolationRaw);
            leakage21List.SetValue(freqIndex, 0, sParamIsolationRaw[2]);
            leakage21List.SetValue(freqIndex, 1, sParamIsolationRaw[3]);
            leakage12List.SetValue(freqIndex, 0, sParamIsolationRaw[4]);
            leakage12List.SetValue(freqIndex, 1, sParamIsolationRaw[5]);
        }
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(thorPort1, thorPort2);
        
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            RF.SetMeasure2PortVector(THORRF.Meas_B, THORRF.Src_LP, powerLevel + (THORRF.TRXCalfactor[thorPort1Index][freqIndex]).loss, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B + THORRF.Src_LP);
            RF.Wait(THORRF.Meas_B + THORRF.Src_LP);
            RF.Read2PortVector(THORRF.Meas_B, THORRF.Src_LP, RF_VECTOR_CARTESIAN, sParamThrough, sParamThrough);
            sParamThroughList.SetValue(freqIndex, sParamThrough);
        }
        
        // Calculate Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            FloatS1D thruCoefficients;
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetThruCoef(thorPort1, thorPort2, rfFreq, thruCoefficients);
            (THORRF.TRX_HPRF_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).twoPortsErrorTerms = \
                SOLTMATH.CalculateTwoPortsErrorTerms(shortReflCoefList[rfFreqUnsigned], openReflCoefList[rfFreqUnsigned], thruCoefficients, \
                leakage21List[freqIndex], leakage12List[freqIndex], sParamThroughList[freqIndex], \
                (THORRF.TRXOnePortCalfactor[thorPort1Index][rfFreqUnsigned]).onePortErrorTerms, \
                (THORRF.HPRFOnePortCalfactor[thorPort2Index][rfFreqUnsigned]).onePortErrorTerms);
            (THORRF.TRX_HPRF_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).exist = true;
        }
    }
}

BoolS ThorDCVAuto::CompressASCIIToBinary(const StringS &fileName, const TMResultS &result) const
{
    IntS status;
    IntS dirSeparator = fileName.RFind("/");
    StringS directory = fileName.Substring(0, dirSeparator+1);
    StringS localFileName = fileName.Substring(dirSeparator+1, fileName.Length());
    StringS failText;
    if (result == TM_FAIL) {
        failText = "_FAIL";
    }

    // Compress text file to binary file
    status = SYS.Command("cd " + directory + "; tar czf " + localFileName + failText + " " + localFileName + ".txt");
    if (status != 0) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Fail to compress file " + fileName, UTL_VOID, NO_SITES, UTL_VOID);
        return false;
    }
    
    // Replace text file
    status = SYS.Command("rm " + fileName + ".txt");
    if (status != 0) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Fail to remove text file " + fileName, UTL_VOID, NO_SITES, UTL_VOID);
        return false;
    }
    
    return true;
}

BoolS ThorDCVAuto::SaveCalfactors(const TMResultM &result)
{
    IntS fileHandle, status;
    StringS fileName;
    unsigned numFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    // Create directory if it does not exist
    const char* dirPath = THORRF.calFilePath;
    DIR* dir = opendir(dirPath);
    if (dir != NULL) {
        closedir(dir); // Directory exists;
    } else {
        std::cout << THORRF.calFilePath << " directory does not exist! Creating directory...." << std::endl;
        SYS.Command("mkdir " + THORRF.calFilePath);
    }
    
    IO.ClearError();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        fileName = THORRF.calFilePath + THORRF.thorTIBSerialNumber + "_" + THORRF.thorSerialNumber[currSite] + "_" + THORRF.getSiteStr(siteIter.GetText());
        fileHandle = IO.Open(fileName + ".txt", "w");
        if (fileHandle == 0) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + fileName, IO.GetErrorNumber(), currSite, UTL_VOID);
            IO.Close(fileHandle);
            return false;
        }
        
        // Write Scalar Loss
        if ((trxScalarCalList[0]).size() > 0) { // If TRX1 Calibration is requested
            IO.Print(fileHandle, "THOR_SCALAR_LOSS:\n");
            
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                numFreq = (hprfScalarCalList[portIndex]).size();
                if (numFreq > 0) {
                    // Low Power Path
                    IO.Print(fileHandle, "\t0:" + portIndex + ":0::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFCalfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                    }
                    // High Power Path
                    IO.Print(fileHandle, "\t0:" + portIndex + ":1::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        if (rfFreqUnsigned == 900000000) {
                            for (unsigned int thorSourceLevel = hpStartLevel; thorSourceLevel <= hpStopLevel; thorSourceLevel += hpStepLevel) {    
                                sprintf(rfFreqUnsignedChar, "%lu", (unsigned long)thorSourceLevel);
                                rfFreqUnsignedString = rfFreqUnsignedChar;
                                //std::cout<<"Writing High Power Cal Factor. Site: " << currSite <<"\tLevel: " <<  std::to_string(thorSourceLevel)   <<"\tCal Fact: "<< double(THORRF.HPRFPACalfactor[portIndex][thorSourceLevel].loss[currSite])  <<std::endl;
                                IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFPACalfactor[portIndex][thorSourceLevel]).loss[currSite]);
                            }

                            //To support legacy cal. Use startLevel = 11dB                          
                            //std::cout<<"Writing 900MHz legacy High Power Cal Factor. Site: " << currSite <<"\tLevel: " <<  hpStartLevel   <<"\tCal Fact: "<< double(THORRF.HPRFPACalfactor[portIndex][hpStartLevel].loss[currSite])  <<std::endl;
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFPACalfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                        }
                    }
                    // PIN Path
                    IO.Print(fileHandle, "\t0:" + portIndex + ":2::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        if (rfFreqUnsigned == 900000000) {
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFPINCalfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                        }
                    }
                    // H2 Path
                    IO.Print(fileHandle, "\t0:" + portIndex + ":3::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        if (rfFreqUnsigned == 900000000) {
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFH2Calfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                        }
                    }
                    // H3 Path
                    IO.Print(fileHandle, "\t0:" + portIndex + ":4::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        if (rfFreqUnsigned == 900000000) {
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.HPRFH3Calfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                        }
                    }
                }
            }
            
            // RX
            for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                numFreq = (rxScalarCalList[portIndex]).size();
                if (numFreq > 0) {
                    IO.Print(fileHandle, "\t1:" + portIndex + ":0::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = rxScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.RXCalfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                    }
                }
            }
            
            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                numFreq = (trxScalarCalList[portIndex]).size();
                if (numFreq > 0) {
                    IO.Print(fileHandle, "\t2:" + portIndex + ":0::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = trxScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t%9.5f\n", (THORRF.TRXCalfactor[portIndex][rfFreqUnsigned]).loss[currSite]);
                    }
                }
            }
        }
        
        // Write One Port Error Terms
        BoolS onePortExist;
        for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
            if (hprfOnePortCalList[portIndex].size() > 0 || trxOnePortCalList[portIndex].size() > 0) {
                onePortExist = true;
                break;
            }
        }
        if (onePortExist) {
            IO.Print(fileHandle, "THOR_ONE_PORT_ERROR_TERMS:\n");
            
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                numFreq = (hprfOnePortCalList[portIndex]).size();
                if (numFreq > 0) {
                    IO.Print(fileHandle, "\t0:" + portIndex + "::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = hprfOnePortCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t");
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00[1][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11[1][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\n", (THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01[1][currSite]);
                    }
                }
            }
            
            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                numFreq = (trxOnePortCalList[portIndex]).size();
                if (numFreq > 0) {
                    IO.Print(fileHandle, "\t2:" + portIndex + "::\n");
                    for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                        rfFreqUnsigned = trxOnePortCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t");
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00[1][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11[1][currSite]);
                        IO.Print(fileHandle, "%9.5f\t", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01[0][currSite]);
                        IO.Print(fileHandle, "%9.5f\n", (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01[1][currSite]);
                    }
                }
            }
        }
        
        // Write Two Ports Error Terms
        BoolS twoPortsExist;
        for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
            if (!twoPortsExist) {
                for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
                    if (hprfTrxTwoPortsCalList[port1Index][port2Index].size() > 0 || trxHprfTwoPortsCalList[port1Index][port2Index].size() > 0) {
                        twoPortsExist = true;
                        break;
                    }
                }
            }
        }
        if (twoPortsExist) {
            IO.Print(fileHandle, "THOR_TWO_PORTS_ERROR_TERMS:\n");   
            // HPRF-TRX
            for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
                for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
                    numFreq = (hprfTrxTwoPortsCalList[port1Index][port2Index]).size();
                    if (numFreq > 0) {
                        IO.Print(fileHandle, "\t0:" + port1Index + ":2:" + port2Index + "::\n");
                        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                            rfFreqUnsigned = hprfTrxTwoPortsCalList[port1Index][port2Index][freqIndex];
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t");
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e30[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e30[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_03[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_03[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e22[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e22[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e10e32[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e10e32[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_11[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\n", (THORRF.HPRF_TRX_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_11[1][currSite]);
                        }
                    }
                }
            }
            
            // TRX-HPRF
            for (UnsignedS port1Index = 0; port1Index < 4; ++port1Index) {
                for (UnsignedS port2Index = 0; port2Index < 4; ++port2Index) {
                    numFreq = (trxHprfTwoPortsCalList[port1Index][port2Index]).size();
                    if (numFreq > 0) {
                        IO.Print(fileHandle, "\t2:" + port1Index + ":0:" + port2Index + "::\n");
                        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                            rfFreqUnsigned = trxHprfTwoPortsCalList[port1Index][port2Index][freqIndex];
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            IO.Print(fileHandle, "\t\t" + rfFreqUnsignedString + ":\t");
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e30[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e30[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_03[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_03[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e22[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e22[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e10e32[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e10e32[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01[1][currSite]);
                            IO.Print(fileHandle, "%9.5f\t", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_11[0][currSite]);
                            IO.Print(fileHandle, "%9.5f\n", (THORRF.TRX_HPRF_TwoPortsCalfactor[port1Index][port2Index][rfFreqUnsigned]).twoPortsErrorTerms.e_11[1][currSite]);
                        }
                    }
                }
            }
        }
        
        IO.Close(fileHandle);
        
        // Compress to Binary
        if(!CompressASCIIToBinary(fileName, result[currSite])) {
            return false;
        }
    }
   
    return true;
}


FloatS GetP1dBLevel(FloatS rfFreq)
{
    FloatS maxLP = 10.0;
    if ((rfFreq >= 2.5e9) && (rfFreq < 5e9))
       return(3); 
    if (rfFreq >= 5e9)
       return(-2.4); 
    return maxLP;
}

TMResultM ThorDCVAuto::ScalarSourceVerify(const ThorPortS &thorPort)
{

    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    
    FloatS lowPowerLevel = 0 dBm, highPowerLevel = 15 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    UnsignedS freqIndexHP;
    
    if (thorPortType == HPRF) {   // HPRF
        UnsignedS numFreq = (hprfScalarCalList[thorPortIndex]).size();
        FloatM1D lowPowerMeas(numFreq), highPowerMeas(numFreq), pinMeas(numFreq);
        double hpLevelStart = 11;
        double hpLevelStop = 46;  
        double levelStep = .25;
        int numLevels = ((hpLevelStop - hpLevelStart) / levelStep) + 5;
        FloatM1D highPowerMeasLevel(numLevels);
        
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectLowPowerPathToMeter(thorPort);
            
        // Source through frequencies
        FloatS powerMeterMeas;
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
                
            // Low Power Path
            THORRF.Source(thorPort, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                lowPowerMeas.SetValue(freqIndex, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreq, lowPowerLevel, true));
            }
            
            if(rfFreqUnsigned == 900000000)
                freqIndexHP = freqIndex;
        }
        
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(thorPort);
            
        BoolS safeConnection = HighPowerSafetyCheck(thorPort); //only source high power if thor adapter 40 dB attenuated path is safely connected
        if(safeConnection)
        {
            TIME.Wait(10 ms);
            // High Power Path
            rfFreqUnsigned = 900000000;
            FloatS rfFreqHP = 1.0*rfFreqUnsigned;
            
            //TODO.   cahce corrupted need to force change so PIN will get procesed
            //should probably be another enum member UTL_VOID and initalise it?
            pinMeas.SetValue(freqIndexHP, THORRF.Measure(thorPort, H2, -10, rfFreqHP));
            
            THORRF.Source(thorPort, highPowerLevel, rfFreqHP, 50 ms);
            TIME.Wait(3 ms);
//            highPowerMeas.SetValue(freqIndexHP, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreqHP, highPowerLevel-40.0)); //account for 40 dB atten on thor adapter
            pinMeas.SetValue(freqIndexHP, THORRF.Measure(thorPort, PIN, highPowerLevel + 5 dB, rfFreqHP));
            if (!SYS.TesterSimulated()) {
                highPowerMeas.SetValue(freqIndexHP, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreqHP, highPowerLevel-40.0)); //account for 40 dB atten on thor adapter
                //HP level Sweep
                int hpLevelIndex = 0;
                for (double hpLevel = hpLevelStart; hpLevel <= hpLevelStop; hpLevel += levelStep) {
                    THORRF.Source(thorPort, hpLevel, rfFreqHP, 50 ms);
                    TIME.Wait(3 ms);
                    highPowerMeasLevel.SetValue(hpLevelIndex, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreqHP, hpLevel-40)); //account for 40 dB atten on thor adapter
                    ++hpLevelIndex;
                }
                //Turn source off
                THORRF.Source(thorPort, -100, 1e9, 50 ms);
            } else {
                highPowerMeas.SetValue(freqIndexHP, 15 dBm);
                pinMeas.SetValue(freqIndexHP, 15 dBm);
            }
            TIME.Wait(40 ms);
        }


verifyData.Resize(6,numFreq);
verifyLowLimit.Resize(6,numFreq);
verifyHighLimit.Resize(6,numFreq);

            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
                rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;


verifyLowLimit[0][freqIndex] = -0.85;
verifyHighLimit[0][freqIndex]  = +0.85;


verifyData[0][freqIndex] = lowPowerMeas[SITE_1][freqIndex];
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_LP, freqIndex), THORRF.Src_LP, lowPowerMeas[freqIndex], verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dBm", "HPRF" + (thorPortIndex+1) + " Low Power Path " + rfFreqUnsignedString, "FAIL"));
                if (rfFreqUnsigned == 900000000) {
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_HP, freqIndex), THORRF.Src_HP, highPowerMeas[freqIndex], 14 dBm, 16 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " High Power Path " + rfFreqUnsignedString, "FAIL"));
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value( getTestId(TID_SCALAR_HPRF_PIN, freqIndex), THORRF.Meas_A, pinMeas[freqIndex], 14 dBm, 16 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " PIN Path " + rfFreqUnsignedString, "FAIL"));

                    int hpLevelIndex = 0;
                    double hpLimit = 0.4; 
                    for (double hpLevel = hpLevelStart; hpLevel <= hpLevelStop; hpLevel += levelStep) {
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_HP_LEVEL, hpLevelIndex), THORRF.Src_HP, highPowerMeasLevel[hpLevelIndex], hpLevel-hpLimit, hpLevel+hpLimit, "dBm", "HPRF" + (thorPortIndex+1) + " High Power Path " + rfFreqUnsignedString +" Level " + CONV.IntToString(hpLevel), "FAIL"));
                        ++hpLevelIndex;
                    }
                }
            }
    }
    else if (thorPortType == TRX) {
        UnsignedS numFreq = (trxScalarCalList[thorPortIndex]).size(); 
        FloatM1D measPower(numFreq);
        FloatM1D measPower1(numFreq);

        //For testing P1dB 
        FloatS1D p1dBArray(numFreq);
        FloatS1D p1dBLevel(numFreq);
        FloatS minTestLevel = -5;
        FloatS maxTestLevel = 8;
        FloatS stepLevel = 0.1;
        int numLevels = (maxTestLevel - minTestLevel)/stepLevel +1;
        FloatS2D sweepArray(numFreq,numLevels);


        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(thorPort);
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;

           if (getenv("RUN_THOR_P1DB"))
           {
// **********************************************************************
               // ******************     Get P1dB level data    **********************
               // **********************************************************************
               bool firstPowerLevel =true;
           
                double refPower =0.0;
                double lastPower = -100.0;
                int levelIndex = 0;
                for (FloatS powerLevel = minTestLevel; powerLevel <= maxTestLevel; powerLevel = powerLevel + stepLevel)
                {
                    FloatS tmpPower;
                    THORRF.Source(thorPort, powerLevel, rfFreq);
                    TIME.Wait(3 ms);
                    if (!SYS.TesterSimulated()) {
                        tmpPower = THORAUTOCONNECTIONS->ReadPower(thorPort, (double)rfFreq, (double)powerLevel);
                    }
                    if (firstPowerLevel)
                    {
                        refPower = powerLevel - tmpPower;
                        firstPowerLevel = false;
                    }
                    if (((powerLevel - tmpPower - refPower) > 1)  && (lastPower < 1))
                    {
                         
                        lastPower = powerLevel - tmpPower - refPower;
                        std::cout << "********* \t";
                        p1dBArray[freqIndex] = lastPower;
                        p1dBLevel[freqIndex] = powerLevel;
                    }
                     sweepArray[freqIndex][levelIndex] = powerLevel - tmpPower - refPower;
                     ++levelIndex;
                 }
                sweepArray.Resize(numFreq,levelIndex);
                std::cout<<std::endl;
           }
// ***********************************************************************************************************************
            
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            THORRF.Source(thorPort, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower.SetValue(freqIndex, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreq, lowPowerLevel));
            }


            FloatS maxLP =  GetP1dBLevel(rfFreq);
            THORRF.Source(thorPort, maxLP, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower1.SetValue(freqIndex, THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreq, maxLP) - maxLP);
            }
        }//freqIndex

        if (getenv("RUN_THOR_P1DB"))   
        {
        // **********************************************************************
        // ******************     Print P1dB level data    **********************
        // **********************************************************************
                std::cout<< std::endl <<"Freq\t\Error\tP1dB"<< std::endl;
                for (int freqIndex = 0; freqIndex < numFreq; ++freqIndex)
                {
                    std::cout<< trxScalarCalList[thorPortIndex][freqIndex] << "\t" <<   p1dBArray[freqIndex] << "\t"<<  p1dBLevel[freqIndex] <<   std::endl;
                }
                std::cout<< std::endl;

                for (int freqIndex = 0; freqIndex < numFreq; ++ freqIndex)
                    std::cout << trxScalarCalList[thorPortIndex][freqIndex] <<"\t";
                std::cout<< std::endl;

                int levelIndex = 0;
                for (FloatS powerLevel = minTestLevel; powerLevel <= maxTestLevel; powerLevel = powerLevel + stepLevel)
                {
                    std::cout << powerLevel<<"\t";  
                    for (int freqIndex = 0; freqIndex < numFreq; ++ freqIndex)
                    {  
                        std::cout << sweepArray[freqIndex][levelIndex]<<"\t";                  
                    }
                    ++levelIndex;
                    std::cout<< std::endl;   
                }
                std::cout<< std::endl;
        }

//**********************************************************************

        // Datalog
        verifyLowLimit.Resize(6,numFreq);
        verifyHighLimit.Resize(6,numFreq);
        verifyData.Resize(6,numFreq);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;

            verifyLowLimit[0][freqIndex] = -0.85;
            verifyHighLimit[0][freqIndex] = +0.85;
            verifyData[0][freqIndex] = measPower[SITE_1][freqIndex];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_TRX, freqIndex), THORRF.Meas_B, measPower[freqIndex], verifyLowLimit[0][freqIndex],verifyHighLimit[0][freqIndex], "dBm", "TRX" + (thorPortIndex+1)  + " " + rfFreqUnsignedString , "FAIL"));
        }
        ThorDlog::Text("\n");
        //P1dB
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) 
        {
            FloatS rfFreq  = 1 * trxScalarCalList[thorPortIndex][freqIndex];
            FloatS maxLP =  GetP1dBLevel(rfFreq);

            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_TRXHP, freqIndex), THORRF.Meas_B, measPower1[freqIndex], -1.0, 1.0, "dBm", "TRX" + (thorPortIndex+1)  + " Path P1dB " +  maxLP + " "+ rfFreqUnsignedString , "FAIL"));
        }
        ThorDlog::Text("\n");
    }
    return result;
}

TMResultM ThorDCVAuto::ResetHPRF1()
{
    ThorPortS thorPort = HPRF1;
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    
    FloatS highPowerLevel = 15 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    StringS rfFreqUnsignedString;
    UnsignedS freqIndexHP;
        
        
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToMeter(thorPort);
            
        BoolS safeConnection = HighPowerSafetyCheck(thorPort); //only source high power if thor adapter 40 dB attenuated path is safely connected
        if(safeConnection)
        {
            TIME.Wait(10 ms);
            // High Power Path
            rfFreqUnsigned = 900000000;
            FloatS rfFreqHP = 1.0*rfFreqUnsigned;
            
            //TODO.   cahce corrupted need to force change so PIN will get procesed
            //should probably be another enum member UTL_VOID and initalise it?
            THORRF.Measure(thorPort, H2, -10, rfFreqHP);
            
            THORRF.Source(thorPort, highPowerLevel, rfFreqHP, 50 ms);
            TIME.Wait(3 ms);
            THORRF.Measure(thorPort, PIN, highPowerLevel + 5 dB, rfFreqHP);

            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->ReadPower(thorPort, rfFreqHP, highPowerLevel-40.0); //account for 40 dB atten on thor adapter

            TIME.Wait(50 ms);
        }
        
    
    return result;
}



TMResultM ThorDCVAuto::ScalarMeasureVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    FloatM measPower;
    FloatS h2Meas, h3Meas;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
        
    if (thorPortType == HPRF) {   // HPRF
        ThorPortS trxPort;
        if (thorPortIndex == 0)
            trxPort = TRX1;
        else if (thorPortIndex == 1)
            trxPort = TRX2;
        else if (thorPortIndex == 2)
            trxPort = TRX3;
        else if (thorPortIndex == 3)
            trxPort = TRX4;
            
        //SITE site = THORRF.getEnclosureSite();
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectLowPowerPathToMeter(thorPort);
        
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            // Check frequency is 900MHz
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (rfFreqUnsigned == 900000000) {
                // H2
                RF.SelectSetup("Source_Meas_A");
                THORRF.HighPowerPath = THORRF.ECBIT_2;
                THORRF.SetThorPortPath(thorPort);
                (THORRF.MeasurementPath).Erase();
                THORRF.UpdateThorPath();
                TIME.Wait(10 ms);
                //THORRF.Source(trxPort, powerLevel, 2*rfFreq);
                //TIME.Wait(3 ms);
                //h2Meas = THORRF.Measure(thorPort, H2, powerLevel + 3 dB, rfFreq) - THORAUTOCONNECTIONS->GetPathLoss(trxPort, thorPort, 2*rfFreq);
                RF.SetSource(THORRF.Meas_A, -15.0, 2*rfFreq);
                TIME.Wait(10 ms);
                RF.Prepare();
                h2Meas = SYS.TesterSimulated() ? 0.0 : THORAUTOCONNECTIONS->ReadPower(thorPort, (double)(rfFreq*2), -15.0, true);
                h2Meas += THORRF.getHarm2CalFactor(SITE_1, rfFreqUnsigned, thorPortIndex);
                RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);

                if (SYS.TesterSimulated()) {
                    h2Meas = 0 dBm;
                }
                //THORRF.Source(trxPort, -100 dBm, 2*rfFreq);
                // Datalog


                verifyLowLimit[0][freqIndex] = -16;
                verifyHighLimit[0][freqIndex] = -14;

                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H2, freqIndex), THORRF.Meas_A, h2Meas, verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dBm", "HPRF" + (thorPortIndex+1) + " H2 Path " + rfFreqUnsignedString, "FAIL"));
            


            
                // H3
                THORRF.MeasurementPath = THORRF.ECBIT_22;
                THORRF.UpdateThorPath();
                TIME.Wait(10 ms);
                //THORRF.Source(trxPort, powerLevel, 3*rfFreq);
                //TIME.Wait(3 ms);
                RF.SetSource(THORRF.Meas_A, -15.0, 3*rfFreq);
                TIME.Wait(10 ms);
                RF.Prepare();
                h3Meas = SYS.TesterSimulated() ? 0.0 : THORAUTOCONNECTIONS->ReadPower(thorPort, (double)(rfFreq*3), -15.0, true);
                h3Meas += THORRF.getHarm3CalFactor(SITE_1, rfFreqUnsigned, thorPortIndex);
                RF.SetSource(THORRF.Meas_A, -100 dBm, rfFreq);
                //h3Meas = THORRF.Measure(thorPort, H3, powerLevel + 3 dB, rfFreq) - THORAUTOCONNECTIONS->GetPathLoss(trxPort, thorPort, 3*rfFreq);
                if (SYS.TesterSimulated()) {
                    h3Meas = 0 dBm;
                }
                //THORRF.Source(trxPort, -100 dBm, 3*rfFreq);
                // Datalog
verifyLowLimit[0][freqIndex] = -16;
verifyHighLimit[0][freqIndex] = -14;


                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H3, freqIndex), THORRF.Meas_A, h3Meas, verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dBm", "HPRF" + (thorPortIndex+1) + " H3 Path " + rfFreqUnsignedString, "FAIL"));

            }









        }
    } else if (thorPortType == RX) {

        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(HPRF1, thorPort);
        // Source and Measure
verifyLowLimit.Resize(6,(rxScalarCalList[thorPortIndex]).size());
verifyHighLimit.Resize(6,(rxScalarCalList[thorPortIndex]).size());
verifyData.Resize(6,(rxScalarCalList[thorPortIndex]).size());

        for (UnsignedS freqIndex = 0; freqIndex < (rxScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            rfFreqUnsigned = rxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            THORRF.Source(HPRF1, powerLevel, rfFreq);
            TIME.Wait(10 ms);
            
            if (SYS.TesterSimulated()) {
                measPower = 0 dBm;
            }else
                measPower = THORRF.Measure(thorPort, SCALAR, powerLevel + 10 dB, rfFreq, 1 KHz, 10) - THORAUTOCONNECTIONS->GetPathLoss(HPRF1, thorPort, rfFreq);
                
            THORRF.Source(HPRF1, -100 dBm, rfFreq);
                
            // Datalog
verifyLowLimit[0][freqIndex] = -1;
verifyHighLimit[0][freqIndex] = +1;
verifyData[0][freqIndex] = measPower[SITE_1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_RX, freqIndex), THORRF.Meas_A, measPower, verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dBm", "RX" + (thorPortIndex+1) + " Path " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::ShortVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    StringS userMessage;
    BoolS userResponse;
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    if (thorPortType == HPRF) {   // HPRF
        UnsignedS numFreq = (hprfOnePortCalList[thorPortIndex]).size();      
        FloatM2D shortMeas(numFreq, 2);
            
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_SHORT);
            
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            FloatS1D shortStd(2);
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_SHORT, rfFreq, shortStd);
            shortMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D shortReflCoef(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            shortReflCoef = shortReflCoefList[rfFreqUnsigned];
            shortReflCoef = CONV.CartesianToPolar(shortReflCoef);
            shortReflCoef[0] = CONV.MagRatioTodB(shortReflCoef[0]);
            if (SYS.TesterSimulated()) {
                shortMeas.SetValue(freqIndex, shortReflCoef);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_SHORT, freqIndex), THORRF.Src_LP, shortMeas[freqIndex][0], shortReflCoef[0]-1 dB, shortReflCoef[0]+1 dB, "dB", "HPRF" + (thorPortIndex+1) + " Short Magnitude " + rfFreqUnsignedString, "FAIL"));
            // Take care of 180/-180 degree boundary case
            if (shortReflCoef[1]-10 < -180) {
                if (shortMeas[freqIndex][1] > 0) {
                    shortMeas.SetValue(freqIndex, 1, shortMeas[freqIndex][1] - 360);
                }
            } else if (shortReflCoef[1]+10 > 180) {
                if (shortMeas[freqIndex][1] < 0) {
                    shortMeas.SetValue(freqIndex, 1, shortMeas[freqIndex][1] + 360);
                }
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_PHASE_SHORT, freqIndex), THORRF.Src_LP, shortMeas[freqIndex][1], shortReflCoef[1]-10, shortReflCoef[1]+10, "degree", "HPRF" + (thorPortIndex+1) + " Short Phase " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPortType == TRX) {   // TRX
        UnsignedS numFreq = (trxOnePortCalList[thorPortIndex]).size();
        FloatM2D shortMeas(numFreq, 2), openMeas(numFreq, 2),loadMeas(numFreq, 2);

        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Short standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = ThorDCVAuto::PromptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            shortMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D shortReflCoef(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            shortReflCoef = shortReflCoefList[rfFreqUnsigned];
            shortReflCoef = CONV.CartesianToPolar(shortReflCoef);
            shortReflCoef[0] = CONV.MagRatioTodB(shortReflCoef[0]);
            if (SYS.TesterSimulated()) {
                shortMeas.SetValue(freqIndex, shortReflCoef);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_MAG_SHORT, freqIndex), THORRF.Meas_B, shortMeas[freqIndex][0], shortReflCoef[0]-1 dB, shortReflCoef[0]+1 dB, "dB", "TRX" + (thorPortIndex+1) + " Short Magnitude " + rfFreqUnsignedString, "FAIL"));
            // Take care of 180/-180 degree boundary case
            if (shortReflCoef[1]-10 < -180) {
                if (shortMeas[freqIndex][1] > 0) {
                    shortMeas.SetValue(freqIndex, 1, shortMeas[freqIndex][1] - 360);
                }
            } else if (shortReflCoef[1]+10 > 180) {
                if (shortMeas[freqIndex][1] < 0) {
                    shortMeas.SetValue(freqIndex, 1, shortMeas[freqIndex][1] + 360);
                }
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_PHASE_SHORT, freqIndex), THORRF.Meas_B, shortMeas[freqIndex][1], shortReflCoef[1]-10, shortReflCoef[1]+10, "degree", "TRX" + (thorPortIndex+1) + " Short Phase " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::OpenVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    StringS userMessage;
    BoolS userResponse;
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    if (thorPortType == HPRF) {   // HPRF
        UnsignedS numFreq = (hprfOnePortCalList[thorPortIndex]).size();      
        FloatM2D openMeas(numFreq, 2);

        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Open standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = ThorDCVAuto::PromptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            openMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D openReflCoef(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            openReflCoef = openReflCoefList[rfFreqUnsigned];
            openReflCoef = CONV.CartesianToPolar(openReflCoef);
            openReflCoef[0] = CONV.MagRatioTodB(openReflCoef[0]);
            if (SYS.TesterSimulated()) {
                openMeas.SetValue(freqIndex, openReflCoef);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_OPEN, freqIndex), THORRF.Src_LP, openMeas[freqIndex][0], openReflCoef[0]-1 dB, openReflCoef[0]+1 dB, "dB", "HPRF" + (thorPortIndex+1) + " Open Magnitude " + rfFreqUnsignedString, "FAIL"));
            // Take care of 180/-180 degree boundary case
            if (openReflCoef[1]-10 < -180) {
                if (openMeas[freqIndex][1] > 0) {
                    openMeas.SetValue(freqIndex, 1, openMeas[freqIndex][1] - 360);
                }
            } else if (openReflCoef[1]+10 > 180) {
                if (openMeas[freqIndex][1] < 0) {
                    openMeas.SetValue(freqIndex, 1, openMeas[freqIndex][1] + 360);
                }
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_PHASE_OPEN, freqIndex), THORRF.Src_LP, openMeas[freqIndex][1], openReflCoef[1]-10, openReflCoef[1]+10, "degree", "HPRF" + (thorPortIndex+1) + " Open Phase " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPortType == TRX) {   // TRX
        UnsignedS numFreq = (trxOnePortCalList[thorPortIndex]).size();
        FloatM2D openMeas(numFreq, 2);
            
        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Open standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = ThorDCVAuto::PromptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            openMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D openReflCoef(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            openReflCoef = openReflCoefList[rfFreqUnsigned];
            openReflCoef = CONV.CartesianToPolar(openReflCoef);
            openReflCoef[0] = CONV.MagRatioTodB(openReflCoef[0]);
            if (SYS.TesterSimulated()) {
                openMeas.SetValue(freqIndex, openReflCoef);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_MAG_OPEN, freqIndex), THORRF.Meas_B, openMeas[freqIndex][0], openReflCoef[0]-1 dB, openReflCoef[0]+1 dB, "dB", "TRX" + (thorPortIndex+1) + " Open Magnitude " + rfFreqUnsignedString, "FAIL"));
            // Take care of 180/-180 degree boundary case
            if (openReflCoef[1]-10 < -180) {
                if (openMeas[freqIndex][1] > 0) {
                    openMeas.SetValue(freqIndex, 1, openMeas[freqIndex][1] - 360);
                }
            } else if (openReflCoef[1]+10 > 180) {
                if (openMeas[freqIndex][1] < 0) {
                    openMeas.SetValue(freqIndex, 1, openMeas[freqIndex][1] + 360);
                }
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_PHASE_OPEN, freqIndex), THORRF.Meas_B, openMeas[freqIndex][1], openReflCoef[1]-10, openReflCoef[1]+10, "degree", "TRX" + (thorPortIndex+1) + " Open Phase " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::LoadVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    if (thorPortType == HPRF) {   // HPRF
        UnsignedS numFreq = (hprfOnePortCalList[thorPortIndex]).size();      
        FloatM1D loadMeas(numFreq);
        FloatM1D Zstd(numFreq);
        FloatM1D Zact(numFreq);

        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_75OHM);
        // Source through frequencies
       //system("xmessage -buttons OK Press okay when ready\n");
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            FloatS1D loadStd(2);
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_75OHM, rfFreq, loadStd);
            
            FloatM1D loadMeasureValue = THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_POLAR, 1 KHz, 10);
            //std::cout << "Freq " << rfFreq << " Measured (log_polar form)" << loadMeasureValue << " and Standard 75ohm (cartesian)" << loadStd << std::endl;
            FloatM1D polarStd = CONV.CartesianToPolar(loadStd);
            
            FloatM ZactS11 = (1+loadMeasureValue[0])/(1-loadMeasureValue[0])*50.0;
            FloatM ZstdS11 = (1+polarStd[0])/(1-polarStd[0])*50.0;
            FloatM magS11Error = CONV.PowerRatioTodB(ZactS11/ZstdS11); 
            
            loadMeas.SetValue(freqIndex, magS11Error);
        }

        
        // Datalog
verifyData.Resize(6,numFreq);
verifyLowLimit.Resize(6,numFreq);
verifyHighLimit.Resize(6,numFreq);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                loadMeas.SetValue(freqIndex, -30 dB);
            }

verifyLowLimit[0][freqIndex] = -1;
verifyHighLimit[0][freqIndex] = +1;
verifyData[0][freqIndex] = loadMeas[SITE_1][freqIndex];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_LOAD, freqIndex), THORRF.Src_LP, loadMeas[freqIndex], verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dB", "HPRF" + (thorPortIndex+1) + " Load Magnitude " + rfFreqUnsignedString, "FAIL"));

        }


    } else if (thorPortType == TRX) {   // TRX
        UnsignedS numFreq = (trxOnePortCalList[thorPortIndex]).size();
        FloatM1D loadMeas(numFreq);
        FloatM1D Zstd(numFreq);
        FloatM1D Zact(numFreq);
    //std::cout << "Thor Port " << thorPort << std::endl;
        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort, RF_AUTOCAL_75OHM);
//system("xmessage -buttons OK Press okay when ready\n");
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            FloatS1D loadStd(2);
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetStandardCoef(thorPort, RF_AUTOCAL_75OHM, rfFreq, loadStd);

            
            FloatM1D loadMeasureValue = THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_POLAR, 1 KHz, 10);
            FloatM1D polarStd = CONV.CartesianToPolar(loadStd);
            
            FloatM ZactS11 = (1+loadMeasureValue[0])/(1-loadMeasureValue[0])*50.0;
            FloatM ZstdS11 = (1+polarStd[0])/(1-polarStd[0])*50.0;
            FloatM magS11Error = CONV.PowerRatioTodB(ZactS11/ZstdS11);

            loadMeas.SetValue(freqIndex, magS11Error);
        }
        
        // Datalog
        verifyData.Resize(6,numFreq);
verifyLowLimit.Resize(6,numFreq);
verifyHighLimit.Resize(6,numFreq);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                loadMeas.SetValue(freqIndex, -30 dB);
            }
verifyLowLimit[0][freqIndex] = -1;
verifyHighLimit[0][freqIndex] = +1;
verifyData[0][freqIndex] = loadMeas[SITE_1][freqIndex];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_MAG_LOAD, freqIndex), THORRF.Meas_B, loadMeas[freqIndex], verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dB", "TRX" + (thorPortIndex+1) + " Load Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::IsolationVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
{
    ThorPortTypeS const thorPort1Type(THORRF.GetPortType(thorPort1));
    UnsignedS const thorPort1Index(THORRF.GetPortIndex(thorPort1));
    ThorPortTypeS const thorPort2Type(THORRF.GetPortType(thorPort2));
    UnsignedS const thorPort2Index(THORRF.GetPortIndex(thorPort2));

    TMResultM result(TM_NOTEST);
    StringS userMessage;
    BoolS userResponse;
    FloatS powerLevel = 0 dBm, resBW = 1 KHz, rfFreq;
    unsigned numFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    // Perform Two Ports Measurements
    if (thorPort1Type == HPRF && thorPort2Type == TRX) {     // HPRF-TRX
        numFreq = (hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D isolationMeas(numFreq, 8);

        if (!SYS.TesterSimulated())
        {
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort1, RF_AUTOCAL_50OHM);
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort2, RF_AUTOCAL_50OHM);
        }
        TIME.Wait(10 ms);
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            isolationMeas.SetValue(freqIndex, THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                isolationMeas.SetValue(freqIndex, 0, -30 dB);
                isolationMeas.SetValue(freqIndex, 2, -40 dB);
                isolationMeas.SetValue(freqIndex, 4, -40 dB);
                isolationMeas.SetValue(freqIndex, 6, -30 dB);
            }
            /*
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S11, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
                */



verifyLowLimit[0][freqIndex] = -30;//For plotting no lower limit
verifyHighLimit[0][freqIndex] = -30;
verifyData[0][freqIndex] = isolationMeas[SITE_1][freqIndex][2];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S21, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][2], UTL_VOID, verifyHighLimit[0][freqIndex], "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S21 Magnitude " + rfFreqUnsignedString, "FAIL"));







verifyLowLimit[1][freqIndex] = -30;//For plotting no lower limit
verifyHighLimit[1][freqIndex] = -30;
verifyData[1][freqIndex] = isolationMeas[SITE_1][freqIndex][4];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S12, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][4], UTL_VOID, verifyHighLimit[1][freqIndex], "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S12 Magnitude " + rfFreqUnsignedString, "FAIL"));
                /*
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S22, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
                */
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {     // TRX-HPRF
        numFreq = (trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D isolationMeas(numFreq, 8);

        if (!SYS.TesterSimulated())
        {
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort1, RF_AUTOCAL_50OHM);
            THORAUTOCONNECTIONS->ConnectPortToStandard(thorPort2, RF_AUTOCAL_50OHM);
        }
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            isolationMeas.SetValue(freqIndex, THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                isolationMeas.SetValue(freqIndex, 0, -30 dB);
                isolationMeas.SetValue(freqIndex, 2, -40 dB);
                isolationMeas.SetValue(freqIndex, 4, -40 dB);
                isolationMeas.SetValue(freqIndex, 6, -30 dB);
            }
            /*
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S11, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
                */

verifyLowLimit[0][freqIndex] = -30;  //For plotting no lower limit
verifyHighLimit[0][freqIndex] = -30;
verifyData[0][freqIndex] = isolationMeas[SITE_1][freqIndex][2];

            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S21, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][2], UTL_VOID, verifyHighLimit[0][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S21 Magnitude " + rfFreqUnsignedString, "FAIL"));

verifyLowLimit[1][freqIndex] = -30;  //For plotting no lower limit
verifyHighLimit[1][freqIndex] = -30;
verifyData[1][freqIndex] = isolationMeas[SITE_1][freqIndex][4];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S12, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][4], UTL_VOID, verifyHighLimit[1][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S12 Magnitude " + rfFreqUnsignedString, "FAIL"));
                /*
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S22, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
                */
        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::ThroughVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
{
    ThorPortTypeS const thorPort1Type(THORRF.GetPortType(thorPort1));
    UnsignedS const thorPort1Index(THORRF.GetPortIndex(thorPort1));
    ThorPortTypeS const thorPort2Type(THORRF.GetPortType(thorPort2));
    UnsignedS const thorPort2Index(THORRF.GetPortIndex(thorPort2));

    TMResultM result(TM_NOTEST);
    StringS userMessage;
    BoolS userResponse;
    FloatS powerLevel = 0 dBm, resBW = 1 KHz, rfFreq;
    unsigned numFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    // Perform Two Ports Measurements
    if (thorPort1Type == HPRF && thorPort2Type == TRX) {     // HPRF-TRX
        numFreq = (hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D throughMeas(numFreq, 8);

        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(thorPort1, thorPort2, RF_AUTOCAL_THRU_10DB);
        // Measure Two Ports Vector
        //system("xmessage -buttons OK Press okay when ready\n");
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            //FloatM1D measuredVal = THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10);
            FloatM1D measuredVal = THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_POLAR, 1 KHz, 10);
                        //std::cout << "Through at Freq " << rfFreq << " S11: " << result[0] << "," << result[1] << std::endl;
            //std::cout << " S21: " << result[2] << "," << result[3] << std::endl;
            //std::cout << " S12: " << result[4] << "," << result[5] << std::endl;
            //std::cout << " S22: " << result[6] << "," << result[7] << std::endl;
            throughMeas.SetValue(freqIndex,measuredVal);
        }
        
        // Datalog
verifyData.Resize(6,numFreq);
verifyLowLimit.Resize(6,numFreq);
verifyHighLimit.Resize(6,numFreq);
        FloatS1D throughSParam(8), throughS11(2), throughS21(2), throughS12(2), throughS22(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            rfFreq = 1.0*rfFreqUnsigned;
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            // Through
            if (!SYS.TesterSimulated())
                    THORAUTOCONNECTIONS->GetThruCoef(thorPort1, thorPort2, rfFreq, throughSParam, RF_AUTOCAL_THRU_10DB);

            TIME.Wait(10 ms);

            throughS11 = CONV.CartesianToPolar(throughSParam.Slice(0, 1));
            //throughS11[0] = CONV.MagRatioTodB(throughS11[0]);
            throughS21 = CONV.CartesianToPolar(throughSParam.Slice(2, 3));
            throughS21[0] = CONV.MagRatioTodB(throughS21[0]);
            throughS12 = CONV.CartesianToPolar(throughSParam.Slice(4, 5));
            throughS12[0] = CONV.MagRatioTodB(throughS12[0]);
            throughS22 = CONV.CartesianToPolar(throughSParam.Slice(6, 7));
            //throughS22[0] = CONV.MagRatioTodB(throughS22[0]);
            if (SYS.TesterSimulated()) {
                throughMeas.SetValue(freqIndex, 0, std::pow(10,((-30 dB)/20)));
                throughMeas.SetValue(freqIndex, 2, std::pow(10,((throughS21[0])/20)));
                throughMeas.SetValue(freqIndex, 3, std::pow(10,((throughS21[1])/20)));
                throughMeas.SetValue(freqIndex, 4, std::pow(10,((throughS12[0])/20)));
                throughMeas.SetValue(freqIndex, 5, std::pow(10,((throughS12[1])/20)));
                throughMeas.SetValue(freqIndex, 6, std::pow(10,((-30 dB)/20)));
            }


FloatM ZactS11 = (1+throughMeas[freqIndex][0])/(1-throughMeas[freqIndex][0])*50.0;
FloatM ZstdS11 = (1+throughS11[0])/(1-throughS11[0])*50.0;
FloatM magS11Error = CONV.PowerRatioTodB(ZactS11/ZstdS11); 

FloatM ZactS22 = (1+throughMeas[freqIndex][6])/(1-throughMeas[freqIndex][6])*50.0;
FloatM ZstdS22 = (1+throughS22[0])/(1-throughS22[0])*50.0;
FloatM magS22Error = CONV.PowerRatioTodB(ZactS22/ZstdS22); 






verifyLowLimit[0][freqIndex] = -1;  
verifyHighLimit[0][freqIndex] = 1;

verifyData[0][freqIndex] = magS11Error[SITE_1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S11, freqIndex), THORRF.Src_LP + THORRF.Meas_B, magS11Error, verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S11 Magnitude " + rfFreqUnsignedString, "FAIL"));






verifyLowLimit[1][freqIndex] = -1.5;  
verifyHighLimit[1][freqIndex] = 1.5;
//verifyLowLimit[1][freqIndex] = throughS21[0]-verifyLowLimit[1][freqIndex];  
//verifyHighLimit[1][freqIndex] = throughS21[0]+verifyHighLimit[1][freqIndex];  
verifyData[1][freqIndex] =  CONV.MagRatioTodB(throughMeas[SITE_1][freqIndex][2]) - throughS21[0] ;
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S21, freqIndex), THORRF.Src_LP + THORRF.Meas_B, CONV.MagRatioTodB(throughMeas[freqIndex][2]) - throughS21[0], verifyLowLimit[1][freqIndex], verifyHighLimit[1][freqIndex], "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S21 Magnitude " + rfFreqUnsignedString, "FAIL"));
 


            // Take care of 180/-180 degree boundary case
            if (throughS21[1]-10 < -180) {
                if (throughMeas[freqIndex][3] > 0) {
                    throughMeas.SetValue(freqIndex, 3, throughMeas[freqIndex][3] - 360);
                }
            } else if (throughS21[1]+10 > 180) {
                if (throughMeas[freqIndex][3] < 0) {
                    throughMeas.SetValue(freqIndex, 3, throughMeas[freqIndex][3] + 360);
                }
            }

verifyLowLimit[2][freqIndex] = -10;  
verifyHighLimit[2][freqIndex] = 10;
//verifyLowLimit[2][freqIndex] = throughS21[1]-verifyLowLimit[2][freqIndex];  
//verifyHighLimit[2][freqIndex] = throughS21[1]+verifyHighLimit[2][freqIndex];  
verifyData[2][freqIndex] = throughMeas[SITE_1][freqIndex][3]- throughS21[1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_PHASE_S21, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][3] - throughS21[1], verifyLowLimit[2][freqIndex], verifyHighLimit[2][freqIndex], "degree", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S21 Phase " + rfFreqUnsignedString, "FAIL"));


verifyLowLimit[3][freqIndex] = -1.5;  
verifyHighLimit[3][freqIndex] = 1.5;
//verifyLowLimit[3][freqIndex] = throughS12[0]-verifyLowLimit[3][freqIndex];  
//verifyHighLimit[3][freqIndex] = throughS12[0]+verifyHighLimit[3][freqIndex];  
verifyData[3][freqIndex] =  CONV.MagRatioTodB(throughMeas[SITE_1][freqIndex][4]) - throughS12[0];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S12, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, CONV.MagRatioTodB(throughMeas[freqIndex][4]) - throughS12[0], verifyLowLimit[3][freqIndex], verifyHighLimit[3][freqIndex] , "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S12 Magnitude " + rfFreqUnsignedString, "FAIL"));




            // Take care of 180/-180 degree boundary case
            if (throughS12[1]-10 < -180) {
                if (throughMeas[freqIndex][5] > 0) {
                    throughMeas.SetValue(freqIndex, 5, throughMeas[freqIndex][5] - 360);
                }
            } else if (throughS12[1]+10 > 180) {
                if (throughMeas[freqIndex][5] < 0) {
                    throughMeas.SetValue(freqIndex, 5, throughMeas[freqIndex][5] + 360);
                }
            }



verifyLowLimit[4][freqIndex] = -10;  
verifyHighLimit[4][freqIndex] = 10;
//verifyLowLimit[4][freqIndex] = throughS12[1]-verifyLowLimit[4][freqIndex];  
//verifyHighLimit[4][freqIndex]= throughS12[1]+verifyHighLimit[4][freqIndex];  
verifyData[4][freqIndex] = throughMeas[SITE_1][freqIndex][5] - throughS12[1];


            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_PHASE_S12, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][5] - throughS12[1], verifyLowLimit[4][freqIndex], verifyHighLimit[4][freqIndex], "degree", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S12 Phase " + rfFreqUnsignedString, "FAIL"));


verifyLowLimit[5][freqIndex] = -1;  
verifyHighLimit[5][freqIndex] = 1;
verifyData[5][freqIndex] = magS22Error[SITE_1];



            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S22, freqIndex),  THORRF.Src_LP + THORRF.Meas_B, magS22Error, verifyLowLimit[5][freqIndex], verifyHighLimit[5][freqIndex], "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {     // TRX-HPRF
        numFreq = (trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D throughMeas(numFreq, 8);

        if (!SYS.TesterSimulated())
            THORAUTOCONNECTIONS->ConnectPorts(thorPort1, thorPort2, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(10 ms);
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            throughMeas.SetValue(freqIndex, THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D throughSParam(8), throughS11(2), throughS21(2), throughS12(2), throughS22(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            // Through
            if (!SYS.TesterSimulated())
                THORAUTOCONNECTIONS->GetThruCoef(thorPort1, thorPort2, rfFreq, throughSParam, RF_AUTOCAL_THRU_10DB);
            throughS11 = CONV.CartesianToPolar(throughSParam.Slice(0, 1));
            //throughS11[0] = CONV.MagRatioTodB(throughS11[0]);
            throughS21 = CONV.CartesianToPolar(throughSParam.Slice(2, 3));
            throughS21[0] = CONV.MagRatioTodB(throughS21[0]);
            throughS12 = CONV.CartesianToPolar(throughSParam.Slice(4, 5));
            throughS12[0] = CONV.MagRatioTodB(throughS12[0]);
            throughS22 = CONV.CartesianToPolar(throughSParam.Slice(6, 7));
            //throughS22[0] = CONV.MagRatioTodB(throughS22[0]);
            if (SYS.TesterSimulated()) {
                throughMeas.SetValue(freqIndex, 0, -30 dB);
                throughMeas.SetValue(freqIndex, 2, throughS21[0]);
                throughMeas.SetValue(freqIndex, 3, throughS21[1]);
                throughMeas.SetValue(freqIndex, 4, throughS12[0]);
                throughMeas.SetValue(freqIndex, 5, throughS12[1]);
                throughMeas.SetValue(freqIndex, 6, -30 dB);
            }




            FloatM ZactS11 = (1+throughMeas[freqIndex][0])/(1-throughMeas[freqIndex][0])*50.0;
            FloatM ZstdS11 = (1+throughS11[0])/(1-throughS11[0])*50.0;
            FloatM magS11Error = CONV.PowerRatioTodB(ZactS11/ZstdS11); 
            
            FloatM ZactS22 = (1+throughMeas[freqIndex][6])/(1-throughMeas[freqIndex][6])*50.0;
            FloatM ZstdS22 = (1+throughS22[0])/(1-throughS22[0])*50.0;
            FloatM magS22Error = CONV.PowerRatioTodB(ZactS22/ZstdS22);
            


verifyLowLimit[0][freqIndex] = -1;  
verifyHighLimit[0][freqIndex] = 1;

verifyData[0][freqIndex] = magS11Error[SITE_1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S11, freqIndex),  THORRF.Meas_B + THORRF.Src_LP, magS11Error, verifyLowLimit[0][freqIndex], verifyHighLimit[0][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S11 Magnitude " + rfFreqUnsignedString, "FAIL"));




verifyLowLimit[1][freqIndex] = 1.5;  
verifyHighLimit[1][freqIndex] = 1.5;
verifyLowLimit[1][freqIndex] = throughS21[0]-verifyLowLimit[1][freqIndex];  
verifyHighLimit[1][freqIndex] = throughS21[0]+verifyHighLimit[1][freqIndex];  
verifyData[1][freqIndex] =  CONV.MagRatioTodB(throughMeas[SITE_1][freqIndex][2]);
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S21, freqIndex),  THORRF.Meas_B + THORRF.Src_LP, CONV.MagRatioTodB(throughMeas[freqIndex][2]), verifyLowLimit[1][freqIndex], verifyHighLimit[1][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S21 Magnitude " + rfFreqUnsignedString, "FAIL"));


            // Take care of 180/-180 degree boundary case
            if (throughS21[1]-10 < -180) {
                if (throughMeas[freqIndex][3] > 0) {
                    throughMeas.SetValue(freqIndex, 3, throughMeas[freqIndex][3] - 360);
                }
            } else if (throughS21[1]+10 > 180) {
                if (throughMeas[freqIndex][3] < 0) {
                    throughMeas.SetValue(freqIndex, 3, throughMeas[freqIndex][3] + 360);
                }
            }


verifyLowLimit[2][freqIndex] = -10;  
verifyHighLimit[2][freqIndex] = 10;
//verifyLowLimit[2][freqIndex] = throughS21[1]-verifyLowLimit[2][freqIndex];  
//verifyHighLimit[2][freqIndex] = throughS21[1]+verifyHighLimit[2][freqIndex];  


verifyData[2][freqIndex] = throughMeas[SITE_1][freqIndex][3] - throughS21[1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_PHASE_S21, freqIndex),  THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][3] - throughS21[1], verifyLowLimit[2][freqIndex], verifyHighLimit[2][freqIndex] , "degree", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S21 Phase " + rfFreqUnsignedString, "FAIL"));





verifyLowLimit[3][freqIndex] = 1.5; 
verifyHighLimit[3][freqIndex] = 1.5;
verifyLowLimit[3][freqIndex] = throughS12[0]-verifyLowLimit[3][freqIndex];  
verifyHighLimit[3][freqIndex]= throughS12[0]+verifyHighLimit[3][freqIndex];  
verifyData[3][freqIndex] = CONV.MagRatioTodB(throughMeas[SITE_1][freqIndex][4]);
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S12, freqIndex),  THORRF.Meas_B + THORRF.Src_LP,  CONV.MagRatioTodB(throughMeas[freqIndex][4]), verifyLowLimit[3][freqIndex], verifyHighLimit[3][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S12 Magnitude " + rfFreqUnsignedString, "FAIL"));



            // Take care of 180/-180 degree boundary case
            if (throughS12[1]-10 < -180) {
                if (throughMeas[freqIndex][5] > 0) {
                    throughMeas.SetValue(freqIndex, 5, throughMeas[freqIndex][5] - 360);
                }
            } else if (throughS12[1]+10 > 180) {
                if (throughMeas[freqIndex][5] < 0) {
                    throughMeas.SetValue(freqIndex, 5, throughMeas[freqIndex][5] + 360);
                }
            }


verifyLowLimit[4][freqIndex] = -10; 
verifyHighLimit[4][freqIndex] = 10;
//verifyLowLimit[4][freqIndex] = throughS12[1]-verifyLowLimit[4][freqIndex];  
//verifyHighLimit[4][freqIndex] = throughS12[1]+verifyHighLimit[4][freqIndex];  
verifyData[4][freqIndex] = throughMeas[SITE_1][freqIndex][5] - throughS12[1];
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_PHASE_S12, freqIndex),  THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][5] - throughS12[1], verifyLowLimit[4][freqIndex], verifyHighLimit[4][freqIndex], "degree", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S12 Phase " + rfFreqUnsignedString, "FAIL"));




verifyLowLimit[5][freqIndex] = -1; 
verifyHighLimit[5][freqIndex] = 1;
verifyData[5][freqIndex] = magS22Error[SITE_1];

            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S22, freqIndex),  THORRF.Meas_B + THORRF.Src_LP, magS22Error, verifyLowLimit[5][freqIndex], verifyHighLimit[5][freqIndex], "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S22 Magnitude " + rfFreqUnsignedString, "FAIL"));



        }
    }
    
    return result;
}

TMResultM ThorDCVAuto::Checker(const SITE& site)
{
    TMResultM result(TM_NOTEST);
    StringS userInput;

    // Check ThorRF Enclosure Presence
    if ((THORRF.thorPresentSites & site).GetNumSites() == 0) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " is not detected! Checker aborted!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, site, UTL_VOID); 
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[site]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized! Checker aborted!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[site], site, UTL_VOID);
        return result;
    }
  
    // Set Active Sites
    THORRF.EnableSites(site);
    RunTime.SetActiveSites(site);
    
    // Start Communication with RF Autocal and Thor Adapter
    if (!OpenCommunication(site)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Loadboard communication failed! Checker aborted!", UTL_VOID, site, UTL_VOID); 
        return result;
    }
   
    // Datalog Header
    PrintDatalogHeader();
    
    if (!SYS.TesterSimulated())
    {
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF1);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF2);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF3);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF4);
    }
    
    // Run Checker
    // HPRF to TRX Check
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
        ThorPortS trxPort = GetThorPort(TRX, portIndex);
        result = ThorDlog::AccumulateResults(result, HPRF_TRXCheck(hprfPort, trxPort));
    }
    // HPRF to RX Check
    ThorPortS hprfPort = GetThorPort(HPRF, 0);
    for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
        ThorPortS rxPort = GetThorPort(RX, portIndex);
        result = ThorDlog::AccumulateResults(result, HPRF_RXCheck(hprfPort, rxPort));
    }
    
    //to make sure at the end of test high power ports are set to attenuated path in adapter
    if (!SYS.TesterSimulated())
    {
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF1);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF2);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF3);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF4);
    }
    
    // Close Communication with RF Autocal and Thor Adapter
    if (!SYS.TesterSimulated())
        CloseCommunication(); 
    
    return result;
}

TMResultM ThorDCVAuto::Calibrate(const SITE &site)
{
    TMResultM result(TM_NOTEST);
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    // Plot
    plotEnabled = false;
    if( !DiagSupportLib::GetCharParameter ("PlotEnable",plotEnabled) ) 
    {
        std::cout<<"Internal Error: Characaterization Parameter plotEnabled not found." <<std::endl;
    }
    else
    {
        std::cout<<"Characaterization Parameter Plot Enabled found: "<<  plotEnabled <<std::endl;
    }



    plotStruct plotInfo;
    plotInfo.xLabel="Frequency";
    plotInfo.yLabel="dB";
    plotInfo.plotLables.Resize(3);// These get resized when used
    plotInfo.plotLables[0] ="Frequency";
    plotInfo.plotLables[1] ="Low Limit";
    plotInfo.plotLables[2] ="High Limit";

    plotStruct plotInfoE00(plotInfo);
    plotStruct plotInfoE11(plotInfo);
    plotStruct plotInfoE10(plotInfo);
    plotStruct plotInfoE03(plotInfo);
    plotStruct plotInfoE30(plotInfo);
    plotStruct plotInfoE22(plotInfo);
    plotStruct plotInfoE32(plotInfo);
    plotStruct plotInfoE23(plotInfo);


    
    // Check ThorRF Enclosure Presence
    if ((THORRF.thorPresentSites & site).GetNumSites() == 0) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " is not detected! Calibration aborted!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, site, UTL_VOID); 
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[site]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized! Calibration aborted!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[site], site, UTL_VOID);
        return result;
    }
 
    // Set Active Sites
    THORRF.EnableSites(site);
    RunTime.SetActiveSites(site);
    
    // Read Config File
    SetDefaultFreqList();
    BoolS readConfigSuccess = ReadConfigFile();
    if (!readConfigSuccess) {
        return result;
    }
    SortFreqList();

    //comment out for switch testing
    // Start Communication with RF Autocal and Thor Adapter
    if (!OpenCommunication(site)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Loadboard communication failed! Cal aborted!", UTL_VOID, site, UTL_VOID); 
        return result;
    }
    

    // Read Calibration File from RF32 Autocal and Thor Adapter
    // to be done.......change below!!!
    /*
    StringS S2PFilePath;
    if (SYS.TesterSimulated()) {
        S2PFilePath = "/opt/ltx_nic/calfiles/";
    } else {
        S2PFilePath = "/run/media/" + TestProg.GetUser() + "/KINGSTON/";
    }
    throughSParamList = ReadSParamFile(S2PFilePath + "THOR_THROUGH.s2p");
    shortReflCoefList = ReadSParamFile(S2PFilePath + "THOR_SHORT.s1p");
    openReflCoefList = ReadSParamFile(S2PFilePath + "THOR_OPEN.s1p");
    // Record Scalar Loss for Through Standard
    FloatS1D polarS21(2);
    for (SParamList::iterator it = throughSParamList.begin(); it != throughSParamList.end(); ++it) {
        polarS21 =  CONV.CartesianToPolar((it->second).Slice(2, 3));
        throughLossList[it->first] = -1.0 * CONV.MagRatioTodB(polarS21[0]);
    }*/
    
    // Datalog Header
    PrintDatalogHeader();
    //added for switch testing
    //for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        //ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                //ScalarMeasureCalibration(hprfPort);}
    
    // Run Calibration
    // Scalar Source Calibration
    // TRX
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS trxPort = GetThorPort(TRX, portIndex);
        if (trxScalarCalList[portIndex].size() > 0) { 
            ScalarSourceCalibration(trxPort);
            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < (trxScalarCalList[portIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = trxScalarCalList[portIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;

                FloatS lowLimit = (3/6e9)  * rfFreqUnsigned;
                FloatS highLimit = (4/6e9)  * rfFreqUnsigned + 4.5; 
                plotInfo.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfo.plotArray.Resize(4+2+1,(trxScalarCalList[portIndex]).size());
                plotInfo.plotArray[portIndex+3][freqIndex] = (THORRF.TRXCalfactor[portIndex][rfFreqUnsigned]).loss[SITE_1];;
                plotInfo.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfo.plotArray[1][freqIndex] = lowLimit;
                plotInfo.plotArray[2][freqIndex] = highLimit;
                plotInfo.plotLables[portIndex+3] =  "TRX" + (portIndex+1);



                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_TRX, freqIndex), THORRF.Meas_B, (THORRF.TRXCalfactor[portIndex][rfFreqUnsigned]).loss, lowLimit dB, highLimit dB, "dB", \
                    "TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));

            }
        }
    }

    plotInfo.name = StringS(getenv("LTX_TESTER"))+StringS("._SN_") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "TRxCalFactor");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfo);
    
    // HPRF
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
        if (hprfScalarCalList[portIndex].size() > 0) { 
            ScalarSourceCalibration(hprfPort);
            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[portIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;


                FloatS lowLimit = (1/6e9)  * rfFreqUnsigned;
                FloatS highLimit = (3.0/6e9)  * rfFreqUnsigned + 3;
                if (rfFreqUnsigned <= 100e6) 
                    lowLimit = lowLimit-0.5;

                plotInfo.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfo.plotArray.Resize(4+2+1,(hprfScalarCalList[portIndex]).size());
                plotInfo.plotArray[portIndex+3][freqIndex] = (THORRF.HPRFCalfactor[portIndex][rfFreqUnsigned]).loss[SITE_1];;
                plotInfo.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfo.plotArray[1][freqIndex] = lowLimit;
                plotInfo.plotArray[2][freqIndex] = highLimit;
                plotInfo.plotLables[portIndex+3] =  "HPRF" + (portIndex+1);



                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_LP, freqIndex),  THORRF.Src_LP, (THORRF.HPRFCalfactor[portIndex][rfFreqUnsigned]).loss, lowLimit dB, highLimit dB, "dB", \
                    "HPRF" + (portIndex+1) + " Low Power Path Freq " + rfFreqUnsignedString, "FAIL"));
                    
                if (rfFreqUnsigned == 900000000) { 
                    for (unsigned int thorSourceLevel = hpStartLevel; thorSourceLevel <= hpStopLevel;  thorSourceLevel += hpStepLevel) {
                        double loLimit = thorSourceLevel/1000.0 -6;
                        double hiLimit = thorSourceLevel/1000.0 + 14;
                        if ((THORRF.HPRFPACalfactor[portIndex][thorSourceLevel]).exist.AnyEqual(false)) {
                            (THORRF.HPRFPACalfactor[portIndex][thorSourceLevel]).loss = -9999.0; // set to arbit value so as Dlog fails
                        }
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_CAL_HPRF_HP_LEVEL, thorSourceLevel),  THORRF.Src_HP, (THORRF.HPRFPACalfactor[portIndex][thorSourceLevel]).loss, loLimit dB, hiLimit dB, "dB", \
                        "HPRF" + (portIndex+1) + " High Power Freq " + rfFreqUnsignedString + " High Power Level "  + CONV.FloatToString(thorSourceLevel/1000.0), "FAIL")); 
                    }
                    if ((THORRF.HPRFPINCalfactor[portIndex][rfFreqUnsigned]).exist.AnyEqual(false)) {
                        (THORRF.HPRFPINCalfactor[portIndex][rfFreqUnsigned]).loss = -9999.0; // set to arbit value so as Dlog fails
                    }
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_CAL_HPRF_HP_PIN_LEVEL, freqIndex), THORRF.Meas_A, (THORRF.HPRFPINCalfactor[portIndex][rfFreqUnsigned]).loss, 45 dB, 55 dB, "dB", \
                        "HPRF" + (portIndex+1) + " PIN Path Freq " + rfFreqUnsignedString, "FAIL")); 
                }

            }
        }
    }
    

    plotInfo.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "HPRFCalFactor");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfo);

    //Dlog the Pin variations. SPR194033
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        for (UnsignedS portIndex1 = portIndex+1; portIndex1 < 4; ++portIndex1) {
            FloatM pInDiff = (THORRF.HPRFPINCalfactor[portIndex][900000000]).loss - (THORRF.HPRFPINCalfactor[portIndex1][900000000]).loss; 
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_CAL_HPRF_HP_PIN_DIFFERENCE, 0) + 1000000, THORRF.Meas_A, pInDiff, -0.5 dB, 0.5 dB, "dB",  "HPRF" + (portIndex+1) + ". HPRF" + (portIndex1+1) + ". PIN Path Difference. Freq 900MHz", "FAIL")); 
        }
    }

    // Scalar Measure Calibration
    // HPRF
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
        if (hprfScalarCalList[portIndex].size() > 0) {
            if (find(hprfScalarCalList[portIndex].begin(), hprfScalarCalList[portIndex].end(), 900000000) != hprfScalarCalList[portIndex].end()) {
                ScalarMeasureCalibration(hprfPort);
                // Datalog
                for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[portIndex]).size(); ++freqIndex) { 
                    rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                    sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                    rfFreqUnsignedString = rfFreqUnsignedChar;                    
                    if (rfFreqUnsigned == 900000000) {
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H2, freqIndex), THORRF.Meas_A, (THORRF.HPRFH2Calfactor[portIndex][rfFreqUnsigned]).loss, 6 dB, 16 dB, "dB", \
                            "HPRF" + (portIndex+1) + " H2 Path Freq " + rfFreqUnsignedString, "FAIL")); 
                           
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H3, freqIndex), THORRF.Meas_A, (THORRF.HPRFH3Calfactor[portIndex][rfFreqUnsigned]).loss, 6 dB, 16 dB, "dB", \
                            "HPRF" + (portIndex+1) + " H3 Path Freq " + rfFreqUnsignedString, "FAIL")); 
                            
                    }
                }
            }
        }
    }
    
    // RX
    for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
        ThorPortS rxPort = GetThorPort(RX, portIndex);
        if (rxScalarCalList[portIndex].size() > 0) { 
            ScalarMeasureCalibration(rxPort);
            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < (rxScalarCalList[portIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = rxScalarCalList[portIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;


                FloatS lowLimit;
                FloatS highLimit;
                lowLimit = (3.0/6e9)  * rfFreqUnsigned + 30;
                highLimit = (10.0/6e9)  * rfFreqUnsigned + 36;
                plotInfo.plotLables.Resize(16+2+1);  //num ports + 2 limits + freq value
                plotInfo.plotArray.Resize(16+2+1,(rxScalarCalList[portIndex]).size());
                plotInfo.plotArray[portIndex+3][freqIndex] = (THORRF.RXCalfactor[portIndex][rfFreqUnsigned]).loss[SITE_1];;
                plotInfo.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfo.plotArray[1][freqIndex] = lowLimit;
                plotInfo.plotArray[2][freqIndex] = highLimit;
                plotInfo.plotLables[portIndex+3] =  "Rx" + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_RX, freqIndex), THORRF.Meas_A, (THORRF.RXCalfactor[portIndex][rfFreqUnsigned]).loss, lowLimit, highLimit, "dB", \
                    "RX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL")); 



            }
        }
    }
    

    plotInfo.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "RxCalFactor");   
    plotInfo.plotLimitString = "set yrange [30:45];"; 
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfo);
    plotInfo.plotLimitString = "";     
    
   
    
    // One Port Vector Calibration
    FloatM1D e00Polar, e11Polar, e10e01Polar;
    FloatM e00LogPolar, e11LogPolar, e10e01LogPolar;
    
    // HPRF
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
        if (hprfOnePortCalList[portIndex].size() > 0) { 
            OnePortVectorCalibration(hprfPort);
            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < (hprfOnePortCalList[portIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = hprfOnePortCalList[portIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;
                e00Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00);
                e11Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11);
                e10e01Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01);
                e00LogPolar = CONV.MagRatioTodB(e00Polar[0]);
                e11LogPolar = CONV.MagRatioTodB(e11Polar[0]);
                e10e01LogPolar = CONV.MagRatioTodB(e10e01Polar[0]);
                if (SYS.TesterSimulated()) {
                    e10e01Polar.SetValue(0, 0.9);
                }

                FloatS lowLimitE00 =  -100.0;
                FloatS highLimitE00 = 100.0;
                plotInfoE00.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE00.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE00.plotArray[portIndex+3][freqIndex] = e00LogPolar[SITE_1];
                plotInfoE00.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE00.plotArray[1][freqIndex] = lowLimitE00;
                plotInfoE00.plotArray[2][freqIndex] = highLimitE00;
                plotInfoE00.plotLables[portIndex+3] =  "E00 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E00, freqIndex), THORRF.Src_LP, e00LogPolar, lowLimitE00, highLimitE00, "", \
                    "e00 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));


                FloatS lowLimitE11 =  -100.0;
                FloatS highLimitE11 = 100.0;
                plotInfoE11.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE11.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE11.plotArray[portIndex+3][freqIndex] = e11LogPolar[SITE_1];
                plotInfoE11.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE11.plotArray[1][freqIndex] = lowLimitE11;
                plotInfoE11.plotArray[2][freqIndex] = highLimitE11;
                plotInfoE11.plotLables[portIndex+3] =  "E11 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E11, freqIndex), THORRF.Src_LP, e11LogPolar, lowLimitE11 , highLimitE11, "", \
                    "e11 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));


                FloatS lowLimitE10 =  -100.0;
                FloatS highLimitE10 = 100.0;
                plotInfoE10.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE10.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE10.plotArray[portIndex+3][freqIndex] = e10e01LogPolar[SITE_1];
                plotInfoE10.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE10.plotArray[1][freqIndex] = lowLimitE10;
                plotInfoE10.plotArray[2][freqIndex] = highLimitE10;
                plotInfoE10.plotLables[portIndex+3] =  "E10 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E10E01, freqIndex), THORRF.Src_LP, e10e01LogPolar, lowLimitE10, highLimitE10, "", \
                    "e10e01 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));

            }
        }
    }




    plotInfoE00.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_HPRF_E00");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE00);
    


    plotInfoE11.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_HPRF_E11");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE11);



    plotInfoE10.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_HPRF_E10");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE10);




    // TRX
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS trxPort = GetThorPort(TRX, portIndex);
        if (trxOnePortCalList[portIndex].size() > 0) { 
            OnePortVectorCalibration(trxPort);
            // Datalog
            for (UnsignedS freqIndex = 0; freqIndex < (trxOnePortCalList[portIndex]).size(); ++freqIndex) {
                rfFreqUnsigned = trxOnePortCalList[portIndex][freqIndex];
                sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                rfFreqUnsignedString = rfFreqUnsignedChar;
                e00Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00);
                e11Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11);
                e10e01Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01);
                e00LogPolar = CONV.MagRatioTodB(e00Polar[0]);
                e11LogPolar = CONV.MagRatioTodB(e11Polar[0]);
                e10e01LogPolar = CONV.MagRatioTodB(e10e01Polar[0]);
                /*
                std::cout << "Freq: " << rfFreqUnsigned << " E00: " << (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00 \
                << " E11: " << (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11 \
                << " E10E01: " << (THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01 << std::endl;
                */
                if (SYS.TesterSimulated()) {
                    e10e01Polar.SetValue(0, 0.9);
                }


                FloatS lowLimitE00 =  -100.0;
                FloatS highLimitE00 = 100.0;
                plotInfoE00.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE00.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE00.plotArray[portIndex+3][freqIndex] = e00LogPolar[SITE_1];
                plotInfoE00.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE00.plotArray[1][freqIndex] = lowLimitE00;
                plotInfoE00.plotArray[2][freqIndex] = highLimitE00;
                plotInfoE00.plotLables[portIndex+3] =  "E00 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E00, freqIndex), THORRF.Meas_B, e00LogPolar, lowLimitE00, highLimitE00, "", \
                    "e00 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));





                FloatS lowLimitE11 =  -100.0;
                FloatS highLimitE11 = 100.0;
                plotInfoE11.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE11.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE11.plotArray[portIndex+3][freqIndex] = e11LogPolar[SITE_1];
                plotInfoE11.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE11.plotArray[1][freqIndex] = lowLimitE11;
                plotInfoE11.plotArray[2][freqIndex] = highLimitE11;
                plotInfoE11.plotLables[portIndex+3] =  "E11 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E11, freqIndex), THORRF.Meas_B, e11LogPolar, lowLimitE11, highLimitE11, "", \
                    "e11 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));




                FloatS lowLimitE10 =  -100.0;
                FloatS highLimitE10 = 100.0;
                plotInfoE10.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                plotInfoE10.plotArray.Resize(4+2+1,(hprfOnePortCalList[portIndex]).size());
                plotInfoE10.plotArray[portIndex+3][freqIndex] = e10e01LogPolar[SITE_1];
                plotInfoE10.plotArray[0][freqIndex] = rfFreqUnsigned;
                plotInfoE10.plotArray[1][freqIndex] = lowLimitE10;
                plotInfoE10.plotArray[2][freqIndex] = highLimitE10;
                plotInfoE10.plotLables[portIndex+3] =  "E10 " + (portIndex+1);
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E10E01, freqIndex), THORRF.Meas_B, e10e01LogPolar, lowLimitE10, highLimitE10, "", \
                    "e10e01 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));

            }
        }
    }
    

    plotInfoE00.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_RF_E00");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE00);
    
    plotInfoE11.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_RF_E11");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE11);


    plotInfoE10.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector1Port_CAL_RF_E10");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE10);




    
    // Two Ports Vector Calibration
    FloatM1D e30Polar, e_03Polar, e22Polar, e10e32Polar, e_11Polar, e_23e_01Polar;
    FloatM   e30LogPolar, e_03LogPolar, e22LogPolar, e10e32LogPolar, e_11LogPolar, e_23e_01LogPolar;
    
    // HPRF-TRX
    for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
        for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
            ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
            ThorPortS trxPort = GetThorPort(TRX, trxIndex);
            if (hprfTrxTwoPortsCalList[hprfIndex][trxIndex].size() > 0) {
                TwoPortsVectorCalibration(hprfPort, trxPort);
                // Datalog
                for (UnsignedS freqIndex = 0; freqIndex < (hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size(); ++freqIndex) {
                    rfFreqUnsigned = hprfTrxTwoPortsCalList[hprfIndex][trxIndex][freqIndex];
                    sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                    rfFreqUnsignedString = rfFreqUnsignedChar;
                    e30Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e30);
                    e_03Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_03);
                    e22Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e22);
                    e10e32Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e10e32);
                    e30LogPolar = CONV.MagRatioTodB(e30Polar[0]);
                    e_03LogPolar = CONV.MagRatioTodB(e_03Polar[0]);
                    e22LogPolar = CONV.MagRatioTodB(e22Polar[0]);
                    e10e32LogPolar = CONV.MagRatioTodB(e10e32Polar[0]);
                    if (SYS.TesterSimulated()) {
                        e10e32Polar.SetValue(0, 0.9);
                    }
                    e_11Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_11);
                    e_23e_01Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01);
                    e_11LogPolar = CONV.MagRatioTodB(e_11Polar[0]);
                    e_23e_01LogPolar = CONV.MagRatioTodB(e_23e_01Polar[0]);
                    if (SYS.TesterSimulated()) {
                        e_23e_01Polar.SetValue(0, 0.9);
                    }






                    //int portIndex =   (hprfIndex *4) + trxIndex;
                    //std::cout<<"Port Index : "<< portIndex <<std::endl;
                    FloatS lowLimitE30 =  -200.0;
                    FloatS highLimitE30 = -20.0;
                    //FloatS targetLimit30 = 0.0;
                    //THORChecker &THORCheck(*THORChecker::getInstance());
                    //StringS namLimite30 = " Vector30";
                    //BoolS rtnBool = THORChecker.GetPWLTaskLimits(namLimite30, rfFreqUnsigned, targetLimit30, lowLimitE30, highLimitE30, UTL_VOID, UTL_VOID, UTL_VOID);
                    
                    plotInfoE30.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE30.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE30.plotArray[hprfIndex+3][freqIndex] = e30LogPolar[SITE_1];
                    plotInfoE30.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE30.plotArray[1][freqIndex] = lowLimitE30;
                    plotInfoE30.plotArray[2][freqIndex] = highLimitE30;
                    plotInfoE30.plotLables[hprfIndex+3] =  "E30_TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E30, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e30LogPolar, lowLimitE30, highLimitE30, "", \
                        "e30 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));




                    FloatS lowLimitE03 =  -200.0;
                    FloatS highLimitE03 = -20.0;
                    plotInfoE03.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE03.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE03.plotArray[hprfIndex+3][freqIndex] = e_03LogPolar[SITE_1];
                    plotInfoE03.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE03.plotArray[1][freqIndex] = lowLimitE03;
                    plotInfoE03.plotArray[2][freqIndex] = highLimitE03;
                    plotInfoE03.plotLables[hprfIndex+3] =  "E03 _TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E03, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_03LogPolar, lowLimitE03, highLimitE03, "", \
                        "e_03 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));



                    FloatS lowLimitE22 =  -100.0;
                    FloatS highLimitE22 = 100.0;
                    plotInfoE22.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE22.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE22.plotArray[hprfIndex+3][freqIndex] = e22LogPolar[SITE_1];
                    plotInfoE22.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE22.plotArray[1][freqIndex] = lowLimitE22;
                    plotInfoE22.plotArray[2][freqIndex] = highLimitE22;
                    plotInfoE22.plotLables[hprfIndex+3] =  "E22_TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E22, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e22LogPolar, lowLimitE22, highLimitE22, "", \
                        "e22 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));


                    FloatS lowLimitE32 =  -100.0;
                    FloatS highLimitE32 = 100.0;
                    plotInfoE32.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE32.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE32.plotArray[hprfIndex+3][freqIndex] = e10e32LogPolar[SITE_1];
                    plotInfoE32.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE32.plotArray[1][freqIndex] = lowLimitE32;
                    plotInfoE32.plotArray[2][freqIndex] = highLimitE32;
                    plotInfoE32.plotLables[hprfIndex+3] =  "E32_TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E10E32, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e10e32LogPolar, lowLimitE32, highLimitE32, "", \
                        "e10e32 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));




                    FloatS lowLimitE11 =  -100.0;
                    FloatS highLimitE11 = 100.0;
                    plotInfoE11.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE11.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE11.plotArray[hprfIndex+3][freqIndex] = e_11LogPolar[SITE_1];
                    plotInfoE11.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE11.plotArray[1][freqIndex] = lowLimitE11;
                    plotInfoE11.plotArray[2][freqIndex] = highLimitE11;
                    plotInfoE11.plotLables[hprfIndex+3] =  "E11_TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E11, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_11LogPolar, lowLimitE11, highLimitE11, "", \
                        "e_11 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));



                    FloatS lowLimitE23 =  -100.0;
                    FloatS highLimitE23 = 100.0;
                    plotInfoE23.plotLables.Resize(4+2+1);  //num ports + 2 limits + freq value
                    plotInfoE23.plotArray.Resize(4+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE23.plotArray[hprfIndex+3][freqIndex] = e_23e_01LogPolar[SITE_1];
                    plotInfoE23.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE23.plotArray[1][freqIndex] = lowLimitE23;
                    plotInfoE23.plotArray[2][freqIndex] = highLimitE23;
                    plotInfoE23.plotLables[hprfIndex+3] =  "E23_TRxPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E23E01, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_23e_01LogPolar, lowLimitE23, highLimitE23, "", \
                        "e_23e_01 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));


                }
            }
        }
    }


    plotInfoE11.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E11");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE11);

    plotInfoE03.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E03");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE03);

    plotInfoE30.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E30");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE30);

    plotInfoE22.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E22");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE22);

    plotInfoE32.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E32");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE32);

    plotInfoE23.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_RF_E23");   
    if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE23);






    
    // TRX-HPRF
    for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
        for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
            ThorPortS trxPort = GetThorPort(TRX, trxIndex);
            ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
            if (trxHprfTwoPortsCalList[trxIndex][hprfIndex].size() > 0) {
                TwoPortsVectorCalibration(trxPort, hprfPort);
                // Datalog
                for (UnsignedS freqIndex = 0; freqIndex < (trxHprfTwoPortsCalList[trxIndex][hprfIndex]).size(); ++freqIndex) {
                    rfFreqUnsigned = trxHprfTwoPortsCalList[trxIndex][hprfIndex][freqIndex];
                    sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                    rfFreqUnsignedString = rfFreqUnsignedChar;
                    e30Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e30);
                    e_03Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_03);
                    e22Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e22);
                    e10e32Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e10e32);
                    e30LogPolar = CONV.MagRatioTodB(e30Polar[0]);
                    e_03LogPolar = CONV.MagRatioTodB(e_03Polar[0]);
                    e22LogPolar = CONV.MagRatioTodB(e22Polar[0]);
                    e10e32LogPolar = CONV.MagRatioTodB(e10e32Polar[0]);
                    if (SYS.TesterSimulated()) {
                        e10e32Polar.SetValue(0, 0.9);
                    }
                    e_11Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_11);
                    e_23e_01Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01);
                    e_11LogPolar = CONV.MagRatioTodB(e_11Polar[0]);
                    e_23e_01LogPolar = CONV.MagRatioTodB(e_23e_01Polar[0]);
                    if (SYS.TesterSimulated()) {
                        e_23e_01Polar.SetValue(0, 0.9);
                    }





                    int portIndex = (4*trxIndex) + hprfIndex;
                    FloatS lowLimitE30 =  -200;
                    FloatS highLimitE30= -20.0;
                    plotInfoE30.plotLables.Resize(16+2+1);  //num ports + 2 limits + freq value
                    plotInfoE30.plotArray.Resize(16+2+1,(hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size());
                    plotInfoE30.plotArray[0][freqIndex] = rfFreqUnsigned;
                    plotInfoE30.plotArray[1][freqIndex] = lowLimitE30;
                    plotInfoE30.plotArray[2][freqIndex] = highLimitE30;
                    plotInfoE30.plotArray[portIndex+3][freqIndex] = e30LogPolar[SITE_1];
                    plotInfoE30.plotLables[portIndex+3] =  "E30_HPRFPort: " + CONV.IntToString(hprfIndex+1) + " RxPort: " + CONV.IntToString(trxIndex+1);
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E30, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e30LogPolar, lowLimitE30, highLimitE30, "", \
                        "e30 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));








                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E03, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_03LogPolar, -200.0, -40.0, "", \
                        "e_03 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));






                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E22, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e22LogPolar, -100.0, 100.0, "", \
                        "e22 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));






                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E10E32, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e10e32LogPolar, -100.0, 100.0, "", \
                        "e10e32 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E11, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_11LogPolar, -100.0, 100.0, "", \
                        "e_11 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E23E01, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_23e_01LogPolar, -100.0, 100.0, "", \
                        "e_23e_01 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));





















                }
            }
        }
    }
    


/* This test is not run
plotInfoE30.name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Vector2Port_CAL_e30MagTRX");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoE30);
*/































    
    //to make sure at the end of test high power ports are set to attenuated path in adapter
    if (!SYS.TesterSimulated())
    {
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF1);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF2);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF3);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF4);
    }
    
    // Store Calibration Data
    if (!SaveCalfactors(result)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Fail to write calibration factors to file!", UTL_VOID, NO_SITES, UTL_VOID);
        return result;
    }
    
    // Close Communication with RF Autocal and Thor Adapter
    CloseCommunication();
    
    return result;
}

TMResultM ThorDCVAuto::Verify(const SITE &site)
{
    TMResultM result(TM_NOTEST), lastResult(TM_NOTEST), localResult;
    //StringS userInput;
    
  // Plot
  plotEnabled = false;
  if( !DiagSupportLib::GetCharParameter ("PlotEnable",plotEnabled) ) 
  {
    std::cout<<"Internal Error: Characaterization Parameter plotEnabled not found." <<std::endl;
  }
  else
  {
    std::cout<<"Characaterization Parameter Plot Enabled found: "<<  plotEnabled <<std::endl;
  }


       // plotInfoVerify.Resize(6);
        verifyData.Resize(6,0);
        verifyLowLimit.Resize(6,0);
        verifyHighLimit.Resize(6,0);


for (int plotIndex =0; plotIndex < 6; ++plotIndex) 
{   


plotInfoVerify[plotIndex].xLabel="Frequency";
plotInfoVerify[plotIndex].yLabel="dB";
plotInfoVerify[plotIndex].plotLables.Resize(3);// These get resized when used
plotInfoVerify[plotIndex].plotLables[0] ="Frequency";
plotInfoVerify[plotIndex].plotLables[1] ="Low Limit";
plotInfoVerify[plotIndex].plotLables[2] ="High Limit";

}



    // Check ThorRF Enclosure Presence
    if ((THORRF.thorPresentSites & site).GetNumSites() == 0) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " is not detected! Calibration aborted!";    
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, site, UTL_VOID); 
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[site]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized! Calibration aborted!";    
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[site], site, UTL_VOID);
        return result;
    }
 
    // Set Active Sites
    THORRF.EnableSites(site);
    RunTime.SetActiveSites(site);
    
    //Read Config File
    SetDefaultFreqList();
    BoolS readConfigSuccess = ReadConfigFile();
    if (!readConfigSuccess) {
        return result;
    }
    SortFreqList();



    /*
    // Read S2P File
    StringS S2PFilePath;
    if (SYS.TesterSimulated()) {
        S2PFilePath = THORRF.getCalFileBasePath();
    } else {
        S2PFilePath = "/run/media/" + TestProg.GetUser() + "/KINGSTON/";
    }
    throughSParamList = ReadSParamFile(S2PFilePath + "THOR_THROUGH.s2p");
    shortReflCoefList = ReadSParamFile(S2PFilePath + "THOR_SHORT.s1p");
    openReflCoefList = ReadSParamFile(S2PFilePath + "THOR_OPEN.s1p");
    
    // Record Scalar Loss for Through Standard
    FloatS1D polarS21(2);
    for (SParamList::iterator it = throughSParamList.begin(); it != throughSParamList.end(); ++it) {
        polarS21 =  CONV.CartesianToPolar((it->second).Slice(2, 3));
        throughLossList[it->first] = -1.0 * CONV.MagRatioTodB(polarS21[0]);
    }
    
    // Power Meter Setup
    if (!SYS.TesterSimulated()) {
        powerMeter.OpenPowerMeter();
        powerMeter.Init();
        TIME.Wait(10 ms);
        if (!powerMeter.isConnected()) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Power Meter is not connected! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
            powerMeter.ClosePowerMeter();
            return result;
        }
    }
    */
    // Start Communication with RF Autocal and Thor Adapter
    if (!OpenCommunication(site)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Loadboard communication failed! Verify aborted!", UTL_VOID, site, UTL_VOID);
        return result;
    }
    
    // Datalog Header
    PrintDatalogHeader();
    
            ResetHPRF1(); //this hack job is here so that scalar source measurement does not fail on first run, do not know the cause
    
            // Scalar Source Verify
            // HPRF





            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);

                if (hprfScalarCalList[portIndex].size() > 0) { 
                    localResult =  ScalarSourceVerify(hprfPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }

                    result = ThorDlog::AccumulateResults(result, localResult);

plotInfoVerify[0].plotLables.Resize(7);
plotInfoVerify[0].plotArray.Resize(7,verifyData[0].GetSize());

                    for (int i = 0; i < verifyData[0].GetSize(); ++i)    
                    {  
                       plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[portIndex][i];
                       plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
                       plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
                       plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];
                    }
                }
                
plotInfoVerify[0].plotLables[portIndex+3] = "HPRF " + (portIndex +1)  ; 

            }

plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "SourceVerify_HPRF");   

if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);







            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxScalarCalList[portIndex].size() > 0) { 
                    localResult = ScalarSourceVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);



plotInfoVerify[0].plotLables.Resize(7);
plotInfoVerify[0].plotArray.Resize(7,verifyData[0].GetSize());
for (int i = 0; i < verifyData[0].GetSize(); ++i)    
{  
  plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[portIndex][i];
  plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
  plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
  plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];

}
                }
plotInfoVerify[0].plotLables[portIndex+3] = "HPRF " + (portIndex +1);

            }
plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_TRx");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);
        


        
            // Scalar Measure Verify
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfScalarCalList[portIndex].size() > 0) {
                    if (find(hprfScalarCalList[portIndex].begin(), hprfScalarCalList[portIndex].end(), 900000000) != hprfScalarCalList[portIndex].end()) {
                        localResult = ScalarMeasureVerify(hprfPort);
                        if (localResult == TM_NOTEST) {
                            return result;
                        }
                        result = ThorDlog::AccumulateResults(result, localResult);

plotInfoVerify[0].plotLables.Resize(7);
plotInfoVerify[0].plotArray.Resize(7,verifyData[0].GetSize());
for (int i = 0; i < verifyData[0].GetSize(); ++i)    
{  


//std::cout<<"Freq: "<< hprfScalarCalList[0][i]  << "High Limit: " <<  verifyHighLimit[0] <<  "\tLowLimit: " << verifyLowLimit[0] << "\tCalFact: " << verifyData[0][i]  <<std::endl;

  plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
  plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
  plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];

}
                    }
                }

plotInfoVerify[0].plotLables[portIndex+3] = "HPRF " + (portIndex +1);

            }
plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_ScalarMeasure");   
//if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);
 






            
            
            // RX
            plotInfoVerify[0].plotLables.Resize(19);
            plotInfoVerify[0].plotArray.Resize(19,verifyData[0].GetSize());
            for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                ThorPortS rxPort = GetThorPort(RX, portIndex);
                if (rxScalarCalList[portIndex].size() > 0) {
                    localResult = ScalarMeasureVerify(rxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);


for (int i = 0; i < verifyData[0].GetSize(); ++i)    
{  
  plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
  plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
  plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];

}


                }

plotInfoVerify[0].plotLables[portIndex+3] = "Rx " + (portIndex +1);
            }



plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Rx");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);
            
        /*
            // One Port Vector Verify
            // HPRF
            // Short
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfOnePortCalList[portIndex].size() > 0) {
                    localResult = ShortVerify(hprfPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = ThorDCVAuto::PromptYesNoRedo("Verification fail. Do you still want to continue?");
                        if (userInput == "N" || userInput == "n") {
                            return result;
                        } else if (userInput == "R" || userInput == "r") {
                            result = lastResult;
                            --portIndex;
                        }
                    }
                    lastResult = result;
                }
            }
            // Open
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfOnePortCalList[portIndex].size() > 0) {
                    localResult = OpenVerify(hprfPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = ThorDCVAuto::PromptYesNoRedo("Verification fail. Do you still want to continue?");
                        if (userInput == "N" || userInput == "n") {
                            return result;
                        } else if (userInput == "R" || userInput == "r") {
                            result = lastResult;
                            --portIndex;
                        }
                    }
                    lastResult = result;
                }
            }*/
            
            // Load
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfOnePortCalList[portIndex].size() > 0) {
                    localResult = LoadVerify(hprfPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);

plotInfoVerify[0].plotLables.Resize(7);
plotInfoVerify[0].plotArray.Resize(7,verifyData[0].GetSize());
for (int i = 0; i < verifyData[0].GetSize(); ++i)    
{  
  plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[portIndex][i];
  plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
  plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
  plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];

}
                }
plotInfoVerify[0].plotLables[portIndex+3] = "HPRF" + (portIndex +1);

            }
plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector1Port_LOAD_HPRF");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);












            /*
            // TRX
            // Short
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxOnePortCalList[portIndex].size() > 0) {
                    localResult = ShortVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = ThorDCVAuto::PromptYesNoRedo("Verification fail. Do you still want to continue?");
                        if (userInput == "N" || userInput == "n") {
                            return result;
                        } else if (userInput == "R" || userInput == "r") {
                            result = lastResult;
                            --portIndex;
                        }
                    }
                    lastResult = result;
                }
            }
            // Open
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxOnePortCalList[portIndex].size() > 0) {
                    localResult = OpenVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = ThorDCVAuto::PromptYesNoRedo("Verification fail. Do you still want to continue?");
                        if (userInput == "N" || userInput == "n") {
                            return result;
                        } else if (userInput == "R" || userInput == "r") {
                            result = lastResult;
                            --portIndex;
                        }
                    }
                    lastResult = result;
                }
            }*/
            // Load
            
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxOnePortCalList[portIndex].size() > 0) {
                    localResult = LoadVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);


plotInfoVerify[0].plotLables.Resize(7);
plotInfoVerify[0].plotArray.Resize(7,verifyData[0].GetSize());
for (int i = 0; i < verifyData[0].GetSize(); ++i)    
{  
  plotInfoVerify[0].plotArray[0][i]= hprfScalarCalList[portIndex][i];
  plotInfoVerify[0].plotArray[1][i]= verifyLowLimit[0][i];
  plotInfoVerify[0].plotArray[2][i]= verifyHighLimit[0][i];
  plotInfoVerify[0].plotArray[portIndex+3][i] = verifyData[0][i];

}
                }
plotInfoVerify[0].plotLables[portIndex+3] = "TRx" + (portIndex +1);

            }

plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector1Port_LOAD_Trx");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);






        /*
            // Two Ports Vector Verify
            // HPRF-TRX
            // Isolation
            for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    if (hprfTrxTwoPortsCalList[hprfIndex][trxIndex].size() > 0) {
                        localResult = IsolationVerify(hprfPort, trxPort);
                        if (localResult == TM_NOTEST) {
                            return result;
                        }
                        result = ThorDlog::AccumulateResults(result, localResult);

int portIndex = hprfIndex*4 + trxIndex;   
for (int plotIndex =0; plotIndex < 2; ++plotIndex) 
{

plotInfoVerify[plotIndex].plotLables.Resize(19);
plotInfoVerify[plotIndex].plotArray.Resize(19,verifyData[plotIndex].GetSize());
for (int i = 0; i < verifyData[plotIndex].GetSize(); ++i)    
{  
  plotInfoVerify[plotIndex].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[plotIndex].plotArray[1][i]= verifyLowLimit[plotIndex];
  plotInfoVerify[plotIndex].plotArray[2][i]= verifyHighLimit[plotIndex];
  plotInfoVerify[plotIndex].plotArray[portIndex+3][i] = verifyData[plotIndex][i];

}
plotInfoVerify[plotIndex].plotLables[portIndex+3] = "HPRF" + (hprfIndex +1) + "\tTRx" + (trxIndex +1);

}

                    }



                }
            }
plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_Isolation_HPRF_TRX_S21Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);


plotInfoVerify[1].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_Isolation_HPRF_TRXS12Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[1]);


*/











            // Through
            for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    if (hprfTrxTwoPortsCalList[hprfIndex][trxIndex].size() > 0) {
                        localResult = ThroughVerify(hprfPort, trxPort);
                        if (localResult == TM_NOTEST) {
                            return result;
                        }
                        result = ThorDlog::AccumulateResults(result, localResult);
                    }
                }

for (int plotIndex =0; plotIndex < 6; ++plotIndex) 
{                      
plotInfoVerify[plotIndex].plotLables.Resize(7);
plotInfoVerify[plotIndex].plotArray.Resize(7,verifyData[plotIndex].GetSize());
for (int i = 0; i < verifyData[plotIndex].GetSize(); ++i)    
{

//std::cout<<"PlotIndex: " << plotIndex  << "\tFreq: "<< hprfScalarCalList[0][i]  << "High Linit: " <<  verifyHighLimit[plotIndex] <<  "\tLowLimit: " << verifyLowLimit[plotIndex] << "\tCalFact: " << verifyData[plotIndex][i]  <<std::endl;

  plotInfoVerify[plotIndex].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[plotIndex].plotArray[1][i]= verifyLowLimit[plotIndex][i];
  plotInfoVerify[plotIndex].plotArray[2][i]= verifyHighLimit[plotIndex][i];
  plotInfoVerify[plotIndex].plotArray[hprfIndex+3][i] = verifyData[plotIndex][i];
}
plotInfoVerify[plotIndex].plotLables[hprfIndex+3] = "HPRF" + (hprfIndex +1) + "\tTRx" + (hprfIndex +1);
}





            }
plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS11Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);

plotInfoVerify[1].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS21Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[1]);

plotInfoVerify[2].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS21Phase");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[2]);

plotInfoVerify[3].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS12Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[3]);

plotInfoVerify[4].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS12Phase");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[4]);

plotInfoVerify[5].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_HPRF_TRX_ThroughS22Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[5]);




            /*
            // TRX-HPRF
            // Isolation
            for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    if (trxHprfTwoPortsCalList[trxIndex][hprfIndex].size() > 0) {
                        localResult = IsolationVerify(trxPort, hprfPort);
                        if (localResult == TM_NOTEST) {
                            return result;
                        }
                        result = ThorDlog::AccumulateResults(result, localResult);




int portIndex = trxIndex*4 + hprfIndex;    
                    
                    
for (int plotIndex =0; plotIndex < 2; ++plotIndex) 
{                       
                    
                    
plotInfoVerify[plotIndex].plotLables.Resize(19);
plotInfoVerify[plotIndex].plotArray.Resize(19,verifyData[plotIndex].GetSize());
for (int i = 0; i < verifyData[plotIndex].GetSize(); ++i)    
{  
  plotInfoVerify[plotIndex].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[plotIndex].plotArray[1][i]= verifyLowLimit[plotIndex];
  plotInfoVerify[plotIndex].plotArray[2][i]= verifyHighLimit[plotIndex];
  plotInfoVerify[plotIndex].plotArray[portIndex+3][i] = verifyData[plotIndex][i];

}
plotInfoVerify[plotIndex].plotLables[portIndex+3] = "TRx" + (trxIndex +1) + "\tHPRF" + (hprfIndex +1) ;

}



                    }
                }
            }

plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_IsolationS21Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);


plotInfoVerify[1].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_IsolationS21Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[1]);
  */




            // Through
            for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    if (trxHprfTwoPortsCalList[trxIndex][hprfIndex].size() > 0) {
                        localResult = ThroughVerify(trxPort, hprfPort);
                        if (localResult == TM_NOTEST) {
                            return result;
                        }
                        result = ThorDlog::AccumulateResults(result, localResult);



                                 
                     
    

                    }
                }
for (int plotIndex =0; plotIndex < 6; ++plotIndex) 
{                       
                     
plotInfoVerify[plotIndex].plotLables.Resize(7);
plotInfoVerify[plotIndex].plotArray.Resize(7,verifyData[plotIndex].GetSize());
for (int i = 0; i < verifyData[plotIndex].GetSize(); ++i)    
{  
  plotInfoVerify[plotIndex].plotArray[0][i]= hprfScalarCalList[0][i];
  plotInfoVerify[plotIndex].plotArray[1][i]= verifyLowLimit[plotIndex][i];
  plotInfoVerify[plotIndex].plotArray[2][i]= verifyHighLimit[plotIndex][i];
  plotInfoVerify[plotIndex].plotArray[trxIndex+3][i] = verifyData[plotIndex][i];

}
plotInfoVerify[plotIndex].plotLables[trxIndex+3] = "TRx" + (trxIndex +1) + "\tHPRF" + (trxIndex +1) ;
}   





            }


/*

plotInfoVerify[0].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S11Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[0]);

plotInfoVerify[1].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S21Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[1]);

plotInfoVerify[2].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S21Phase");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[2]);

plotInfoVerify[3].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S12Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[3]);

plotInfoVerify[4].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S12Phase");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[4]);

plotInfoVerify[5].name = StringS(getenv("LTX_TESTER"))+StringS( "._SN") + StringS (THORRF.thorSerialNumber[site]) + StringS(".")+ StringS( "Verify_Vector2_THROUGH_TRX_HPRF_S22Mag");   
if (plotEnabled) ThorDCVAuto::PlotData(plotInfoVerify[5]);
*/








    

    //RunTime.SetActiveSites(activeSites);
    //THORRF.EnableSites(activeSites);
    
    
    //to make sure at the end of test high power ports are set to attenuated path in adapter
    if(!SYS.TesterSimulated())
    {
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF1);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF2);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF3);
        THORAUTOCONNECTIONS->ConnectPortToMeter(HPRF4);
    }
    // Close Communication with RF Autocal and Thor Adapter
    CloseCommunication();
    
    return result;
}

// This function is only supported in SMC+. It should not be called from application program.
TMResultM ThorDCVAuto::ResetSwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */, int resetValue)
{
    // initialize the result to pass
    TMResultM result(TM_PASS);

    // since it is called from SMC+, site string is already set
    StringS siteSelect = THORRF.getSiteStr();

    // Set Mux Control
    SITE currSite(SITE_1); // only site1 is supported in SMC+
    int enclosure_index(0);
        if (siteSelect == "SITE_1") {
        enclosure_index = 0;
    } else if (siteSelect == "SITE_2") {
        enclosure_index = 1;
    } else if (siteSelect == "SITE_3") {
        enclosure_index = 2;
    } else if (siteSelect == "SITE_4") {
        enclosure_index = 3;
    } else if (siteSelect == "SITE_5") {
        enclosure_index = 4;
    } else if (siteSelect == "SITE_6") {
        enclosure_index = 5;
    } else if (siteSelect == "SITE_7") {
        enclosure_index = 6;
    } else if (siteSelect == "SITE_8") {
        enclosure_index = 7;
    }

    // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
    HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
    TIME.Wait(10 ms);

    StringS relaySelect;
    switch (switchNum) {
    case 1:
        relaySelect = "SW1";
        break;
    case 2:
        relaySelect = "SW2";
        break;
    case 3:
        relaySelect = "SW3";
        break;
    default:
        break; // should not happened
    }

    // Reset Switch 
    UnsignedS1D resetWrite(4, 0);
    // SW1
    if (relaySelect == "SW1") {
        UnsignedS1D sw1Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        TIME.Wait(10 ms);
        std::cout << "SW1 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        THORRF.sw1Count[currSite] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
        if (THORRF.sw1Count[currSite] != 0) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW1 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW1 Count for Rack " << rackNum << " Enclosure " << enclosureNum << " after reset = " << THORRF.sw1Count[currSite] << std::endl;
    } 
    // SW2
    if (relaySelect == "SW2") {
        UnsignedS1D sw2Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        TIME.Wait(10 ms);
        std::cout << "SW2 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        THORRF.sw2Count[currSite] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
        if (THORRF.sw2Count[currSite] != 0) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW2 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW2 Count for Rack " << rackNum << " Enclosure " << enclosureNum << " after reset = " << THORRF.sw2Count[currSite] << std::endl;
    } 
    // SW3
    if (relaySelect == "SW3") {
        UnsignedS1D sw3Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        TIME.Wait(10 ms);
        std::cout << "SW3 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        THORRF.sw3Count[currSite] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
        if (THORRF.sw3Count[currSite] != 0) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW3 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW3 Count for Rack " << rackNum << " Enclosure " << enclosureNum << " after reset = " << THORRF.sw3Count[currSite] << std::endl;
    }

    return result;
}

TMResultM ThorDCVAuto::DisplaySwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */)
{
    TMResultM result(TM_PASS);
    // since it is called from SMC+, site string is already set
    StringS siteSelect = THORRF.getSiteStr();

    // Set Mux Control
    int enclosure_index(0);
    if (siteSelect == "SITE_1") {
        enclosure_index = 0;
    } else if (siteSelect == "SITE_2") {
        enclosure_index = 1;
    } else if (siteSelect == "SITE_3") {
        enclosure_index = 2;
    } else if (siteSelect == "SITE_4") {
        enclosure_index = 3;
    } else if (siteSelect == "SITE_5") {
        enclosure_index = 4;
    } else if (siteSelect == "SITE_6") {
        enclosure_index = 5;
    } else if (siteSelect == "SITE_7") {
        enclosure_index = 6;
    } else if (siteSelect == "SITE_8") {
        enclosure_index = 7;
    } 
    // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
    HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
    TIME.Wait(10 ms);

    StringS relaySelect;
    switch (switchNum) {
    case 1:
        relaySelect = "SW1";
        break;
    case 2:
        relaySelect = "SW2";
        break;
    case 3:
        relaySelect = "SW3";
        break;
    default:
        break; // should not happened
    }

    // Reset Switch 
    UnsignedS1D resetWrite(4, 0);
    // SW1
    if (relaySelect == "SW1") {
        UnsignedS1D sw1Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        TIME.Wait(10 ms);
        std::cout << "SW1 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0] << std::endl;
    } 
    // SW2
    if (relaySelect == "SW2") {
        UnsignedS1D sw2Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        TIME.Wait(10 ms);
        std::cout << "SW2 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0] << std::endl;
    } 
    // SW3
    if (relaySelect == "SW3") {
        UnsignedS1D sw3Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        TIME.Wait(10 ms);
        std::cout << "SW3 Last Cycle Count for Rack " << rackNum << " Enclosure " << enclosureNum << " = " << \
            (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0] << std::endl;
    }

    return result;
}

const std::string & ThorDCVAuto::getInstallThorCfgPath() const
{
    return installThorCfgPath;
}

void ThorDCVAuto::setFirstResetSwCounterSmc(bool flag)
{
    firstResetSwCounterSmc = flag;
}

bool ThorDCVAuto::getFirstResetSwCounterSmc() const
{
    return firstResetSwCounterSmc;
}

void ThorDCVAuto::setEnableResetSwCounterSmc(bool flag)
{
    enableResetSwCounterSmc = flag;
}

bool ThorDCVAuto::getEnableResetSwCounterSmc() const
{
    return enableResetSwCounterSmc;
}

// ---------------------------------------------------------------------------

void ThorDCVAuto::PlotData(plotStruct plotInfo)
{
    GNUPlotSV   plotSV(plotInfo.name);
    plotSV.SetBinaryDataFileMode(false);
    plotSV.SetPersist(true);
    plotSV.SetLinesPointsStyle(0);
    plotSV.SetXLabel(plotInfo.xLabel);
    plotSV.SetYLabel(plotInfo.yLabel);
    plotSV.SetTitle(plotInfo.name);
    plotSV.WriteToPipe(plotInfo.plotLimitString);
    plotSV.PlotXY(plotInfo.plotArray, plotInfo.plotLables);
    WriteSVArray(plotInfo.plotArray, plotInfo.plotLables, "/tmp/" + plotInfo.name + ".txt", ",");
    plotSV.Close();
}

// ---------------------------------------------------------------------------

void ThorDCVAuto::SetDcvTestPins(ThorRF & THORRF, int rackNum /* 1-2 */, int enclosureNum /* 1-4 */)
{
    int enclosureIndex1Based = enclosureNum + (rackNum - 1) * HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    const TestPins & testPins(enclosureTestPins[enclosureIndex1Based - 1]);
    THORRF.setOperationMode(SmcMode, enclosureIndex1Based);
    THORRF.setThorEnablePins(testPins.thorEnable);
    THORRF.setSrcHpPins(testPins.srcHp);
    THORRF.setSrcLpPins(testPins.srcLp);
    THORRF.setMeasAPins(testPins.measA);
    THORRF.setMeasBPins(testPins.measB);
}

// ---------------------------------------------------------------------------

ThorDCVAuto::TestPins ThorDCVAuto::GetDcvTestPins(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */)
{
    int enclosureIndex0Based = (enclosureNum-1) + (rackNum-1) * HPRF_HWSupport::MAX_ENCLOSURES_PER_RACK;
    return (enclosureTestPins[enclosureIndex0Based]);
}

// ---------------------------------------------------------------------------

BoolS ThorDCVAuto::PromptYesNo(const StringS &message)
{
    StringS userInput("");
    UnsignedS attempt = 0;
    do {
        if (attempt > 0) {
            if (userInput != "Y" && userInput != "y" && userInput != "N" && userInput != "n") {
                IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
            }
        }
        IO.Print(IO.Stdout, "\n" + message + "\n");
        IO.Print(IO.Stdout, "Press 'Y' or 'y' to continue, 'N' or 'n' to cancel\n");
        TIME.Wait(10 ms);
        IO.Scan(IO.Stdin, "%s", userInput);
        ++attempt;
    } while (userInput != "Y" && userInput != "y" && userInput != "N" && userInput != "n");
    
    if (userInput == "Y" || userInput == "y") {
        return true;
    }
    
    return false;
}

// ---------------------------------------------------------------------------

StringS ThorDCVAuto::PromptYesNoRedo(const StringS &message)
{
    StringS userInput("");
    UnsignedS attempt = 0;
    do {
        if (attempt > 0) {
            if (userInput != "Y" && userInput != "y" && userInput != "N" && userInput != "n" && userInput != "R" && userInput != "r") {
                IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
            }
        }
        IO.Print(IO.Stdout, "\n" + message + "\n");
        IO.Print(IO.Stdout, "Press 'Y' or 'y' to continue, 'N' or 'n' to cancel, 'R' or 'r' to redo\n");
        TIME.Wait(10 ms);
        IO.Scan(IO.Stdin, "%s", userInput);
        ++attempt;
    } while (userInput != "Y" && userInput != "y" && userInput != "N" && userInput != "n" && userInput != "R" && userInput != "r");
    
    return userInput;
}

// ---------------------------------------------------------------------------

void ThorDCVAuto::SetDefaultFreqList()
{   
    // Diagnostics FFFile 
	std::vector<std::string> diagTaskPaths = UTL::Plugin::GetDiagnosticTaskPaths("rf32");
	std::string DiagFile = diagTaskPaths[0];
	DiagFile += "/RF32Calibration_RFCALCFG.csv";
	std::string defaultFFF = "DEFAULT_RFCALCFG.csv"; 
	
	// next read the diagnostic frequencies.  numFF is updated.
	int numFF = 0;
    numFF = UTLFocusFrequencySupport::ReadFocusFreqFiles(SORTED_BY_MODE, defaultFFF.c_str(), true, DiagFile.c_str()); 
	
    for (int portIndex = 0; portIndex < 16; ++portIndex)
    {  
        calFreqList.resize(0);
        (rxScalarCalList[portIndex]).resize(0);
        (rxScalarCalList[portIndex]).push_back(900000000); //Add 900Mz for High Power calibration. Required for Thor
        
        if (portIndex < 4)
        {
            (hprfScalarCalList[portIndex]).resize(0);
            (trxScalarCalList[portIndex]).resize(0);
            (hprfOnePortCalList[portIndex]).resize(0);
            (trxOnePortCalList[portIndex]).resize(0);
            (hprfTrxTwoPortsCalList[portIndex][portIndex]).resize(0);
            (trxHprfTwoPortsCalList[portIndex][portIndex]).resize(0);
            
            //Add 900Mz for High Power calibration. Required for Thor
            (hprfScalarCalList[portIndex]).push_back(900000000);
            (trxScalarCalList[portIndex]).push_back(900000000);
            (trxOnePortCalList[portIndex]).push_back(900000000);
            (hprfOnePortCalList[portIndex]).push_back(900000000);
            (hprfTrxTwoPortsCalList[portIndex][portIndex]).push_back(900000000);
        }
        
        for ( int arryIdx = 0 ; arryIdx < numFF; arryIdx++ )
        {
            UTLFocusFrequencySupport::UTLFocusFrequencyStruct *data = UTLFocusFrequencySupport::GetFocusFreqData(arryIdx);            
            if (data->mode != "RF_SETUP_SOURCE") { //Skip for Measure, Noise, Swept and Vector
                continue;
            } else {
                unsigned long freq = data->frequency;
                if (freq == 6000000000) //Skip 6GHz
                    continue;
                
                (rxScalarCalList[portIndex]).push_back(freq);
                if (portIndex < 4)
                {
                    (hprfScalarCalList[portIndex]).push_back(freq);
                    (trxScalarCalList[portIndex]).push_back(freq);
                    (trxOnePortCalList[portIndex]).push_back(freq);
                    (hprfOnePortCalList[portIndex]).push_back(freq);
                    (hprfTrxTwoPortsCalList[portIndex][portIndex]).push_back(freq);
                }             
            }
        }
    }//for portIndex
}//SetDefaultFreqList()

// ---------------------------------------------------------------------------

void ThorDCVAuto::SortFreqList()
{
    sort(calFreqList.begin(), calFreqList.end());
    for (int portIndex = 0; portIndex < 16; ++portIndex)
    {        
        sort((rxScalarCalList[portIndex]).begin(),(rxScalarCalList[portIndex]).end());
        if (portIndex<4)
        {
           sort((hprfScalarCalList[portIndex]).begin(), (hprfScalarCalList[portIndex]).end());
           sort((trxScalarCalList[portIndex]).begin(), (trxScalarCalList[portIndex]).end());
           sort((hprfOnePortCalList[portIndex]).begin(), (hprfOnePortCalList[portIndex]).end());
           sort((trxOnePortCalList[portIndex]).begin(), (trxOnePortCalList[portIndex]).end());
           sort((hprfTrxTwoPortsCalList[portIndex][portIndex]).begin(), (hprfTrxTwoPortsCalList[portIndex][portIndex]).end());
           sort((trxHprfTwoPortsCalList[portIndex][portIndex]).begin(), (trxHprfTwoPortsCalList[portIndex][portIndex]).end());
        }//if portIndex < 4
    }//for portIndex
}//SortFreqList()
