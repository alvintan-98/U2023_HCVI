/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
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
#include "thor_driver/ThorDCV/thordcv.h"
#include "thor_driver/Support/HPRF_AppSupport.h" // for HPRF_AppSupport
#include "genericDlog.h"
#include "thor_driver/Support/thordlog.h"
#include "Source/IDrivers/Multipliers.h"  // should be last

using namespace LTXC;
using namespace DCV;  //for DLOG
using namespace HPRF_APPSUPPORT; // for HPRF_AppSupport

namespace {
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
    };
    // Calculate a test ID number appropriate for the current test.
    // The algorithm allows for up to 1000 distinct frequencies.
    int getTestId(int test, int freqIdx) {
        int id = (test * 1000) + freqIdx;
        return id;
    }
}

ThorDCV *ThorDCV::getInstance()
{
    static ThorDCV *instance = 0;
    if (instance == 0)
        instance = new ThorDCV();
    return instance;
}

ThorDCV::ThorDCV() :
    SOLTMATH(*SoltMath::getInstance()),
    THORRF(*ThorRF::getInstance()),
    thorDCVVersion("20200729"), // TODO: need to update for a new revision of ThorDCV
    firstResetSwCounterSmc(false),
    enableResetSwCounterSmc(false)
{
    // path for the THOR_CALCFG.csv from the install package
    installThorCfgPath = getenv("CUSTOMER_DIR");
    installThorCfgPath += "/plugins/diagnostics/tasks/thor";
}

StringS ThorDCV::getThorDCVVersion() const
{
    return thorDCVVersion;
}

BoolM ThorDCV::Initialize(BoolS loadCalFiles)
{
    THORRF.loadCalfiles = loadCalFiles;
    return (THORRF.Initialize());
}

void ThorDCV::PrintDatalogHeader() const
{
    if (THORRF.getOperationMode() == AppMode) {
        // called from Application
        DLOG.Text("Tester: " + SYS.GetTesterName());
        DLOG.Text("Unison Version: " + SYS.GetTesterOS());
        DLOG.Text("Thor Driver Version: " + THORRF.getThorDriverVersion());
        DLOG.Text("Thor DCV Version: " + thorDCVVersion);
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
        ThorDlog::Text("Thor DCV Version: " + thorDCVVersion);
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

BoolS ThorDCV::promptYesNo(const StringS &message) const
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

StringS ThorDCV::promptYesNoRedo(const StringS &message) const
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

BoolS ThorDCV::BailOut(const StringS &userMessage) const
{
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return false;
    }
    
    return true;
}

ThorPortS ThorDCV::GetThorPort(const ThorPortTypeS &portType, const UnsignedS &portIndex) const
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

TMResultM ThorDCV::HPRF_TRXCheck(const ThorPortS &hprfPort, const ThorPortS &trxPort) const
{
    UnsignedS const hprfPortIndex(THORRF.GetPortIndex(hprfPort));
    UnsignedS const trxPortIndex(THORRF.GetPortIndex(trxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower;
    FloatS rfFreq = 900 MHz, lowPowerLevel = 0 dBm, highPowerLevel = -40 dBm, resBW = 1 KHz;
    int freqIndex = 0;  // representing rfFReq == 900 MHz
    UnsignedS average = 10;
    
    // Prompt User
    StringS userMessage = "Please connect HPRF" + (hprfPortIndex+1) + " to TRX" + (trxPortIndex+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[ActiveSites.GetLargestSite()], NO_SITES, UTL_VOID);
        return result;
    }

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
    
    // Test #4: H2 Path
    // Set Path
    (THORRF.MeasurementPath).Erase();
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Meas_B");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetSource(THORRF.Meas_B, lowPowerLevel, rfFreq*2);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, lowPowerLevel+6 dB, rfFreq*2, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    if (SYS.TesterSimulated()) {
        measPower = -16 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Meas_B, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_H2, freqIndex), THORRF.Meas_B + THORRF.Meas_A, measPower, lowPowerLevel-26 dB, lowPowerLevel-6 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " H2 Path", "FAIL"));
    
    // Test #5: H3 Path
    // Set Path
    THORRF.MeasurementPath = THORRF.ECBIT_22;
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SetSource(THORRF.Meas_B, lowPowerLevel, rfFreq*3);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, lowPowerLevel+6 dB, rfFreq*3, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    if (SYS.TesterSimulated()) {
        measPower = -16 dBm;
    }
    // Power Down
    RF.SetSource(THORRF.Meas_B, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    // Datalog
    result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_H3, freqIndex), THORRF.Meas_B + THORRF.Meas_A, measPower, lowPowerLevel-26 dB, lowPowerLevel-6 dB, "dBm", \
        "HPRF" + (hprfPortIndex+1) + "-TRX" + (trxPortIndex+1) + " H3 Path", "FAIL"));
        
    return result;
}

TMResultM ThorDCV::TRX_RXCheck(const ThorPortS &trxPort, const ThorPortS &rxPort) const
{
    UnsignedS const trxPortIndex(THORRF.GetPortIndex(trxPort));
    UnsignedS const rxPortIndex(THORRF.GetPortIndex(rxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower;
    FloatS rfFreq = 900 MHz, sourceLevel = 0 dBm, resBW = 1 KHz;
    int freqIndex = 0;  // representing rfFReq == 900 MHz
    UnsignedS average = 10;
    
    // Prompt User
    StringS userMessage = "Please connect TRX" + (trxPortIndex+1) + " to RX" + (rxPortIndex+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[ActiveSites.GetLargestSite()], NO_SITES, UTL_VOID);
        return result;
    }
    
    // Test Scalar Path
    // Set Path
    THORRF.MeasurementPath = THORRF.ECBIT_21 + THORRF.ECBIT_22;
    THORRF.SetThorPortPath(trxPort);
    THORRF.SetThorPortPath(rxPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    // Source and Measure
    RF.SelectSetup("Source_Meas_B");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetSource(THORRF.Meas_B, sourceLevel, rfFreq);
    TIME.Wait(3 ms);
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel - 20 dB, rfFreq, resBW, average);
    RF.Prepare();
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    // Power Down
    RF.SetSource(THORRF.Meas_B, -100 dBm, rfFreq);
    TIME.Wait(3 ms);   
    // Datalog
    result = ThorDlog::Value(getTestId(TID_CHK_HPRF_TRX_H3, freqIndex), THORRF.Meas_B + THORRF.Meas_A, measPower, sourceLevel-40 dB, sourceLevel-30 dB, "dBm", \
        "TRX" + (trxPortIndex+1) + "-RX" + (rxPortIndex+1) + " Path", "FAIL");
        
    return result;
}

TMResultM ThorDCV::HPRF_RXCheck(const ThorPortS &hprfPort, const ThorPortS &rxPort) const
{
    UnsignedS const hprfPortIndex(THORRF.GetPortIndex(hprfPort));
    UnsignedS const rxPortIndex(THORRF.GetPortIndex(rxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower, measPin, measH2, measH3;
    FloatS rfFreq = 900 MHz, sourceLevel = 0 dBm, highPowerLevel = -10 dBm, resBW = 1 KHz;
    int freqIndex = 0;
    UnsignedS average = 10;
    
    // Prompt User
    StringS userMessage = "Please connect HPRF" + (hprfPortIndex+1) + " to RX" + (rxPortIndex+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }

    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[ActiveSites.GetLargestSite()], NO_SITES, UTL_VOID);
        return result;
    }
    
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

    if (hprfPortIndex == 0) { // Test HPRF1 only 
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
        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_H2, freqIndex), THORRF.Src_HP + THORRF.Meas_A, measH2, UTL_VOID, -70.0, "dBm", \
            "HPRF" + (hprfPortIndex+1) + "-RX" + (rxPortIndex+1) + " 2ndHarmonics", "FAIL"));
            
        // Test 3rd Harmonics
        // Set Path
        THORRF.MeasurementPath = THORRF.ECBIT_22;
        THORRF.UpdateThorPath();
        TIME.Wait(10 ms);
        // Source and Measure
        RF.SetSource(THORRF.Src_HP, highPowerLevel, rfFreq);
        TIME.Wait(3 ms);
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
        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_CHK_HPRF_H3, freqIndex), THORRF.Src_HP + THORRF.Meas_A, measH3, UTL_VOID, -70.0, "dBm", \
            "HPRF" + (hprfPortIndex+1) + "-RX" + (rxPortIndex+1) + " 3rdHarmonics", "FAIL"));
    }
    
    return result;
}

StringS ThorDCV::StripWhiteSpace(const StringS &inString) const
{
    const char *charInString = inString;
    std::string basicInString = charInString;
    basicInString.erase(remove_if(basicInString.begin(), basicInString.end(), ::isspace), basicInString.end());
    charInString = basicInString.c_str();
    return charInString;
}

StringS1D ThorDCV::Tokenize(const StringS &inString, boost::char_separator<char> sep) const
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

BoolS ThorDCV::ReadConfigFile(const BoolS &debug)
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

