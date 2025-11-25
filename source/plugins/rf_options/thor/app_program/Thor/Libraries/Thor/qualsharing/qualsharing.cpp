#include "thor.h"
#include "ecbit.h"
#include "HPRF_AppSupport.h"  // for HPRF_HWSupport

using namespace LTXC;
using namespace HPRF_APPSUPPORT;

StringS thorDriverVersion = "20220201 - Shared";
const unsigned maxFreqInterpolation = 100000000;

namespace {
    bool hp46_license_exist(false);
}

ScalarLoss::ScalarLoss() {
//    loss.Resize(4);
//    exist.Resize(4);    
}

PORTTYPE ThorRFPort::GetPortType()
{
    return portType;
}

UnsignedS ThorRFPort::GetPortIndex()
{
    return portIndex;
}

std::ostream &operator << (std::ostream &o, ThorRFPort &thorPort)
{
    std::string portTypeString;
    switch (thorPort.GetPortType()) {
        case HPRF:
            portTypeString = "HPRF";
            break;
        case TRX:
            portTypeString = "TRX";
            break;
        case RX:
            portTypeString = "RX";
            break;
    }
    
    return o << portTypeString << thorPort.GetPortIndex()+1;
}

bool ThorRFPort::operator == (const ThorRFPort &otherPort)
{
    return ((portType == otherPort.portType) && (portIndex == otherPort.portIndex));
}

bool ThorRFPort::operator != (const ThorRFPort &otherPort)
{
    return ((portType != otherPort.portType) || (portIndex != otherPort.portIndex));
}

std::ostream &operator << (std::ostream &o, const ThorPortTypeS &mode)
{
    if (mode == HPRF) {
        return o << "THOR_PORT_HPRF";
    } else if (mode == RX) {
        return o << "THOR_PORT_RX";
    } else if (mode == TRX) {
        return o << "THOR_PORT_TRX";
    } else {
        return o << "THOR_PORT_UNKNOWN";
    }
}

std::ostream &operator << (std::ostream &o, const ThorMeasureTypeS &mode)
{
    if (mode == SCALAR) {
        return o << "THOR_MEASURE_SCALAR";
    } else if (mode == PIN) {
        return o << "THOR_MEASURE_PIN";
    } else if (mode == H2) {
        return o << "THOR_MEASURE_H2";
    } else if (mode == H3) {
        return o << "THOR_MEASURE_H3";
    } else {
        return o << "THOR_MEASURE_UNKNOWN";
    }
}

ThorRF::ThorRF()
{
    loadCalfiles = true;
    ARRAY_SIZE = 1000;
    calFilePath = "/opt/ltx_nic/calfiles/ThorCalibration/";
    relayWriteTimeInterval = 300;
    relayWarningCount = 9750000;
    relayLifeCount = 10000000;
    maxHPRFLevel = 39dBm;  // default level below which license is not required
    maxMsrLevel = 46;
}

BoolS ThorRF::Initialize()
{ 

    // Thor Inventory
    std::cout << std::endl << "Thor Inventory:" << std::endl;
    // Read Thor TIB Serial Number
    thorTIBSerialNumber = ReadThorTIBSerialNumber();
    if (thorTIBSerialNumber.Length() == 0){
        return initDone;
    }  
    
    if (thorTIBVersion == "TIB2") {
        Adapterboard TIB2adapterboard = Adapterboard::Find("Thor_4_Sites_TIB2");
        if (TIB2adapterboard.Valid()) {
	          TestProg.SetActiveAdapterboard("Thor_4_Sites_TIB2");
        }
        EEPROM_CTRL_C = "EEPROM_CTRL_C";
        EEPROM_CTRL_D = "EEPROM_CTRL_D";
    }
    
    // Initialize member variables
    ECBIT_1 = "ECBIT_1";
    ECBIT_2 = "ECBIT_2";
    ECBIT_3 = "ECBIT_3";
    ECBIT_4 = "ECBIT_4";
    ECBIT_5 = "ECBIT_5";
    ECBIT_6 = "ECBIT_6";
    ECBIT_7 = "ECBIT_7";
    ECBIT_8 = "ECBIT_8"; 
    ECBIT_9 = "ECBIT_9";
    ECBIT_10 = "ECBIT_10";
    ECBIT_11 = "ECBIT_11";
    ECBIT_12 = "ECBIT_12";
    ECBIT_13 = "ECBIT_13";
    ECBIT_14 = "ECBIT_14";
    ECBIT_15 = "ECBIT_15";
    ECBIT_16 = "ECBIT_16";
    ECBIT_17 = "ECBIT_17";
    ECBIT_18 = "ECBIT_18";
    ECBIT_19 = "ECBIT_19";
    ECBIT_20 = "ECBIT_20";
    ECBIT_21 = "ECBIT_21";
    ECBIT_22 = "ECBIT_22";
    ECBIT_23 = "ECBIT_23";
    ECBIT_24 = "ECBIT_24";
    ECBIT_25 = "ECBIT_25";    
    EEPROM_CTRL_A = "EEPROM_CTRL_A";
    EEPROM_CTRL_B = "EEPROM_CTRL_B";
    
    std::cout << std::endl << "Thor Driver Version: " << thorDriverVersion << std::endl;
    
    // Check adapterboard to determine number of Thor Modules needed
    numThorModule = 0;
    PinML all_pins;
    Adapterboard CheckThorPins = Adapterboard::Find("SingleSite");
    if (CheckThorPins.Valid()) {
        all_pins = CheckThorPins.GetPinList();
    }
    else {
        std::cout << std::endl << "One Site Adapterboard Named SingleSite Not Detected" << std::endl;    
        return false;
    }
    
    for (int numPins = 0; numPins < all_pins.GetNumPins(); ++numPins) {
        StringS tempPinName = all_pins[numPins].GetName();
        if(tempPinName == "ThorEnable") {
            ++numThorModule;
            ThorEnable = "ThorEnable";
            Src_HP = "Src_HP";
            Src_LP = "Src_LP";
            Meas_A = "Meas_A";
            Meas_B = "Meas_B";
            ThorEnable_List += ThorEnable;
            Src_HP_List += Src_HP;
            Src_LP_List += Src_LP;
            Meas_A_List += Meas_A;
            Meas_B_List += Meas_B;
            DefineRFSetupNames(numThorModule);
        }
        if(tempPinName == "ThorEnable_2") {
            ++numThorModule;
            ThorEnable_2 = "ThorEnable_2";
            Src_HP_2 = "Src_HP_2";
            Src_LP_2 = "Src_LP_2";
            Meas_A_2 = "Meas_A_2";
            Meas_B_2 = "Meas_B_2";
            ThorEnable_List += ThorEnable_2;
            Src_HP_List += Src_HP_2;
            Src_LP_List += Src_LP_2;
            Meas_A_List += Meas_A_2;
            Meas_B_List += Meas_B_2;
            DefineRFSetupNames(numThorModule);
        }
        if(tempPinName == "ThorEnable_3") {
            ++numThorModule;
            ThorEnable_3 = "ThorEnable_3";
            Src_HP_3 = "Src_HP_3";
            Src_LP_3 = "Src_LP_3";
            Meas_A_3 = "Meas_A_3";
            Meas_B_3 = "Meas_B_3";
            ThorEnable_List += ThorEnable_3;
            Src_HP_List += Src_HP_3;
            Src_LP_List += Src_LP_3;
            Meas_A_List += Meas_A_3;
            Meas_B_List += Meas_B_3;
            DefineRFSetupNames(numThorModule);
        }
        if(tempPinName == "ThorEnable_4") {
            ++numThorModule;
            ThorEnable_4 = "ThorEnable_4";
            Src_HP_4 = "Src_HP_4";
            Src_LP_4 = "Src_LP_4";
            Meas_A_4 = "Meas_A_4";
            Meas_B_4 = "Meas_B_4";
            ThorEnable_List += ThorEnable_4;
            Src_HP_List += Src_HP_4;
            Src_LP_List += Src_LP_4;
            Meas_A_List += Meas_A_4;
            Meas_B_List += Meas_B_4;
            DefineRFSetupNames(numThorModule);
        }                
    }
    
    std::cout << std::endl << "Based on Adapterboard, Number of Thor Enclosures Required: " << numThorModule << std::endl;

    sw1LastState.Resize(numThorModule);
    sw2LastState.Resize(numThorModule);
    sw3LastState.Resize(numThorModule);
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        sw1LastState[thorIter] = "UTL_VOID";
        sw2LastState[thorIter] = "UTL_VOID";
        sw3LastState[thorIter] = "UTL_VOID";
    }
    sw1Count.Resize(numThorModule);
    sw2Count.Resize(numThorModule);
    sw3Count.Resize(numThorModule);
  
    // RF Setups
    SetupRF();
    
    IntS thorPresentCheck;
    // Read Thor Module Serial Number
    thorSerialNumber = ReadThorModuleSerialNumber();
    thorPresentCheck = 0;
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        if (thorSerialNumber[thorIter].Length() > 0) {
            ++thorPresentCheck;
        }
    }
        
    if(thorPresentCheck == numThorModule) {
        // All thor module serial numbers required by program have been found
        // Continue with initialization
    } else {
        // Unable to read Thor Module Serial Numbers for required enclosures
        std::cout << std::endl << "Unable to read required Thor Module serial numbers, exiting Initialization" << std::endl;
        initDone = false;
        return initDone;
    }
       
    // Read Switch Counters
    ReadSwitchCounters();

    // Enable Write to all Thor
    EnableAllEnclosures();
    TIME.Wait(10ms);

    // Initialize ECBIT Module
    ResetEcbit();
    TIME.Wait(5ms);

    // Check ECBIT Revision and powering up Thor
    std::cout << std::endl << "Powering up Thor...." << std::endl;
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        EnableEnclosure(thorIter);
        // Context based switching to identified bus for enclosure access based on last EnableSites()
        HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;
        TIME.Wait(10ms);
        UnsignedS ecbitRev = ECBIT_BUS0.GetRev();
        if (ecbitRev >= 9) {
            ECBIT_BUS0.Set(ECBIT_25);
            TIME.Wait(10ms);
            std::cout << "Thor Enclosure " << thorIter+1 << " is powered up" << std::endl;
        }
        // else {
        //     std::cout << "Thor Enclosure " << thorIter+1 << " driver is outdated! " << "Thor Enclosure " << thorIter+1 << " needed for program.  Exiting initialization" << std::endl;
        //     CBIT.Open(ThorEnable_List[thorIter]);   // TODO: Need better solution
        //     initDone = false;
        //     return initDone;
        // }
    }
    
    PowerSupplyEnable = ECBIT_25;

    // Enable Write to all Thor
    EnableAllEnclosures();
    
    // Loading Thor Calfactor
    if (loadCalfiles) {
        initDone = ReadCalfactor();
        if(!initDone) {
           std::cout << "Unable to read cal factors for required Thor Enclosure(s)" << std::endl;
           return initDone;
        }
    } else {
        initDone = true;
    }
    
    // Initialization Done
    std::cout << "Thor initialization completed for " << numThorModule << " Thor Enclosures" << std::endl;
       
    // Start Timer for Relay Write
    TIME.StartTimer();
    
    return initDone;
}

BoolS ThorRF::AcquireHighPowerLicense(const FloatM &rfLevel)
{

    BoolS status(true);
    
    if (rfLevel.AnyGreater(maxHPRFLevel) && (hp46_license_exist == false)) {
        if (hp46_license_exist == false) {
            if (RunTime.TestAndCheckoutLicense("THR_HP46")) {
                maxHPRFLevel = 46dBm;
                std::cout << std::endl << "THR_HP46 license found" << std::endl;
            } 
	    else {
                status = false;
                ERR.ReportError(ERR_GENERIC_CRITICAL, "THR_HP46 license is not available!", UTL_VOID, NO_SITES, UTL_VOID);
            }
	}
    }
    return status;
}

void ThorRF::DefineRFSetupNames(const IntS thorEnclosureNumber)
{

    if(thorEnclosureNumber == 1) {
        Source_Src_HP_Setup.Resize(4);
        CWPulse_Src_HP_Wave.Resize(4);
        Source_Src_LP_Setup.Resize(4);
        Source_Src_LP_Mod_Setup.Resize(4);
        Source_Src_LP_Two_Tones_Setup.Resize(4);
        Source_Src_LP_Two_Tones_CW_Mod_Setup.Resize(4);
        Source_Src_LP_Two_Tones_Mod_Setup.Resize(4);
        Source_Meas_B_Setup.Resize(4);
        Source_Meas_B_Mod_Setup.Resize(4);
        Source_Meas_B_Two_Tones_Setup.Resize(4);
        Source_Meas_B_Two_Tones_CW_Mod_Setup.Resize(4);
        Source_Meas_B_Two_Tones_Mod_Setup.Resize(4);
        Measure_Src_LP_Setup.Resize(4);
        Measure_Meas_A_Setup.Resize(4);
        Measure_Meas_B_Setup.Resize(4);
        OnePort_Src_LP_Setup.Resize(4);
        OnePort_Meas_B_Setup.Resize(4);

        Source_Src_HP_Setup[0] = "Source_Src_HP";
        CWPulse_Src_HP_Wave[0] = "CWPulse_Src_HP";
        Source_Src_LP_Setup[0] = "Source_Src_LP";
        Source_Src_LP_Mod_Setup[0] = "Source_Src_LP_Mod";
        Source_Src_LP_Two_Tones_Setup[0] = "Source_Src_LP_Two_Tones";
        Source_Src_LP_Two_Tones_CW_Mod_Setup[0] = "Source_Src_LP_Two_Tones_CW_Mod";
        Source_Src_LP_Two_Tones_Mod_Setup[0] = "Source_Src_LP_Two_Tones_Mod";
        Source_Meas_B_Setup[0] = "Source_Meas_B";
        Source_Meas_B_Mod_Setup[0] = "Source_Meas_B_Mod";
        Source_Meas_B_Two_Tones_Setup[0] = "Source_Meas_B_Two_Tones";
        Source_Meas_B_Two_Tones_CW_Mod_Setup[0] = "Source_Meas_B_Two_Tones_CW_Mod";
        Source_Meas_B_Two_Tones_Mod_Setup[0] = "Source_Meas_B_Two_Tones_Mod";
        Measure_Src_LP_Setup[0] = "Measure_Src_LP";
        Measure_Meas_A_Setup[0] = "Measure_Meas_A";
        Measure_Meas_B_Setup[0] = "Measure_Meas_B";
        OnePort_Src_LP_Setup[0] = "OnePort_Src_LP";
        OnePort_Meas_B_Setup[0] = "OnePort_Meas_B";
    }
    
    if(thorEnclosureNumber == 2) {
        Source_Src_HP_Setup[1] = "Source_Src_HP_2";
        CWPulse_Src_HP_Wave[1] = "CWPulse_Src_HP_2";
        Source_Src_LP_Setup[1] = "Source_Src_LP_2";
        Source_Src_LP_Mod_Setup[1] = "Source_Src_LP_Mod_2";
        Source_Src_LP_Two_Tones_Setup[1] = "Source_Src_LP_Two_Tones_2";
        Source_Src_LP_Two_Tones_CW_Mod_Setup[1] = "Source_Src_LP_Two_Tones_CW_Mod_2";
        Source_Src_LP_Two_Tones_Mod_Setup[1] = "Source_Src_LP_Two_Tones_Mod_2";
        Source_Meas_B_Setup[1] = "Source_Meas_B_2";
        Source_Meas_B_Mod_Setup[1] = "Source_Meas_B_Mod_2";
        Source_Meas_B_Two_Tones_Setup[1] = "Source_Meas_B_Two_Tones_2";
        Source_Meas_B_Two_Tones_CW_Mod_Setup[1] = "Source_Meas_B_Two_Tones_CW_Mod_2";
        Source_Meas_B_Two_Tones_Mod_Setup[1] = "Source_Meas_B_Two_Tones_Mod_2";
        Measure_Src_LP_Setup[1] = "Measure_Src_LP_2";
        Measure_Meas_A_Setup[1] = "Measure_Meas_A_2";
        Measure_Meas_B_Setup[1] = "Measure_Meas_B_2";
        OnePort_Src_LP_Setup[1] = "OnePort_Src_LP_2";
        OnePort_Meas_B_Setup[1] = "OnePort_Meas_B_2";    
    }
    
    if(thorEnclosureNumber == 3) {
        Source_Src_HP_Setup[2] = "Source_Src_HP_3";
        CWPulse_Src_HP_Wave[2] = "CWPulse_Src_HP_3";
        Source_Src_LP_Setup[2] = "Source_Src_LP_3";
        Source_Src_LP_Mod_Setup[2] = "Source_Src_LP_Mod_3";
        Source_Src_LP_Two_Tones_Setup[2] = "Source_Src_LP_Two_Tones_3";
        Source_Src_LP_Two_Tones_CW_Mod_Setup[2] = "Source_Src_LP_Two_Tones_CW_Mod_3";
        Source_Src_LP_Two_Tones_Mod_Setup[2] = "Source_Src_LP_Two_Tones_Mod_3";
        Source_Meas_B_Setup[2] = "Source_Meas_B_3";
        Source_Meas_B_Mod_Setup[2] = "Source_Meas_B_Mod_3";
        Source_Meas_B_Two_Tones_Setup[2] = "Source_Meas_B_Two_Tones_3";
        Source_Meas_B_Two_Tones_CW_Mod_Setup[2] = "Source_Meas_B_Two_Tones_CW_Mod_3";
        Source_Meas_B_Two_Tones_Mod_Setup[2] = "Source_Meas_B_Two_Tones_Mod_3";
        Measure_Src_LP_Setup[2] = "Measure_Src_LP_3";
        Measure_Meas_A_Setup[2] = "Measure_Meas_A_3";
        Measure_Meas_B_Setup[2] = "Measure_Meas_B_3";
        OnePort_Src_LP_Setup[2] = "OnePort_Src_LP_3";
        OnePort_Meas_B_Setup[2] = "OnePort_Meas_B_3";    
    }
    
    if(thorEnclosureNumber == 4) {
        Source_Src_HP_Setup[3] = "Source_Src_HP_4";
        CWPulse_Src_HP_Wave[3] = "CWPulse_Src_HP_4";
        Source_Src_LP_Setup[3] = "Source_Src_LP_4";
        Source_Src_LP_Mod_Setup[3] = "Source_Src_LP_Mod_4";
        Source_Src_LP_Two_Tones_Setup[3] = "Source_Src_LP_Two_Tones_4";
        Source_Src_LP_Two_Tones_CW_Mod_Setup[3] = "Source_Src_LP_Two_Tones_CW_Mod_4";
        Source_Src_LP_Two_Tones_Mod_Setup[3] = "Source_Src_LP_Two_Tones_Mod_4";
        Source_Meas_B_Setup[3] = "Source_Meas_B_4";
        Source_Meas_B_Mod_Setup[3] = "Source_Meas_B_Mod_4";
        Source_Meas_B_Two_Tones_Setup[3] = "Source_Meas_B_Two_Tones_4";
        Source_Meas_B_Two_Tones_CW_Mod_Setup[3] = "Source_Meas_B_Two_Tones_CW_Mod_4";
        Source_Meas_B_Two_Tones_Mod_Setup[3] = "Source_Meas_B_Two_Tones_Mod_4";
        Measure_Src_LP_Setup[3] = "Measure_Src_LP_4";
        Measure_Meas_A_Setup[3] = "Measure_Meas_A_4";
        Measure_Meas_B_Setup[3] = "Measure_Meas_B_4";
        OnePort_Src_LP_Setup[3] = "OnePort_Src_LP_4";
        OnePort_Meas_B_Setup[3] = "OnePort_Meas_B_4";    
    }


}

void ThorRF::SetupRF() const
{
    // Check for the availability of RF 2nd Generator
    BoolS secondGenPresent;
    BoardInfoStruct infoRFGen2 = SYS.TesterBoardInfo(TESTHEAD_CRATE, 194, secondGenPresent);
    if (secondGenPresent) {
        std::cout << "Second RF Generator (" << infoRFGen2.PartName << ") is present." << std::endl;
    } else {
        std::cout << "Second RF Generator (RFE_GEN_SGMA_6G) is not present." << std::endl;
    }
    
    // Check the availability of 2nd SWG
    BoolS secondSWGPresent;
    BoardInfoStruct infoSWG2 = SYS.TesterBoardInfo(TESTHEAD_CRATE, 10, secondSWGPresent);
    if (secondSWGPresent) {
        std::cout << "Second SWG (" << infoSWG2.PartName << ") is present. " << std::endl;
    } else {
        std::cout << "Second SWG (SWGHSB) is not present. " << std::endl;
    }
    
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        // Source Src_HP
        RF.DefineSetup(Source_Src_HP_Setup[thorIter], Src_HP_List[thorIter], RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup(Source_Src_HP_Setup[thorIter]);
        RF.SelectSetup(Source_Src_HP_Setup[thorIter]);
        // CW Pulse Waveform for Src_HP
        RF.DefineWaveform(CWPulse_Src_HP_Wave[thorIter], Src_HP_List[thorIter], 10MHz, 500MHz, RF_MODULATION_I_Q);
        RF.SetWaveformFilterFrequency(CWPulse_Src_HP_Wave[thorIter], 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
        FloatS1D iData(ARRAY_SIZE, 1.0), qData(ARRAY_SIZE, 0.0);
        RF.LoadWaveform(CWPulse_Src_HP_Wave[thorIter], iData, qData, false, RF_TONE_1);
        // Source Src_LP
        RF.DefineSetup(Source_Src_LP_Setup[thorIter], Src_LP_List[thorIter], RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup(Source_Src_LP_Setup[thorIter]);
        // Source Src_LP_Mod
        RF.DefineSetup(Source_Src_LP_Mod_Setup[thorIter], Src_LP_List[thorIter], RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup(Source_Src_LP_Mod_Setup[thorIter]);
        if (secondGenPresent) {
            // Source Src_LP_Two_Tones
            RF.DefineSetup(Source_Src_LP_Two_Tones_Setup[thorIter], Src_LP_List[thorIter], RF_SOURCE_2TONE, RF_GEN_SPLIT);
            RF.ResolveSetup(Source_Src_LP_Two_Tones_Setup[thorIter]);
            // Source Src_LP_Two_Tones_CW_Mod
            RF.DefineSetup(Source_Src_LP_Two_Tones_CW_Mod_Setup[thorIter], Src_LP_List[thorIter], RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup(Source_Src_LP_Two_Tones_CW_Mod_Setup[thorIter]);
            // Source Src_LP_Two_Tones_Mod
            if (secondSWGPresent) {
                RF.DefineSetup(Source_Src_LP_Two_Tones_Mod_Setup[thorIter], Src_LP_List[thorIter], RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
                RF.ResolveSetup(Source_Src_LP_Two_Tones_Mod_Setup[thorIter]);
            }
        }
        // Source Meas_B
        RF.DefineSetup(Source_Meas_B_Setup[thorIter], Meas_B_List[thorIter], RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup(Source_Meas_B_Setup[thorIter]);
        // Source Meas_B_Mod
        RF.DefineSetup(Source_Meas_B_Mod_Setup[thorIter], Meas_B_List[thorIter], RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup(Source_Meas_B_Mod_Setup[thorIter]);
        if (secondGenPresent) {
            // Source Meas_B_Two_Tones
            RF.DefineSetup(Source_Meas_B_Two_Tones_Setup[thorIter], Meas_B_List[thorIter], RF_SOURCE_2TONE, RF_GEN_SPLIT);
            RF.ResolveSetup(Source_Meas_B_Two_Tones_Setup[thorIter]);
            // Source Meas_B_Two_Tones_CW_Mod
            RF.DefineSetup(Source_Meas_B_Two_Tones_CW_Mod_Setup[thorIter], Meas_B_List[thorIter], RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup(Source_Meas_B_Two_Tones_CW_Mod_Setup[thorIter]);
            // Source Meas_B_Two_Tones_Mod
            if (secondSWGPresent) {
                RF.DefineSetup(Source_Meas_B_Two_Tones_Mod_Setup[thorIter], Meas_B_List[thorIter], RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
                RF.ResolveSetup(Source_Meas_B_Two_Tones_Mod_Setup[thorIter]);
            }
        }
        // Measure Src_LP
        RF.DefineSetup(Measure_Src_LP_Setup[thorIter], Src_LP_List[thorIter], RF_MEASURE);
        RF.ResolveSetup(Measure_Src_LP_Setup[thorIter]);
        // Measure Meas_A
        RF.DefineSetup(Measure_Meas_A_Setup[thorIter], Meas_A_List[thorIter], RF_MEASURE);
        RF.ResolveSetup(Measure_Meas_A_Setup[thorIter]);
        // Measure Meas_B
        RF.DefineSetup(Measure_Meas_B_Setup[thorIter], Meas_B_List[thorIter], RF_MEASURE);
        RF.ResolveSetup(Measure_Meas_B_Setup[thorIter]);
        // 1-Port Vector Src_LP
        RF.DefineSetup(OnePort_Src_LP_Setup[thorIter], Src_LP_List[thorIter], RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup(OnePort_Src_LP_Setup[thorIter]);
        // 1-Port Vector Meas_B
        RF.DefineSetup(OnePort_Meas_B_Setup[thorIter], Meas_B_List[thorIter], RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup(OnePort_Meas_B_Setup[thorIter]);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 1 Site 2 
    if ((LoadedSites & (SITE_1 + SITE_2)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_1 + SITE_2);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 3 Site 4 
    if ((LoadedSites & (SITE_3 + SITE_4)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_3 + SITE_4);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 1 Site 4 
    if ((LoadedSites & (SITE_1 + SITE_4)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_1 + SITE_4);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1_Site4", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 2 Site 3
    if ((LoadedSites & (SITE_2 + SITE_3)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_2 + SITE_3);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site2_Site3", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site2_Site3");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 1
    if ((LoadedSites & SITE_1).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_1);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1"); 
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 2
    if ((LoadedSites & SITE_2).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_2);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site2", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site2");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 3
    if ((LoadedSites & SITE_3).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_3);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site3", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site3");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 4
    if ((LoadedSites & SITE_4).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_4);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site4", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 1 Site 2 
    if ((LoadedSites & (SITE_1 + SITE_2)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_1 + SITE_2);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 3 Site 4 
    if ((LoadedSites & (SITE_3 + SITE_4)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_3 + SITE_4);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 1 Site 4 
    if ((LoadedSites & (SITE_1 + SITE_4)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_1 + SITE_4);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1_Site4", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 2 Site 3
    if ((LoadedSites & (SITE_2 + SITE_3)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_2 + SITE_3);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site2_Site3", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site2_Site3");
        RunTime.SetActiveSites(LoadedSites);
    }
     // 2-Ports Vector Meas_B to Src_LP Site 1
    if ((LoadedSites & SITE_1).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_1);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 2
    if ((LoadedSites & SITE_2).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_2);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site2", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site2");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 3
    if ((LoadedSites & SITE_3).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_3);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site3", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site3");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 4
    if ((LoadedSites & SITE_4).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_4);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site4", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site4");
        RunTime.SetActiveSites(LoadedSites);
    }
}

void ThorRF::ResetEcbit() const
{
    // Context based switching to indentified bus for enclosure access based on last EnableSites()
    HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;

    ECBIT_BUS0.SetModAddr(0x00);
    ECBIT_BUS0.Reset();
}

void ThorRF::EnableSites(const Sites &sites) const
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::EnableSites() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);

    // Sites activeSites = ActiveSites;
    // //SitesContext cxt(LOADED_SITES_TYPE);
    // //RunTime.SetActiveSites(thorPresentSites);
    // CBIT.Open(ThorEnable);
    // if (numThorModule > 1) {
    //     CBIT.Open(ThorEnable_2);
    // }
    // if (numThorModule > 2) {
    //     CBIT.Open(ThorEnable_3);
    // }
    // if (numThorModule > 3) {
    //     CBIT.Open(ThorEnable_4);
    // }
    // //for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
    // for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
    //     //SITE currSite = siteIter.GetValue();
    //     //RunTime.SetActiveSites(currSite);
    //     if (thorIter == 0) {
    //         CBIT.Close(ThorEnable);
    //     }
    //     if (thorIter == 1) {
    //         CBIT.Close(ThorEnable_2);
    //     }
    //     if (thorIter == 2) {
    //         CBIT.Close(ThorEnable_3);
    //     }
    //     if (thorIter == 3) {
    //         CBIT.Close(ThorEnable_4);
    //     }
    // }
    // //RunTime.SetActiveSites(activeSites);
}

void ThorRF::EnableAllEnclosures()
{
    //Sites activeSites = ActiveSites;
    //SitesContext cxt(LOADED_SITES_TYPE);
    //RunTime.SetActiveSites(thorPresentSites);
    // CBIT.Open(ThorEnable);
    // if (numThorModule > 1) {
    //     CBIT.Open(ThorEnable_2);
    // }
    // if (numThorModule > 2) {
    //     CBIT.Open(ThorEnable_3);
    // }
    // if (numThorModule > 3) {
    //     CBIT.Open(ThorEnable_4);
    // }
    // //for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
    //     //SITE currSite = siteIter.GetValue();
    //     //RunTime.SetActiveSites(currSite);
    // for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
    //     if (thorIter == 0) {
    //         CBIT.Close(ThorEnable);
    //     }
    //     if (thorIter == 1) {
    //         CBIT.Close(ThorEnable_2);
    //     }
    //     if (thorIter == 2) {
    //         CBIT.Close(ThorEnable_3);
    //     }
    //     if (thorIter == 3) {
    //         CBIT.Close(ThorEnable_4);
    //     }
    // }
    //RunTime.SetActiveSites(activeSites);

    unsigned int enclosure_mask = 0;
    switch (numThorModule) {
        case 1: enclosure_mask = 0x01; break; // Enc 1
        case 2: enclosure_mask = 0x03; break; // Enc 1, 2
        case 3: enclosure_mask = 0x07; break; // Enc 1, 2, 3
        case 4: enclosure_mask = 0x0F; break; // Enc 1, 2, 3, 4
        case 5: enclosure_mask = 0x1F; break; // Enc 1, ..., 5
        case 6: enclosure_mask = 0x3F; break; // Enc 1, ..., 6
        case 7: enclosure_mask = 0x7F; break; // Enc 1, ..., 7
        case 8: enclosure_mask = 0xFF; break; // Enc 1, ..., 8
    }

    // ENCLOSURE_SELECT(16) with enclosure bit-field for braodcasting
    // with Bit#n = 0 to deselect the #n enclosure and
    //      Bit#n = 1 to select   the #n enclosure
    // NOTE: On ThorRF TIB1/2, this will write site selction to CBIT 1..4
    //       On ThorRF DI, this writes to MainCpld.Reg1 (0x1, ThorRF Box Selection, 0-7)
    HPRF_AppSupport::EnclosureSelect(enclosure_mask);
}

void ThorRF::EnableEnclosure(const IntS EnclosureNumber) 
{

    // CBIT.Open(ThorEnable);
    // if (numThorModule > 1) {
    //     CBIT.Open(ThorEnable_2);
    // }
    // if (numThorModule > 2) {
    //     CBIT.Open(ThorEnable_3);
    // }
    // if (numThorModule > 3) {
    //     CBIT.Open(ThorEnable_4);
    // }
    
    // switch (EnclosureNumber) {
    //     case 0:
    //         CBIT.Close(ThorEnable);
    //         break;
    //     case 1:
    //         CBIT.Close(ThorEnable_2);
    //         break;
    //     case 2:
    //         CBIT.Close(ThorEnable_3);
    //         break;
    //     case 3:
    //         CBIT.Close(ThorEnable_4);
    //         break;
    // }

    // EnclosureNumber     enclosure_mask
    //        0               0x1
    //        1               0x2
    //        2               0x4
    //        3               0x8
    unsigned int enclosure_mask = 0x1 << EnclosureNumber;

    // ENCLOSURE_SELECT(16) with enclosure bit-field for braodcasting
    // with Bit#n = 0 to deselect the #n enclosure and
    //      Bit#n = 1 to select   the #n enclosure
    // NOTE: On ThorRF TIB1/2, this will write site selction to CBIT 1..4
    //       On ThorRF DI, this writes to MainCpld.Reg1 (0x1, ThorRF Box Selection, 0-7)
    HPRF_AppSupport::EnclosureSelect(enclosure_mask);
}

void ThorRF::DetectActiveSites()
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::DetectActiveSites() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);

    // // Cache Last Thor Active Sites
    // lastThorActiveSites = NO_SITES;
    // for (SiteIter siteIter = thorActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //     SITE currSite = siteIter.GetValue();
    //     lastThorActiveSites += currSite;
    // }
    
    // // Adjust Thor Active Sites
    // if (ActiveSites != thorActiveSites) {
    //     if ((ActiveSites | thorPresentSites) > thorPresentSites) {
    //         std::cout << "Unable to run " << ((ActiveSites|thorPresentSites) - thorPresentSites) << " without Thor initialization!" << std::endl;
    //         std::cout << "Setting active sites to " << (ActiveSites & thorPresentSites) << std::endl;
    //         RunTime.SetActiveSites(ActiveSites & thorPresentSites);
    //     }
    //     thorActiveSites = ActiveSites;
    //     EnableSites(thorActiveSites);
    //     TIME.Wait(3ms);
    // }
}

IntS ThorRF::DetectActiveEnclosure(ThorRFPort &rfPort)
{

    IntS EnclosureNumber;
    
    if (rfPort.GetPortType() == HPRF) {
        if ((rfPort.GetPortIndex() >= 0) && (rfPort.GetPortIndex() <= 3)) {
            EnclosureNumber = 0;
        }
        if ((rfPort.GetPortIndex() >= 4) && (rfPort.GetPortIndex() <= 7)) {
            EnclosureNumber = 1;
        }
        if ((rfPort.GetPortIndex() >= 8) && (rfPort.GetPortIndex() <= 11)) {
            EnclosureNumber = 2;
        }
        if ((rfPort.GetPortIndex() >= 12) && (rfPort.GetPortIndex() <= 15)) {
            EnclosureNumber = 3;
        }
    }
    
    if (rfPort.GetPortType() == TRX) {
        if ((rfPort.GetPortIndex() >= 0) && (rfPort.GetPortIndex() <= 3)) {
            EnclosureNumber = 0;
        }
        if ((rfPort.GetPortIndex() >= 4) && (rfPort.GetPortIndex() <= 7)) {
            EnclosureNumber = 1;
        }
        if ((rfPort.GetPortIndex() >= 8) && (rfPort.GetPortIndex() <= 11)) {
            EnclosureNumber = 2;
        }
        if ((rfPort.GetPortIndex() >= 12) && (rfPort.GetPortIndex() <= 15)) {
            EnclosureNumber = 3;
        }
    }
    
    if (rfPort.GetPortType() == RX) {

        if ((rfPort.GetPortIndex() >= 0) && (rfPort.GetPortIndex() <= 15)) {
            EnclosureNumber = 0;
        }
        if ((rfPort.GetPortIndex() >= 16) && (rfPort.GetPortIndex() <= 31)) {
            EnclosureNumber = 1;
        }
        if ((rfPort.GetPortIndex() >= 32) && (rfPort.GetPortIndex() <= 47)) {
            EnclosureNumber = 2;
        }
        if ((rfPort.GetPortIndex() >= 48) && (rfPort.GetPortIndex() <= 63)) {
            EnclosureNumber = 3;
        }
    }
    
    return EnclosureNumber;
}

StringS ThorRF::ReadThorTIBSerialNumber()
{
    StringS serialNumber;

    // Read Thor TIB EEPROM
    //     For ThorDI it will return user loadboard details.
    //     For ThorDI needs to go to ThorDI instrument.
    StringS partNumber(HPRF_AppSupport::GetHPRFInstrumentPartNumber().c_str()); // "974-1819" for ThorRF DI
    // BoardInfoStruct boardInfo;
    // boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    // StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;

    std::cout << "---------------------------New library with ThorRF DI support----------------------" << std::endl;
    // if (SYS.TesterSimulated()) {
    //     partNumber = "974-1798";
    // }
    if ((partNumber != "974-1798") && (partNumber != "999-2222") && (partNumber != "974-1819") && (partNumber != "979-1819")) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Thor TIB1 or TIB2 or DI not detected!", partNumber, NO_SITES, UTL_VOID);
        return serialNumber;
    } else {
        serialNumber = HPRF_AppSupport::GetHPRFInstrumentSerialNumber().c_str();
        // serialNumber = boardInfo.SerialNumber;
        if (SYS.TesterSimulated()) {
            serialNumber = "0000000";
        }
        if (partNumber == "974-1798") {
            std::cout << "Thor TIB1 S/N: " << serialNumber << std::endl;
            thorTIBVersion = "TIB1";
        }
        else if (partNumber == "999-2222") {
            std::cout << "Thor TIB2 S/N: " << serialNumber << std::endl;
            thorTIBVersion = "TIB2";
        }
        else {
            std::cout << "Thor DITIB2 S/N: " << serialNumber << std::endl;
            thorTIBVersion = "DI";
        }
    }

    // BoardInfoStruct boardInfo;
    // boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    // StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
    // if (SYS.TesterSimulated()) {
    //     partNumber = "999-2222";
    // }
    // if ((partNumber != "974-1798") && (partNumber != "999-2222")) {
    //     ERR.ReportError(ERR_GENERIC_CRITICAL, "Thor TIB1 or TIB2 not detected!", partNumber, NO_SITES, UTL_VOID);
    //     return serialNumber;
    // } else {
    //     serialNumber = boardInfo.SerialNumber;
    //     if (SYS.TesterSimulated()) {
    //         serialNumber = "0000000";
    //     }
    //     if (partNumber == "974-1798") {
    //         std::cout << "Thor TIB1 S/N: " << serialNumber << std::endl;
    //         thorTIBVersion = "TIB1";
    //     }
    //     else {
    //         std::cout << "Thor TIB2 S/N: " << serialNumber << std::endl;
    //         thorTIBVersion = "TIB2";
    //     }           
    // }
    
    return serialNumber;
}

StringS1D ThorRF::ReadThorModuleSerialNumber()
{
    StringS1D serialNumber;
    serialNumber.Resize(numThorModule);

    // Read Thor EEPROM Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    //for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        //SITE currSite = siteIter.GetValue();
        
        // Set Mux Control
        // if (thorIter == 0) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //         CBIT.Close(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //     }            
        // } else if (thorIter == 1) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //         CBIT.Open(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Open(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //     }
        // } else if (thorIter == 2) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //         CBIT.Close(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //     }          
        // } else if (thorIter == 3) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //         CBIT.Open(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Open(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //     }
        // }
        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        int enclosure_index = thorIter;
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10ms);
        
        // Read EEPROM
        BoardInfoStruct boardInfo;
        boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1);
        StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
        if (SYS.TesterSimulated()) {
            partNumber = "979-1787";
        }
        if (partNumber != "650-6723" && partNumber != "979-1787") {
            std::cout << "Thor Enclosure " << thorIter+1 << " not detected. Thor Enclosure " << thorIter+1 << " will be disabled!" << std::endl;
        } else {
            serialNumber[thorIter] = boardInfo.SerialNumber;
            if (SYS.TesterSimulated()) {
                serialNumber[thorIter] = "0000000" + (thorIter + 1);
            }
            std::cout << "Thor Enclosure " << thorIter+1 << ": S/N " << serialNumber[thorIter] << std::endl;
        }
    }
    
    return serialNumber;
}

void ThorRF::ReadSwitchCounters()
{
    // Read Switch Counters Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    //for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        
        // Set Mux Control
        // if (thorIter == 0) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //         CBIT.Close(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //     }            
        // } else if (thorIter == 1) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //         CBIT.Open(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Open(EEPROM_CTRL_A);
        //         CBIT.Close(EEPROM_CTRL_B);
        //     }
        // } else if (thorIter == 2) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //         CBIT.Close(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //     }          
        // } else if (thorIter == 3) {
        //     if (thorTIBVersion == "TIB2") {
        //         CBIT.Close(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //         CBIT.Open(EEPROM_CTRL_C);
        //         CBIT.Close(EEPROM_CTRL_D);
        //     }
        //     else {
        //         CBIT.Open(EEPROM_CTRL_A);
        //         CBIT.Open(EEPROM_CTRL_B);
        //     }
        // }
        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        int enclosure_index = thorIter;
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10ms);
        
        // Read Switch Counters
        std::cout << std::endl << "Thor Enclosure " << thorIter+1 << " switch counts: " << std::endl;
        // SW1
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        sw1Count[thorIter] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
        std::cout << "SW1 Count = " << sw1Count[thorIter] << std::endl;
        if (sw1Count[thorIter] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW1 on Thor Enclosure #" << thorIter << " has switched " << sw1Count[thorIter] << " times and ";
            if (sw1Count[thorIter] < relayLifeCount) {
                std::cout << "is nearing ";
            } else {
                std::cout << "has exceeded ";
            }
            std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
            std::cout << "Please replace it as soon as possible!" << std::endl;
        }
        // SW2
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        sw2Count[thorIter] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
        std::cout << "SW2 Count = " << sw2Count[thorIter] << std::endl;
        if (sw2Count[thorIter] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW2 on Thor Enclosure #" << thorIter << " has switched " << sw2Count[thorIter] << " times and ";
            if (sw2Count[thorIter] < relayLifeCount) {
                std::cout << "is nearing ";
            } else {
                std::cout << "has exceeded ";
            }
            std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
            std::cout << "Please replace it as soon as possible!" << std::endl;
        }
        // SW3
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        sw3Count[thorIter] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
        std::cout << "SW3 Count = " << sw3Count[thorIter] << std::endl;
        if (sw3Count[thorIter] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW3 on Thor Enclosure #" << thorIter << " has switched " << sw3Count[thorIter] << " times and ";
            if (sw3Count[thorIter] < relayLifeCount) {
                std::cout << "is nearing ";
            } else {
                std::cout << "has exceeded ";
            }
            std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
            std::cout << "Please replace it as soon as possible!" << std::endl;
        }
    }
}

void ThorRF::SetThorPortPath(ThorRFPort &rfPort)
{
    // RX Path
    if (rfPort.GetPortType() == RX) {
        switch (rfPort.GetPortIndex()%16) {
            case 0:
                RXPath = ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12;
                break;
            case 1:
                RXPath = ECBIT_19 + ECBIT_20 + ECBIT_11;
                break;
            case 2:
                RXPath = ECBIT_19 + ECBIT_20;
                break;
            case 3:
                RXPath = ECBIT_19 + ECBIT_20 + ECBIT_12;
                break;
            case 4:
                RXPath = ECBIT_19 + ECBIT_13 + ECBIT_14;
                break;
            case 5:
                RXPath = ECBIT_19 + ECBIT_13;
                break;
            case 6:
                RXPath = ECBIT_19;
                break;
            case 7:
                RXPath = ECBIT_19 + ECBIT_14;
                break;
            case 8:
                RXPath = ECBIT_15 + ECBIT_16;
                break;
            case 9:
                RXPath = ECBIT_15;
                break;
            case 10:
                RXPath.Erase();
                break;
            case 11:
                RXPath = ECBIT_16;
                break;
            case 12:
                RXPath = ECBIT_20 + ECBIT_17 + ECBIT_18;
                break;
            case 13:
                RXPath = ECBIT_20 + ECBIT_17;
                break;
            case 14:
                RXPath = ECBIT_20;
                break;
            case 15:
                RXPath = ECBIT_20 + ECBIT_18;
                break;
        }
    // TRX Path
    } else if (rfPort.GetPortType() == TRX) {
        switch (rfPort.GetPortIndex()%4) {
            case 0:
                TRXPath = ECBIT_24;
                break;
            case 1:
                TRXPath.Erase();
                break;
            case 2:
                TRXPath = ECBIT_23;
                break;
            case 3:
                TRXPath = ECBIT_23 + ECBIT_24;
                break;
        }
    // HPRF Path
    } else if (rfPort.GetPortType() == HPRF) {
        switch (rfPort.GetPortIndex()%4) {
            case 0:
                HPRFPath = ECBIT_6;
                break;
            case 1:
                HPRFPath = ECBIT_5;
                break;
            case 2:
                HPRFPath = ECBIT_4;
                break;
            case 3:
                HPRFPath = ECBIT_3;
                break;
        }
    }
}

void ThorRF::UpdateThorPath(BoolS debug, BoolS forceRelayCounterWrite)
{
    // Set ECBITS
    ECBITSets = PowerSupplyEnable + HPRFPath + RXPath + TRXPath + HighPowerPath + MeasurementPath;
    // Context based switching to indentified bus for enclosure access based on last EnableSites()
    HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;

    ECBIT_BUS0.Set(ECBITSets);
    if (radiallDelay10ms) {
        TIME.Wait(10ms);
    }
    if (debug) {
        std::cout << "Active ECBITS = ";
        for (PinMLIter pinIter = ECBITSets.Begin(); !pinIter.End(); ++pinIter) {
            std::cout << *pinIter << " ";
        }
        std::cout << std::endl;
    }
    
    // Check if Mechanical Relay switched
    // SW1
    StringS sw1State = ((ECBITSets * ECBIT_1)[0]).GetName();
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        if (sw1LastState[thorIter] != sw1State) {
            ++sw1Count[thorIter];
        }
        sw1LastState[thorIter] = sw1State;
    }
    // SW2
    StringS sw2State = ((ECBITSets * ECBIT_2)[0]).GetName();
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        if (sw2LastState[thorIter] != sw2State) {
            ++sw2Count[thorIter];
        }
        sw2LastState[thorIter] = sw2State;
    }
    // SW3
    StringS sw3State = ((ECBITSets * (ECBIT_3 + ECBIT_4 + ECBIT_5 + ECBIT_6))[0]).GetName();
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        if (sw3LastState[thorIter] != sw3State) {
            ++sw3Count[thorIter];
        }
        sw3LastState[thorIter] = sw3State;
    }
    
    // Write to EEPROM if forced or relay write time interval lapsed
    if (forceRelayCounterWrite || (TIME.GetTimer() > relayWriteTimeInterval)) {
        //for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
        for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
            //SITE currSite = siteIter.GetValue();
            // Set Mux Control
            // if (thorIter == 0) {
            //     if (thorTIBVersion == "TIB2") {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Close(EEPROM_CTRL_B);
            //         CBIT.Close(EEPROM_CTRL_C);
            //         CBIT.Close(EEPROM_CTRL_D);
            //     }
            //     else {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Close(EEPROM_CTRL_B);
            //     }            
            // } else if (thorIter == 1) {
            //     if (thorTIBVersion == "TIB2") {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Close(EEPROM_CTRL_B);
            //         CBIT.Open(EEPROM_CTRL_C);
            //         CBIT.Close(EEPROM_CTRL_D);
            //     }
            //     else {
            //         CBIT.Open(EEPROM_CTRL_A);
            //         CBIT.Close(EEPROM_CTRL_B);
            //     }
            // } else if (thorIter == 2) {
            //     if (thorTIBVersion == "TIB2") {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Open(EEPROM_CTRL_B);
            //         CBIT.Close(EEPROM_CTRL_C);
            //         CBIT.Close(EEPROM_CTRL_D);
            //     }
            //     else {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Open(EEPROM_CTRL_B);
            //     }          
            // } else if (thorIter == 3) {
            //     if (thorTIBVersion == "TIB2") {
            //         CBIT.Close(EEPROM_CTRL_A);
            //         CBIT.Open(EEPROM_CTRL_B);
            //         CBIT.Open(EEPROM_CTRL_C);
            //         CBIT.Close(EEPROM_CTRL_D);
            //     }
            //     else {
            //         CBIT.Open(EEPROM_CTRL_A);
            //         CBIT.Open(EEPROM_CTRL_B);
            //     }
            // }
            // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
            int enclosure_index = thorIter;
            HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
            TIME.Wait(10ms);
            
            // SW1
            UnsignedS1D sw1Write(4), sw1Read(4);
            sw1Write[3] = (sw1Count[thorIter] & 0xFF000000) >> 24;
            sw1Write[2] = (sw1Count[thorIter] & 0x00FF0000) >> 16;
            sw1Write[1] = (sw1Count[thorIter] & 0x0000FF00) >> 8;
            sw1Write[0] = (sw1Count[thorIter] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, sw1Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Write);
            if (sw1Count[thorIter] != ((sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, SITE_1, UTL_VOID);
            }
            
            // SW2
            UnsignedS1D sw2Write(4), sw2Read(4);
            sw2Write[3] = (sw2Count[thorIter] & 0xFF000000) >> 24;
            sw2Write[2] = (sw2Count[thorIter] & 0x00FF0000) >> 16;
            sw2Write[1] = (sw2Count[thorIter] & 0x0000FF00) >> 8;
            sw2Write[0] = (sw2Count[thorIter] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, sw2Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Write);
            if (sw2Count[thorIter] != ((sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW2 on EEPROM", UTL_VOID, SITE_1, UTL_VOID);
            }
            
            // SW3
            UnsignedS1D sw3Write(4), sw3Read(4);
            sw3Write[3] = (sw3Count[thorIter] & 0xFF000000) >> 24;
            sw3Write[2] = (sw3Count[thorIter] & 0x00FF0000) >> 16;
            sw3Write[1] = (sw3Count[thorIter] & 0x0000FF00) >> 8;
            sw3Write[0] = (sw3Count[thorIter] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, sw3Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Write);
            if (sw3Count[thorIter] != ((sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, SITE_1, UTL_VOID);
            }
        }
            
        // Restart Timer
        TIME.StopTimer();
        TIME.StartTimer();
    }
}

void ThorRF::ClearAllEcbits()
{
    HPRFPath.Clear();
    RXPath.Erase();
    TRXPath.Erase();
    MeasurementPath.Erase();
    PowerSupplyEnable.Clear();
    HighPowerPath.Clear();
    UpdateThorPath(false, true);
}

BoolS ThorRF::ExtractBinaryToASCII(const StringS &fileName) const
{
    IntS status;
    IntS dirSeparator = fileName.RFind("/");
    StringS directory = fileName.Substring(0, dirSeparator+1);
    StringS localFileName = fileName.Substring(dirSeparator+1, fileName.Length());

    // Extract file
    if (IO.Exist(fileName)) {
        status = SYS.Command("cd " + directory + "; tar xzf " + localFileName);
        if (status != 0) {
            std::cout << "Fail to extract file " + fileName << std::endl;
            return false;
        }
    } else {
        std::cout << "Unable to find file " + fileName << std::endl;
        return false;
    }
    
    return true;
}

BoolS ThorRF::RemoveASCIIFile(const StringS &fileName) const
{
    IntS status = SYS.Command("rm " + fileName + ".txt");
    if (status != 0) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Fail to remove file " + fileName, UTL_VOID, NO_SITES, UTL_VOID);
        return false;
    }
    
    return true;
}

BoolS ThorRF::ReadCalfactor()
{
    BoolS status;
    BoolS1D newHPPACalFound(numThorModule, false);
    UnsignedS indexCorrection;
    //for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    for (IntS thorIter = 0; thorIter < numThorModule; ++thorIter) {
        StringS siteString = "SITE_"+(thorIter+1);
        //SITE currSite = siteIter.GetValue();
        StringS fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[thorIter] + "_" + siteString;
        //StringS fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[currSite] + "_" + siteIter.GetText();
        // Extract Binary file to ASCII
        status = ExtractBinaryToASCII(fileName);
        if (!status) {
            continue;
        }
        IO.ClearError();
        if (!IO.Exist(fileName + ".txt")) { 
            ERR.ReportError(ERR_GENERIC_CRITICAL, "File " + fileName + ".txt does not exist!", IO.GetErrorNumber(), SITE_1, UTL_VOID);
            continue;
        }
        IntS fileHandle = IO.Open(fileName + ".txt", "r");
        if (fileHandle == 0) {
            IntS errorNum = IO.GetErrorNumber();
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + fileName +".txt;" + IO.GetErrorText(errorNum), errorNum, SITE_1, UTL_VOID);
            IO.Close(fileHandle);
            continue;
        } else {
            StringS readLine, calType;
            UnsignedS1D pathID(4);
            IntS readReturn = IO.ReadLine(fileHandle, readLine);
            do {
                if ((readLine == "THOR_SCALAR_LOSS:\n") || (readLine == "THOR_SCALAR_LOSS:")) { // Scalar Calfactor
                    calType = "SCALAR";
                } else if ((readLine == "THOR_ONE_PORT_ERROR_TERMS:\n") || (readLine == "THOR_ONE_PORT_ERROR_TERMS:")) { // One Port Error Term
                    calType = "ONEPORT";
                } else if ((readLine == "THOR_TWO_PORTS_ERROR_TERMS:\n") || (readLine == "THOR_TWO_PORTS_ERROR_TERMS:")) { // Two Ports Error Terms
                    calType = "TWOPORTS";
                } else if (readLine.Find("::") >= 0) { // Path Index
                    UnsignedS currPos = -1, lastPos = 0, pathIDIndex = 0;
                    do {
                        lastPos = currPos + 1;
                        currPos = readLine.Find(":", lastPos);
                        if (currPos > lastPos) {
                            pathID[pathIDIndex] = CONV.StringToUnsigned(readLine.Substring(lastPos, currPos-lastPos));
                            ++pathIDIndex;
                        }
                    } while (currPos > lastPos);
                } else { // Other Lines
                    UnsignedS colonPos = readLine.Find(":");
                    if ((readLine.Length() - colonPos) > 2) { // Calfactors
                        unsigned long freqUnsigned = strtoul(readLine.Substring(0, colonPos), NULL, 0);
                        if (calType == "SCALAR") { // Scalar calfactor
                            FloatS loss = CONV.StringToFloat(readLine.Substring(colonPos+1, readLine.Length()-colonPos));
                            // Port Type
                            switch (pathID[0]) {
                                case 0: // HPRF Port
                                    // Path Type
                                    if(thorIter == 0)
                                        indexCorrection = 0;
                                    else if(thorIter == 1)
                                        indexCorrection = 4;
                                    else if(thorIter == 2)
                                        indexCorrection = 8;
                                    else if(thorIter == 3)
                                        indexCorrection = 12;
                                    switch (pathID[2]) {
                                        case 0: // Low Power                                         
                                            (HPRFCalfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                            (HPRFCalfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;  
                                            break;
                                        case 1: // High Power
                                            (HPRFPACalfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                            (HPRFPACalfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                            if ((newHPPACalFound[thorIter] == false) && ((freqUnsigned != 900000000))) {
                                                newHPPACalFound[thorIter] = true;
                                            }
                                            break;
                                        case 2: // PIN
                                            (HPRFPINCalfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                            (HPRFPINCalfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                            break;
                                        case 3: // H2
                                            (HPRFH2Calfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                            (HPRFH2Calfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                            break;
                                        case 4: // H3
                                            (HPRFH3Calfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                            (HPRFH3Calfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                            break;
                                    }
                                    break;
                                case 1: // RX Port
                                    if(thorIter == 0)
                                        indexCorrection = 0;
                                    else if(thorIter == 1)
                                        indexCorrection = 16;
                                    else if(thorIter == 2)
                                        indexCorrection = 32;
                                    else if(thorIter == 3)
                                        indexCorrection = 48;                                     
                                    (RXCalfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                    (RXCalfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                    break;
                                case 2: // TRX Port
                                    if(thorIter == 0)
                                        indexCorrection = 0;
                                    else if(thorIter == 1)
                                        indexCorrection = 4;
                                    else if(thorIter == 2)
                                        indexCorrection = 8;
                                    else if(thorIter == 3)
                                        indexCorrection = 12;
                                    (TRXCalfactor[pathID[1] + indexCorrection][freqUnsigned]).loss = loss;
                                    (TRXCalfactor[pathID[1] + indexCorrection][freqUnsigned]).exist = true;
                                    break;
                            }
                        } else if (calType == "ONEPORT") { // One Port Calfactor
                            StringS errorTermsString = readLine.Substring(colonPos+1, readLine.Length()-colonPos-2);
                            UnsignedS prevTab = 0, currTab = 0;                      
                            FloatS1D e00(2), e11(2), e10e01(2);                    
                            for (UnsignedS index = 0; index < 6; ++index) {
                                currTab = errorTermsString.Find("\t", prevTab+1);
                                switch (index) {
                                    case 0:
                                        e00[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 1:
                                        e00[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 2:
                                        e11[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 3:
                                        e11[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 4:
                                        e10e01[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 5:
                                        e10e01[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                }
                                prevTab = currTab;
                            }

                            if (pathID[0] == 0) {
                                //(HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e00 = e00;
                                //(HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e11 = e11;
                                //(HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e10e01 = e10e01;
                                //(HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).exist[thorIter] = true;
                            } else if (pathID[0] == 2) {
                                //(TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e00 = e00;
                                //(TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e11 = e11;
                                //(TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e10e01 = e10e01;
                                //(TRXOnePortCalfactor[pathID[1]][freqUnsigned]).exist[thorIter] = true;
                            }
                        } else if (calType == "TWOPORTS") { // Two Ports Calfactor
                            StringS errorTermsString = readLine.Substring(colonPos+1, readLine.Length()-colonPos-2);
                            UnsignedS prevTab = 0, currTab = 0;                      
                            FloatS1D e30(2), e_03(2), e22(2), e10e32(2), e_23e_01(2), e_11(2);
                            for (UnsignedS index = 0; index < 12; ++index) {
                                currTab = errorTermsString.Find("\t", prevTab+1);
                                switch (index) {
                                    case 0:
                                        e30[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 1:
                                        e30[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 2:
                                        e_03[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 3:
                                        e_03[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 4:
                                        e22[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 5:
                                        e22[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 6:
                                        e10e32[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 7:
                                        e10e32[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 8:
                                        e_23e_01[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 9:
                                        e_23e_01[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 10:
                                        e_11[0] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                    case 11:
                                        e_11[1] = CONV.StringToFloat(errorTermsString.Substring(prevTab, currTab-prevTab));
                                        break;
                                }
                                prevTab = currTab;
                            }
 
                            if (pathID[0] == 0 && pathID[2] == 2) {
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e30 = e30;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_03 = e_03;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e22 = e22;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e10e32 = e10e32;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_23e_01 = e_23e_01;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_11 = e_11;
                                //(HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).exist[thorIter] = true;
                            } else if (pathID[0] == 2 && pathID[2] == 0) {
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e30 = e30;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_03 = e_03;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e22 = e22;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e10e32 = e10e32;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_23e_01 = e_23e_01;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_11 = e_11;
                                //(TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).exist[thorIter] = true;
                            }
                        }
                    }
                }
                readReturn = IO.ReadLine(fileHandle, readLine);
            } while (readReturn >= 0); 
        }
        IO.Close(fileHandle);
        std::cout << "Thor calfactors loaded for Thor Enclosure " << thorIter+1 << std::endl;
        TIME.Wait(100ms);
        
        // Remove text file
        status = RemoveASCIIFile(fileName);
    }
    
    if (newHPPACalFound.AllNotEqual(true)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Failed to load High Power calfactors for one or more calibration files.  Recalibration required.", UTL_VOID, NO_SITES, UTL_VOID);
        status = false;
    } 
    
    return status;
}

FloatS ThorRF::GetCalfactorPA(ScalarCalfactor &calfactor, const FloatS &targetPower, const IntS &enclosure) const
{

    FloatS rfLevelWithCal(6); // default to 6 to give error in caller, if cal factor is not found for any site
    int attenuator = 40;
    int hpStartLevel = 1000;
    int hpStopLevel = 47000;
    int hpStepLevel = 100;
    
    for (int thorSourceLevel = hpStartLevel; thorSourceLevel <= hpStopLevel; thorSourceLevel +=hpStepLevel) {
        FloatS &pwrAbove = calfactor[thorSourceLevel].loss; // actual power meter measurement and not a loss
        if ((targetPower) < pwrAbove) {
            double correction = pwrAbove - targetPower;
            rfLevelWithCal = thorSourceLevel/1000.0 - correction - attenuator;
            // std::cout<<"Target power: " <<  targetPower  <<"\tPowerAbove: " <<  pwrAbove <<"\tcorrection: " << correction << "\tReturning CF: " <<  rfLevelWithCal <<std::endl;
            break; // out of thorSourceLevel loop
        }
    } // for Source Level
    
    return rfLevelWithCal;
    
}


FloatS ThorRF::GetCalfactor(ScalarCalfactor &calfactor, const unsigned long &rfFreqUnsigned, const IntS &enclosure) const
{
    FloatS lowerLoss(calfactor[rfFreqUnsigned].loss), upperLoss(calfactor[rfFreqUnsigned].loss), interpolatedLoss(calfactor[rfFreqUnsigned].loss);
    unsigned searchResolution = 100000, lowerDistance = 0, upperDistance = 0;
    unsigned long lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
//        std::cout << "Enclosure : " << enclosure << " CalFactor Loss : " << interpolatedLoss<< std::endl;
        return interpolatedLoss;
    }
    
    // Search for Lower Calfactor
    for (unsigned distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
        lowerFreq = rfFreqUnsigned - distance;
        // Guard against minimum freq range
        if (lowerFreq < 10000000) {
            std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
//            std::cout << "Enclosure : " << enclosure << " CalFactor Loss : " << interpolatedLoss<< std::endl;
            return interpolatedLoss;
        }
        // Obtain Lower Calfactor
        if ((calfactor[lowerFreq]).exist == true) {
            lowerDistance = distance;
            lowerCalfactorFound = true;
            lowerLoss = calfactor[lowerFreq].loss;
            break;
        } 
    }
    
    // Search for Upper Calfactor
    for (unsigned distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
        upperFreq = rfFreqUnsigned + distance;
        // Guard against maximum freq range
        if (upperFreq > 8500000000) {
            std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
//            std::cout << "Enclosure : " << enclosure << " CalFactor Loss : " << interpolatedLoss << std::endl;
            return interpolatedLoss;
        }
        // Obtain Upper Calfactor
        if ((calfactor[upperFreq]).exist == true) {
            upperDistance = distance;
            upperCalfactorFound = true;
            upperLoss = calfactor[upperFreq].loss;
            break;
        }
    }
    
    // Perform interpolation
    // Upper and Lower Loss Found
    if (lowerCalfactorFound && upperCalfactorFound) {
        interpolatedLoss = lowerLoss + ((lowerDistance)/((lowerDistance + upperDistance))) * (upperLoss - lowerLoss);
    // Only Lower Loss Found
    } else if (lowerCalfactorFound) {
        interpolatedLoss = lowerLoss;
    // Only Upper Loss Found
    } else if (upperCalfactorFound) {
        interpolatedLoss = upperLoss;
    // Interpolation failed!
    } else {
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
    }
//    std::cout << "Enclosure : " << enclosure << " CalFactor Loss : " << interpolatedLoss << std::endl;
    return interpolatedLoss;
}

OnePortErrorTerms ThorRF::GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::GetCalfactor() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    OnePortErrorTerms interpolatedOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms);
    return interpolatedOnePortErrorTerms;

    // OnePortErrorTerms lowerOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), upperOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), \
    //     interpolatedOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms);
    // unsigned lowerDistance = 0, upperDistance = 0, lowerFreq, upperFreq;
    // BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // // Search for On The Spot Calfactor
    // if (calfactor[rfFreqUnsigned].exist == true) {
    //     return interpolatedOnePortErrorTerms;
    // }
    
    // // Search for Lower Calfactor
    // for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
    //     lowerFreq = rfFreqUnsigned - distance;
    //     // Guard against minimum freq range
    //     if (lowerFreq < 300000000) {
    //         std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
    //         return interpolatedOnePortErrorTerms;
    //     }
    //     // Obtain Lower Calfactor
    //     if ((calfactor[lowerFreq]).exist == true) {
    //         lowerDistance = distance;
    //         lowerCalfactorFound = true;
    //         lowerOnePortErrorTerms = calfactor[lowerFreq].onePortErrorTerms;
    //         break;
    //     }
    // }
    
    // // Search for Upper Calfactor
    // for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
    //     upperFreq = rfFreqUnsigned + distance;
    //     // Guard against maximum freq range
    //     if (upperFreq > 8500000000) {
    //         std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
    //         return interpolatedOnePortErrorTerms;
    //     }
    //     // Obtain Upper Calfactor
    //     if ((calfactor[upperFreq]).exist == true) {
    //         upperDistance = distance;
    //         upperCalfactorFound = true;
    //         upperOnePortErrorTerms = calfactor[upperFreq].onePortErrorTerms;
    //         break;
    //     }
    // }
    
    // // Perform interpolation
    // // Upper and Lower Loss Found
    // if (lowerCalfactorFound && upperCalfactorFound) {
    //     interpolatedOnePortErrorTerms.e00 = lowerOnePortErrorTerms.e00 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e00 - lowerOnePortErrorTerms.e00);
    //     interpolatedOnePortErrorTerms.e11 = lowerOnePortErrorTerms.e11 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e11 - lowerOnePortErrorTerms.e11);
    //     interpolatedOnePortErrorTerms.e10e01 = lowerOnePortErrorTerms.e10e01 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e10e01 - lowerOnePortErrorTerms.e10e01);
    // // Only Lower Loss Found
    // } else if (lowerCalfactorFound) {
    //     interpolatedOnePortErrorTerms = lowerOnePortErrorTerms;
    // // Only Upper Loss Found
    // } else if (upperCalfactorFound) {
    //     interpolatedOnePortErrorTerms = upperOnePortErrorTerms;
    // // Interpolation failed!
    // } else {
    //     ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
    // }
    
    // return interpolatedOnePortErrorTerms;
}

TwoPortsErrorTerms ThorRF::GetCalfactor(TwoPortsCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::GetCalfactor() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    TwoPortsErrorTerms interpolatedTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms); 
    return interpolatedTwoPortsErrorTerms;

    // TwoPortsErrorTerms lowerTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms), upperTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms), \
    //     interpolatedTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms);
    // unsigned lowerDistance = 0, upperDistance = 0, lowerFreq, upperFreq;
    // BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // // Search for On The Spot Calfactor
    // if (calfactor[rfFreqUnsigned].exist == true) {
    //     return interpolatedTwoPortsErrorTerms;
    // }
    
    // // Search for Lower Calfactor
    // for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
    //     lowerFreq = rfFreqUnsigned - distance;
    //     // Guard against minimum freq range
    //     if (lowerFreq < 300000000) {
    //         std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
    //         return interpolatedTwoPortsErrorTerms;
    //     }
    //     // Obtain Lower Calfactor
    //     if ((calfactor[lowerFreq]).exist == true) {
    //         lowerDistance = distance;
    //         lowerCalfactorFound = true;
    //         lowerTwoPortsErrorTerms = calfactor[lowerFreq].twoPortsErrorTerms;
    //         break;
    //     }
    // }
    
    // // Search for Upper Calfactor
    // for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
    //     upperFreq = rfFreqUnsigned + distance;
    //     // Guard against maximum freq range
    //     if (upperFreq > 8500000000) {
    //         std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
    //         return interpolatedTwoPortsErrorTerms;
    //     }
    //     // Obtain Upper Calfactor
    //     if ((calfactor[upperFreq]).exist == true) {
    //         upperDistance = distance;
    //         upperCalfactorFound = true;
    //         upperTwoPortsErrorTerms = calfactor[upperFreq].twoPortsErrorTerms;
    //         break;
    //     }
    // }
    
    // // Perform interpolation
    // // Upper and Lower Loss Found
    // if (lowerCalfactorFound && upperCalfactorFound) {
    //     interpolatedTwoPortsErrorTerms.e30 = lowerTwoPortsErrorTerms.e30 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e30 - lowerTwoPortsErrorTerms.e30);
    //     interpolatedTwoPortsErrorTerms.e_03 = lowerTwoPortsErrorTerms.e_03 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_03 - lowerTwoPortsErrorTerms.e_03);
    //     interpolatedTwoPortsErrorTerms.e22 = lowerTwoPortsErrorTerms.e22 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e22 - lowerTwoPortsErrorTerms.e22);
    //     interpolatedTwoPortsErrorTerms.e10e32 = lowerTwoPortsErrorTerms.e10e32 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e10e32 - lowerTwoPortsErrorTerms.e10e32);
    //     interpolatedTwoPortsErrorTerms.e_23e_01 = lowerTwoPortsErrorTerms.e_23e_01 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_23e_01 - lowerTwoPortsErrorTerms.e_23e_01);
    //     interpolatedTwoPortsErrorTerms.e_11 = lowerTwoPortsErrorTerms.e_11 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_11 - lowerTwoPortsErrorTerms.e_11);
    // // Only Lower Loss Found
    // } else if (lowerCalfactorFound) {
    //     interpolatedTwoPortsErrorTerms = lowerTwoPortsErrorTerms;
    // // Only Upper Loss Found
    // } else if (upperCalfactorFound) {
    //     interpolatedTwoPortsErrorTerms = upperTwoPortsErrorTerms;
    // // Interpolation failed!
    // } else {
    //     ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
    // }
    
    // return interpolatedTwoPortsErrorTerms;
}

void ThorRF::Source(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth)
{   
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    //DetectActiveSites();
    
    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(sourcePort); 
    
    // HPRF
    if (sourcePort.GetPortType() == HPRF) {
        if (rfSourceLevel < 10dBm) {
            // Low Power Path
            if (HighPowerPath != UTL_VOID) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Src_LP_Setup[ActiveEnclosure]) {
                    RF.SelectSetup(Source_Src_LP_Setup[ActiveEnclosure]);
            }
            
            // Source CW
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (SYS.TesterSimulated()) {
                    rf32Level[currSite] = rfSourceLevel[currSite];
                } else {
                    rf32Level[currSite] = rfSourceLevel[currSite] + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                }
            }
            if (rf32Level.AnyGreater(15dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 15dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP_List[ActiveEnclosure]);
                        return;
                    }
                }
                return;
            }
            RF.SetSource(Src_LP_List[ActiveEnclosure], rf32Level, rfFreq);
        } else {
            // High Power
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return;
            }
            
            // Check Max Power
            if (rfSourceLevel.AnyGreater(maxHPRFLevel) && AcquireHighPowerLicense(rfSourceLevel) && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }

            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Src_HP_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Source_Src_HP_Setup[ActiveEnclosure]);
            }           
            
            // AWG Connection
            if (RF.GetAWGConnectState(Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1).AnyEqual(CONNECT_OFF)) {
                RF.ConnectAWG(Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            }
  
            // Modulation State
            if (RF.GetModulationState(Src_HP_List[ActiveEnclosure]).AnyEqual(false)) {
                    RF.EnableModulation(Src_HP_List[ActiveEnclosure]);
            }
                   
            // Waveform
            RF.SelectWaveform(CWPulse_Src_HP_Wave[ActiveEnclosure], Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            UnsignedS pulseWidthUnsigned = pulseWidth*1e6; // To cater for microseconds pulsewidth
            if (lastPulseWidth != pulseWidthUnsigned) {
                UnsignedS loopCount = (pulseWidth*10MHz)/ARRAY_SIZE;
                FloatS sampleRate = (loopCount*ARRAY_SIZE)/pulseWidth;
                RF.SetWaveformLoopCount(CWPulse_Src_HP_Wave[ActiveEnclosure], loopCount, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformSampleRate(CWPulse_Src_HP_Wave[ActiveEnclosure], sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            }
            RF.Prepare();
            lastPulseWidth = pulseWidthUnsigned;
            
            // Sourcing
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (SYS.TesterSimulated()) {
                    rf32Level[currSite] = rfSourceLevel[currSite] - 44dB;
                } else {
                    rf32Level[currSite] = GetCalfactorPA(HPRFPACalfactor[sourcePort.GetPortIndex()], rfSourceLevel[currSite], ActiveEnclosure);      
                }
            }
            if (rf32Level.AnyGreater(5dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP_List[ActiveEnclosure]);
                    }
                }
                return;
            }
            RF.SetSource(Src_HP_List[ActiveEnclosure], rf32Level, rfFreq);
            RF.StartAWG(Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            swgRunPort = Src_HP_List[ActiveEnclosure];
        }
    // RX
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
        return;
    // TRX
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B_List[ActiveEnclosure]);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Meas_B_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Source_Meas_B_Setup[ActiveEnclosure]);
        }

        // Source CW
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (SYS.TesterSimulated()) {
                rf32Level[currSite] = rfSourceLevel[currSite];
            } else {
                rf32Level[currSite] = rfSourceLevel[currSite] + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);       
            }
        }
        if (rf32Level.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B_List[ActiveEnclosure]);
                }
            }
            return;
        }
        RF.SetSource(Meas_B_List[ActiveEnclosure], rf32Level, rfFreq);
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTones(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2)
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::SourceTwoTones() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    return;
    
    // FloatM rf32Level1, rf32Level2;
    // unsigned long rfFreqUnsigned1 = freq1;
    // unsigned long rfFreqUnsigned2 = freq2;
    
    // // Ensure Thor Active Sites is equal to RunTime Active Sites
    // //DetectActiveSites();
    
    // // Detect Active Enclosure
    // IntS ActiveEnclosure;
    // ActiveEnclosure = DetectActiveEnclosure(sourcePort); 
    
    // // HPRF
    // if (sourcePort.GetPortType() == HPRF) {
    //     // Check requested level
    //     if (level1 > 10dBm || level2 > 10dBm) {
    //         ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
    //         return;
    //     }

    //     // Low Power Path
    //     if (HighPowerPath != UTL_VOID) { //|| lastThorActiveSites != thorActiveSites) {
    //         HighPowerPath.Clear();
    //         radiallDelay10ms = true;
    //     }
    //     if ((sourcePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
    //         (sourcePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) { // || \
    //         //lastThorActiveSites != thorActiveSites) {
    //         radiallDelay10ms = true;
    //     }
    //     if (radiallDelay10ms) {
    //         SetThorPortPath(sourcePort);
    //         UpdateThorPath();
    //         radiallDelay10ms = false;
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Src_LP_Two_Tones_Setup[ActiveEnclosure]) {
    //         RF.SelectSetup(Source_Src_LP_Two_Tones_Setup[ActiveEnclosure]);
    //     }
        
    //     // Source CW
    //     if (SYS.TesterSimulated()) {
    //         rf32Level1 = level1;
    //         rf32Level2 = level2;
    //     } else {
    //         rf32Level1 = level1;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
    //         rf32Level2 = level2;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
    //     }
    //     if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP_List[ActiveEnclosure]);
    //                 return;
    //             }
    //         }
    //         return;
    //     }
    //     RF.SetSource(Src_LP_List[ActiveEnclosure], rf32Level1, freq1, rf32Level2, freq2);
    // // RX
    // } else if (sourcePort.GetPortType() == RX) {
    //     ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
    //     return;
    // // TRX
    // } else if (sourcePort.GetPortType() == TRX) {
    //     // Check Max Power
    //     if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
    //         ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B_List[ActiveEnclosure]);
    //         return;
    //     }
    
    //     // Set Path
    //     if ((sourcePort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
    //         (sourcePort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) { // || \
    //         //lastThorActiveSites != thorActiveSites) {
    //         SetThorPortPath(sourcePort);
    //         UpdateThorPath();
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Meas_B_Two_Tones_Setup[ActiveEnclosure]) {
    //         RF.SelectSetup(Source_Meas_B_Two_Tones_Setup[ActiveEnclosure]);
    //     }

    //     // Source CW
    //     if (SYS.TesterSimulated()) {
    //         rf32Level1 = level1;
    //         rf32Level2 = level2;
    //     } else {
    //         rf32Level1 = level1;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
    //         rf32Level2 = level2;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);      
    //     }
    //     if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B_List[ActiveEnclosure]);
    //             }
    //         }
    //         return;
    //     }
    //     RF.SetSource(Meas_B_List[ActiveEnclosure], rf32Level1, freq1, rf32Level2, freq2);
    // } else {
    //     ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
    //     return;
    // }
}

void ThorRF::SourceMod(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, \
    const FloatM1D &iData, const FloatM1D &qData, const FloatS &sampleRate, const UnsignedS &loop, const StringS &syncRef)
{
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    StringS waveNamePort;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    //DetectActiveSites();
    
    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(sourcePort); 
    
    // Check Thor Port Type
    if (sourcePort.GetPortType() == HPRF) 
    {
        if (rfSourceLevel < 10dBm) 
        {
            // Low Power Path
            if (HighPowerPath != UTL_VOID) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Src_LP_Mod_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Source_Src_LP_Mod_Setup[ActiveEnclosure]);
            }
            
            // Waveform
            waveNamePort = waveName + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
            StringS1D definedWaveforms = RF.GetWaveforms(Src_LP_List[ActiveEnclosure]);
            if (definedWaveforms.AllNotEqual(waveNamePort)) {
                RF.DefineWaveform(waveNamePort, Src_LP_List[ActiveEnclosure], sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
            }
            RF.SelectWaveform(waveNamePort, Src_LP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            
            // AWG Connection
            RF.ConnectAWG(Src_LP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            
            // Modulation State
            RF.EnableModulation(Src_LP_List[ActiveEnclosure]);
            
            // Source Signal
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (SYS.TesterSimulated()) {
                    rf32Level[currSite] = rfSourceLevel[currSite];
                } else {
                    rf32Level[currSite] = rfSourceLevel[currSite] + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                }
            }
            if (rf32Level.AnyGreater(15dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 15dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP_List[ActiveEnclosure]);
                        return;
                    }
                }
                return;
            }
            RF.SetSource(Src_LP_List[ActiveEnclosure], rf32Level, rfFreq);
            
            // Trigger State
            if (syncRef != "") {            
                RF.ConnectTrigger(Src_LP_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
                RF.Prepare();
            } else {
                RF.Prepare();
                RF.StartAWG(Src_LP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            }

            swgRun = true;
            swgRunPort = Src_LP_List[ActiveEnclosure];
        } else {
            // High Power
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return;
            }

            // Check Max Power
            if (rfSourceLevel.AnyGreater(maxHPRFLevel) && AcquireHighPowerLicense(rfSourceLevel) && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            RF.SelectSetup(Source_Src_HP_Setup[ActiveEnclosure]);
            
            // Waveform
            waveNamePort = waveName + "Src_HP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
            StringS1D definedWaveforms = RF.GetWaveforms(Src_HP_List[ActiveEnclosure]);
            if (definedWaveforms.AllNotEqual(waveNamePort)) {
                RF.DefineWaveform(waveNamePort, Src_HP_List[ActiveEnclosure], sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
            }  
            RF.SelectWaveform(waveNamePort, Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            
            // AWG Connection
            RF.ConnectAWG(Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            
            // Modulation State
            RF.EnableModulation(Src_HP_List[ActiveEnclosure]);
            
            // Source Signal
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (SYS.TesterSimulated()) {
                    rf32Level[currSite] = rfSourceLevel[currSite] - 44dB;
                } else {              
                    rf32Level[currSite] = GetCalfactorPA(HPRFPACalfactor[sourcePort.GetPortIndex()], rfSourceLevel[currSite], ActiveEnclosure);         
                }
            }
            if (rf32Level.AnyGreater(5dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP_List[ActiveEnclosure]);
                    }
                }
                return;
            }
            RF.SetSource(Src_HP_List[ActiveEnclosure], rf32Level, rfFreq);
            
            // Trigger State
            if (syncRef != "") {
                RF.ConnectTrigger(Src_HP_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
                RF.Prepare();
            } else {
                RF.Prepare();
                RF.StartAWG(Src_HP_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
            }

            swgRun = true;
            swgRunPort = Src_HP_List[ActiveEnclosure];
        }
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
        return;
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B_List[ActiveEnclosure]);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != Source_Meas_B_Mod_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Source_Meas_B_Mod_Setup[ActiveEnclosure]);
        }
        
        // Waveform
        waveNamePort = waveName + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B_List[ActiveEnclosure]);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Meas_B_List[ActiveEnclosure], sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
        }    
        RF.SelectWaveform(waveNamePort, Meas_B_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
        
        // AWG Connection
        RF.ConnectAWG(Meas_B_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
        
        // Modulation State
        RF.EnableModulation(Meas_B_List[ActiveEnclosure]);
        
        // Source Signal
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (SYS.TesterSimulated()) {
                rf32Level[currSite] = rfSourceLevel[currSite];
            } else {
                rf32Level[currSite] = rfSourceLevel[currSite] + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
            }
        }
        if (rf32Level.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B_List[ActiveEnclosure]);
                }
            }
            return;
        }
        RF.SetSource(Meas_B_List[ActiveEnclosure], rf32Level, rfFreq);
        
        // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Meas_B_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Meas_B_List[ActiveEnclosure], RF_MODULATION_I_Q, RF_TONE_1);
        }

        swgRun = true;
        swgRunPort = Meas_B_List[ActiveEnclosure];
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTonesCWMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
    const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef)
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::SourceTwoTonesCWMod() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    return;
    
    // FloatM rf32Level1, rf32Level2;
    // unsigned long rfFreqUnsigned1 = freq1;
    // unsigned long rfFreqUnsigned2 = freq2;
    // StringS waveNamePort;

    // // Ensure Thor Active Sites is equal to BinTool Active Sites
    // DetectActiveSites();
    
    // // Check Thor Port Type
    // if (sourcePort.GetPortType() == HPRF) {
    //     // Check requested level
    //     if (level1 > 10dBm || level2 > 10dBm) {
    //         ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
    //         return;
    //     }
        
    //     // Low Power Path
    //     if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
    //         HighPowerPath.Clear();
    //         radiallDelay10ms = true;
    //     }
    //     if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
    //         (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         radiallDelay10ms = true;
    //     }
    //     if (radiallDelay10ms) {
    //         SetThorPortPath(sourcePort);
    //         UpdateThorPath();
    //         radiallDelay10ms = false;
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_CW_Mod") {
    //         RF.SelectSetup("Source_Src_LP_Two_Tones_CW_Mod");
    //     }
        
    //     // Waveform
    //     waveNamePort = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
    //     StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
    //     if (definedWaveforms.AllNotEqual(waveNamePort)) {
    //         RF.DefineWaveform(waveNamePort, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
    //         RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.SetWaveformLoopCount(waveNamePort, loop1, RF_MODULATION_I_Q, RF_TONE_1);
    //     }
    //     RF.SelectWaveform(waveNamePort, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
        
    //     // AWG Connection
    //     RF.ConnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
            
    //     // Modulation State
    //     RF.EnableModulation(Src_LP);
        
    //     // Source Signal
    //     if (SYS.TesterSimulated()) {
    //         rf32Level1 = level1;
    //         rf32Level2 = level2;
    //     } else {
    //         rf32Level1 = level1;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
    //         rf32Level2 = level2;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);     
    //     }
    //     if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP);
    //                 return;
    //             }
    //         }
    //         return;
    //     }
    //     RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2);        
 
    //     // Trigger State
    //     if (syncRef != "") {
    //         RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.Prepare();
    //     } else {
    //         RF.Prepare();
    //         RF.StartAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
    //     }

    //     swgRun = true;
    //     swgRunPort = Src_LP;
    // } else if (sourcePort.GetPortType() == RX) {
    //     ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
    //     return;
    // } else if (sourcePort.GetPortType() == TRX) {
    //     // Check Max Power
    //     if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
    //         ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B);
    //         return;
    //     }
    
    //     // Set Path
    //     if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
    //         (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         SetThorPortPath(sourcePort);
    //         UpdateThorPath();
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_CW_Mod") {
    //         RF.SelectSetup("Source_Meas_B_Two_Tones_CW_Mod");
    //     }
        
    //     // Waveform
    //     waveNamePort = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
    //     StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
    //     if (definedWaveforms.AllNotEqual(waveNamePort)) {
    //         RF.DefineWaveform(waveNamePort, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
    //         RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.SetWaveformLoopCount(waveNamePort, loop1, RF_MODULATION_I_Q, RF_TONE_1);
    //     }    
    //     RF.SelectWaveform(waveNamePort, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
    //     // AWG Connection
    //     RF.ConnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
    //     // Modulation State
    //     RF.EnableModulation(Meas_B);
        
    //     // Source Signals
    //     if (SYS.TesterSimulated()) {
    //         rf32Level1 = level1;
    //         rf32Level2 = level2;
    //     } else {
    //         rf32Level1 = level1;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
    //         rf32Level2 = level2;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
    //     }
    //     if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B);
    //             }
    //         }
    //         return;
    //     }
    //     RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2);
        
    //     // Trigger State
    //     if (syncRef != "") {
    //         RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
    //         RF.Prepare();
    //     } else {
    //         RF.Prepare();
    //         RF.StartAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
    //     }

    //     swgRun = true;
    //     swgRunPort = Meas_B;
    // } else {
    //     ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
    //     return;
    // }
}

void ThorRF::SourceTwoTonesMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
    const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, \
    const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef)
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::SourceTwoTonesMod() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    return;
    
//     FloatM rf32Level1, rf32Level2;
//     unsigned long rfFreqUnsigned1 = freq1;
//     unsigned long rfFreqUnsigned2 = freq2;
//     StringS waveNamePort1, waveNamePort2;

//     // Ensure Thor Active Sites is equal to BinTool Active Sites
//     DetectActiveSites();
    
//     // Check Thor Port Type
//     if (sourcePort.GetPortType() == HPRF) {
//         // Check requested level
//         if (level1 > 10dBm || level2 > 10dBm) {
//             ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
//             return;
//         }
        
//         // Low Power Path
//         if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
//             HighPowerPath.Clear();
//             radiallDelay10ms = true;
//         }
//         if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
//             (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
//             lastThorActiveSites != thorActiveSites) {
//             radiallDelay10ms = true;
//         }
//         if (radiallDelay10ms) {
//             SetThorPortPath(sourcePort);
//             UpdateThorPath();
//             radiallDelay10ms = false;
//         }
        
//         // RF Setup
//         if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_Mod") {
//             RF.SelectSetup("Source_Src_LP_Two_Tones_Mod");
//         }
        
//         // Waveform
//         // Waveform 1
//         waveNamePort1 = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
//         StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
//         if (definedWaveforms.AllNotEqual(waveNamePort1)) {
//             RF.DefineWaveform(waveNamePort1, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
//             RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.SetWaveformFilterFrequency(waveNamePort1, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
//         }
//         RF.SelectWaveform(waveNamePort1, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
//         // Waveform 2
//         waveNamePort2 = waveName2 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
//         definedWaveforms = RF.GetWaveforms(Src_LP);
//         if (definedWaveforms.AllNotEqual(waveNamePort2)) {
//             RF.DefineWaveform(waveNamePort2, Src_LP, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
//             RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.SetWaveformFilterFrequency(waveNamePort2, 100MHz, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.SetWaveformLoopCount(waveNamePort2, loop2, RF_MODULATION_I_Q, RF_TONE_2);
//         }
//         RF.SelectWaveform(waveNamePort2, Src_LP, RF_MODULATION_I_Q, RF_TONE_2);
        
//         // AWG Connection
//         RF.ConnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
            
//         // Modulation State
//         RF.EnableModulation(Src_LP);
        
//         // Source Signal
//         if (SYS.TesterSimulated()) {
//             rf32Level1 = level1;
//             rf32Level2 = level2;
//         } else {
//             rf32Level1 = level1;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
//             rf32Level2 = level2;// + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
//         }
//         if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
//             for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
//                 SITE currSite = siteIter.GetValue();
//                 if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
//                     ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP);
//                     return;
//                 }
//             }
//             return;
//         }
//         RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2);        

//         // Trigger State
//         if (syncRef != "") {
//             RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_BOTH);
//             RF.Prepare();
//         } else {
//             RF.Prepare();
//             RF.StartAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
//         }

//         swgRun = true;
//         swgRunPort = Src_LP;
//     } else if (sourcePort.GetPortType() == RX) {
//         ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
//         return;
//     } else if (sourcePort.GetPortType() == TRX) {
//         // Check Max Power
//         if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
//             ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B);
//             return;
//         }
    
//         // Set Path
//         if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
//             (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || 
//             lastThorActiveSites != thorActiveSites) {
//             SetThorPortPath(sourcePort);
//             UpdateThorPath();
//         }
        
//         // RF Setup
//         if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_Mod") {
//             RF.SelectSetup("Source_Meas_B_Two_Tones_Mod");
//         }
        
//         // Waveform
//         // Waveform 1
//         waveNamePort1 = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
//         StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
//         if (definedWaveforms.AllNotEqual(waveNamePort1)) {
//             RF.DefineWaveform(waveNamePort1, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
//             RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.SetWaveformFilterFrequency(waveNamePort1, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
//             RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
//         }    
//         RF.SelectWaveform(waveNamePort1, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
//         // Waveform 2
//         waveNamePort2 = waveName2 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
//         definedWaveforms = RF.GetWaveforms(Meas_B);
//         if (definedWaveforms.AllNotEqual(waveNamePort2)) {
//             RF.DefineWaveform(waveNamePort2, Meas_B, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
//             RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.SetWaveformFilterFrequency(waveNamePort2, 100MHz, RF_MODULATION_I_Q, RF_TONE_2);
//             RF.SetWaveformLoopCount(waveNamePort2, loop2, RF_MODULATION_I_Q, RF_TONE_2);
//         }    
//         RF.SelectWaveform(waveNamePort2, Meas_B, RF_MODULATION_I_Q, RF_TONE_2);
        
//         // AWG Connection
//         RF.ConnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
        
//         // Modulation State
//         RF.EnableModulation(Meas_B);
        
//         // Source Signals
//         if (SYS.TesterSimulated()) {
//             rf32Level1 = level1;
//             rf32Level2 = level2;
//         } else {
//             rf32Level1 = level1;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
//             rf32Level2 = level2;// + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2); 
//         }
//         if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
//             for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
//                 SITE currSite = siteIter.GetValue();
//                 if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
//                     ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B);
//                 }
//             }
//             return;
//         }
//         RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2);
        
//        // Trigger State
//         if (syncRef != "") {
//             RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_BOTH);
//             RF.Prepare();
//         } else {
//             RF.Prepare();
//             RF.StartAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
//         }

//         swgRun = true;
//         swgRunPort = Meas_B;
//     } else {
//         ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
//         return;
//     }
}

FloatM ThorRF::Measure(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW, const UnsignedS &average, RFDataModeS dataMode, FloatM1D &timeDomain)
{
    FloatM measPower, rf32Level, rfCalFactor;
    unsigned long rfFreqUnsigned = rfFreq;
    FloatS rfFreqMeasure;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    //DetectActiveSites();
    
    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(measurePort);
    
    // Resize Time Domain
    UnsignedS resBWUnsigned = resBW;
    if (timeDomain != UTL_VOID) {
        if (resBWUnsigned <= 100) {
            timeDomain.Resize(32768);
        } else if (resBWUnsigned == 300) {
            timeDomain.Resize(16384);
        } else if (resBWUnsigned == 1000) {
            timeDomain.Resize(4096);
        } else if (resBWUnsigned == 3000) {
            timeDomain.Resize(2048);
        } else if (resBWUnsigned == 10000) {
            timeDomain.Resize(512);
        } else if (resBWUnsigned == 30000) {
            timeDomain.Resize(128);
        } else if (resBWUnsigned == 100000) {
            timeDomain.Resize(32);
        }
    }
    
    // Setup Measurement Path
    switch(measType) {
        case SCALAR:
            MeasurementPath = ECBIT_21 + ECBIT_22;
            break;
        case PIN:
            MeasurementPath = ECBIT_21;
            break;
        case H2:
            MeasurementPath.Erase();
            break;
        case H3:
            MeasurementPath = ECBIT_22;
            break;
    }

    // HPRF
    if (measurePort.GetPortType() == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP_List[ActiveEnclosure]);
                return measPower;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Src_LP_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Measure_Src_LP_Setup[ActiveEnclosure]);
            }
        
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0dB;
            } else {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    rfCalFactor[currSite] = GetCalfactor(HPRFCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                }
            }
        
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP_List[ActiveEnclosure]);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP_List[ActiveEnclosure]);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP_List[ActiveEnclosure]);
            RF.SetMeasure(Src_LP_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Src_LP_List[ActiveEnclosure]);
            RF.Wait(Src_LP_List[ActiveEnclosure]);
            RF.ReadPower(Src_LP_List[ActiveEnclosure], measPower, measPower);
            measPower += rfCalFactor;
            
            // Time Domain
            if (timeDomain != UTL_VOID) {
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                }
            }
        // High Power
        } else {
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return measPower;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return measPower;
            }
            
            // Check Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue();
                            rfCalFactor[currSite] = GetCalfactor(HPRFPINCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue();
                            rfCalFactor[currSite] = GetCalfactor(HPRFH2Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue();
                            rfCalFactor[currSite] = GetCalfactor(HPRFH3Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = 3.0 * rfFreq;
                    break;
            }
            
            // High Power Path
            if (HighPowerPath != ECBIT_2) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms || measurementType != measType) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            measurementType = measType;
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_A_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Measure_Meas_A_Setup[ActiveEnclosure]);
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP_List[ActiveEnclosure]);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A_List[ActiveEnclosure]);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_A_List[ActiveEnclosure]);
            RF.SetMeasure(Meas_A_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreqMeasure, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Meas_A_List[ActiveEnclosure]);
            RF.Wait(Meas_A_List[ActiveEnclosure]);
            RF.ReadPower(Meas_A_List[ActiveEnclosure], measPower, measPower);
            measPower += rfCalFactor;
            if (timeDomain != UTL_VOID) {
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                }
            }
        }
    // RX
    } else if (measurePort.GetPortType() == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A_List[ActiveEnclosure]);
            return measPower;
        }
    
        // Set Path
        if (((measurePort.GetPortIndex()%4 == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) || \
            ((measurePort.GetPortIndex()%4 == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) || \
            ((measurePort.GetPortIndex()%4 == 2) && (RXPath != ECBIT_19 + ECBIT_20)) || \
            ((measurePort.GetPortIndex()%4 == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) || \
            ((measurePort.GetPortIndex()%4 == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) || \
            ((measurePort.GetPortIndex()%4 == 5) && (RXPath != ECBIT_19 + ECBIT_13)) || \
            ((measurePort.GetPortIndex()%4 == 6) && (RXPath != ECBIT_19)) || \
            ((measurePort.GetPortIndex()%4 == 7) && (RXPath != ECBIT_19 + ECBIT_14)) || \
            ((measurePort.GetPortIndex()%4 == 8) && (RXPath != ECBIT_15 + ECBIT_16)) || \
            ((measurePort.GetPortIndex()%4 == 9) && (RXPath != ECBIT_15)) || \
            ((measurePort.GetPortIndex()%4 == 10) && (RXPath.GetNumPins() > 0)) || \
            ((measurePort.GetPortIndex()%4 == 11) && (RXPath != ECBIT_16)) || \
            ((measurePort.GetPortIndex()%4 == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) || \
            ((measurePort.GetPortIndex()%4 == 13) && (RXPath != ECBIT_20 + ECBIT_17)) || \
            ((measurePort.GetPortIndex()%4 == 14) && (RXPath != ECBIT_20)) || \
            ((measurePort.GetPortIndex()%4 == 15) && (RXPath != ECBIT_20 + ECBIT_18)) || \
            (measurementType != measType)) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_A_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Measure_Meas_A_Setup[ActiveEnclosure]);
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30dB;
        } else {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                rfCalFactor[currSite] = GetCalfactor(RXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
            }
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_A_List[ActiveEnclosure]);
                }
            }
            return measPower;
        }
        
        // Measurement Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A_List[ActiveEnclosure]);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_A_List[ActiveEnclosure]);
        RF.SetMeasure(Meas_A_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, resBW, average);
        RF.Prepare();

        // Start Measure
        RF.StartMeasure(Meas_A_List[ActiveEnclosure]);
        RF.Wait(Meas_A_List[ActiveEnclosure]);
        RF.ReadPower(Meas_A_List[ActiveEnclosure], measPower, measPower);
        measPower += rfCalFactor;
        if (timeDomain != UTL_VOID) {
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }
    // TRX
    } else if (measurePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B_List[ActiveEnclosure]);
            return measPower;
        }
    
        // Set Path
        if ((measurePort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (measurePort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
            (measurePort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (measurePort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_B_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Measure_Meas_B_Setup[ActiveEnclosure]);
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0dB;
        } else {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                rfCalFactor = GetCalfactor(TRXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
            }
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B_List[ActiveEnclosure]);
                }
            }
            return measPower;
        }
        
        // Measure Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B_List[ActiveEnclosure]);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B_List[ActiveEnclosure]);
        RF.SetMeasure(Meas_B_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, resBW, average);
        RF.Prepare();
        
        // Start Measure
        RF.StartMeasure(Meas_B_List[ActiveEnclosure]);
        RF.Wait(Meas_B_List[ActiveEnclosure]);
        RF.ReadPower(Meas_B_List[ActiveEnclosure], measPower, measPower);
        measPower += rfCalFactor;
        if (timeDomain != UTL_VOID) {
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return measPower;
    }
    
    return measPower;
}