BoolS ThorDCV::ScalarSourceCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    // Perform Power Meter Measurement
    StringS userMessage;
    BoolS userResponse;
    Sites activeSites = ActiveSites;
    FloatS lowPowerLevel = 0 dBm, highPowerLevel = -40 dBm, measPower, loss, rfFreq;
    unsigned long rfFreqUnsigned;
 
    // HPRF
    if (thorPortType == HPRF) {
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to power meter for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        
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
                measPower = powerMeter.MeasurePowerDbm();
            }
            loss = lowPowerLevel - measPower;
            (THORRF.HPRFCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.HPRFCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
            
        // High Power Path
        // Set Path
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
                    measPower = powerMeter.MeasurePowerDbm();
                }
                RF.ReadPower(THORRF.Meas_A, measPIN, measPIN);
                loss = highPowerLevel - measPower;
                lossPIN = measPower - measPIN;
                if (SYS.TesterSimulated()) {
                    lossPIN = 50 dB;
                }
                (THORRF.HPRFPACalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
                (THORRF.HPRFPACalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
                (THORRF.HPRFPINCalfactor[thorPortIndex][rfFreqUnsigned]).loss = lossPIN;
                (THORRF.HPRFPINCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;  
            }
        }
        RF.DisableModulation(THORRF.Src_HP);
    } else if (thorPortType == TRX) {
        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to power meter for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        
        // Set Path
        THORRF.SetThorPortPath(thorPort);
        THORRF.UpdateThorPath();
        TIME.Wait(10 ms);
            
        // Select RF Setup
        RF.SelectSetup("Source_Meas_B");
            
        // Source & Measure through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < (trxScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            RF.SetSource(THORRF.Meas_B, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower = powerMeter.MeasurePowerDbm();
            }
            loss = lowPowerLevel - measPower;
            (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.TRXCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
        RF.Terminate(THORRF.Meas_B);
    }
    
    return true;
}

BoolS ThorDCV::ScalarMeasureCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    StringS userMessage;
    BoolS userResponse;
    FloatS rfFreq, resBW = 1 KHz;
    UnsignedS average = 10;
    FloatM measPower, sourceLevel = 0 dBm, loss;
    unsigned long rfFreqUnsigned;
    
    // HPRF
    if (thorPortType == HPRF) {
        // User Prompt
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to TRX1 for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        
        // Select RF Setup
        RF.SelectSetup("Source_Meas_B");
        RF.SelectSetup("Measure_Meas_A");
        
        // Set Path
        THORRF.HighPowerPath = THORRF.ECBIT_2;
        THORRF.SetThorPortPath(thorPort);
        THORRF.SetThorPortPath(TRX1);
        TIME.Wait(10 ms);
        
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            // H2
            // Set Path
            (THORRF.MeasurementPath).Erase();
            THORRF.UpdateThorPath();
            TIME.Wait(10 ms);
            // Source and Measure
            rfFreqUnsigned = 2 * (hprfScalarCalList[thorPortIndex][freqIndex]);
            rfFreq = 1.0 * rfFreqUnsigned;
            // Check Frequency       
            if (rfFreqUnsigned == 1800000000) {
                if (((THORRF.TRXCalfactor[0][rfFreqUnsigned]).exist).AnyEqual(false)) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "TRX1 H2 Calfactor does not exist! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                    return false;
                }
                RF.SetSource(THORRF.Meas_B, sourceLevel + (THORRF.TRXCalfactor[0][rfFreqUnsigned]).loss, rfFreq);
                TIME.Wait(10 ms);
                RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel - 6 dB, rfFreq, resBW, average);
                RF.Prepare();
                RF.StartMeasure(THORRF.Meas_A);
                RF.Wait(THORRF.Meas_A);
                RF.ReadPower(THORRF.Meas_A, measPower, measPower);
                RF.SetSource(THORRF.Meas_B, -100 dBm, rfFreq);
                loss = sourceLevel - measPower - throughLossList[rfFreqUnsigned];
                if (SYS.TesterSimulated()) {
                    loss = 11 dB;
                }
                (THORRF.HPRFH2Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).loss = loss;
                (THORRF.HPRFH2Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).exist = true;
            }

            // H3
            // Set Path
            THORRF.MeasurementPath = THORRF.ECBIT_22;
            THORRF.UpdateThorPath();
            TIME.Wait(10 ms);
            // Source and Measure
            rfFreqUnsigned = 3 * (hprfScalarCalList[thorPortIndex][freqIndex]);
            rfFreq = 1.0 * rfFreqUnsigned;
            // Check Frequency
            if (rfFreqUnsigned == 2700000000) {
                if (((THORRF.TRXCalfactor[0][rfFreqUnsigned]).exist).AnyEqual(false)) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "TRX1 H3 Calfactor does not exist! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
                    return false;
                }
                RF.SetSource(THORRF.Meas_B, sourceLevel + (THORRF.TRXCalfactor[0][rfFreqUnsigned]).loss, rfFreq);
                TIME.Wait(3 ms);
                RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel - 6 dB, rfFreq, resBW, average);
                RF.Prepare();
                RF.StartMeasure(THORRF.Meas_A);
                RF.Wait(THORRF.Meas_A);
                RF.ReadPower(THORRF.Meas_A, measPower, measPower);
                RF.SetSource(THORRF.Meas_B, -100 dBm, rfFreq);
                loss = sourceLevel - measPower - throughLossList[rfFreqUnsigned];
                if (SYS.TesterSimulated()) {
                    loss = 11 dB;
                }
                (THORRF.HPRFH3Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).loss = loss;
                (THORRF.HPRFH3Calfactor[thorPortIndex][hprfScalarCalList[thorPortIndex][freqIndex]]).exist = true;
            }
        }
        RF.Terminate(THORRF.Meas_B);
    } else if (thorPortType == RX) {
        // User Prompt
        userMessage = "Please connect RX" + (thorPortIndex+1) + " to HPRF1 for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
            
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
                return false;
            }
            RF.SetSource(THORRF.Src_LP, sourceLevel + (THORRF.HPRFCalfactor[0][rfFreqUnsigned]).loss, rfFreq);
            TIME.Wait(10 ms);
            RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, sourceLevel-25 dB, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_A);
            RF.Wait(THORRF.Meas_A);
            RF.ReadPower(THORRF.Meas_A, measPower, measPower);
            RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
            loss = sourceLevel - measPower - throughLossList[rfFreqUnsigned];
            if (SYS.TesterSimulated()) {
                loss = 35 dB;
            }
            (THORRF.RXCalfactor[thorPortIndex][rfFreqUnsigned]).loss = loss;
            (THORRF.RXCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
        RF.Terminate(THORRF.Src_LP);
    }
    
    return true;
}

SParamList ThorDCV::ReadSParamFile(const StringS &fileName)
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

BoolS ThorDCV::OnePortVectorCalibration(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    StringS userMessage;
    BoolS userResponse;
    Sites activeSites = ActiveSites;
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned numFreq;
    unsigned long rfFreqUnsigned; 

    // Set Path
    THORRF.HighPowerPath.Clear();
    THORRF.SetThorPortPath(thorPort);
    THORRF.UpdateThorPath();
    TIME.Wait(10 ms);
    
    // Measure One Port Vector
    FloatM1D shortMeas(2, 0.0), openMeas(2, 0.0), loadMeas(2, 0.0);
    shortMeas.SetValue(0, -1.0);
    openMeas.SetValue(0, 1.0);
    if (thorPortType == HPRF) {   // HPRF
        RF.SelectSetup("OnePort_Src_LP");
        numFreq = (hprfOnePortCalList[thorPortIndex]).size();
        FloatM2D shortMeasList(numFreq, 2), openMeasList(numFreq, 2), loadMeasList(numFreq, 2);

        // Short
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Short Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Short
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, shortMeas, shortMeas);
            shortMeasList.SetValue(freqIndex, shortMeas);
        }
            
        // Open
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Open Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Open
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, openMeas, openMeas);
            openMeasList.SetValue(freqIndex, openMeas);
        }
            
        // Load
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Load Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Load
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Src_LP, powerLevel + (THORRF.HPRFCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP);
            RF.Wait(THORRF.Src_LP);
            RF.Read1PortVector(THORRF.Src_LP, RF_VECTOR_CARTESIAN, loadMeas, loadMeas);
            loadMeasList.SetValue(freqIndex, loadMeas);
        }
        
        // Calculate One Port Error Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            (THORRF.HPRFOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).onePortErrorTerms = SOLTMATH.CalculateOnePortErrorTerms(shortReflCoefList[rfFreqUnsigned], \
                openReflCoefList[rfFreqUnsigned], shortMeasList[freqIndex], openMeasList[freqIndex], loadMeasList[freqIndex]);
            (THORRF.HPRFOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
    }  else if (thorPortType == TRX) {    // TRX
        RF.SelectSetup("OnePort_Meas_B");
        numFreq = (trxOnePortCalList[thorPortIndex]).size();   
        FloatM2D shortMeasList(numFreq, 2), openMeasList(numFreq, 2), loadMeasList(numFreq, 2);
            
        // Short
        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Short Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Short
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, shortMeas, shortMeas);
            shortMeasList.SetValue(freqIndex, shortMeas);
        }
            
        // Open
        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Open Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Open
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, openMeas, openMeas);
            openMeasList.SetValue(freqIndex, openMeas);
        }
            
        // Load
        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Load Standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Load
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            RF.SetMeasure1PortVector(THORRF.Meas_B, powerLevel + (THORRF.TRXCalfactor[thorPortIndex][freqIndex]).loss, rfFreq, 1 KHz, 10);
            RF.Prepare();
            RF.StartMeasure(THORRF.Meas_B);
            RF.Wait(THORRF.Meas_B);
            RF.Read1PortVector(THORRF.Meas_B, RF_VECTOR_CARTESIAN, loadMeas, loadMeas);
            loadMeasList.SetValue(freqIndex, loadMeas);
        }

        // Calculate One Port Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            (THORRF.TRXOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).onePortErrorTerms = SOLTMATH.CalculateOnePortErrorTerms(shortReflCoefList[rfFreqUnsigned], \
                openReflCoefList[rfFreqUnsigned], shortMeasList[freqIndex], openMeasList[freqIndex], loadMeasList[freqIndex]);
            (THORRF.TRXOnePortCalfactor[thorPortIndex][rfFreqUnsigned]).exist = true;
        }
    }
    
    return true;
}