FloatM1D ThorRF::MeasureUser(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, \
    const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average, RFDataModeS dataMode, const StringS &syncRef)
{
    FloatM rf32Level, rfCalFactor;
    unsigned long rfFreqUnsigned = rfFreq;
    FloatS rfFreqMeasure;
    FloatM1D timeDomain(samples);

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    //DetectActiveSites();
    
    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(measurePort);
    
    // Store Measurement Setup
    digitizerSampleSize = samples;
    measureRFFreq = rfFreq;
       
    // Setup Measurement Path
    switch(measType) {
        case SCALAR:
            MeasurementPath = ECBIT_21 + ECBIT_22;
            break;
        case PIN:
            MeasurementPath = ECBIT_21;
            break;
        case H2:
            MeasurementPath.Erase();
            break;
        case H3:
            MeasurementPath = ECBIT_22;
            break;
    }

    // HPRF
    if (measurePort.GetPortType() == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            measurementType = SCALAR;

            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP_List[ActiveEnclosure]);
                return timeDomain;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Src_LP_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Measure_Src_LP_Setup[ActiveEnclosure]);
            }
            
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0dB;
            } else {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    rfCalFactor[currSite] = GetCalfactor(HPRFCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                }
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP_List[ActiveEnclosure]);
                    }
                }
                return timeDomain;
            }
            
            // Set Measure
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntS loOffsetUnsigned = LOOffset;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP_List[ActiveEnclosure]);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
            IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Src_LP_List[ActiveEnclosure]);
            RF.SetMeasureUser(Src_LP_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);

            // Digitizer Setup
            UnsignedS sampleRateUnsigned = sampleRate;
            UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Src_LP_List[ActiveEnclosure]);
            UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Src_LP_List[ActiveEnclosure]);
            UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Src_LP_List[ActiveEnclosure]);
            RF.SetDigitizer(Src_LP_List[ActiveEnclosure], sampleRate, samples, average);
            
            // Trigger State
            if (syncRef != "") {
                measDataMode = dataMode;
                measThorPort = measurePort;
                RF.ConnectTrigger(Src_LP_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef);
                RF.Prepare();
                digRun = true;
                digRunPort = Src_LP_List[ActiveEnclosure];
            } else {
                RF.Prepare();
                RF.StartMeasure(Src_LP_List[ActiveEnclosure]);
                RF.Wait(Src_LP_List[ActiveEnclosure]);
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", UTL_VOID, NO_SITES, Src_LP_List[ActiveEnclosure]);
                    return timeDomain;
                }
            }       
        // High Power
        } 
        else {
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return timeDomain;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_HP_List[ActiveEnclosure]);
                return timeDomain;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms || measurementType != measType) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            measurementType = measType;
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_A_Setup[ActiveEnclosure]) {
                RF.SelectSetup(Measure_Meas_A_Setup[ActiveEnclosure]);
            }
            
            // Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue(); 
                            rfCalFactor[currSite] = GetCalfactor(HPRFPINCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue();
                            rfCalFactor[currSite] = GetCalfactor(HPRFH2Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                            SITE currSite = siteIter.GetValue();
                            rfCalFactor[currSite] = GetCalfactor(HPRFH3Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
                        }
                    }
                    rfFreqMeasure = 3.0 * rfFreq;
                    break;
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP_List[ActiveEnclosure]);
                    }
                }
                return timeDomain;
            }
            
            // Measure Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntS loOffsetUnsigned = LOOffset;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A_List[ActiveEnclosure]);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
            IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_A_List[ActiveEnclosure]);
            RF.SetMeasureUser(Meas_A_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreqMeasure, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
            
            // Setup Digitizer
            UnsignedS sampleRateUnsigned = sampleRate;
            UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_A_List[ActiveEnclosure]);
            UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_A_List[ActiveEnclosure]);
            UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_A_List[ActiveEnclosure]);
            RF.SetDigitizer(Meas_A_List[ActiveEnclosure], sampleRate, samples, average);
            
            // Trigger State
            if (syncRef != "") {
                measDataMode = dataMode;
                measThorPort = measurePort;
                RF.ConnectTrigger(Meas_A_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef);
                RF.Prepare();
                digRun = true;
                digRunPort = Meas_A_List[ActiveEnclosure];
            } else {
                RF.Prepare();
                RF.StartMeasure(Meas_A_List[ActiveEnclosure]);
                RF.Wait(Meas_A_List[ActiveEnclosure]);
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    if (measurementType == PIN) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else if (measurementType == H2) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else if (measurementType == H3) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
                        return timeDomain;
                    }
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
                    return timeDomain;
                }
            }  
        }
    // RX
    } else if (measurePort.GetPortType() == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A_List[ActiveEnclosure]);
            return timeDomain;
        }
    
        // Set Path
        if (((measurePort.GetPortIndex()%4 == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) || \
            ((measurePort.GetPortIndex()%4 == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) || \
            ((measurePort.GetPortIndex()%4 == 2) && (RXPath != ECBIT_19 + ECBIT_20)) || \
            ((measurePort.GetPortIndex()%4 == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) || \
            ((measurePort.GetPortIndex()%4 == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) || \
            ((measurePort.GetPortIndex()%4 == 5) && (RXPath != ECBIT_19 + ECBIT_13)) || \
            ((measurePort.GetPortIndex()%4 == 6) && (RXPath != ECBIT_19)) || \
            ((measurePort.GetPortIndex()%4 == 7) && (RXPath != ECBIT_19 + ECBIT_14)) || \
            ((measurePort.GetPortIndex()%4 == 8) && (RXPath != ECBIT_15 + ECBIT_16)) || \
            ((measurePort.GetPortIndex()%4 == 9) && (RXPath != ECBIT_15)) || \
            ((measurePort.GetPortIndex()%4 == 10) && (RXPath.GetNumPins() > 0)) || \
            ((measurePort.GetPortIndex()%4 == 11) && (RXPath != ECBIT_16)) || \
            ((measurePort.GetPortIndex()%4 == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) || \
            ((measurePort.GetPortIndex()%4 == 13) && (RXPath != ECBIT_20 + ECBIT_17)) || \
            ((measurePort.GetPortIndex()%4 == 14) && (RXPath != ECBIT_20)) || \
            ((measurePort.GetPortIndex()%4 == 15) && (RXPath != ECBIT_20 + ECBIT_18)) || \
            (measurementType != measType)) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_A_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Measure_Meas_A_Setup[ActiveEnclosure]);
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30dB;
        } else {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                rfCalFactor[currSite] = GetCalfactor(RXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
            }
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_A_List[ActiveEnclosure]);
                }
            }
            return timeDomain;
        }
        
        // Measure Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        IntS loOffsetUnsigned = LOOffset;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A_List[ActiveEnclosure]);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
        IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_A_List[ActiveEnclosure]);
        RF.SetMeasureUser(Meas_A_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
        
        // Setup Digitizer
        UnsignedS sampleRateUnsigned = sampleRate;
        UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_A_List[ActiveEnclosure]);
        UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_A_List[ActiveEnclosure]);
        UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_A_List[ActiveEnclosure]);
        RF.SetDigitizer(Meas_A_List[ActiveEnclosure], sampleRate, samples, average);
        
        // Trigger State
        if (syncRef != "") {
            measDataMode = dataMode;
            measThorPort = measurePort;
            RF.ConnectTrigger(Meas_A_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef);
            RF.Prepare();
            digRun = true;
            digRunPort = Meas_A_List[ActiveEnclosure];
        } else {
            RF.Prepare();
            RF.StartMeasure(Meas_A_List[ActiveEnclosure]);
            RF.Wait(Meas_A_List[ActiveEnclosure]);
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }  
    // TRX
    } else if (measurePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B_List[ActiveEnclosure]);
            return timeDomain;
        }
    
        // Set Path
        if ((measurePort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (measurePort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
            (measurePort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (measurePort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != Measure_Meas_B_Setup[ActiveEnclosure]) {
            RF.SelectSetup(Measure_Meas_B_Setup[ActiveEnclosure]);
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0dB;
        } else {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                rfCalFactor[currSite] = GetCalfactor(TRXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
            }
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B_List[ActiveEnclosure]);
                }
            }
            return timeDomain;
        }

        // Setup Measure
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        IntS loOffsetUnsigned = LOOffset;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B_List[ActiveEnclosure]);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B_List[ActiveEnclosure])[ActiveSites.GetLargestSite()];
        IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_B_List[ActiveEnclosure]);
        RF.SetMeasureUser(Meas_B_List[ActiveEnclosure], RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
        
        // Setup Digitizer
        UnsignedS sampleRateUnsigned = sampleRate;
        UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_B_List[ActiveEnclosure]);
        UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_B_List[ActiveEnclosure]);
        UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_B_List[ActiveEnclosure]);
        RF.SetDigitizer(Meas_B_List[ActiveEnclosure], sampleRate, samples, average);       
        
        // Trigger State
        if (syncRef != "") {
            measDataMode = dataMode;
            measThorPort = measurePort;
            RF.ConnectTrigger(Meas_B_List[ActiveEnclosure], DSP_TRIGGER_START, syncRef);
            RF.Prepare();
            digRun = true;
            digRunPort = Meas_B_List[ActiveEnclosure];
        } else {
            RF.Prepare();
            RF.StartMeasure(Meas_B_List[ActiveEnclosure]);
            RF.Wait(Meas_B_List[ActiveEnclosure]);
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }  
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return timeDomain;
    }
    
    return timeDomain;
}

void ThorRF::Start(const PinM &trigPin, const StringS &syncRef, SyncRefSourceTypeS syncRefSource)
{
    if (syncRef != "" && trigPin != UTL_VOID) {
        SYS.ConnectSyncRef(trigPin, syncRef, syncRefSource);
        TIME.Wait(1.0ms);
    }
    
    if (swgRun && syncRef != "") {
        if (RF.GetAWGConnectState(swgRunPort, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
            RF.StartAWG(swgRunPort, RF_MODULATION_I_Q, RF_TONE_BOTH);
        } else {
            RF.StartAWG(swgRunPort, RF_MODULATION_I_Q, RF_TONE_1);
        }
    }
    
    if (digRun && syncRef != "") {
        RF.StartMeasure(digRunPort);
    }
    
    if (syncRefSource == SYNC_REF_SOURCE_SEQUENCE)
        ;
    else if (syncRef != "" && trigPin != UTL_VOID) {
        SYS.GenerateTrigger(trigPin);
    }
}

FloatM1D ThorRF::ReadTimeDomain()
{
    FloatM1D timeDomain(digitizerSampleSize);
    unsigned long rfFreqUnsigned = measureRFFreq;
    
    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(measThorPort);

    if (measDataMode != RF_DATA_RAW && measDataMode != RF_DATA_CALIBRATED) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Data Mode!", measDataMode, NO_SITES, UTL_VOID);
        return timeDomain;
    }

    // HPRF
    if (measThorPort.GetPortType() == HPRF) {
        if (measurementType == SCALAR) {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Src_LP_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(HPRFCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
                }
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP_List[ActiveEnclosure]);
                return timeDomain;
            }
        } else {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (measurementType == PIN) {
                        timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(HPRFPINCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
                    } else if (measurementType == H2) {
                        timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(HPRFH2Calfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
                    } else if (measurementType == H3) {
                        timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(HPRFH3Calfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
                    } else {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A_List[ActiveEnclosure]);
                        return timeDomain;
                    }
                }
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP_List[ActiveEnclosure]);
                return timeDomain;
            }
        }
    } else if (measThorPort.GetPortType() == RX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_A_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(RXCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
            }
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP_List[ActiveEnclosure]);
            return timeDomain;
        }
    } else if (measThorPort.GetPortType() == TRX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_B_List[ActiveEnclosure], RF_DATA_CALIBRATED, timeDomain, timeDomain);
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                timeDomain[currSite] *= CONV.dBToMagRatio(GetCalfactor(TRXCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure));
            }
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP_List[ActiveEnclosure]);
            return timeDomain;
        }
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return timeDomain;
    }
    
    return timeDomain;
}