BoolS ThorDCV::TwoPortsVectorCalibration(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
{
    ThorPortTypeS const thorPort1Type(THORRF.GetPortType(thorPort1));
    UnsignedS const thorPort1Index(THORRF.GetPortIndex(thorPort1));
    ThorPortTypeS const thorPort2Type(THORRF.GetPortType(thorPort2));
    UnsignedS const thorPort2Index(THORRF.GetPortIndex(thorPort2));

    StringS userMessage;
    BoolS userResponse;
    Sites activeSites = ActiveSites;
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
        





















        
        // Isolation
        // Prompt User
        userMessage = "Please connect Load to both HPRF" + (thorPort1Index+1) + " and TRX" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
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
        }
            
        // Through
        // Prompt User
        userMessage = "Please connect Through between HPRF" + (thorPort1Index+1) + " and TRX" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            RF.SetMeasure2PortVector(THORRF.Src_LP, THORRF.Meas_B, powerLevel + (THORRF.HPRFCalfactor[thorPort1Index][freqIndex]).loss, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(THORRF.Src_LP + THORRF.Meas_B);
            RF.Wait(THORRF.Src_LP + THORRF.Meas_B);
            RF.Read2PortVector(THORRF.Src_LP, THORRF.Meas_B, RF_VECTOR_CARTESIAN, sParamThrough, sParamThrough);
            sParamThroughList.SetValue(freqIndex, sParamThrough);
        }
        
        // Calculate Calfactors
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            (THORRF.HPRF_TRX_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).twoPortsErrorTerms = \
                SOLTMATH.CalculateTwoPortsErrorTerms(shortReflCoefList[rfFreqUnsigned], openReflCoefList[rfFreqUnsigned], throughSParamList[rfFreqUnsigned], \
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

        // Isolation
        // Prompt User
        userMessage = "Please connect Load to both TRX" + (thorPort1Index+1) + " and HPRF" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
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
            
        // Through
        // Prompt User
        userMessage = "Please connect Through between TRX" + (thorPort1Index+1) + " and HPRF" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return false;
        }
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
            (THORRF.TRX_HPRF_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).twoPortsErrorTerms = \
                SOLTMATH.CalculateTwoPortsErrorTerms(shortReflCoefList[rfFreqUnsigned], openReflCoefList[rfFreqUnsigned], throughSParamList[rfFreqUnsigned], \
                leakage21List[freqIndex], leakage12List[freqIndex], sParamThroughList[freqIndex], \
                (THORRF.TRXOnePortCalfactor[thorPort1Index][rfFreqUnsigned]).onePortErrorTerms, \
                (THORRF.HPRFOnePortCalfactor[thorPort2Index][rfFreqUnsigned]).onePortErrorTerms);
            (THORRF.TRX_HPRF_TwoPortsCalfactor[thorPort1Index][thorPort2Index][rfFreqUnsigned]).exist = true;
        }
    }

    return true;
}

BoolS ThorDCV::CompressASCIIToBinary(const StringS &fileName, const TMResultS &result) const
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

BoolS ThorDCV::SaveCalfactors(const TMResultM &result)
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