FloatM1D ThorRF::Measure1PortVector(ThorRFPort &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, \
    const FloatS &resBW, const UnsignedS &average)
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::Measure1PortVector() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    FloatM1D s11Calibrated(2);
    return s11Calibrated;

    // FloatM1D s11Raw(2), s11Calibrated(2);
    // FloatM rf32Level;
    // unsigned long rfFreqUnsigned = rfFreq;
    // OnePortErrorTerms onePortErrorTerms;

    // // Ensure Thor Active Sites is equal to BinTool Active Sites
    // DetectActiveSites();

    // // RX Port
    // if (thorPort.GetPortType() == RX) {
    //     ERR.ReportError(ERR_INVALID_PIN, "RX Port does not support vector measurement", UTL_VOID, NO_SITES, Meas_A);
    //     return s11Raw;
    // // HPRF Port
    // } else if (thorPort.GetPortType() == HPRF) {
    //     // Check Max Power
    //     if (rfMeasureLevel.AnyGreater(10dBm)) {
    //         ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
    //         return s11Raw;
    //     }
    
    //     // Low Power Path
    //     if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
    //         HighPowerPath.Clear();
    //         radiallDelay10ms = true;
    //     }
    //     if ((thorPort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
    //         (thorPort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         radiallDelay10ms = true;
    //     }
    //     if (radiallDelay10ms) {
    //         SetThorPortPath(thorPort);
    //         UpdateThorPath();
    //         radiallDelay10ms = false;
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup() != "OnePort_Src_LP") {
    //         RF.SelectSetup("OnePort_Src_LP");
    //     }

    //     // RF32 Level
    //     if (SYS.TesterSimulated()) {
    //         rf32Level = rfMeasureLevel;
    //     } else {
    //         rf32Level = rfMeasureLevel;// + GetCalfactor(HPRFCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
    //     }
    //     if (rf32Level.AnyGreater(10dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level[currSite] > 10dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
    //             }
    //         }
    //         return s11Raw;
    //     }
        
    //     // Setup Measure
    //     IntM rf32LevelUnsigned = rf32Level;
    //     unsigned long rfFreqUnsigned = rfFreq;
    //     UnsignedS resBWUnsigned = resBW;
    //     IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
    //     unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
    //     UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP);
    //     RF.SetMeasure1PortVector(Src_LP, rf32Level, rfFreq, resBW, average);
    //     RF.Prepare();

    //     // Start Measure
    //     RF.StartMeasure(Src_LP);
    //     RF.Wait(Src_LP);
    //     RF.Read1PortVector(Src_LP, RF_VECTOR_CARTESIAN, s11Raw, s11Raw);
        
    //     // Obtain One Port Error Terms
    //     if (SYS.TesterSimulated()) {
    //         FloatM1D e00(2, 0.0), e11(2, 0.0), e10e01(2, 0.707);
    //         onePortErrorTerms.e00 = e00;
    //         onePortErrorTerms.e11 = e11;
    //         onePortErrorTerms.e10e01 = e10e01;
    //     } else {
    //         //onePortErrorTerms = 0.0;//GetCalfactor(HPRFOnePortCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
    //     }
        
    //     // Deembedding
    //     s11Calibrated = SOLTMATH.DeembedOnePortMeasurement(s11Raw, onePortErrorTerms);
    // // TRX Port
    // } else if (thorPort.GetPortType() == TRX) {
    //     // Check Max Power
    //     if (rfMeasureLevel.AnyGreater(10dBm)) {
    //         ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
    //         return s11Raw;
    //     }
    
    //     // Set Path
    //     if ((thorPort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (thorPort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
    //         (thorPort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (thorPort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         SetThorPortPath(thorPort);
    //         UpdateThorPath();
    //     }
        
    //     // RF Setup
    //     if (RF.GetCurrentSetup() != "OnePort_Meas_B") {
    //         RF.SelectSetup("OnePort_Meas_B");
    //     }

    //     // RF32 Level
    //     if (SYS.TesterSimulated()) {
    //         rf32Level = rfMeasureLevel;
    //     } else {
    //         rf32Level = rfMeasureLevel;// + GetCalfactor(TRXCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
    //     }
    //     if (rf32Level.AnyGreater(10dBm)) {
    //         for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //             SITE currSite = siteIter.GetValue();
    //             if (rf32Level[currSite] > 10dBm) {
    //                 ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
    //             }
    //         }
    //         return s11Raw;
    //     }
        
    //     // Measure Setup
    //     IntM rf32LevelUnsigned = rf32Level;
    //     unsigned long rfFreqUnsigned = rfFreq;
    //     UnsignedS resBWUnsigned = resBW;
    //     IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
    //     unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
    //     UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B);
    //     RF.SetMeasure1PortVector(Meas_B, rf32Level, rfFreq, resBW, average);
    //     RF.Prepare();
        
    //     // Start Measure
    //     RF.StartMeasure(Meas_B);
    //     RF.Wait(Meas_B);
    //     RF.Read1PortVector(Meas_B, RF_VECTOR_CARTESIAN, s11Raw, s11Raw);
        
    //     // Obtain One Port Error Terms
    //     if (SYS.TesterSimulated()) {
    //         FloatM1D zero(2, 0.0), one(2, 0.707);
    //         onePortErrorTerms.e00 = zero;
    //         onePortErrorTerms.e11 = zero;
    //         onePortErrorTerms.e10e01 = one;
    //     } else {
    //         //onePortErrorTerms = 0.0;//GetCalfactor(TRXOnePortCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
    //     }
        
    //     // Deembedding
    //     s11Calibrated = SOLTMATH.DeembedOnePortMeasurement(s11Raw, onePortErrorTerms);
    // }
    
    // // Return Format Type
    // if (resultType != RF_VECTOR_CARTESIAN) {
    //     s11Calibrated = CONV.CartesianToPolar(s11Calibrated);
    //     if (resultType == RF_VECTOR_LOG_POLAR || resultType == RF_VECTOR_RETURN_LOSS) {
    //         s11Calibrated.SetValue(0, CONV.MagRatioTodB(s11Calibrated[0]));
    //     } else if (resultType == RF_VECTOR_VSWR) {
    //         s11Calibrated.SetValue(0, (1 + s11Calibrated[0]) / (1 - s11Calibrated[0]));
    //     }
    // }

    // return s11Calibrated;
}