TMResultM ThorDCV::ScalarSourceVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    
    // Perform Power Meter Measurement
    StringS userMessage;
    BoolS userResponse;
    FloatS lowPowerLevel = 0 dBm, highPowerLevel = 15 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    if (thorPortType == HPRF) {   // HPRF
        UnsignedS numFreq = (hprfScalarCalList[thorPortIndex]).size();
        FloatM1D lowPowerMeas(numFreq), highPowerMeas(numFreq), pinMeas(numFreq);

        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to power meter for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
            
        // Source through frequencies
        FloatS powerMeterMeas;
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
                
            // Low Power Path
            THORRF.Source(thorPort, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                lowPowerMeas.SetValue(freqIndex, powerMeter.MeasurePowerDbm());
            }
                
            // High Power Path
            if (rfFreqUnsigned == 900000000) {

               //TODO.   cahce corrupted need to force change so PIN will get procesed
               //should probably be another enum member UTL_VOID and initalise it?
               pinMeas.SetValue(freqIndex, THORRF.Measure(thorPort, H2, -10, rfFreq));

                THORRF.Source(thorPort, highPowerLevel, rfFreq, 50 ms);
                TIME.Wait(3 ms);
                pinMeas.SetValue(freqIndex, THORRF.Measure(thorPort, PIN, highPowerLevel + 5 dB, rfFreq));
                if (!SYS.TesterSimulated()) {
                    highPowerMeas.SetValue(freqIndex, powerMeter.MeasurePowerDbm());
                } else {
                    highPowerMeas.SetValue(freqIndex, 15 dBm);
                    pinMeas.SetValue(freqIndex, 15 dBm);
                }
            }
        }

        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_LP, freqIndex), THORRF.Src_LP, lowPowerMeas[freqIndex], -1 dBm, 1 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " Low Power Path " + rfFreqUnsignedString, "FAIL"));
            if (rfFreqUnsigned == 900000000) {
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_HP, freqIndex), THORRF.Src_HP, highPowerMeas[freqIndex], 14 dBm, 16 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " High Power Path " + rfFreqUnsignedString, "FAIL"));
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_PIN, freqIndex), THORRF.Meas_A, pinMeas[freqIndex], 14 dBm, 16 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " PIN Path " + rfFreqUnsignedString, "FAIL"));
            }
        }
    } else if (thorPortType == TRX) {
        UnsignedS numFreq = (trxScalarCalList[thorPortIndex]).size();
        FloatM1D measPower(numFreq);

        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to power meter for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            THORRF.Source(thorPort, lowPowerLevel, rfFreq);
            TIME.Wait(3 ms);
            if (!SYS.TesterSimulated()) {
                measPower.SetValue(freqIndex, powerMeter.MeasurePowerDbm());
            }
        }
        
        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxScalarCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_TRX, freqIndex), THORRF.Meas_B, measPower[freqIndex], -1 dBm, 1 dBm, "dBm", "TRX" + (thorPortIndex+1) + " Path " + rfFreqUnsignedString , "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCV::ScalarMeasureVerify(const ThorPortS &thorPort)
{
    ThorPortTypeS const thorPortType(THORRF.GetPortType(thorPort));
    UnsignedS const thorPortIndex(THORRF.GetPortIndex(thorPort));

    TMResultM result(TM_NOTEST);
    StringS userMessage;
    BoolS userResponse;
    FloatS powerLevel = 0 dBm, rfFreq;
    unsigned long rfFreqUnsigned;
    FloatM measPower, h2Meas, h3Meas;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    if (thorPortType == HPRF) {   // HPRF
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to TRX1 for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            // Check frequency is 900MHz
            rfFreqUnsigned = hprfScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (rfFreqUnsigned == 900000000) {
                // H2
                THORRF.Source(TRX1, powerLevel, 2*rfFreq);
                TIME.Wait(3 ms);
                h2Meas = THORRF.Measure(thorPort, H2, powerLevel + 3 dB, rfFreq) + throughLossList[2*rfFreqUnsigned];
                if (SYS.TesterSimulated()) {
                    h2Meas = 0 dBm;
                }
                THORRF.Source(TRX1, -100 dBm, 2*rfFreq);
                // Datalog
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H2, freqIndex), THORRF.Meas_A, h2Meas, -1 dBm, 1 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " H2 Path " + rfFreqUnsignedString, "FAIL"));
            
                // H3
                THORRF.Source(TRX1, powerLevel, 3*rfFreq);
                TIME.Wait(3 ms);
                h3Meas = THORRF.Measure(thorPort, H3, powerLevel + 3 dB, rfFreq) + throughLossList[3*rfFreqUnsigned];
                if (SYS.TesterSimulated()) {
                    h3Meas = 0 dBm;
                }
                THORRF.Source(TRX1, -100 dBm, 3*rfFreq);
                // Datalog
                result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_H3, freqIndex), THORRF.Meas_A, h3Meas, -1 dBm, 1 dBm, "dBm", "HPRF" + (thorPortIndex+1) + " H3 Path " + rfFreqUnsignedString, "FAIL"));
            }
        }
    } else if (thorPortType == RX) {
        // User Prompt
        userMessage = "Please connect RX" + (thorPortIndex+1) + " to HPRF1 for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
            
        // Source and Measure
        for (UnsignedS freqIndex = 0; freqIndex < (rxScalarCalList[thorPortIndex]).size(); ++freqIndex) {
            rfFreqUnsigned = rxScalarCalList[thorPortIndex][freqIndex];
            rfFreq = 1.0 * rfFreqUnsigned;
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            THORRF.Source(HPRF1, powerLevel, rfFreq);
            TIME.Wait(10 ms);
            measPower = THORRF.Measure(thorPort, SCALAR, powerLevel + 10 dB, rfFreq, 1 KHz, 10) + throughLossList[rfFreqUnsigned];
            if (SYS.TesterSimulated()) {
                measPower = 0 dBm;
            }
            THORRF.Source(HPRF1, -100 dBm, rfFreq);
                
            // Datalog
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_RX, freqIndex), THORRF.Meas_A, measPower, -1 dBm, 1 dBm, "dBm", "RX" + (thorPortIndex+1) + " Path " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCV::ShortVerify(const ThorPortS &thorPort)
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
            
        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Short standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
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
        userResponse = promptYesNo(userMessage);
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

TMResultM ThorDCV::OpenVerify(const ThorPortS &thorPort)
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
        userResponse = promptYesNo(userMessage);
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
        userResponse = promptYesNo(userMessage);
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

TMResultM ThorDCV::LoadVerify(const ThorPortS &thorPort)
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
        FloatM2D loadMeas(numFreq, 2);

        // Prompt User
        userMessage = "Please connect HPRF" + (thorPortIndex+1) + " to Load standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfOnePortCalList[thorPortIndex][freqIndex];
            loadMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                loadMeas.SetValue(freqIndex, 0, -30 dB);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_LOAD, freqIndex), THORRF.Src_LP, loadMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", "HPRF" + (thorPortIndex+1) + " Load Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPortType == TRX) {   // TRX
        UnsignedS numFreq = (trxOnePortCalList[thorPortIndex]).size();
        FloatM2D loadMeas(numFreq, 2);

        // Prompt User
        userMessage = "Please connect TRX" + (thorPortIndex+1) + " to Load standard for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Source through frequencies
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxOnePortCalList[thorPortIndex][freqIndex];
            loadMeas.SetValue(freqIndex, THORRF.Measure1PortVector(thorPort, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxOnePortCalList[thorPortIndex][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            if (SYS.TesterSimulated()) {
                loadMeas.SetValue(freqIndex, 0, -30 dB);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_MAG_LOAD, freqIndex), THORRF.Meas_B, loadMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", "TRX" + (thorPortIndex+1) + " Load Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCV::IsolationVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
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

        // Prompt User
        userMessage = "Please connect Load to both HPRF" + (thorPort1Index+1) + " and TRX" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S11, freqIndex), THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S21, freqIndex), THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][2], UTL_VOID, -30 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S21 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S12, freqIndex), THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][4], UTL_VOID, -30 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S12 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_ISO_S22, freqIndex), THORRF.Src_LP + THORRF.Meas_B, isolationMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Isolation S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {     // TRX-HPRF
        numFreq = (trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D isolationMeas(numFreq, 8);

        // Prompt User
        userMessage = "Please connect Load to both TRX" + (thorPort1Index+1) + " and HPRF" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S11, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S21, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][2], UTL_VOID, -30 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S21 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S12, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][4], UTL_VOID, -30 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S12 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_ISO_S22, freqIndex), THORRF.Meas_B + THORRF.Src_LP, isolationMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Isolation S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCV::ThroughVerify(const ThorPortS &thorPort1, const ThorPortS &thorPort2)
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

        // Prompt User
        userMessage = "Please connect Through between HPRF" + (thorPort1Index+1) + " and TRX" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            throughMeas.SetValue(freqIndex, THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D throughSParam(8), throughS11(2), throughS21(2), throughS12(2), throughS22(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = hprfTrxTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            // Through
            throughSParam = throughSParamList[rfFreqUnsigned];
            throughS11 = CONV.CartesianToPolar(throughSParam.Slice(0, 1));
            throughS11[0] = CONV.MagRatioTodB(throughS11[0]);
            throughS21 = CONV.CartesianToPolar(throughSParam.Slice(2, 3));
            throughS21[0] = CONV.MagRatioTodB(throughS21[0]);
            throughS12 = CONV.CartesianToPolar(throughSParam.Slice(4, 5));
            throughS12[0] = CONV.MagRatioTodB(throughS12[0]);
            throughS22 = CONV.CartesianToPolar(throughSParam.Slice(6, 7));
            throughS22[0] = CONV.MagRatioTodB(throughS22[0]);
            if (SYS.TesterSimulated()) {
                throughMeas.SetValue(freqIndex, 0, -30 dB);
                throughMeas.SetValue(freqIndex, 2, throughS21[0]);
                throughMeas.SetValue(freqIndex, 3, throughS21[1]);
                throughMeas.SetValue(freqIndex, 4, throughS12[0]);
                throughMeas.SetValue(freqIndex, 5, throughS12[1]);
                throughMeas.SetValue(freqIndex, 6, -30 dB);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S11, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S21, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][2], throughS21[0]-1.5 dB, throughS21[0]+1.5 dB, "dB", \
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_PHASE_S21, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][3], throughS21[1]-10, throughS21[1]+10, "degree", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S21 Phase " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S12, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][4], throughS12[0]-1.5 dB, throughS12[0]+1.5 dB, "dB", \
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_PHASE_S12, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][5], throughS12[1]-10, throughS12[1]+10, "degree", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S12 Phase " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_THRU_MAG_S22, freqIndex), THORRF.Src_LP + THORRF.Meas_B, throughMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "HPRF" + (thorPort1Index+1) + "-TRX" + (thorPort2Index+1) + " Through S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {     // TRX-HPRF
        numFreq = (trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index]).size();
        FloatM2D throughMeas(numFreq, 8);

        // Prompt User
        userMessage = "Please connect Through between TRX" + (thorPort1Index+1) + " and HPRF" + (thorPort2Index+1) + " for " + THORRF.getSiteText(ActiveSites.GetText());
        userResponse = promptYesNo(userMessage);
        if (!userResponse) {
            return result;
        }
        // Measure Two Ports Vector
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreq = 1.0 * trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            throughMeas.SetValue(freqIndex, THORRF.Measure2PortsVector(thorPort1, thorPort2, powerLevel, rfFreq, RF_VECTOR_LOG_POLAR, 1 KHz, 10));
        }
        
        // Datalog
        FloatS1D throughSParam(8), throughS11(2), throughS21(2), throughS12(2), throughS22(2);
        for (UnsignedS freqIndex = 0; freqIndex < numFreq; ++freqIndex) {
            rfFreqUnsigned = trxHprfTwoPortsCalList[thorPort1Index][thorPort2Index][freqIndex];
            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
            rfFreqUnsignedString = rfFreqUnsignedChar;
            // Through
            throughSParam = throughSParamList[rfFreqUnsigned];
            throughS11 = CONV.CartesianToPolar(throughSParam.Slice(0, 1));
            throughS11[0] = CONV.MagRatioTodB(throughS11[0]);
            throughS21 = CONV.CartesianToPolar(throughSParam.Slice(2, 3));
            throughS21[0] = CONV.MagRatioTodB(throughS21[0]);
            throughS12 = CONV.CartesianToPolar(throughSParam.Slice(4, 5));
            throughS12[0] = CONV.MagRatioTodB(throughS12[0]);
            throughS22 = CONV.CartesianToPolar(throughSParam.Slice(6, 7));
            throughS22[0] = CONV.MagRatioTodB(throughS22[0]);
            if (SYS.TesterSimulated()) {
                throughMeas.SetValue(freqIndex, 0, -30 dB);
                throughMeas.SetValue(freqIndex, 2, throughS21[0]);
                throughMeas.SetValue(freqIndex, 3, throughS21[1]);
                throughMeas.SetValue(freqIndex, 4, throughS12[0]);
                throughMeas.SetValue(freqIndex, 5, throughS12[1]);
                throughMeas.SetValue(freqIndex, 6, -30 dB);
            }
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S11, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][0], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S11 Magnitude " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S21, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][2], throughS21[0]-1.5 dB, throughS21[0]+1.5 dB, "dB", \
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_PHASE_S21, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][3], throughS21[1]-10, throughS21[1]+10, "degree", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S21 Phase " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S12, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][4], throughS12[0]-1.5 dB, throughS12[0]+1.5 dB, "dB", \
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
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_PHASE_S12, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][5], throughS12[1]-10, throughS12[1]+10, "degree", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S12 Phase " + rfFreqUnsignedString, "FAIL"));
            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_THRU_MAG_S22, freqIndex), THORRF.Meas_B + THORRF.Src_LP, throughMeas[freqIndex][6], UTL_VOID, -20 dB, "dB", \
                "TRX" + (thorPort1Index+1) + "-HPRF" + (thorPort2Index+1) + " Through S22 Magnitude " + rfFreqUnsignedString, "FAIL"));
        }
    }
    
    return result;
}

TMResultM ThorDCV::HarmonicsPathPCBCheck(const UnsignedS &portIndex)
{
    TMResultM result(TM_NOTEST);
    FloatM measPower;
    FloatS rfFreq = 900 MHz, powerLevel = 0 dBm, resBW = 1 KHz;
    int freqIndex = 1;   // representing 900 MHz
    UnsignedS average = 10;
    
    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[ActiveSites.GetLargestSite()], \
            NO_SITES, UTL_VOID);
        return result;
    }
    
    // Get Port Name
    StringS portName;
    switch (portIndex) {
        case 0:
            portName = "J7";
            THORRF.MeasurementPath = THORRF.ECBIT_21;
            break;
        case 1:
            portName = "J12";
            (THORRF.MeasurementPath).Erase();
            break;
        case 2:
            portName = "J15";
            THORRF.MeasurementPath = THORRF.ECBIT_22;
            break;
    }
    
    // Prompt User
    StringS userMessage = "Please connect RF Port " + THORRF.Meas_A.GetResourceInstance() + " to PCB J3 port and RF Port " + \
        THORRF.Src_LP.GetResourceInstance() + " to PCB " + portName + " port";
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }
    
    // Set Path
    THORRF.UpdateThorPath();
    
    // RF Source & Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, powerLevel + 3 dB, rfFreq, resBW, average);
    RF.SetSource(THORRF.Src_LP, powerLevel, rfFreq);
    RF.Prepare();
    TIME.Wait(3 ms);
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    
    // Datalog
    return (ThorDlog::Value(getTestId(TID_MEAS_A_PATH, freqIndex), THORRF.Meas_A, measPower, powerLevel-6 dB, powerLevel, "dBm", "MEAS_A port to " + portName + " port", "FAIL"));
}

TMResultM ThorDCV::RXPathPCBCheck(const ThorPortS &rxPort)
{
    UnsignedS const rxPortIndex(THORRF.GetPortIndex(rxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower;
    FloatS rfFreq = 900 MHz, powerLevel = 0 dBm, resBW = 1 KHz;
    int freqIndex = 1;   // representing 900 MHz
    UnsignedS average = 10;
    
    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone[ActiveSites.GetLargestSite()], \
            NO_SITES, UTL_VOID);
        return result;
    }
    
    // Get Port Name
    StringS portName;
    switch (rxPortIndex) {
        case 0:
            portName = "J1";
            break;
        case 1:
            portName = "J5";
            break;
        case 2:
            portName = "J10";
            break;
        case 3:
            portName = "J13";
            break;
        case 4:
            portName = "J16";
            break;
        case 5:
            portName = "J19";
            break;
        case 6:
            portName = "J23";
            break;
        case 7:
            portName = "J27";
            break;
        case 8:
            portName = "J2";
            break;
        case 9:
            portName = "J6";
            break;
        case 10:
            portName = "J11";
            break;
        case 11:
            portName = "J14";
            break;
        case 12:
            portName = "J17";
            break;
        case 13:
            portName = "J20";
            break;
        case 14:
            portName = "J24";
            break;
        case 15:
            portName = "J30";
            break;
    }
    
    // Prompt User
    StringS userMessage = "Please connect RF Port " + THORRF.Meas_A.GetResourceInstance() + " to PCB J3 port and RF Port " + \
        THORRF.Src_LP.GetResourceInstance() + " to PCB " + portName + " port";
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }
    
    // Set Path
    THORRF.SetThorPortPath(rxPort);
    THORRF.MeasurementPath = THORRF.ECBIT_21 + THORRF.ECBIT_22;
    THORRF.UpdateThorPath();
    
    // RF Source & Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, powerLevel + 3 dB, rfFreq, resBW, average);
    RF.SetSource(THORRF.Src_LP, powerLevel, rfFreq);
    RF.Prepare();
    TIME.Wait(3 ms);
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    
    // Datalog
    return (ThorDlog::Value(getTestId(TID_MEAS_A_RX, freqIndex), THORRF.Meas_A, measPower, powerLevel-6 dB, powerLevel, "dBm", "MEAS_A port to RX" + \
        (rxPortIndex+1) + " port", "FAIL"));
}

TMResultM ThorDCV::TRXPathPCBCheck(const ThorPortS &trxPort)
{
    UnsignedS const trxPortIndex(THORRF.GetPortIndex(trxPort));

    TMResultM result(TM_NOTEST);
    FloatM measPower;
    FloatS rfFreq = 900 MHz, powerLevel = 0 dBm, resBW = 1 KHz;
    int freqIndex = 1;   // representing 900 MHz
    UnsignedS average = 10;
    
    // Check Initialization
    if (!THORRF.initDone[ActiveSites.GetLargestSite()]) {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = instName + " has not been initialized!!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), THORRF.initDone, NO_SITES, UTL_VOID);
        return result;
    }
    
    // Get Port Name
    StringS portName;
    switch (trxPortIndex) {
        case 0:
            portName = "J18";
            break;
        case 1:
            portName = "J21";
            break;
        case 2:
            portName = "J25";
            break;
        case 3:
            portName = "J31";
            break;
    }
    
    // Prompt User
    StringS userMessage = "Please connect RF Port " + THORRF.Meas_A.GetResourceInstance() + " to PCB J4 port and RF Port " + \
        THORRF.Src_LP.GetResourceInstance() + " to PCB " + portName + " port";
    BoolS userResponse = promptYesNo(userMessage);
    if (!userResponse) {
        return result;
    }
    
    // Set Path
    THORRF.SetThorPortPath(trxPort);
    THORRF.UpdateThorPath();
    
    // RF Source & Measure
    RF.SelectSetup("Source_Src_LP");
    RF.SelectSetup("Measure_Meas_A");
    RF.SetMeasure(THORRF.Meas_A, RF_SCALAR, powerLevel + 3 dB, rfFreq, resBW, average);
    RF.SetSource(THORRF.Src_LP, powerLevel, rfFreq);
    RF.Prepare();
    TIME.Wait(3 ms);
    RF.StartMeasure(THORRF.Meas_A);
    RF.Wait(THORRF.Meas_A);
    RF.ReadPower(THORRF.Meas_A, measPower, measPower);
    
    // Power Down
    RF.SetSource(THORRF.Src_LP, -100 dBm, rfFreq);
    TIME.Wait(3 ms);
    
    // Datalog
    return (ThorDlog::Value(getTestId(TID_MEAS_B_B, freqIndex), THORRF.Meas_A, measPower, powerLevel-6 dB, powerLevel, "dBm", "MEAS_B port to MEAS_B_" + \
        (trxPortIndex+1) + " port", "FAIL"));
}