FloatM1D ThorRF::Measure2PortsVector(ThorRFPort &thorPort1, ThorRFPort &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, \
    const FloatS &resBW, const UnsignedS &average)
{
    ERR.ReportError(ERR_GENERIC_CRITICAL, "ThorRF::Measure2PortsVector() is not supported in this version of ThorRF driver", UTL_VOID, NO_SITES, UTL_VOID);
    FloatM1D sParamCalibrated(8);
    return sParamCalibrated;

    // FloatM1D sParamRaw(8), sParamCalibrated(8);
    // unsigned long rfFreqUnsigned = rfFreq;
    // FloatM scalarCalfactor, rf32Level;
    // OnePortErrorTerms port1ErrorTerms, port2ErrorTerms;
    // TwoPortsErrorTerms twoPortsErrorTerms;

    // // Ensure Thor Active Sites is equal to BinTool Active Sites
    // DetectActiveSites();
    
    // // Check Port Pairs 
    // if (thorPort1.GetPortType() == RX || thorPort2.GetPortType() == RX) {
    //     ERR.ReportError(ERR_GENERIC_CRITICAL, "RX Port cannot be used for vector measurement!!", UTL_VOID, NO_SITES, Meas_A);
    //     return sParamRaw;
    // }
    // if (thorPort1.GetPortType() == thorPort2.GetPortType()) {
    //     ERR.ReportError(ERR_GENERIC_CRITICAL, "Two Ports vector measurement must be across HPRF and TRX ports!!!", UTL_VOID, NO_SITES, UTL_VOID);
    //     return sParamRaw;
    // }
    
    // // Check Max Power
    // if (rfMeasureLevel.AnyGreater(10dBm)) {
    //     ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, UTL_VOID);
    //     return sParamRaw;
    // }
    
    // // Set Path
    // if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
    //     HighPowerPath.Clear();
    //     radiallDelay10ms = true;
    // }
    // if (thorPort1.GetPortType() == HPRF) {
    //     if ((thorPort1.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort1.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
    //         (thorPort1.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort1.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         radiallDelay10ms = true;
    //     }
    // } else if (thorPort2.GetPortType() == HPRF) {
    //     if ((thorPort2.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort2.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
    //         (thorPort2.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort2.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
    //         lastThorActiveSites != thorActiveSites) {
    //         radiallDelay10ms = true;
    //     }
    // }
    // if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //     if (radiallDelay10ms || (thorPort2.GetPortIndex() == 0 && TRXPath != ECBIT_24) || \
    //         (thorPort2.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || (thorPort2.GetPortIndex() == 2 && TRXPath != ECBIT_23) || \
    //         (thorPort2.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) { 
    //         SetThorPortPath(thorPort1);
    //         SetThorPortPath(thorPort2);
    //         UpdateThorPath();
    //         radiallDelay10ms = false;
    //     }
    // } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //     if (radiallDelay10ms || (thorPort1.GetPortIndex() == 0 && TRXPath != ECBIT_24) || \
    //         (thorPort1.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || (thorPort1.GetPortIndex() == 2 && TRXPath != ECBIT_23) || \
    //         (thorPort1.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) {
    //         SetThorPortPath(thorPort1);
    //         SetThorPortPath(thorPort2);
    //         UpdateThorPath();
    //         radiallDelay10ms = false;
    //     }
    // }
    
    // // RF32 Level
    // if (SYS.TesterSimulated()) {
    //     scalarCalfactor = 0.0dB;
    // } else {
    //     if (thorPort1.GetPortType() == HPRF) {
    //         scalarCalfactor = 0.0;//GetCalfactor(HPRFCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
    //     } else if (thorPort1.GetPortType() == TRX) {
    //         scalarCalfactor = 0.0;//GetCalfactor(TRXCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
    //     }
    // }
    // rf32Level = rfMeasureLevel + scalarCalfactor;
    // if (rf32Level.AnyGreater(10dBm)) {
    //     for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
    //         SITE currSite = siteIter.GetValue();
    //         if (rf32Level[currSite] > 10dBm) {
    //             ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, UTL_VOID);
    //         }
    //     }
    //     return sParamRaw;
    // }
    
    // // Perform 2-Ports Vector Measurement based on Active Sites
    // Sites activeSites = ActiveSites;
    // // Two Stages
    // if ((activeSites & (SITE_1 + SITE_3)).GetNumSites() == 2 || (activeSites & (SITE_2 + SITE_4)).GetNumSites() == 2) {
    //     // First Stage
    //     RunTime.SetActiveSites((activeSites & SITE_1) + (activeSites & SITE_2));
    //     EnableSites((activeSites & SITE_1) + (activeSites & SITE_2));
        
    //     // Measure S-Parameters
    //     if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //         RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
    //         RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
    //         RF.StartMeasure(Src_LP + Meas_B);
    //         RF.Wait(Src_LP + Meas_B);
    //         RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
    //     } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //         RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
    //         RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
    //         RF.StartMeasure(Meas_B + Src_LP);
    //         RF.Wait(Meas_B + Src_LP);
    //         RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
    //     }

    //     // Second Stage
    //     EnableSites((activeSites & SITE_3) + (activeSites & SITE_4));
    //     RunTime.SetActiveSites((activeSites & SITE_3) + (activeSites & SITE_4));
        
    //     // Measure S-Parameters
    //     if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //         RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
    //         RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
    //         RF.StartMeasure(Src_LP + Meas_B);
    //         RF.Wait(Src_LP + Meas_B);
    //         RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
    //     } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //         RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
    //         RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
    //         RF.StartMeasure(Meas_B + Src_LP);
    //         RF.Wait(Meas_B + Src_LP);
    //         RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw); 
    //     }
        
    //     // Enable all active sites
    //     RunTime.SetActiveSites(activeSites);
    //     EnableSites(activeSites);
    // // One Stage 
    // } else {
    //     // RF Setup
    //     if ((activeSites & (SITE_1 + SITE_2)).GetNumSites() == 2) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site2") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site2") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
    //             }
    //         }
    //      } else if ((activeSites & (SITE_1 + SITE_4)).GetNumSites() == 2) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site4") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site4");
    //             }
    //         } else if (thorPort1.GetPortIndex() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site4") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site4");
    //             }
    //         }
    //     } else if ((activeSites & (SITE_2 + SITE_3)).GetNumSites() == 2) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2_Site3") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2_Site3");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2_Site3") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2_Site3");
    //             }
    //         }
    //     } else if ((activeSites & (SITE_3 + SITE_4)).GetNumSites() == 2) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3_Site4") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3_Site4") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
    //             }
    //         }
    //     } else if ((activeSites & SITE_1).GetNumSites() == 1) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1");
    //             }
    //         }
    //     } else if ((activeSites & SITE_2).GetNumSites() == 1) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2");
    //             }
    //         }
    //     } else if ((activeSites & SITE_3).GetNumSites() == 1) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3");
    //             }
    //         }
    //     } else if ((activeSites & SITE_4).GetNumSites() == 1) {
    //         if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site4") {
    //                 RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site4");
    //             }
    //         } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //             if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site4") {
    //                 RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site4");
    //             }
    //         }
    //     }
        
    //     // Measure S-Parameters
    //     if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //         // Measure Setup
    //         IntM rf32LevelUnsigned = rf32Level;
    //         unsigned long rfFreqUnsigned = rfFreq;
    //         UnsignedS resBWUnsigned = resBW;
    //         IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
    //         unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
    //         UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP);
    //         RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
            
    //         // Start Measure
    //         RF.StartMeasure(Src_LP + Meas_B);
    //         RF.Wait(Src_LP + Meas_B);
    //         RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
    //     } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //         // Measure Setup
    //         IntM rf32LevelUnsigned = rf32Level;
    //         unsigned long rfFreqUnsigned = rfFreq;
    //         UnsignedS resBWUnsigned = resBW;
    //         IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
    //         unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
    //         UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B);
    //         RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
    //         RF.Prepare();
            
    //         // Start Measure
    //         RF.StartMeasure(Meas_B + Src_LP);
    //         RF.Wait(Meas_B + Src_LP);
    //         RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
    //     }
    // }
    
    // // Obtain Error Terms
    // if (SYS.TesterSimulated()) {
    //     FloatM1D zero(2, 0.0), one(2, 0.707);
    //     port1ErrorTerms.e00 = zero;
    //     port1ErrorTerms.e11 = zero;
    //     port1ErrorTerms.e10e01 = one;
    //     port2ErrorTerms.e00 = zero;
    //     port2ErrorTerms.e11 = zero;
    //     port2ErrorTerms.e10e01 = one;
    //     twoPortsErrorTerms.e30 = zero;
    //     twoPortsErrorTerms.e_03 = zero;
    //     twoPortsErrorTerms.e22 = zero;
    //     twoPortsErrorTerms.e10e32 = one;
    //     twoPortsErrorTerms.e_23e_01 = one;
    //     twoPortsErrorTerms.e_11 = zero;
    // } else {
    //     if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
    //         //port1ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
    //         //port2ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort2.GetPortIndex()], rfFreqUnsigned);
    //         //twoPortsErrorTerms = GetCalfactor(HPRF_TRX_TwoPortsCalfactor[thorPort1.GetPortIndex()][thorPort2.GetPortIndex()], rfFreqUnsigned);
    //     } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
    //         //port1ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
    //         //port2ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort2.GetPortIndex()], rfFreqUnsigned);
    //         //twoPortsErrorTerms = GetCalfactor(TRX_HPRF_TwoPortsCalfactor[thorPort1.GetPortIndex()][thorPort2.GetPortIndex()], rfFreqUnsigned);
    //     }
    // }
    
    // // Deembedding
    // sParamCalibrated = SOLTMATH.DeembedTwoPortsMeasurement(sParamRaw, port1ErrorTerms, port2ErrorTerms, twoPortsErrorTerms);
    
    // // Return Format Type
    // if (resultType == RF_VECTOR_POLAR || resultType == RF_VECTOR_LOG_POLAR) {
    //     sParamCalibrated = CONV.CartesianToPolar(sParamCalibrated);
    //     if (resultType == RF_VECTOR_LOG_POLAR) {
    //         sParamCalibrated.SetValue(0, CONV.MagRatioTodB(sParamCalibrated[0]));
    //         sParamCalibrated.SetValue(2, CONV.MagRatioTodB(sParamCalibrated[2]));
    //         sParamCalibrated.SetValue(4, CONV.MagRatioTodB(sParamCalibrated[4]));
    //         sParamCalibrated.SetValue(6, CONV.MagRatioTodB(sParamCalibrated[6]));
    //     }
    // }
    
    // return sParamCalibrated;
}