TMResultM ThorDCV::Checker()
{
    TMResultM result(TM_NOTEST), lastResult(TM_NOTEST), localResult;
    StringS userInput;
    
    // Set Active Sites to where Thor boxes are detected
    RunTime.SetActiveSites(THORRF.thorPresentSites);

    // Datalog Header
    PrintDatalogHeader();
    
    // Site Iteration
    Sites activeSites = ActiveSites;
    for (SiteIter siteIter = activeSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (promptYesNo("Do you want to run Checker on " + THORRF.getSiteText(siteIter.GetText()) + "?")) {
            THORRF.EnableSites(currSite);
            RunTime.SetActiveSites(currSite);

            // HPRF to TRX Check
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                localResult = HPRF_TRXCheck(hprfPort, trxPort);
                if (localResult == TM_NOTEST) {
                    return result;
                }
                result = ThorDlog::AccumulateResults(result, localResult);
                TIME.Wait(10 ms);
                if (result[currSite] == TM_FAIL) {
                    userInput = promptYesNoRedo("Diagnostic fail. Do you still want to continue?");
                    if (userInput == "N" || userInput == "n") {
                        return result;
                    } else if (userInput == "R" || userInput == "r") {
                        result = lastResult;
                        --portIndex;
                    }
                }
                lastResult = result;
            }

            // HPRF to RX Check
            ThorPortS hprfPort = GetThorPort(HPRF, 0);
            for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                ThorPortS rxPort = GetThorPort(RX, portIndex);
                localResult = HPRF_RXCheck(hprfPort, rxPort);
                if (localResult == TM_NOTEST) {
                    return result;
                }
                result = ThorDlog::AccumulateResults(result, localResult);
                TIME.Wait(10 ms);
                if (result[currSite] == TM_FAIL) {
                    userInput = promptYesNoRedo("Diagnostic fail. Do you still want to continue?");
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
    }
    
    RunTime.SetActiveSites(activeSites);
    THORRF.EnableSites(activeSites);
    
    return result;
}

namespace {

typedef struct {
    unsigned long freqLow;
    unsigned long freqHigh;
    double limitLow;   // limits in dB
    double limitHigh;
} limitStruct;

// Given a frequency, return the datalog limits associated with that
// frequency.  The frequency ranges and limits come from SPR179321.
// In case of overlapping frequency ranges, this function will return the
// limits for the lowest matching frequency range.
// In case of no matching frequency range, limits of +1 and -1 will be
// returned, thus guaranteeing a datalog failure.
void getCalLimits(unsigned long freq, double& lowLim, double& highLim)
{
    static limitStruct calLimits[] = {
        {         0, 2000000000, -0.5,  4.0},
        {2000000000, 4000000000,  2.5,  5.5},
        {4000000000, 6000000000,  3.5,  6.5},
    };
    static unsigned const numRanges = sizeof(calLimits) / sizeof(calLimits[0]);

    lowLim  =  1.0;
    highLim = -1.0;
    for (unsigned i=0; i<numRanges; ++i) {
        if ((freq >= calLimits[i].freqLow) && (freq <= calLimits[i].freqHigh)) {
            lowLim  = calLimits[i].limitLow;
            highLim = calLimits[i].limitHigh;
            break;
        }
    }
    return;
}

}

TMResultM ThorDCV::Calibrate()
{
    TMResultM result(TM_NOTEST), lastResult(TM_NOTEST);
    unsigned long rfFreqUnsigned;
    StringS userInput;
    char rfFreqUnsignedChar[11];
    StringS rfFreqUnsignedString;
    
    // Set Active Sites to where Thor boxes are detected
    RunTime.SetActiveSites(THORRF.thorPresentSites);
    
    // Read Config File
    BoolS readConfigSuccess = ReadConfigFile();
    if (!readConfigSuccess) {
        return result;
    }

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
    
    // Setup Power Meter
    if (!SYS.TesterSimulated()) {
        powerMeter.OpenPowerMeter();
        powerMeter.Init();
        TIME.Wait(10 ms);
        if (!powerMeter.isConnected()) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Power Meter is not connected! Calibration will not be performed!", UTL_VOID, NO_SITES, UTL_VOID);
            return result;
        }
    }

    // Datalog Header
    PrintDatalogHeader();
    
    // Site Iteration
    BoolS calDone;
    FloatM1D e00Polar, e11Polar, e10e01Polar, e30Polar, e_03Polar, e22Polar, e10e32Polar, e_11Polar, e_23e_01Polar;
    Sites activeSites = ActiveSites;
    for (SiteIter siteIter = activeSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        
        if (promptYesNo("Do you want to run Calibration on " + THORRF.getSiteText(siteIter.GetText()) + "?")) {
            THORRF.EnableSites(currSite);
            RunTime.SetActiveSites(currSite);
        
            // Scalar Source Calibration
            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxScalarCalList[portIndex].size() > 0) { 
                    calDone = ScalarSourceCalibration(trxPort);
                    if (!calDone) {
                        return result;
                    }
                    // Datalog
                    // FloatS lowerLimit(-0.5dB), upperLimit(6dB); Not used
                    for (UnsignedS freqIndex = 0; freqIndex < (trxScalarCalList[portIndex]).size(); ++freqIndex) {
                        rfFreqUnsigned = trxScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        double loLim = 0.0;
                        double hiLim = 0.0;
                        getCalLimits(rfFreqUnsigned, loLim, hiLim);
                        double dlogValSim = 0.0;
                        if (SYS.TesterSimulated())
                            dlogValSim = (hiLim - loLim)/2.0 + loLim;
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_TRX, freqIndex), THORRF.Meas_B,
                            ((SYS.TesterSimulated()) ? dlogValSim  : (THORRF.TRXCalfactor[portIndex][rfFreqUnsigned]).loss),
                            loLim dB, hiLim dB, "dB", \
                            "TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                    }
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfScalarCalList[portIndex].size() > 0) { 
                    calDone = ScalarSourceCalibration(hprfPort);
                    if (!calDone) {
                        return result;
                    }
                    // Datalog
                    // FloatS lowerLimit(-0.5dB), upperLimit(6dB); not used
                    for (UnsignedS freqIndex = 0; freqIndex < (hprfScalarCalList[portIndex]).size(); ++freqIndex) {
                        rfFreqUnsigned = hprfScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        double loLim = 0.0;
                        double hiLim = 0.0;
                        getCalLimits(rfFreqUnsigned, loLim, hiLim);
                        double dlogValSim = 0.0;
                        if (SYS.TesterSimulated())
                            dlogValSim = (hiLim - loLim)/2.0 + loLim;
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_LP, freqIndex), THORRF.Src_LP,
                            (SYS.TesterSimulated() ? dlogValSim : THORRF.HPRFCalfactor[portIndex][rfFreqUnsigned].loss),
                            loLim dB, hiLim, "dB", \
                            "HPRF" + (portIndex+1) + " Low Power Path Freq " + rfFreqUnsignedString, "FAIL"));
                        if (rfFreqUnsigned == 900000000) { 
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_HP, freqIndex), THORRF.Src_HP, (THORRF.HPRFPACalfactor[portIndex][rfFreqUnsigned]).loss, -54 dB, -34 dB, "dB", \
                                "HPRF" + (portIndex+1) + " High Power Path Freq " + rfFreqUnsignedString, "FAIL")); 
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_HPRF_PIN, freqIndex), THORRF.Meas_A, (THORRF.HPRFPINCalfactor[portIndex][rfFreqUnsigned]).loss, 45 dB, 55 dB, "dB", \
                                "HPRF" + (portIndex+1) + " PIN Path Freq " + rfFreqUnsignedString, "FAIL")); 
                        }
                    }
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
        
            // Scalar Measure Calibration
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfScalarCalList[portIndex].size() > 0) {
                    if (find(hprfScalarCalList[portIndex].begin(), hprfScalarCalList[portIndex].end(), 900000000) != hprfScalarCalList[portIndex].end()) {
                        calDone = ScalarMeasureCalibration(hprfPort);
                        if (!calDone) {
                            return result;
                        }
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
            }
            // RX
            for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                ThorPortS rxPort = GetThorPort(RX, portIndex);
                if (rxScalarCalList[portIndex].size() > 0) { 
                    calDone = ScalarMeasureCalibration(rxPort);
                    if (!calDone) {
                        return result;
                    }
                    // Datalog
                    for (UnsignedS freqIndex = 0; freqIndex < (rxScalarCalList[portIndex]).size(); ++freqIndex) {
                        rfFreqUnsigned = rxScalarCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_SCALAR_RX, freqIndex), THORRF.Meas_A, (THORRF.RXCalfactor[portIndex][rfFreqUnsigned]).loss, 30 dB, 45 dB, "dB", \
                            "RX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL")); 
                    }
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
        
            // One Port Vector Calibration
            // HPRF
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfOnePortCalList[portIndex].size() > 0) { 
                    calDone = OnePortVectorCalibration(hprfPort);
                    if (!calDone) {
                        return result;
                    }
                    // Datalog
                    for (UnsignedS freqIndex = 0; freqIndex < (hprfOnePortCalList[portIndex]).size(); ++freqIndex) {
                        rfFreqUnsigned = hprfOnePortCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        e00Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00);
                        e11Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11);
                        e10e01Polar = CONV.CartesianToPolar((THORRF.HPRFOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01);
                        if (SYS.TesterSimulated()) {
                            e10e01Polar.SetValue(0, 0.9);
                        }
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E00, freqIndex), THORRF.Src_LP, e00Polar[0], 0.0, 0.6, "", \
                            "e00 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E11, freqIndex), THORRF.Src_LP, e11Polar[0], 0.0, 0.6, "", \
                            "e11 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_MAG_E10E01, freqIndex), THORRF.Src_LP, e10e01Polar[0], 0.1, 1.0, "", \
                            "e10e01 Mag HPRF" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                    }
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxOnePortCalList[portIndex].size() > 0) { 
                    calDone = OnePortVectorCalibration(trxPort);
                    if (!calDone) {
                        return result;
                    }
                    // Datalog
                    for (UnsignedS freqIndex = 0; freqIndex < (trxOnePortCalList[portIndex]).size(); ++freqIndex) {
                        rfFreqUnsigned = trxOnePortCalList[portIndex][freqIndex];
                        sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                        rfFreqUnsignedString = rfFreqUnsignedChar;
                        e00Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e00);
                        e11Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e11);
                        e10e01Polar = CONV.CartesianToPolar((THORRF.TRXOnePortCalfactor[portIndex][rfFreqUnsigned]).onePortErrorTerms.e10e01);
                        if (SYS.TesterSimulated()) {
                            e10e01Polar.SetValue(0, 0.9);
                        }
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E00, freqIndex), THORRF.Meas_B, e00Polar[0], 0.0, 0.6, "", \
                            "e00 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E11, freqIndex), THORRF.Meas_B, e11Polar[0], 0.0, 0.6, "", \
                            "e11 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_MAG_E10E01, freqIndex), THORRF.Meas_B, e10e01Polar[0], 0.1, 1.0, "", \
                            "e10e01 Mag TRX" + (portIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                    }
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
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
        
            // Two Ports Vector Calibration
            // HPRF-TRX
            for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    if (hprfTrxTwoPortsCalList[hprfIndex][trxIndex].size() > 0) {
                        calDone = TwoPortsVectorCalibration(hprfPort, trxPort);
                        if (!calDone) {
                            return result;
                        }
                        // Datalog
                        for (UnsignedS freqIndex = 0; freqIndex < (hprfTrxTwoPortsCalList[hprfIndex][trxIndex]).size(); ++freqIndex) {
                            rfFreqUnsigned = hprfTrxTwoPortsCalList[hprfIndex][trxIndex][freqIndex];
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            e30Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e30);
                            e_03Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_03);
                            e22Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e22);
                            e10e32Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e10e32);
                            if (SYS.TesterSimulated()) {
                                e10e32Polar.SetValue(0, 0.9);
                            }
                            e_11Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_11);
                            e_23e_01Polar = CONV.CartesianToPolar((THORRF.HPRF_TRX_TwoPortsCalfactor[hprfIndex][trxIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01);
                            if (SYS.TesterSimulated()) {
                                e_23e_01Polar.SetValue(0, 0.9);
                            }
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E30, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e30Polar[0], 0.0, 0.3, "", \
                                "e30 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E03, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_03Polar[0], 0.0, 0.3, "", \
                                "e_03 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E22, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e22Polar[0], 0.0, 0.6, "", \
                                "e22 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E10E32, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e10e32Polar[0], 0.1, 1.0, "", \
                                "e10e32 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E11, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_11Polar[0], 0.0, 0.6, "", \
                                "e_11 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_HPRF_TRX_MAG_E23E01, freqIndex), THORRF.Src_LP + THORRF.Meas_B, e_23e_01Polar[0], 0.1, 1.0, "", \
                                "e_23e_01 Mag HPRF" + (hprfIndex+1) + "-TRX" + (trxIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        }
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --trxIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
            // TRX-HPRF
            for (UnsignedS trxIndex = 0; trxIndex < 4; ++trxIndex) {
                for (UnsignedS hprfIndex = 0; hprfIndex < 4; ++hprfIndex) {
                    ThorPortS trxPort = GetThorPort(TRX, trxIndex);
                    ThorPortS hprfPort = GetThorPort(HPRF, hprfIndex);
                    if (trxHprfTwoPortsCalList[trxIndex][hprfIndex].size() > 0) {
                        calDone = TwoPortsVectorCalibration(trxPort, hprfPort);
                        if (!calDone) {
                            return result;
                        }
                        // Datalog
                        for (UnsignedS freqIndex = 0; freqIndex < (trxHprfTwoPortsCalList[trxIndex][hprfIndex]).size(); ++freqIndex) {
                            rfFreqUnsigned = trxHprfTwoPortsCalList[trxIndex][hprfIndex][freqIndex];
                            sprintf(rfFreqUnsignedChar, "%lu", rfFreqUnsigned);
                            rfFreqUnsignedString = rfFreqUnsignedChar;
                            e30Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e30);
                            e_03Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_03);
                            e22Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e22);
                            e10e32Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e10e32);
                            if (SYS.TesterSimulated()) {
                                e10e32Polar.SetValue(0, 0.9);
                            }
                            e_11Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_11);
                            e_23e_01Polar = CONV.CartesianToPolar((THORRF.TRX_HPRF_TwoPortsCalfactor[trxIndex][hprfIndex][rfFreqUnsigned]).twoPortsErrorTerms.e_23e_01);
                            if (SYS.TesterSimulated()) {
                                e_23e_01Polar.SetValue(0, 0.9);
                            }
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E30, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e30Polar[0], 0.0, 0.3, "", \
                                "e30 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E03, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_03Polar[0], 0.0, 0.3, "", \
                                "e_03 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E22, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e22Polar[0], 0.0, 0.6, "", \
                                "e22 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E10E32, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e10e32Polar[0], 0.1, 1.0, "", \
                                "e10e32 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E11, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_11Polar[0], 0.0, 0.6, "", \
                                "e_11 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                            result = ThorDlog::AccumulateResults(result, ThorDlog::Value(getTestId(TID_TRX_HPRF_MAG_E23E01, freqIndex), THORRF.Meas_B + THORRF.Src_LP, e_23e_01Polar[0], 0.1, 1.0, "", \
                                "e_23e_01 Mag TRX" + (trxIndex+1) + "-HPRF" + (hprfIndex+1) + " Freq " + rfFreqUnsignedString, "FAIL"));
                        }
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Calibration fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --hprfIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
        
            // Store Calibration Data
            calDone = SaveCalfactors(result);
            if (!calDone) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Fail to write calibration factors to file!", UTL_VOID, NO_SITES, UTL_VOID);
                return result;
            }
        }
    }
    if (!SYS.TesterSimulated()) {
        powerMeter.ClosePowerMeter();
    }
    RunTime.SetActiveSites(activeSites);
    THORRF.EnableSites(activeSites);
    
    return result;
}