void ThorRF::CleanUp(const PinM &trigPin)
{
    if (swgRun) {
        if (swgRunPort == Src_LP) {
            if (RF.GetAWGConnectState(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_LP);
        } else if (swgRunPort == Src_LP_2) {
            if (RF.GetAWGConnectState(Src_LP_2, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_LP_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_LP_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_LP_2, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_LP_2, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_LP_2);
        } else if (swgRunPort == Src_LP_3) {
            if (RF.GetAWGConnectState(Src_LP_3, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_LP_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_LP_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_LP_3, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_LP_3, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_LP_3);
        } else if (swgRunPort == Src_LP_4) {
            if (RF.GetAWGConnectState(Src_LP_4, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_LP_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_LP_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_LP_4, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_LP_4, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_LP_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_LP_4);
        } else if (swgRunPort == Src_HP) {
            if (RF.GetAWGConnectState(Src_HP, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_HP);
        } else if (swgRunPort == Src_HP_2) {
            if (RF.GetAWGConnectState(Src_HP_2, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_HP_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_HP_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_HP_2, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_HP_2, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_HP_2);
        } else if (swgRunPort == Src_HP_3) {
            if (RF.GetAWGConnectState(Src_HP_3, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_HP_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_HP_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_HP_3, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_HP_3, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_HP_3);
        } else if (swgRunPort == Src_HP_4) {
            if (RF.GetAWGConnectState(Src_HP_4, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Src_HP_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Src_HP_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Src_HP_4, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Src_HP_4, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Src_HP_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Src_HP_4);
        } else if (swgRunPort == Meas_B) {
            if (RF.GetAWGConnectState(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Meas_B);
        } else if (swgRunPort == Meas_B_2) {
            if (RF.GetAWGConnectState(Meas_B_2, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Meas_B_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Meas_B_2, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Meas_B_2, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Meas_B_2, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_2, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Meas_B_2);
        } else if (swgRunPort == Meas_B_3) {
            if (RF.GetAWGConnectState(Meas_B_3, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Meas_B_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Meas_B_3, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Meas_B_3, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Meas_B_3, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_3, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Meas_B_3);
        } else if (swgRunPort == Meas_B_4) {
            if (RF.GetAWGConnectState(Meas_B_4, RF_MODULATION_I_Q, RF_TONE_BOTH) == CONNECT_ON) {
                RF.StopAWG(Meas_B_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                RF.DisconnectAWG(Meas_B_4, RF_MODULATION_I_Q, RF_TONE_BOTH);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_BOTH);
                }
            } else {
                RF.StopAWG(Meas_B_4, RF_MODULATION_I_Q, RF_TONE_1);
                RF.DisconnectAWG(Meas_B_4, RF_MODULATION_I_Q, RF_TONE_1);
                if (trigPin != UTL_VOID) {
                    RF.DisconnectTrigger(Meas_B_4, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            RF.DisableModulation(Meas_B_4);
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Abnormal State!", UTL_VOID, NO_SITES, UTL_VOID);
        }
        swgRun = false;
    }
    
    if (digRun && trigPin != UTL_VOID) {
        if (digRunPort == Meas_A) {
            RF.DisconnectTrigger(Meas_A, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_A_2) {
            RF.DisconnectTrigger(Meas_A_2, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_A_3) {
            RF.DisconnectTrigger(Meas_A_3, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_A_4) {
            RF.DisconnectTrigger(Meas_A_4, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_B) {
            RF.DisconnectTrigger(Meas_B, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_B_2) {
            RF.DisconnectTrigger(Meas_B_2, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_B_3) {
            RF.DisconnectTrigger(Meas_B_3, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_B_4) {
            RF.DisconnectTrigger(Meas_B_4, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Src_LP) {
            RF.DisconnectTrigger(Src_LP, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Src_LP_2) {
            RF.DisconnectTrigger(Src_LP_2, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Src_LP_3) {
            RF.DisconnectTrigger(Src_LP_3, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Src_LP_4) {
            RF.DisconnectTrigger(Src_LP_4, DSP_TRIGGER_START);
            digRun = false;
        }
    }
    
    if(trigPin != UTL_VOID) {
        SYS.DisconnectSyncRef(trigPin);
    }
}

void ThorRF::ShutDown()
{
        
    // Enable Write to all Thor Enclosures present during initialization
    EnableAllEnclosures();
    
    // Turn off all ECBITs including turning off supply to PA
    ClearAllEcbits();
    std::cout << "Shutting Down Thor modules" << std::endl;
    TIME.Wait(10ms);
    
    // Read latest switch count before shutdown
    ReadSwitchCounters();
}

void ThorRF::SetUserThorPortPath(ThorRFPort &thorPort)
{
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    //DetectActiveSites();

    // Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(thorPort); 

    // ONLY USE Low Power Path
    if (HighPowerPath != UTL_VOID) {
        HighPowerPath.Clear();
        radiallDelay10ms = true;
    }

    if (thorPort.GetPortType() == HPRF) {
        if ((thorPort.GetPortIndex()%4 == 0 && HPRFPath != ECBIT_6) || (thorPort.GetPortIndex()%4 == 1 && HPRFPath != ECBIT_5) || \
            (thorPort.GetPortIndex()%4 == 2 && HPRFPath != ECBIT_4) || (thorPort.GetPortIndex()%4 == 3 && HPRFPath != ECBIT_3)) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
    }
    else if (thorPort.GetPortType() == TRX) {
    
        // Set Path
        if ((thorPort.GetPortIndex()%4 == 0 && TRXPath != ECBIT_24) || (thorPort.GetPortIndex()%4 == 1 && TRXPath.GetNumPins() > 0) || \
            (thorPort.GetPortIndex()%4 == 2 && TRXPath != ECBIT_23) || (thorPort.GetPortIndex()%4 == 3 && TRXPath != (ECBIT_23 + ECBIT_24))) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
        }
    }
    else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "RX Thor ports are not supported.", UTL_VOID, NO_SITES, UTL_VOID);
    }
}

FloatM ThorRF::GetUserCalFactor(ThorRFPort &thorPort, const FloatS &rfFreq)
{

    //Detect Active Enclosure
    IntS ActiveEnclosure;
    ActiveEnclosure = DetectActiveEnclosure(thorPort);
    
    unsigned long rfFreqUnsigned = rfFreq;

    if (thorPort.GetPortType() == HPRF) {
        return GetCalfactor(HPRFCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);
    }
    else if (thorPort.GetPortType() == TRX) {
        return GetCalfactor(TRXCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned, ActiveEnclosure);       
    }
    else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "RX Thor ports are not supported.", UTL_VOID, NO_SITES, UTL_VOID);
    }

    return 0.0;
}

ThorDriverConfigS ThorRF::GetThorDriverConfig()
{

    return SHARED;
    
}


ThorRF THORRF;
ThorRFPort HPRF1(HPRF, 0), HPRF2(HPRF, 1), HPRF3(HPRF, 2), HPRF4(HPRF, 3), RX1(RX, 0), RX2(RX, 1), RX3(RX, 2), RX4(RX, 3), RX5(RX, 4), RX6(RX, 5), RX7(RX, 6), RX8(RX, 7), \
    RX9(RX, 8), RX10(RX, 9), RX11(RX, 10), RX12(RX, 11), RX13(RX, 12), RX14(RX, 13), RX15(RX, 14), RX16(RX, 15), TRX1(TRX, 0), TRX2(TRX, 1), TRX3(TRX, 2), TRX4(TRX, 3), \
           HPRF5(HPRF, 4), HPRF6(HPRF, 5), HPRF7(HPRF, 6), HPRF8(HPRF, 7), RX17(RX, 16), RX18(RX, 17), RX19(RX, 18), RX20(RX, 19), RX21(RX, 20), RX22(RX, 21), RX23(RX, 22), RX24(RX, 23), \
    RX25(RX, 24), RX26(RX, 25), RX27(RX, 26), RX28(RX, 27), RX29(RX, 28), RX30(RX, 29), RX31(RX, 30), RX32(RX, 31), TRX5(TRX, 4), TRX6(TRX, 5), TRX7(TRX, 6), TRX8(TRX, 7), \
           HPRF9(HPRF, 8), HPRF10(HPRF, 9), HPRF11(HPRF, 10), HPRF12(HPRF, 11), RX33(RX, 32), RX34(RX, 33), RX35(RX, 34), RX36(RX, 35), RX37(RX, 36), RX38(RX, 37), RX39(RX, 38), RX40(RX, 39), \
    RX41(RX, 40), RX42(RX, 41), RX43(RX, 42), RX44(RX, 43), RX45(RX, 44), RX46(RX, 45), RX47(RX, 46), RX48(RX, 47), TRX9(TRX, 8), TRX10(TRX, 9), TRX11(TRX, 10), TRX12(TRX, 11), \
           HPRF13(HPRF, 12), HPRF14(HPRF, 13), HPRF15(HPRF, 14), HPRF16(HPRF, 15), RX49(RX, 48), RX50(RX, 49), RX51(RX, 50), RX52(RX, 51), RX53(RX, 52), RX54(RX, 53), RX55(RX, 54), RX56(RX, 55), \
    RX57(RX, 56), RX58(RX, 57), RX59(RX, 58), RX60(RX, 59), RX61(RX, 60), RX62(RX, 61), RX63(RX, 62), RX64(RX, 63), TRX13(TRX, 12), TRX14(TRX, 13), TRX15(TRX, 14), TRX16(TRX, 15);