TMResultM ThorDCV::Verify()
{
    TMResultM result(TM_NOTEST), lastResult(TM_NOTEST), localResult;
    StringS userInput;
    
    // Set Active Sites to where Thor boxes are detected
    RunTime.SetActiveSites(THORRF.thorPresentSites);
    
    // Read Config File
    BoolS readConfigSuccess = ReadConfigFile();
    if (!readConfigSuccess) {
        return result;
    }
    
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

    // Datalog Header
    PrintDatalogHeader();
    
    // Site Iteration
    Sites activeSites = ActiveSites;
    for (SiteIter siteIter = activeSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        
        if (promptYesNo("Do you want to run Verification on " + THORRF.getSiteText(siteIter.GetText()) + "?")) {
            THORRF.EnableSites(currSite);
            RunTime.SetActiveSites(currSite);
    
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
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
            // TRX
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxScalarCalList[portIndex].size() > 0) { 
                    localResult = ScalarSourceVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
            }
            // RX
            for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
                ThorPortS rxPort = GetThorPort(RX, portIndex);
                if (rxScalarCalList[portIndex].size() > 0) {
                    localResult = ScalarMeasureVerify(rxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
            // Load
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS hprfPort = GetThorPort(HPRF, portIndex);
                if (hprfOnePortCalList[portIndex].size() > 0) {
                    localResult = LoadVerify(hprfPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] ==  TM_FAIL) {
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
            // Load
            for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
                ThorPortS trxPort = GetThorPort(TRX, portIndex);
                if (trxOnePortCalList[portIndex].size() > 0) {
                    localResult = LoadVerify(trxPort);
                    if (localResult == TM_NOTEST) {
                        return result;
                    }
                    result = ThorDlog::AccumulateResults(result, localResult);
                    TIME.Wait(10 ms);
                    if (result[currSite] == TM_FAIL) {
                        userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --trxIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --trxIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --hprfIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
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
                        TIME.Wait(10 ms);
                        if (result[currSite] == TM_FAIL) {
                            userInput = promptYesNoRedo("Verification fail. Do you still want to continue?");
                            if (userInput == "N" || userInput == "n") {
                                return result;
                            } else if (userInput == "R" || userInput == "r") {
                                result = lastResult;
                                --hprfIndex;
                            }
                        }
                        lastResult = result;
                    }
                }
            }
        }
    }
    if (!SYS.TesterSimulated()) {
        powerMeter.ClosePowerMeter();
    }
    RunTime.SetActiveSites(activeSites);
    THORRF.EnableSites(activeSites);
    
    return result;
}

TMResultM ThorDCV::PCBChecker()
{
    TMResultM result(TM_NOTEST), lastResult(TM_NOTEST), localResult;
    StringS userInput;
    
    // Initialize THOR
    Initialize(false);
    RunTime.SetActiveSites(THORRF.thorPresentSites);
    
    // MEAS_PIN, MEAS_2H and MEAS_3H Ports Check
    for (UnsignedS portIndex = 0; portIndex < 3; ++portIndex) {
        localResult = HarmonicsPathPCBCheck(portIndex);
        if (localResult == TM_NOTEST) {
            return result;
        }
        result = ThorDlog::AccumulateResults(result, localResult);
        if (result.AnyEqual(TM_FAIL)) {
            userInput = promptYesNoRedo("PCB Checker fail. Do you still want to continue?");
            if (userInput == "N" || userInput == "n") {
                return result;
            } else if (userInput == "R" || userInput == "r") {
                result = lastResult;
                --portIndex;
            }
        }
        lastResult = result;
    }
    
    // RX Ports Check
    for (UnsignedS portIndex = 0; portIndex < 16; ++portIndex) {
        ThorPortS rxPort = GetThorPort(RX, portIndex);
        localResult = RXPathPCBCheck(rxPort);
        if (localResult == TM_NOTEST) {
            return result;
        }
        result = ThorDlog::AccumulateResults(result, localResult);
        if (result.AnyEqual(TM_FAIL)) {
            userInput = promptYesNoRedo("PCB Checker fail. Do you still want to continue?");
            if (userInput == "N" || userInput == "n") {
                return result;
            } else if (userInput == "R" || userInput == "r") {
                result = lastResult;
                --portIndex;
            }
        }
        lastResult = result;
    }
    
    // MEAS_B Ports Check
    for (UnsignedS portIndex = 0; portIndex < 4; ++portIndex) {
        ThorPortS trxPort = GetThorPort(TRX, portIndex);
        localResult = TRXPathPCBCheck(trxPort);
        if (localResult == TM_NOTEST) {
            return result;
        }
        result = ThorDlog::AccumulateResults(result, localResult);
        if (result.AnyEqual(TM_FAIL)) {
            userInput = promptYesNoRedo("PCB Checker fail. Do you still want to continue?");
            if (userInput == "N" || userInput == "n") {
                return result;
            } else if (userInput == "R" || userInput == "r") {
                result = lastResult;
                --portIndex;
            }
        }
        lastResult = result;
    }
    
    return result;
}

// This function is only supported n application program. It is not updated to work with Smc+
TMResultM ThorDCV::ResetRelayCounter()
{
    TMResultM result(TM_NOTEST);

    // Disclaimer
    IO.Print(IO.Stdout, "\nWarning! Resetting Relay Counter can only be done by authorized personnel! \n");
    IO.Print(IO.Stdout, "When unsure, enter 'n' at the next prompt to cancel this operation.\n");
    IO.Print(IO.Stdout, "Answering 'y' means that you are fully responsible to enter accurate information.\n");
    IO.Print(IO.Stdout, "Failing to do so will result in undesired behavior.\n");
    
    StringS userInput("");
    UnsignedS attempt = 0;
    do {
        if (attempt > 0) {
            if (userInput != "y" && userInput != "n") {
                IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
            }
        }
        IO.Print(IO.Stdout, "Enter 'y' to continue, 'n' to cancel\n");
        TIME.Wait(10 ms);
        IO.Scan(IO.Stdin, "%s", userInput);
        ++attempt;
    } while (userInput != "y" && userInput != "n");
    if (userInput == "n") {
        return result;
    }
    
    BoolS additionalRelayChanged;
    do {
        additionalRelayChanged = false;
        
        // Which Sites?
        attempt = 0;
        StringS siteSelect;
        IO.Print(IO.Stdout, "\nPlease enter which ThorRF sites the relay change occured on.\n");
        do {
            if (attempt > 0) {
                if (siteSelect != "SITE_1" && siteSelect != "SITE_2" && siteSelect != "SITE_3" && siteSelect != "SITE_4" && siteSelect != "SITE_5" && siteSelect != "SITE_6" && siteSelect != "SITE_7" && siteSelect != "SITE_8") {
                    IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
                }
            }
            IO.Print(IO.Stdout, "Enter 'SITE_1', 'SITE_2', 'SITE_3', 'SITE_4', 'SITE_5', 'SITE_6', 'SITE_7' or 'SITE_8'\n");
            TIME.Wait(10 ms);
            IO.Scan(IO.Stdin, "%s", siteSelect);
            ++attempt;
        } while (siteSelect != "SITE_1" && siteSelect != "SITE_2" && siteSelect != "SITE_3" && siteSelect != "SITE_4" && siteSelect != "SITE_5" && siteSelect != "SITE_6" && siteSelect != "SITE_7" && siteSelect != "SITE_8");
    
        // Set Mux Control
        SITE currSite(NO_SITES);
        if (siteSelect == "SITE_1") {
            currSite = SITE_1;
        } else if (siteSelect == "SITE_2") {
            currSite = SITE_2;
        } else if (siteSelect == "SITE_3") {
            currSite = SITE_3;
        } else if (siteSelect == "SITE_4") {
            currSite = SITE_4;
        } else if (siteSelect == "SITE_5") {
            currSite = SITE_5;
        } else if (siteSelect == "SITE_6") {
            currSite = SITE_6;
        } else if (siteSelect == "SITE_7") {
            currSite = SITE_7;
        } else if (siteSelect == "SITE_8") {
            currSite = SITE_8;
        }
        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        int enclosure_index = (currSite - SITE_1);
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10 ms);
    
        // Which Relay?
        attempt = 0;
        StringS relaySelect;
        IO.Print(IO.Stdout, "\nPlease enter which relay was changed on " + siteSelect + ".\n");
        do {
            if (attempt > 0) {
                if (relaySelect != "SW1" && relaySelect != "SW2" && relaySelect != "SW3" && relaySelect != "ALL") {
                    IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
                }
            }
            IO.Print(IO.Stdout, "Enter 'SW1', 'SW2' or 'SW3'\n");
            TIME.Wait(10 ms);
            IO.Scan(IO.Stdin, "%s", relaySelect);
            ++attempt;
        } while (relaySelect != "SW1" && relaySelect != "SW2" && relaySelect != "SW3" && relaySelect != "ALL");
    
        // Reset Relay
        UnsignedS1D resetWrite(4, 0);
        // SW1
        if (relaySelect == "SW1" || relaySelect == "ALL") {
            UnsignedS1D sw1Read(4);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
            TIME.Wait(10 ms);
            std::cout << "SW1 Last Cycle Count for " << siteSelect << " = " << \
                (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0] << std::endl;
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, resetWrite);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
            THORRF.sw1Count[currSite] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
            if (THORRF.sw1Count[currSite] != 0) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Relay Count SW1 on EEPROM for " + siteSelect, UTL_VOID, NO_SITES, UTL_VOID);
            }
            std::cout << "SW1 Count for " << siteSelect << " after reset = " << THORRF.sw1Count[currSite] << std::endl;
        } 
        // SW2
        if (relaySelect == "SW2" || relaySelect == "ALL") {
            UnsignedS1D sw2Read(4);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
            TIME.Wait(10 ms);
            std::cout << "SW2 Last Cycle Count for " << siteSelect << " = " << \
                (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0] << std::endl;
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, resetWrite);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
            THORRF.sw2Count[currSite] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
            if (THORRF.sw2Count[currSite] != 0) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Relay Count SW2 on EEPROM for " + siteSelect, UTL_VOID, NO_SITES, UTL_VOID);
            }
            std::cout << "SW2 Count for " << siteSelect << " after reset = " << THORRF.sw2Count[currSite] << std::endl;
        } 
        // SW3
        if (relaySelect == "SW3" || relaySelect == "ALL") {
            UnsignedS1D sw3Read(4);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
            TIME.Wait(10 ms);
            std::cout << "SW3 Last Cycle Count for " << siteSelect << " = " << \
                (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0] << std::endl;
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, resetWrite);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
            THORRF.sw3Count[currSite] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
            if (THORRF.sw3Count[currSite] != 0) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Relay Count SW3 on EEPROM for " + siteSelect, UTL_VOID, NO_SITES, UTL_VOID);
            }
            std::cout << "SW3 Count for " << siteSelect << " after reset = " << THORRF.sw3Count[currSite] << std::endl;
        }
    
        // Update Result
        result[currSite] = TM_PASS;
        
        // Additional Relay?
        attempt = 0;
        StringS additionalRelay;
        IO.Print(IO.Stdout, "\nIs there additional relay that was changed?\n");
        do {
            if (attempt > 0) {
                if (additionalRelay != "yes" && additionalRelay != "no") {
                    IO.Print(IO.Stdout, "Invalid entry. Please try again.\n");
                }
            }
            IO.Print(IO.Stdout, "Enter 'yes' or 'no'\n");
            TIME.Wait(10 ms);
            IO.Scan(IO.Stdin, "%s", additionalRelay);
            ++attempt;
        } while (additionalRelay != "yes" && additionalRelay != "no");
        
        if (additionalRelay == "yes") {
            additionalRelayChanged = true;
        } else if (additionalRelay == "no") {
            additionalRelayChanged = false;
        }
    } while (additionalRelayChanged);
    
    return result;
}

// This function is only supported in SMC+. It should not be called from application program.
TMResultM ThorDCV::ResetSwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */, int resetValue)
{
    // initialize the result to pass
    TMResultM result(TM_PASS);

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

    UnsignedS attempt = 0;
    StringS switchCountStr;
    int switchCount(0);
    bool isDigit(true);
    IO.Print(IO.Stdout, "\nPlease enter a new count (between 0 and %d) for %s\n", THORRF.relayLifeCount, relaySelect);
    do {
        
        if (attempt > 0) {
            if (switchCount < 0 || switchCount > THORRF.relayLifeCount || !isDigit) {
                IO.Print(IO.Stdout, "Invalid switch count. Please try again.\n");
            }
        }
        IO.Print(IO.Stdout, "Enter count or hit return for 0\n");
        TIME.Wait(10 ms);
        switchCountStr.Clear();
        IO.Scan(IO.Stdin, "%s", switchCountStr);

        std::string const countStr(switchCountStr);
        isDigit = true;
        switchCount = 0;
        if ( ! countStr.empty()) {
            for (size_t i(0); i < countStr.size(); ++i) {
                if ( ! isdigit(countStr.c_str()[i]))
                    isDigit = false;
            }
            if (isDigit)
                switchCount = atoi(countStr.c_str());
        }
        ++attempt;
    } while (switchCount < 0 || switchCount > THORRF.relayLifeCount || ! isDigit);

    // since it is called from SMC+, site string is already set
    StringS siteSelect = THORRF.getSiteStr();

    // Set Mux Control
    SITE currSite(SITE_1); // only site1 is supported in SMC+
    int enclosure_index = (currSite - SITE_1);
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

    // Reset Switch 
    UnsignedS1D resetWrite(4, 0);
    resetWrite[3] = (switchCount >> 24) & 0xFF;
    resetWrite[2] = (switchCount >> 16) & 0xFF;
    resetWrite[1] = (switchCount >> 8)  & 0xFF;
    resetWrite[0] = (switchCount >> 0)  & 0xFF;
#if 0
    // keep this code for debugging
    std::cout << "switchCount = 0x" << std::hex << switchCount << std::dec << std::endl;
    std::cout << "resetWrite=" << resetWrite << std::endl;
    std::cout << "resetWrite[0]=" << resetWrite[0]
        << ", resetWrite[1]=" << resetWrite[1]
        << ", resetWrite[2]=" << resetWrite[2]
        << ", resetWrite[3]=" << resetWrite[3]
        << std::endl;
#endif

    // SW1
    if (relaySelect == "SW1") {
        UnsignedS1D sw1Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        TIME.Wait(10 ms);
        std::cout << "SW1 Last Cycle Count = " << \
            (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        THORRF.sw1Count[currSite] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
        if (!SYS.TesterSimulated() && THORRF.sw1Count[currSite] != switchCount) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW1 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW1 Count after reset = " << (SYS.TesterSimulated() ? switchCount : THORRF.sw1Count[currSite]) << std::endl<<std::endl;
    } 
    // SW2
    if (relaySelect == "SW2") {
        UnsignedS1D sw2Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        TIME.Wait(10 ms);
        std::cout << "SW2 Last Cycle Count = " << \
            (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        THORRF.sw2Count[currSite] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
        if (!SYS.TesterSimulated() && THORRF.sw2Count[currSite] != switchCount) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW2 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW2 Count after reset = " << (SYS.TesterSimulated() ? switchCount : THORRF.sw2Count[currSite]) << std::endl<<std::endl;
    } 
    // SW3
    if (relaySelect == "SW3") {
        UnsignedS1D sw3Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        TIME.Wait(10 ms);
        std::cout << "SW3 Last Cycle Count = " << \
            (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0] << std::endl;
        SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, resetWrite);
        TIME.Wait(10 ms);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        THORRF.sw3Count[currSite] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
        if (!SYS.TesterSimulated() && THORRF.sw3Count[currSite] != switchCount) {
            result[currSite] = TM_FAIL;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Resetting Switch Count SW3 on EEPROM for Enclosure " + enclosureNum, UTL_VOID, NO_SITES, UTL_VOID);
        }
        std::cout << "SW3 Count after reset = " << (SYS.TesterSimulated() ? switchCount : THORRF.sw3Count[currSite]) << std::endl<<std::endl;
    }

    return result;
}

TMResultM ThorDCV::DisplaySwitchCounter(int rackNum /* 1-2 */, int enclosureNum /* 1-4 */, int switchNum /* 1-3 */)
{
    TMResultM result(TM_PASS);
    // since it is called from SMC+, site string is already set
    StringS siteSelect = THORRF.getSiteStr();

    int enclosure_index(0);
    // Set Mux Control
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
    int count(0);
    switch (switchNum) {
    case 1: {
        relaySelect = "SW1";
        UnsignedS1D sw1Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        count = ((sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0]);
        break;
    }
    case 2: {
        relaySelect = "SW2";
        UnsignedS1D sw2Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        count = ((sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0]);

        break;
    }
    case 3: {
        relaySelect = "SW3";
        UnsignedS1D sw3Read(4);
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        count = ((sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0]);
        break;
    }
    default:
        break; // should not happened
    }

    std::cout << relaySelect << " Count = " << count << std::endl;
    if (count > THORRF.relayWarningCount) {
        std::cout << "NOTICE! Relay " << relaySelect << " on Thor Rack #" << rackNum << " Enclosure #" << enclosureNum << " has switched " << count << " times and ";
        if (count < THORRF.relayLifeCount) {
            std::cout << "is nearing ";
        } else {
            std::cout << "has exceeded ";
        }
        std::cout << "the recommended switch count maximum of " << THORRF.relayLifeCount << "." << std::endl;
        std::cout << "Please replace it as soon as possible!" << std::endl;
    }

    return result;
}

const std::string & ThorDCV::getInstallThorCfgPath() const
{
    return installThorCfgPath;
}

void ThorDCV::setFirstResetSwCounterSmc(bool flag)
{
    firstResetSwCounterSmc = flag;
}

bool ThorDCV::getFirstResetSwCounterSmc() const
{
    return firstResetSwCounterSmc;
}

void ThorDCV::setEnableResetSwCounterSmc(bool flag)
{
    enableResetSwCounterSmc = flag;
}

bool ThorDCV::getEnableResetSwCounterSmc() const
{
    return enableResetSwCounterSmc;
}

