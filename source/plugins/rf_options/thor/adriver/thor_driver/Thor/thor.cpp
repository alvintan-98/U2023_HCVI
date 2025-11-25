/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include "thor.h"
#include "thor_driver/Support/HPRF_AppSupport.h" // for HPRF_AppSupport
#include "Source/IDrivers/Multipliers.h"  // should be last

using namespace LTXC;
using namespace HPRF_APPSUPPORT; // for HPRF_AppSupport


namespace {
    const FloatS defaultHPRFLevel = 37 dBm;
    const unsigned long maxFreqInterpolation = 100000000;
    const FloatS ThorMaxLP = 16.0 dBm;
    bool verbose2(false);
} // namespace

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------

ThorRF *ThorRF::getInstance()
{
  static ThorRF *instance = 0;
  if (instance == 0)
    instance = new ThorRF();
  return instance;
}

ThorRF::ThorRF() :
    // Ecbit    ECBIT_BUS0 (0, 0x00) ; //Instantiate a single object ECBIT_BUS0 of a class Ecbit  
    // Ecbit    ECBIT_BUS1 (1, 0x00) ; //Instantiate a single object ECBIT_BUS1 of a class Ecbit 
    ecbitBus(0, 0x00),
    thorDriverVersion("20200729"), // TODO: need to update for a new revision of ThorRF
    enclosureNum(0), // Default to 0 for application program. SMC+ will change to 1, 2, 3, 4
    operationMode(AppMode), // Default to an application mode. It will be set to SmcPlus for SMC+
    enclosureSite(NO_SITES),
    enclosureSiteStr("NO_SITES"),
    enclosureNumStr("Enclosure 0"),
    verbose(true)
{
    loadCalfiles = true;
    ARRAY_SIZE = 1000;
    calFileBasePath = getenv("CALFILES");
    if (calFileBasePath == "")
        calFileBasePath = "."; // in EUT environment, calfiles will be in the current directory
    calFileBasePath += "/";
    calFilePath = calFileBasePath + "ThorCalibration/";
    relayWriteTimeInterval = 300;
    relayWarningCount = 9750000;
    relayLifeCount = 10000000;
    maxHPRFLevel = defaultHPRFLevel;
    maxMsrLevel = 46; //Set highest measure level without license

    minHPFreq = 890000000;
    maxHPFreq = 910000000;



    // Initialize member variables

    // These cbit pins are intialized for application program but they will be set by DCV
    ECBIT_1 =  "ECBIT_1";
    ECBIT_2 =  "ECBIT_2";
    ECBIT_3 =  "ECBIT_3";
    ECBIT_4 =  "ECBIT_4";
    ECBIT_5 =  "ECBIT_5";
    ECBIT_6 =  "ECBIT_6";
    ECBIT_7 =  "ECBIT_7";
    ECBIT_8 =  "ECBIT_8"; 
    ECBIT_9 =  "ECBIT_9";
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

    // These pins are initialized for application program but they will be set 
    // by DCV to one of the 4 sets similar to 4 sites
    ThorEnable = "ThorEnable";
    Src_HP = "Src_HP";
    Src_LP = "Src_LP";
    Meas_A = "Meas_A";
    Meas_B = "Meas_B";

    sw1LastState = "UTL_VOID";
    sw2LastState = "UTL_VOID";
    sw3LastState = "UTL_VOID";
}

const StringS & ThorRF::getThorDriverVersion() const 
{
    return thorDriverVersion;
}

ThorPortTypeS ThorRF::GetPortType(const ThorPortS &port)
{
    ThorPortTypeS portType(HPRF);
    switch (port) {
    case HPRF1:
    case HPRF2:
    case HPRF3:
    case HPRF4:
        portType = HPRF;
        break;
    case RX1:
    case RX2:
    case RX3:
    case RX4:
    case RX5:
    case RX6:
    case RX7:
    case RX8:
    case RX9:
    case RX10:
    case RX11:
    case RX12:
    case RX13:
    case RX14:
    case RX15:
    case RX16:
        portType = RX;
        break;
    case TRX1:
    case TRX2:
    case TRX3:
    case TRX4:
        portType = TRX;
        break;
    default:
        break;
    }
    return portType;
}

UnsignedS ThorRF::GetPortIndex(const ThorPortS &port)
{
    UnsignedS portIndex(0);
    switch (port) {
    case HPRF1:
    case RX1:
    case TRX1:
        portIndex = 0;
        break;
    case HPRF2:
    case RX2:
    case TRX2:
        portIndex = 1;
        break;
    case HPRF3:
    case RX3:
    case TRX3:
        portIndex = 2;
        break;
    case HPRF4:
    case RX4:
    case TRX4:
        portIndex = 3;
        break;
    case RX5:
        portIndex = 4;
        break;
    case RX6:
        portIndex = 5;
        break;
    case RX7:
        portIndex = 6;
        break;
    case RX8:
        portIndex = 7;
        break;
    case RX9:
        portIndex = 8;
        break;
    case RX10:
        portIndex = 9;
        break;
    case RX11:
        portIndex = 10;
        break;
    case RX12:
        portIndex = 11;
        break;
    case RX13:
        portIndex = 12;
        break;
    case RX14:
        portIndex = 13;
        break;
    case RX15:
        portIndex = 14;
        break;
    case RX16:
        portIndex = 15;
        break;
    default:
        break;
    }
    return portIndex;
}

BoolM ThorRF::Initialize()
{
    if (verbose2) std::cout << "Enter ThorRF::Initialize()" << std::endl;
    initDone = false; // initializing initDone to false

    // Thor Inventory
    if (verbose)
        std::cout << std::endl << "Thor Inventory:" << std::endl;
    // Read Thor TIB Serial Number
    thorTIBSerialNumber = ReadThorTIBSerialNumber();
    if (thorTIBSerialNumber.Length() == 0){
        if (verbose2) std::cout << "Exit ThorRF::Initialize() = " << initDone << " due to (thorTIBSerialNumber.Length() == 0)" << std::endl;
        return initDone;
    }

    // NOTE: Thor library used by DCV, does not set Active Adapterboard, since it relies on auto-generated DCV loadboard    
    // if (thorTIBVersion == "TIB2") { // TODO, Niraj: Verify whether we need this AdapterBoard for DI or NOT
    //     TestProg.SetActiveAdapterboard("Thor_4_Sites_TIB2");
    //     // EEPROM_CTRL_C = "EEPROM_CTRL_C";
    //     // EEPROM_CTRL_D = "EEPROM_CTRL_D";
    // }

    // RF Setups
    SetupRF();

    // Read Thor Module Serial Number
    thorSerialNumber = ReadThorModuleSerialNumber();
    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (thorSerialNumber[currSite].Length() > 0) {
            thorPresentSites += currSite;
        }
    }
    if (thorPresentSites.GetNumSites() <= 0) {
        if (verbose2) std::cout << "Exit ThorRF::Initialize() = " << initDone << " due to (thorPresentSites.GetNumSites() <= 0)" << std::endl;
        return initDone;
    }

    RunTime.SetActiveSites(thorPresentSites);

    // Read Switch Counters
    ReadSwitchCounters();

    // Enable Write to all Thor
    EnableSites(ActiveSites);
    TIME.Wait(10 ms);

    // Initialize ECBIT Module
    ResetEcbit();
    TIME.Wait(5 ms);

    // Check ECBIT Revision and powering up Thor
    if (verbose)
        std::cout << std::endl << "Powering up Thor...." << std::endl;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        EnableSites(currSite);
        TIME.Wait(10 ms);

        // Context based switching to indentified bus for enclosure access based on last EnableSites()
        HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;

        UnsignedS ecbitRev = ecbitBus.GetRev();
        if (verbose2) std::cout << "    ecbitRev= " << ecbitRev << std::endl;
        if (ecbitRev >= 9) {
            ecbitBus.Set(ECBIT_25);
            TIME.Wait(10 ms);
            if (verbose)
                std::cout << getSiteText(siteIter.GetText()) << " is powered up" << std::endl;
        } else {
            std::cout << "Thor " << getSiteText(siteIter.GetText()) << " either hardware doesn't exist or driver is outdated! ECBIT Rev is " << ecbitRev << "!";
            if (thorPresentSites.GetNumSites() > 1) {
                // To avoid an error ("Invalid Number Of Sites (0)"),
                // only subtract a site if thorPresentSites has more than 1 site
                std::cout << " " << getSiteText(siteIter.GetText()) << " will be disabled!";
                std::cout << std::endl;
                // CBIT.Open(ThorEnable); // Niraj to review with Danny to confirm its usage
                thorPresentSites -= currSite;
            } else {
                std::cout << std::endl;
                // Since there is only one site and the hardware doesn't exist or driver is outdated, need to exit the function here
                initDone[currSite] = false;
                return initDone;
            }
            
        }
    }
    RunTime.SetActiveSites(thorPresentSites);
    PowerSupplyEnable = ECBIT_25;

    // Enable Write to all Thor
    EnableSites(ActiveSites);
    
    // Loading Thor Calfactor
    if (loadCalfiles) {
        initDone = ReadCalfactor();
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (!initDone[currSite]) {
                if (thorPresentSites.GetNumSites() > 1) {
                    // To avoid an error ("Invalid Number Of Sites (0)"),
                    // only subtract a site if thorPresentSites has more than 1 site
                    thorPresentSites -= currSite;
                } else {
                    // Since there is only one site and reading calfactor has an error, need to exit the function here
                    initDone[currSite] = false;
                    if (verbose2) std::cout << "    initDone= " << initDone << std::endl;
                    return initDone;
                }
            }
        }
        RunTime.SetActiveSites(thorPresentSites);
        EnableSites(ActiveSites);
    } else {
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            initDone[currSite] = true;
        }
    }

    // Initialization Done
    if (verbose)
        std::cout << "Thor initialization completed for " << getSiteText(ActiveSites.GetText()) << std::endl;
    RunTime.SetActiveSites(LoadedSites);
    
    // Start Timer for Relay Write
    TIME.StartTimer();

    if (verbose2) std::cout << "    RETURN initDone= " << initDone << std::endl;
    if (verbose2) std::cout << "Exit  ThorRF::Initialization() = " << initDone << std::endl;
    return initDone;
}

BoolS ThorRF::AcquireHighPowerLicense()
{
    BoolS status(true);
    if (maxHPRFLevel <= defaultHPRFLevel) {
        // Usage of ThorRF library under SmcMode (Non AppMode), does not require license
        if ((operationMode != AppMode) || (RunTime.TestAndCheckoutLicense("THR_HP46"))) {
            maxHPRFLevel = 46 dBm;
            std::cout << std::endl << "THR_HP46 license found" << std::endl;
        } else {
            status = false;
            ERR.ReportError(ERR_GENERIC_CRITICAL, "THR_HP46 license is not available!", UTL_VOID, NO_SITES, UTL_VOID);
        }
    }
    return status;
}

void ThorRF::SetupRF() const
{
    if (verbose2) std::cout << "Enter ThorRF::SetupRF()" << std::endl;
    // Check for the availability of RF 2nd Generator
    BoolS secondGenPresent;
    BoardInfoStruct infoRFGen2 = SYS.TesterBoardInfo(TESTHEAD_CRATE, 194, secondGenPresent);
    if (verbose) {
        if (secondGenPresent) {
            std::cout << "Second RF Generator (" << infoRFGen2.PartName << ") is present." << std::endl;
        } else {
            std::cout << "Second RF Generator (RFE_GEN_SGMA_6G) is not present." << std::endl;
        }
    }
    
    // Check the availability of 2nd SWG
    BoolS secondSWGPresent;
    BoardInfoStruct infoSWG2 = SYS.TesterBoardInfo(TESTHEAD_CRATE, 10, secondSWGPresent);
    if (verbose) {
        if (secondSWGPresent) {
            std::cout << "Second SWG (" << infoSWG2.PartName << ") is present. " << std::endl;
        } else {
            std::cout << "Second SWG (SWGHSB) is not present. " << std::endl;
        }
    }

    // Source Src_HP
    RF.DefineSetup("Source_Src_HP", Src_HP, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Src_HP");
    RF.SelectSetup("Source_Src_HP");
    // CW Pulse Waveform for Src_HP
    RF.DefineWaveform("CWPulse_Src_HP", Src_HP, 10 MHz, 500 MHz, RF_MODULATION_I_Q);
    RF.SetWaveformFilterFrequency("CWPulse_Src_HP", 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
    FloatS1D iData(ARRAY_SIZE, 1.0), qData(ARRAY_SIZE, 0.0);
    RF.LoadWaveform("CWPulse_Src_HP", iData, qData, false, RF_TONE_1);
    // Source Src_LP
    RF.DefineSetup("Source_Src_LP", Src_LP, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Src_LP");
    // Source Src_LP_Mod
    RF.DefineSetup("Source_Src_LP_Mod", Src_LP, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Src_LP_Mod");
    if (secondGenPresent) {
        // Source Src_LP_Two_Tones
        RF.DefineSetup("Source_Src_LP_Two_Tones", Src_LP, RF_SOURCE_2TONE, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_LP_Two_Tones");
        // Source Src_LP_Two_Tones_CW_Mod
        RF.DefineSetup("Source_Src_LP_Two_Tones_CW_Mod", Src_LP, RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_LP_Two_Tones_CW_Mod");
        // Source Src_LP_Two_Tones_Mod
        if (secondSWGPresent) {
            RF.DefineSetup("Source_Src_LP_Two_Tones_Mod", Src_LP, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Src_LP_Two_Tones_Mod");
        }
    }
    // Source Meas_B
    RF.DefineSetup("Source_Meas_B", Meas_B, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Meas_B");
    // Source Meas_B_Mod
    RF.DefineSetup("Source_Meas_B_Mod", Meas_B, RF_SOURCE_MOD, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Meas_B_Mod");
    if (secondGenPresent) {
        // Source Meas_B_Two_Tones
        RF.DefineSetup("Source_Meas_B_Two_Tones", Meas_B, RF_SOURCE_2TONE, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Meas_B_Two_Tones");
        // Source Meas_B_Two_Tones_CW_Mod
        RF.DefineSetup("Source_Meas_B_Two_Tones_CW_Mod", Meas_B, RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Meas_B_Two_Tones_CW_Mod");
        // Source Meas_B_Two_Tones_Mod
        if (secondSWGPresent) {
            RF.DefineSetup("Source_Meas_B_Two_Tones_Mod", Meas_B, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Meas_B_Two_Tones_Mod");
        }
    }
    //Source Meas_A only used for autocal of harmonics path loss
    RF.DefineSetup("Source_Meas_A", Meas_A, RF_SOURCE_CW, RF_GEN_SPLIT);
    RF.ResolveSetup("Source_Meas_A");
    // Measure Src_LP
    RF.DefineSetup("Measure_Src_LP", Src_LP, RF_MEASURE);
    RF.ResolveSetup("Measure_Src_LP");
    // Measure Meas_A
    RF.DefineSetup("Measure_Meas_A", Meas_A, RF_MEASURE);
    RF.ResolveSetup("Measure_Meas_A");
    // Measure Meas_B
    RF.DefineSetup("Measure_Meas_B", Meas_B, RF_MEASURE);
    RF.ResolveSetup("Measure_Meas_B");
    // 1-Port Vector Src_LP
    RF.DefineSetup("OnePort_Src_LP", Src_LP, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    RF.ResolveSetup("OnePort_Src_LP");
    // 1-Port Vector Meas_B
    RF.DefineSetup("OnePort_Meas_B", Meas_B, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
    RF.ResolveSetup("OnePort_Meas_B");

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

    /*TODO Reenable when ready to test second Rack
//Second rack
    // 2-Ports Vector Src_LP to Meas_B Site 5 Site 6 
    if ((LoadedSites & (SITE_5 + SITE_6)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_5 + SITE_6);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site5_Site6", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site5_Site6");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 7 Site 8 
    if ((LoadedSites & (SITE_7 + SITE_8)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_7 + SITE_8);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site7_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site7_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 5 Site 8 
    if ((LoadedSites & (SITE_5 + SITE_8)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_5 + SITE_8);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site5_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site5_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 6 Site 7
    if ((LoadedSites & (SITE_6 + SITE_7)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_6 + SITE_7);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site6_Site7", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site6_Site7");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 5
    if ((LoadedSites & SITE_5).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_5);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site5", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site5"); 
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 6
    if ((LoadedSites & SITE_6).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_6);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site6", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site6");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 7
    if ((LoadedSites & SITE_7).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_7);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site7", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site7");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 8
    if ((LoadedSites & SITE_8).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_8);
        RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 5 Site 6 
    if ((LoadedSites & (SITE_5 + SITE_6)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_5 + SITE_6);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site5_Site6", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site5_Site6");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 7 Site 8 
    if ((LoadedSites & (SITE_7 + SITE_8)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_7 + SITE_8);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site7_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site7_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 5 Site 8 
    if ((LoadedSites & (SITE_5 + SITE_8)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_5 + SITE_8);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site5_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site5_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Meas_B to Src_LP Site 6 Site 7
    if ((LoadedSites & (SITE_6 + SITE_7)).GetNumSites() == 2) {
        RunTime.SetActiveSites(SITE_6 + SITE_7);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site6_Site7", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site6_Site7");
        RunTime.SetActiveSites(LoadedSites);
    }
     // 2-Ports Vector Meas_B to Src_LP Site 5
    if ((LoadedSites & SITE_5).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_5);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site5", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site5");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 6
    if ((LoadedSites & SITE_6).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_6);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site6", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site6");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 7
    if ((LoadedSites & SITE_7).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_7);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site7", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site7");
        RunTime.SetActiveSites(LoadedSites);
    }
    // 2-Ports Vector Src_LP to Meas_B Site 8
    if ((LoadedSites & SITE_8).GetNumSites() == 1) {
        RunTime.SetActiveSites(SITE_8);
        RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
        RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site8");
        RunTime.SetActiveSites(LoadedSites);
    }
*/

    if (verbose2) std::cout << "Exit  ThorRF::SetupRF()" << std::endl;

}

void ThorRF::ResetEcbit()
{
    if (verbose2) std::cout << "Enter ThorRF::ResetEcbit()" << std::endl;

    // Context based switching to indentified bus for enclosure access based on last EnableSites()
    HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;

    ecbitBus.SetModAddr(0x00);
    ecbitBus.Reset();
    if (verbose2) std::cout << "Exit  ThorRF::ResetEcbit()" << std::endl;
}

void ThorRF::EnableSites(const Sites &sites) const
{
    if (verbose2) std::cout << "Enter ThorRF::EnableSites(sites=" << sites << ")" << std::endl;
    // (Option 1) Convert sites into enclosure_mask (shown below)
    // (Option 2) Use Pin: ThorEnable into enclosure_mask (based on sites)
    unsigned int enclosure_mask = 0;
    for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        enclosure_mask |= ((0x1) << (currSite - SITE_1));
    }
    if (operationMode != AppMode) {
        enclosure_mask = ((0x1) << (enclosureSite - SITE_1));
    }
    if (verbose2) std::cout << "    enclosure_mask=" << enclosure_mask << std::endl;
    // ENCLOSURE_SELECT(16) with enclosure bit-field for braodcasting
    // with Bit#n = 0 to deselect the #n enclosure and
    //      Bit#n = 1 to select   the #n enclosure
    // NOTE: On ThorRF TIB1/2, this will write site selction to CBIT 1..4
    //       On ThorRF DI, this writes to MainCpld.Reg1 (0x1, ThorRF Box Selection, 0-7)
    HPRF_AppSupport::EnclosureSelect(enclosure_mask);

    // Sites activeSites = ActiveSites;
    // SitesContext cxt(LOADED_SITES_TYPE);
    // RunTime.SetActiveSites(thorPresentSites);
    // CBIT.Open(ThorEnable);
    // for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
    //     SITE currSite = siteIter.GetValue();
    //     RunTime.SetActiveSites(currSite);
    //     CBIT.Close(ThorEnable);
    // }
    // RunTime.SetActiveSites(activeSites);

    if (verbose2) std::cout << "Exit  ThorRF::EnableSites(...)" << std::endl;
}

void ThorRF::DetectActiveSites()
{
    // Cache Last Thor Active Sites
    lastThorActiveSites = NO_SITES;
    for (SiteIter siteIter = thorActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        lastThorActiveSites += currSite;
    }
    
    // Adjust Thor Active Sites
    if (ActiveSites != thorActiveSites) {
        if ((ActiveSites | thorPresentSites) > thorPresentSites) {
            std::cout << "Unable to run " << getSiteText(((ActiveSites|thorPresentSites) - thorPresentSites).GetText()) << " without Thor initialization!" << std::endl;
            std::cout << "Setting active sites to " << getSiteText((ActiveSites & thorPresentSites).GetText()) << std::endl;
            RunTime.SetActiveSites(ActiveSites & thorPresentSites);
        }
        thorActiveSites = ActiveSites;
        EnableSites(thorActiveSites);
        TIME.Wait(3 ms);
    }
}

StringS ThorRF::ReadThorTIBSerialNumber()
{
    if (verbose2) std::cout << "Enter ThorRF::ReadThorTIBSerialNumber()" << std::endl;
    StringS serialNumber;

    // Read Thor TIB EEPROM
    //     For ThorDI it will return user loadboard details.
    //     For ThorDI needs to go to ThorDI instrument.
    StringS partNumber(HPRF_AppSupport::GetHPRFInstrumentPartNumber().c_str()); // "979-1819" for ThorRF DI
    // BoardInfoStruct boardInfo;
    // boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
    // StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;

    if (SYS.TesterSimulated()) {
        partNumber = "974-1798";
    }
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
        else { // (partNumber == "979-1819") || (partNumber == "974-1819")
            std::cout << "Thor DI S/N: " << serialNumber << std::endl;
            thorTIBVersion = "DI";
        }
        if (verbose)
            std::cout << "Thor TIB/DI S/N: " << serialNumber << std::endl;
    }
    
    if (verbose2) std::cout << "Exit  ThorRF::ReadThorTIBSerialNumber() = " << serialNumber << std::endl;
    return serialNumber;
}

StringM ThorRF::ReadThorModuleSerialNumber()
{
    if (verbose2) std::cout << "Enter ThorRF::ReadThorModuleSerialNumber()" << std::endl;
    StringM serialNumber;

    // Read Thor EEPROM Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        SITE const encSite(getEnclosureSite(currSite));

        // Set Mux Control
        // if (encSite == SITE_1) {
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
        // } else if (encSite == SITE_2) {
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
        // } else if (encSite == SITE_3) {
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
        // } else if (encSite == SITE_4) {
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
        int enclosure_index = (encSite - SITE_1);
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10 ms);
        
        // Read EEPROM
        BoardInfoStruct boardInfo;
        // TODO, NIRAJ: This will not work with Tom's solution. Need new way to handle it.
        // We will have to design something like, DUT_BOARD_I2CBUS_EEP0..7
        //                                        DUT_RF_INTERCEPTOR1..8
        // Loadboard handler knows 
        // MAIN talks to actual Loadboard 
        // AUX1 talks to stackup Adapter
        // 
        boardInfo = SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1); // DUT_BOARD_I2CBUS_EEP0
        StringS partNumber = boardInfo.Prefix + "-" + boardInfo.PartNumber;
        if (SYS.TesterSimulated()) {
            partNumber = "979-1787";
        }
        if (partNumber != "650-6723" && partNumber != "979-1787") {
            std::cout << "No Thor detected on " << getSiteText(siteIter.GetText()) << ". " << getSiteText(siteIter.GetText()) << " will be disabled!" << std::endl;
        } else {
            serialNumber[currSite] = boardInfo.SerialNumber;
            if (SYS.TesterSimulated()) {
                serialNumber[currSite] = "0000000" + UnsignedS(encSite);
            }
            if (verbose)
                std::cout << getSiteText(siteIter.GetText()) << ": S/N " << serialNumber[currSite] << std::endl;
        }
    }
    
    if (verbose2) std::cout << "Exit  ThorRF::ReadThorModuleSerialNumber() = " << serialNumber << std::endl;
    return serialNumber;
}

void ThorRF::ReadSwitchCounters()
{
    if (verbose2) std::cout << "Enter ThorRF::ReadSwitchCounters()" << std::endl;
    // Read Switch Counters Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        SITE const encSite(getEnclosureSite(currSite));
        
        // Set Mux Control
        // if (encSite == SITE_1) {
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
        // } 
        // else if (encSite == SITE_2) {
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
        // } 
        // else if (encSite == SITE_3) {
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
        // } 
        // else if (encSite == SITE_4) {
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
        // } //else if (encSite == SITE_5) {
        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        int enclosure_index = (encSite - SITE_1);
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10 ms);
        
        // Read Switch Counters
        if (verbose)
            std::cout << std::endl << getSiteText(siteIter.GetText()) << " switch counts: " << std::endl;
        // SW1
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read); // DUT_BOARD_I2CBUS_EEP0
        sw1Count[currSite] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
        if (verbose) {
            std::cout << "SW1 Count = " << sw1Count[currSite] << std::endl;
            if (sw1Count[currSite] > relayWarningCount) {
                std::cout << "NOTICE! Relay SW1 on Thor Enclosure #" << encSite << " has switched " << sw1Count[currSite] << " times and ";
                if (sw1Count[currSite] < relayLifeCount) {
                    std::cout << "is nearing ";
                } else {
                    std::cout << "has exceeded ";
                }
                std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
                std::cout << "Please replace it as soon as possible!" << std::endl;
            }
        }
        // SW2
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read); // DUT_BOARD_I2CBUS_EEP0
        sw2Count[currSite] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
        if (verbose) {
            std::cout << "SW2 Count = " << sw2Count[currSite] << std::endl;
            if (sw2Count[currSite] > relayWarningCount) {
                std::cout << "NOTICE! Relay SW2 on Thor Enclosure #" << encSite << " has switched " << sw2Count[currSite] << " times and ";
                if (sw2Count[currSite] < relayLifeCount) {
                    std::cout << "is nearing ";
                } else {
                    std::cout << "has exceeded ";
                }
                std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
                std::cout << "Please replace it as soon as possible!" << std::endl;
            }
        }
        // SW3
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read); // DUT_BOARD_I2CBUS_EEP0
        sw3Count[currSite] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
        if (verbose) {
            std::cout << "SW3 Count = " << sw3Count[currSite] << std::endl;
            if (sw3Count[currSite] > relayWarningCount) {
                std::cout << "NOTICE! Relay SW3 on Thor Enclosure #" << encSite << " has switched " << sw3Count[currSite] << " times and ";
                if (sw3Count[currSite] < relayLifeCount) {
                    std::cout << "is nearing ";
                } else {
                    std::cout << "has exceeded ";
                }
                std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
                std::cout << "Please replace it as soon as possible!" << std::endl;
            }
        }
    }
    if (verbose2) std::cout << "Exit  ThorRF::ReadSwitchCounters()" << std::endl;
}

void ThorRF::SetThorPortPath(const ThorPortS &rfPort)
{
    ThorPortTypeS const rfPortType(GetPortType(rfPort));
    UnsignedS const rfPortIndex(GetPortIndex(rfPort));
    // RX Path
    if (rfPortType == RX) {
        switch (rfPortIndex) {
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
    } else if (rfPortType == TRX) {
        switch (rfPortIndex) {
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
    } else if (rfPortType == HPRF) {
        switch (rfPortIndex) {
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

    ecbitBus.Set(ECBITSets);
    if (radiallDelay10ms) {
        TIME.Wait(10 ms);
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
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (sw1LastState[currSite] != sw1State) {
            ++sw1Count[currSite];
        }
        sw1LastState[currSite] = sw1State;
    }
    // SW2
    StringS sw2State = ((ECBITSets * ECBIT_2)[0]).GetName();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (sw2LastState[currSite] != sw2State) {
            ++sw2Count[currSite];
        }
        sw2LastState[currSite] = sw2State;
    }
    // SW3
    StringS sw3State = ((ECBITSets * (ECBIT_3 + ECBIT_4 + ECBIT_5 + ECBIT_6))[0]).GetName();
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (sw3LastState[currSite] != sw3State) {
            ++sw3Count[currSite];
        }
        sw3LastState[currSite] = sw3State;
    }
    
    // Write to EEPROM if forced or relay write time interval lapsed
    if (forceRelayCounterWrite || (TIME.GetTimer() > relayWriteTimeInterval)) {
        for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            SITE const encSite(getEnclosureSite(currSite));

            // Set Mux Control
            // if (encSite == SITE_1) {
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
            // } else if (encSite == SITE_2) {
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
            // } else if (encSite == SITE_3) {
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
            // } else if (encSite == SITE_4) {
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
            int enclosure_index = (encSite - SITE_1);
            HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
            TIME.Wait(10 ms);
            
            // SW1
            UnsignedS1D sw1Write(4), sw1Read(4);
            sw1Write[3] = (sw1Count[currSite] & 0xFF000000) >> 24;
            sw1Write[2] = (sw1Count[currSite] & 0x00FF0000) >> 16;
            sw1Write[1] = (sw1Count[currSite] & 0x0000FF00) >> 8;
            sw1Write[0] = (sw1Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, sw1Write);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Write); // DUT_BOARD_I2CBUS_EEP0
            if (sw1Count[currSite] != ((sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, encSite, UTL_VOID);
            }
            
            // SW2
            UnsignedS1D sw2Write(4), sw2Read(4);
            sw2Write[3] = (sw2Count[currSite] & 0xFF000000) >> 24;
            sw2Write[2] = (sw2Count[currSite] & 0x00FF0000) >> 16;
            sw2Write[1] = (sw2Count[currSite] & 0x0000FF00) >> 8;
            sw2Write[0] = (sw2Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, sw2Write);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Write); // DUT_BOARD_I2CBUS_EEP0
            if (sw2Count[currSite] != ((sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW2 on EEPROM", UTL_VOID, encSite, UTL_VOID);
            }
            
            // SW3
            UnsignedS1D sw3Write(4), sw3Read(4);
            sw3Write[3] = (sw3Count[currSite] & 0xFF000000) >> 24;
            sw3Write[2] = (sw3Count[currSite] & 0x00FF0000) >> 16;
            sw3Write[1] = (sw3Count[currSite] & 0x0000FF00) >> 8;
            sw3Write[0] = (sw3Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, sw3Write);
            TIME.Wait(10 ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Write); // DUT_BOARD_I2CBUS_EEP0
            if (sw3Count[currSite] != ((sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, encSite, UTL_VOID);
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

BoolM ThorRF::ReadCalfactor()
{
    BoolM status(true);
    BoolM newHPPACalFound(false);
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        SITE const encSite(getEnclosureSite(currSite));
        StringS fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[currSite] + "_" + getSiteStr(siteIter.GetText());
        // Extract Binary file to ASCII
        status[currSite] = ExtractBinaryToASCII(fileName);
        if (!status[currSite]) {
            continue;
        }
        IO.ClearError();
        if (!IO.Exist(fileName + ".txt")) { 
            ERR.ReportError(ERR_GENERIC_CRITICAL, "File " + fileName + ".txt does not exist!", IO.GetErrorNumber(), encSite, UTL_VOID);
            continue;
        }
        IntS fileHandle = IO.Open(fileName + ".txt", "r");
        if (fileHandle == 0) {
            IntS errorNum = IO.GetErrorNumber();
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + fileName +".txt;" + IO.GetErrorText(errorNum), errorNum, encSite, UTL_VOID);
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
                                    switch (pathID[2]) {
                                        case 0: // Low Power
                                            (HPRFCalfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                            (HPRFCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                            break;
                                        case 1: // High Power
                                            (HPRFPACalfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                            (HPRFPACalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                            if ((newHPPACalFound[currSite] == false) && (((freqUnsigned < minHPFreq) || (freqUnsigned > maxHPFreq)) )) {
                                                newHPPACalFound[currSite] = true;
                                            }
                                            break;
                                        case 2: // PIN
                                            (HPRFPINCalfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                            (HPRFPINCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                            break;
                                        case 3: // H2
                                            (HPRFH2Calfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                            (HPRFH2Calfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                            break;
                                        case 4: // H3
                                            (HPRFH3Calfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                            (HPRFH3Calfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                            break;
                                    }
                                    break;
                                case 1: // RX Port
                                    (RXCalfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                    (RXCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                                    break;
                                case 2: // TRX Port
                                    (TRXCalfactor[pathID[1]][freqUnsigned]).loss[currSite] = loss;
                                    (TRXCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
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
                                (HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e00[currSite] = e00;
                                (HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e11[currSite] = e11;
                                (HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e10e01[currSite] = e10e01;
                                (HPRFOnePortCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
                            } else if (pathID[0] == 2) {
                                (TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e00[currSite] = e00;
                                (TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e11[currSite] = e11;
                                (TRXOnePortCalfactor[pathID[1]][freqUnsigned]).onePortErrorTerms.e10e01[currSite] = e10e01;
                                (TRXOnePortCalfactor[pathID[1]][freqUnsigned]).exist[currSite] = true;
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
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e30[currSite] = e30;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_03[currSite] = e_03;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e22[currSite] = e22;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e10e32[currSite] = e10e32;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_23e_01[currSite] = e_23e_01;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_11[currSite] = e_11;
                                (HPRF_TRX_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).exist[currSite] = true;
                            } else if (pathID[0] == 2 && pathID[2] == 0) {
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e30[currSite] = e30;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_03[currSite] = e_03;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e22[currSite] = e22;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e10e32[currSite] = e10e32;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_23e_01[currSite] = e_23e_01;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).twoPortsErrorTerms.e_11[currSite] = e_11;
                                (TRX_HPRF_TwoPortsCalfactor[pathID[1]][pathID[3]][freqUnsigned]).exist[currSite] = true;
                            }
                        }
                    }
                }
                readReturn = IO.ReadLine(fileHandle, readLine);
            } while (readReturn >= 0); 
        }
        IO.Close(fileHandle);
        if (verbose)
            std::cout << "Thor calfactors loaded for " << getSiteText(siteIter.GetText()) << std::endl;
        TIME.Wait(100 ms);
        
        // Remove text file
        status[currSite] = RemoveASCIIFile(fileName);
    }
    if (newHPPACalFound.AnyEqual(false)) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Failed to load High Power calfactors for one or more calibration files. Recalibration required.", UTL_VOID, NO_SITES, UTL_VOID);
        status = false;
    }
    
    return status;
}

FloatM ThorRF::GetCalfactorPA(ScalarCalfactor &calfactor, const FloatM &targetPower) const
{
    FloatM rfLevelWithCal(6); // default to 6 to give error in caller, if cal factor is not found for any site
    int attenuator = 40;
    int hpStartLevel = 1000;
    int hpStopLevel = 47000;
    int hpStepLevel = 100;

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        for (int thorSourceLevel = hpStartLevel; thorSourceLevel <= hpStopLevel; thorSourceLevel += hpStepLevel) {
            FloatM &pwrAbove = calfactor[thorSourceLevel].loss; // actual power meter measurement and not a loss
            if (targetPower[currSite] < pwrAbove[currSite]) {
                double correction = pwrAbove[currSite] - targetPower[currSite];
                rfLevelWithCal[currSite] = thorSourceLevel/1000.0 - correction - attenuator;
                // std::cout<<"Target power: " <<  targetPower[currSite]  <<"\tPowerAbove: " <<  pwrAbove[currSite] <<"\tcorrection: " << correction << "\tReturning CF: " <<  rfLevelWithCal[currSite] <<std::endl;
                break; // out of thorSourceLevel loop, will continue with next site
            }
        } //For Source Level
    } //for site
    return (rfLevelWithCal);
}

FloatM ThorRF::GetCalfactor(ScalarCalfactor &calfactor, const unsigned long &rfFreqUnsigned) const
{
    FloatM lowerLoss(calfactor[rfFreqUnsigned].loss), upperLoss(calfactor[rfFreqUnsigned].loss), interpolatedLoss(calfactor[rfFreqUnsigned].loss);
    unsigned long searchResolution = 100000, lowerDistance = 0, upperDistance = 0;
    unsigned long lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
        return interpolatedLoss;
    }
    
    // Search for Lower Calfactor
    for (unsigned long distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
        lowerFreq = rfFreqUnsigned - distance;
        // Guard against minimum freq range
        if (lowerFreq < 10000000) {
            std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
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
    for (unsigned long distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
        upperFreq = rfFreqUnsigned + distance;
        // Guard against maximum freq range
        if (upperFreq > 8500000000) {
            std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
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
        interpolatedLoss = lowerLoss + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperLoss - lowerLoss);
    // Only Lower Loss Found
    } else if (lowerCalfactorFound) {
        interpolatedLoss = lowerLoss;
    // Only Upper Loss Found
    } else if (upperCalfactorFound) {
        interpolatedLoss = upperLoss;
    // Interpolation failed!
    } else {
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", FloatS(rfFreqUnsigned), NO_SITES, UTL_VOID);
    }
    
    return interpolatedLoss;
}

OnePortErrorTerms ThorRF::GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const
{
    OnePortErrorTerms lowerOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), upperOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), \
        interpolatedOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms);
    unsigned long lowerDistance = 0, upperDistance = 0, lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
        return interpolatedOnePortErrorTerms;
    }
    
    // Search for Lower Calfactor
    for (unsigned long distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
        lowerFreq = rfFreqUnsigned - distance;
        // Guard against minimum freq range
        if (lowerFreq < 300000000) {
            std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
            return interpolatedOnePortErrorTerms;
        }
        // Obtain Lower Calfactor
        if ((calfactor[lowerFreq]).exist == true) {
            lowerDistance = distance;
            lowerCalfactorFound = true;
            lowerOnePortErrorTerms = calfactor[lowerFreq].onePortErrorTerms;
            break;
        }
    }
    
    // Search for Upper Calfactor
    for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
        upperFreq = rfFreqUnsigned + distance;
        // Guard against maximum freq range
        if (upperFreq > 8500000000) {
            std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
            return interpolatedOnePortErrorTerms;
        }
        // Obtain Upper Calfactor
        if ((calfactor[upperFreq]).exist == true) {
            upperDistance = distance;
            upperCalfactorFound = true;
            upperOnePortErrorTerms = calfactor[upperFreq].onePortErrorTerms;
            break;
        }
    }
    
    // Perform interpolation
    // Upper and Lower Loss Found
    if (lowerCalfactorFound && upperCalfactorFound) {
        interpolatedOnePortErrorTerms.e00 = lowerOnePortErrorTerms.e00 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e00 - lowerOnePortErrorTerms.e00);
        interpolatedOnePortErrorTerms.e11 = lowerOnePortErrorTerms.e11 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e11 - lowerOnePortErrorTerms.e11);
        interpolatedOnePortErrorTerms.e10e01 = lowerOnePortErrorTerms.e10e01 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperOnePortErrorTerms.e10e01 - lowerOnePortErrorTerms.e10e01);
    // Only Lower Loss Found
    } else if (lowerCalfactorFound) {
        interpolatedOnePortErrorTerms = lowerOnePortErrorTerms;
    // Only Upper Loss Found
    } else if (upperCalfactorFound) {
        interpolatedOnePortErrorTerms = upperOnePortErrorTerms;
    // Interpolation failed!
    } else {
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", FloatS(rfFreqUnsigned), NO_SITES, UTL_VOID);
    }
    
    return interpolatedOnePortErrorTerms;
}

TwoPortsErrorTerms ThorRF::GetCalfactor(TwoPortsCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const
{
    TwoPortsErrorTerms lowerTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms), upperTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms), \
        interpolatedTwoPortsErrorTerms(calfactor[rfFreqUnsigned].twoPortsErrorTerms);
    unsigned lowerDistance = 0, upperDistance = 0, lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
        return interpolatedTwoPortsErrorTerms;
    }
    
    // Search for Lower Calfactor
    for (unsigned long distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
        lowerFreq = rfFreqUnsigned - distance;
        // Guard against minimum freq range
        if (lowerFreq < 300000000) {
            std::cout << "Search frequency below minimum range. Interpolation Stopped!" << std::endl;
            return interpolatedTwoPortsErrorTerms;
        }
        // Obtain Lower Calfactor
        if ((calfactor[lowerFreq]).exist == true) {
            lowerDistance = distance;
            lowerCalfactorFound = true;
            lowerTwoPortsErrorTerms = calfactor[lowerFreq].twoPortsErrorTerms;
            break;
        }
    }
    
    // Search for Upper Calfactor
    for (unsigned long distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
        upperFreq = rfFreqUnsigned + distance;
        // Guard against maximum freq range
        if (upperFreq > 8500000000) {
            std::cout << "Search frequency above maximum range. Interpolation Stopped!" << std::endl;
            return interpolatedTwoPortsErrorTerms;
        }
        // Obtain Upper Calfactor
        if ((calfactor[upperFreq]).exist == true) {
            upperDistance = distance;
            upperCalfactorFound = true;
            upperTwoPortsErrorTerms = calfactor[upperFreq].twoPortsErrorTerms;
            break;
        }
    }
    
    // Perform interpolation
    // Upper and Lower Loss Found
    if (lowerCalfactorFound && upperCalfactorFound) {
        interpolatedTwoPortsErrorTerms.e30 = lowerTwoPortsErrorTerms.e30 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e30 - lowerTwoPortsErrorTerms.e30);
        interpolatedTwoPortsErrorTerms.e_03 = lowerTwoPortsErrorTerms.e_03 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_03 - lowerTwoPortsErrorTerms.e_03);
        interpolatedTwoPortsErrorTerms.e22 = lowerTwoPortsErrorTerms.e22 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e22 - lowerTwoPortsErrorTerms.e22);
        interpolatedTwoPortsErrorTerms.e10e32 = lowerTwoPortsErrorTerms.e10e32 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e10e32 - lowerTwoPortsErrorTerms.e10e32);
        interpolatedTwoPortsErrorTerms.e_23e_01 = lowerTwoPortsErrorTerms.e_23e_01 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_23e_01 - lowerTwoPortsErrorTerms.e_23e_01);
        interpolatedTwoPortsErrorTerms.e_11 = lowerTwoPortsErrorTerms.e_11 + (FloatM(lowerDistance)/(FloatM(lowerDistance + upperDistance))) * (upperTwoPortsErrorTerms.e_11 - lowerTwoPortsErrorTerms.e_11);
    // Only Lower Loss Found
    } else if (lowerCalfactorFound) {
        interpolatedTwoPortsErrorTerms = lowerTwoPortsErrorTerms;
    // Only Upper Loss Found
    } else if (upperCalfactorFound) {
        interpolatedTwoPortsErrorTerms = upperTwoPortsErrorTerms;
    // Interpolation failed!
    } else {
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", FloatS(rfFreqUnsigned), NO_SITES, UTL_VOID);
    }
    
    return interpolatedTwoPortsErrorTerms;
}

void ThorRF::Source(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth)
{   
    ThorPortTypeS const sourcePortType(GetPortType(sourcePort));
    UnsignedS const sourcePortIndex(GetPortIndex(sourcePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    DetectActiveSites();
    
    // HPRF
    if (sourcePortType == HPRF) {
        if (rfSourceLevel < 10 dBm) {
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP") {
                RF.SelectSetup("Source_Src_LP");
            }
        
            // Source CW
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel;
            } else {
                rf32Level = rfSourceLevel + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned);
            }
            if (rf32Level.AnyGreater(ThorMaxLP)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > ThorMaxLP) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_LP);
                        return;
                    }
                }
                return;
            }

            FloatS maxLevel = -2000;
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
            {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > maxLevel) 
                {
                    maxLevel = rf32Level[currSite];
                }
            }
            RF.SetSource(Src_LP, rf32Level, rfFreq, RF_PERFORMANCE_HIGH_SNR, maxLevel);
        } else {
            // High Power
            // Check Frequency
            if ((rfFreqUnsigned < minHPFreq) || (rfFreqUnsigned > maxHPFreq)) {

                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP);
                return;
            }
            
            // Check Max Power
            if (rfSourceLevel.AnyGreater(defaultHPRFLevel) && AcquireHighPowerLicense() && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }

            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_HP") {
                RF.SelectSetup("Source_Src_HP");
            }
            
            // AWG Connection
            if (RF.GetAWGConnectState(Src_HP, RF_MODULATION_I_Q, RF_TONE_1).AnyEqual(CONNECT_OFF)) {
                RF.ConnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            }
            
            // Modulation State
            if (RF.GetModulationState(Src_HP).AnyEqual(false)) {
                RF.EnableModulation(Src_HP);
            }
            
            // Waveform
            RF.SelectWaveform("CWPulse_Src_HP", Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            UnsignedS pulseWidthUnsigned = pulseWidth*1e6; // To cater for microseconds pulsewidth
            if (lastPulseWidth != pulseWidthUnsigned) {
                UnsignedS loopCount = (pulseWidth*10 MHz)/ARRAY_SIZE;
                FloatS sampleRate = (loopCount*ARRAY_SIZE)/pulseWidth;
                RF.SetWaveformLoopCount("CWPulse_Src_HP", loopCount, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformSampleRate("CWPulse_Src_HP", sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            }
            RF.Prepare();
            lastPulseWidth = pulseWidthUnsigned;
            
            // Sourcing
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel - 44 dB;
            } else {
                rf32Level = GetCalfactorPA(HPRFPACalfactor[sourcePortIndex], rfSourceLevel);
            }
            if (rf32Level.AnyGreater(5 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_HP);
                    }
                }
                return;
            }


            FloatS maxLevel = -2000;
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
            {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > maxLevel) 
                {
                    maxLevel = rf32Level[currSite];
                }
            }


            RF.SetSource(Src_HP, rf32Level, rfFreq, RF_PERFORMANCE_HIGH_SNR, maxLevel);
            RF.StartAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            swgRunPort = Src_HP;
        }
    // RX
    } else if (sourcePortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    // TRX
    } else if (sourcePortType == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePortIndex == 0 && TRXPath != ECBIT_24) || (sourcePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (sourcePortIndex == 2 && TRXPath != ECBIT_23) || (sourcePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B") {
            RF.SelectSetup("Source_Meas_B");
        }

        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level = rfSourceLevel;
        } else {
            rf32Level = rfSourceLevel + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned);       
        }
        if (rf32Level.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_B);
                }
            }
            return;
        }


        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level[currSite] > maxLevel) 
            {
                maxLevel = rf32Level[currSite];
            }
        }

        RF.SetSource(Meas_B, rf32Level, rfFreq,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTones(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2)
{
    ThorPortTypeS const sourcePortType(GetPortType(sourcePort));
    UnsignedS const sourcePortIndex(GetPortIndex(sourcePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    DetectActiveSites();
    
    // HPRF
    if (sourcePortType == HPRF) {
        // Check requested level
        if (level1 > 10 dBm || level2 > 10 dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Requested power level is out of range!!", level1, NO_SITES, UTL_VOID);
            return;
        }
    
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
            (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones") {
            RF.SelectSetup("Source_Src_LP_Two_Tones");
        }
        
        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level1[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, getEnclosureSite(currSite), Src_LP);
                    return;
                }
            }
            return;
        }

        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite];
            }

        }

        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel); 
    // RX
    } else if (sourcePortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    // TRX
    } else if (sourcePortType == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10 dBm)|| level2.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", (level1.AnyGreater(10 dBm) ? level1 : level2), NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePortIndex == 0 && TRXPath != ECBIT_24) || (sourcePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (sourcePortIndex == 2 && TRXPath != ECBIT_23) || (sourcePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones") {
            RF.SelectSetup("Source_Meas_B_Two_Tones");
        }

        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned2);      
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level2[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, getEnclosureSite(currSite), Meas_B);
                }
            }
            return;
        }


        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite];
            }

        }

        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2,  RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceMod(const ThorPortS &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, const FloatM1D &iData, const FloatM1D &qData, const FloatS &sampleRate, const UnsignedS &loop, const StringS &syncRef)
{
    ThorPortTypeS const sourcePortType(GetPortType(sourcePort));
    UnsignedS const sourcePortIndex(GetPortIndex(sourcePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    StringS waveNamePort;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePortType == HPRF) {
        if (rfSourceLevel < 10 dBm) {
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Mod") {
                RF.SelectSetup("Source_Src_LP_Mod");
            }
            
            // Waveform
            waveNamePort = waveName + "Src_LP" + CONV.UnsignedToString(sourcePortIndex);
            StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
            if (definedWaveforms.AllNotEqual(waveNamePort)) {
                RF.DefineWaveform(waveNamePort, Src_LP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformFilterFrequency(waveNamePort, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
            }
            RF.SelectWaveform(waveNamePort, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // AWG Connection
            RF.ConnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // Modulation State
            RF.EnableModulation(Src_LP);
            
            // Source Signal
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel;
            } else {
                rf32Level = rfSourceLevel + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned);
            }
            if (rf32Level.AnyGreater(ThorMaxLP)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > ThorMaxLP) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_LP);
                        return;
                    }
                }
                return;
            }

            FloatS maxLevel = -2000;
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
            {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > maxLevel) 
                {
                    maxLevel = rf32Level[currSite];
                }
            }


            RF.SetSource(Src_LP, rf32Level, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
            
            // Trigger State
            if (syncRef != "") {
                RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
                RF.Prepare();
            } else {
                RF.Prepare();
                RF.StartAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
            }

            swgRun = true;
            swgRunPort = Src_LP;
        } else {
            // High Power
            // Check Frequency
            if ((rfFreqUnsigned < minHPFreq) || (rfFreqUnsigned > maxHPFreq))  {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP);
                return;
            }
            
            // Check Max Power
            if (rfSourceLevel.AnyGreater(defaultHPRFLevel) && AcquireHighPowerLicense() && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            RF.SelectSetup("Source_Src_HP");
            
            // Waveform
            waveNamePort = waveName + "Src_HP" + CONV.UnsignedToString(sourcePortIndex);
            StringS1D definedWaveforms = RF.GetWaveforms(Src_HP);
            if (definedWaveforms.AllNotEqual(waveNamePort)) {
                RF.DefineWaveform(waveNamePort, Src_HP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformFilterFrequency(waveNamePort, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
                RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
            }  
            RF.SelectWaveform(waveNamePort, Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // AWG Connection
            RF.ConnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // Modulation State
            RF.EnableModulation(Src_HP);
            
            // Source Signal
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel - 44 dB;
            } else {
                rf32Level = GetCalfactorPA(HPRFPACalfactor[sourcePortIndex], rfSourceLevel);
            }
            if (rf32Level.AnyGreater(5 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_HP);
                    }
                }
                return;
            }


            FloatS maxLevel = -2000;
            for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
            {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > maxLevel) 
                {
                    maxLevel = rf32Level[currSite];
                }
            }

            RF.SetSource(Src_HP, rf32Level, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
            
            // Trigger State
            if (syncRef != "") {
                RF.ConnectTrigger(Src_HP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
                RF.Prepare();
            } else {
                RF.Prepare();
                RF.StartAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            }

            swgRun = true;
            swgRunPort = Src_HP;
        }
    } else if (sourcePortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePortType == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePortIndex == 0 && TRXPath != ECBIT_24) || (sourcePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (sourcePortIndex == 2 && TRXPath != ECBIT_23) || (sourcePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Mod") {
            RF.SelectSetup("Source_Meas_B_Mod");
        }
        
        // Waveform
        waveNamePort = waveName + "Meas_B" + CONV.UnsignedToString(sourcePortIndex);
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Meas_B, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
        }    
        RF.SelectWaveform(waveNamePort, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
        // AWG Connection
        RF.ConnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
        // Modulation State
        RF.EnableModulation(Meas_B);
        
        // Source Signal
        if (SYS.TesterSimulated()) {
            rf32Level = rfSourceLevel;
        } else {
            rf32Level = rfSourceLevel + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_B);
                }
            }
            return;
        }

        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level[currSite] > maxLevel) 
            {
                maxLevel = rf32Level[currSite];
            }
        }
        RF.SetSource(Meas_B, rf32Level, rfFreq, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
        
        // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        }

        swgRun = true;
        swgRunPort = Meas_B;
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTonesCWMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef)
{
    ThorPortTypeS const sourcePortType(GetPortType(sourcePort));
    UnsignedS const sourcePortIndex(GetPortIndex(sourcePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    StringS waveNamePort;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePortType == HPRF) {
        // Check requested level
        if (level1 > 10 dBm || level2 > 10 dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Requested power level is out of range!!", (level1 > 10 dBm ? level1 : level2), NO_SITES, UTL_VOID);
            return;
        }
        
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
            (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_CW_Mod") {
            RF.SelectSetup("Source_Src_LP_Two_Tones_CW_Mod");
        }
        
        // Waveform
        waveNamePort = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePortIndex);
        StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }
        RF.SelectWaveform(waveNamePort, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
        
        // AWG Connection
        RF.ConnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
            
        // Modulation State
        RF.EnableModulation(Src_LP);
        
        // Source Signal
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned2);     
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level1[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, currSite, Src_LP);
                    return;
                }
            }
            return;
        }


        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite];
            }

        }


        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2,   RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);        
 
        // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
        }

        swgRun = true;
        swgRunPort = Src_LP;
    } else if (sourcePortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePortType == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10 dBm)|| level2.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", (level1.AnyGreater(10 dBm) ? level1 : level2), NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePortIndex == 0 && TRXPath != ECBIT_24) || (sourcePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (sourcePortIndex == 2 && TRXPath != ECBIT_23) || (sourcePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_CW_Mod") {
            RF.SelectSetup("Source_Meas_B_Two_Tones_CW_Mod");
        }
        
        // Waveform
        waveNamePort = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePortIndex);
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }    
        RF.SelectWaveform(waveNamePort, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
        // AWG Connection
        RF.ConnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        
        // Modulation State
        RF.EnableModulation(Meas_B);
        
        // Source Signals
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level2[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, currSite, Meas_B);
                }
            }
            return;
        }


        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite];
            }

        }

        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
        
        // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_1);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        }

        swgRun = true;
        swgRunPort = Meas_B;
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTonesMod(const ThorPortS &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef)
{
    ThorPortTypeS const sourcePortType(GetPortType(sourcePort));
    UnsignedS const sourcePortIndex(GetPortIndex(sourcePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    StringS waveNamePort1, waveNamePort2;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePortType == HPRF) {
        // Check requested level
        if (level1 > 10 dBm || level2 > 10 dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Requested power level is out of range!!", (level1 > 10 dBm ? level1 : level2), NO_SITES, UTL_VOID);
            return;
        }
        
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePortIndex == 0 && HPRFPath != ECBIT_6) || (sourcePortIndex == 1 && HPRFPath != ECBIT_5) ||
            (sourcePortIndex == 2 && HPRFPath != ECBIT_4) || (sourcePortIndex == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_Mod") {
            RF.SelectSetup("Source_Src_LP_Two_Tones_Mod");
        }
        
        // Waveform
        // Waveform 1
        waveNamePort1 = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePortIndex);
        StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort1)) {
            RF.DefineWaveform(waveNamePort1, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort1, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }
        RF.SelectWaveform(waveNamePort1, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
        // Waveform 2
        waveNamePort2 = waveName2 + "Src_LP" + CONV.UnsignedToString(sourcePortIndex);
        definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort2)) {
            RF.DefineWaveform(waveNamePort2, Src_LP, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
            RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformFilterFrequency(waveNamePort2, 100 MHz, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformLoopCount(waveNamePort2, loop2, RF_MODULATION_I_Q, RF_TONE_2);
        }
        RF.SelectWaveform(waveNamePort2, Src_LP, RF_MODULATION_I_Q, RF_TONE_2);
        
        // AWG Connection
        RF.ConnectAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
            
        // Modulation State
        RF.EnableModulation(Src_LP);
        
        // Source Signal
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePortIndex], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level1[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, currSite, Src_LP);
                    return;
                }
            }
            return;
        }

        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite]; 
            }

        }


        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);        
 
        // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_BOTH);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Src_LP, RF_MODULATION_I_Q, RF_TONE_BOTH);
        }

        swgRun = true;
        swgRunPort = Src_LP;
    } else if (sourcePortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePortType == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10 dBm)|| level2.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", (level1.AnyGreater(10 dBm) ? level1 : level2), NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePortIndex == 0 && TRXPath != ECBIT_24) || (sourcePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (sourcePortIndex == 2 && TRXPath != ECBIT_23) || (sourcePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_Mod") {
            RF.SelectSetup("Source_Meas_B_Two_Tones_Mod");
        }
        
        // Waveform
        // Waveform 1
        waveNamePort1 = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePortIndex);
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort1)) {
            RF.DefineWaveform(waveNamePort1, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort1, 100 MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }    
        RF.SelectWaveform(waveNamePort1, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        // Waveform 2
        waveNamePort2 = waveName2 + "Meas_B" + CONV.UnsignedToString(sourcePortIndex);
        definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort2)) {
            RF.DefineWaveform(waveNamePort2, Meas_B, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
            RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformFilterFrequency(waveNamePort2, 100 MHz, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformLoopCount(waveNamePort2, loop2, RF_MODULATION_I_Q, RF_TONE_2);
        }    
        RF.SelectWaveform(waveNamePort2, Meas_B, RF_MODULATION_I_Q, RF_TONE_2);
        
        // AWG Connection
        RF.ConnectAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
        
        // Modulation State
        RF.EnableModulation(Meas_B);
        
        // Source Signals
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePortIndex], rfFreqUnsigned2); 
        }
        if (rf32Level1.AnyGreater(ThorMaxLP) || rf32Level2.AnyGreater(ThorMaxLP)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > ThorMaxLP || rf32Level2[currSite] > ThorMaxLP) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, getEnclosureSite(currSite), Meas_B);
                }
            }
            return;
        }


        FloatS maxLevel = -2000;
        for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) 
        {
            SITE currSite = siteIter.GetValue();
            if (rf32Level1[currSite] > maxLevel) 
            {
                maxLevel = rf32Level1[currSite];
            }
            if (rf32Level2[currSite] > maxLevel) 
            {
                maxLevel = rf32Level2[currSite];
            }

        }

        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2, RF_PERFORMANCE_HIGH_LINEARITY, maxLevel);
        
       // Trigger State
        if (syncRef != "") {
            RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef, RF_MODULATION_I_Q, RF_TONE_BOTH);
            RF.Prepare();
        } else {
            RF.Prepare();
            RF.StartAWG(Meas_B, RF_MODULATION_I_Q, RF_TONE_BOTH);
        }

        swgRun = true;
        swgRunPort = Meas_B;
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

FloatM ThorRF::Measure(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW, const UnsignedS &average, RFDataModeS dataMode, FloatM1D &timeDomain)
{
    ThorPortTypeS const measurePortType(GetPortType(measurePort)); 
    UnsignedS const measurePortIndex(GetPortIndex(measurePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();
    
    FloatM measPower, rf32Level, rfCalFactor;
    unsigned long rfFreqUnsigned = rfFreq;
    FloatS rfFreqMeasure;

    // Ensure Thor Active Sites is equal to BinTool Active Sites 
    DetectActiveSites();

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
        default:
            break;
    }

    // HPRF
    if (measurePortType == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20 dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
                return measPower;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePortIndex == 0 && HPRFPath != ECBIT_6) || (measurePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (measurePortIndex == 2 && HPRFPath != ECBIT_4) || (measurePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Src_LP") {
                RF.SelectSetup("Measure_Src_LP");
            }
        
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0 dB;
            } else {
                rfCalFactor = GetCalfactor(HPRFCalfactor[measurePortIndex], rfFreqUnsigned);
            }
        
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_LP);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            RF.SetMeasure(Src_LP, RF_SCALAR, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Src_LP);
            RF.Wait(Src_LP);
            RF.ReadPower(Src_LP, measPower, measPower);
            measPower += rfCalFactor;
            
            // Time Domain
            if (timeDomain != UTL_VOID) {
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Src_LP, RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Src_LP, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                }
            }
        // High Power
        } else {
            // Check Frequency
            if ((rfFreqUnsigned < minHPFreq) || (rfFreqUnsigned > maxHPFreq))  {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return measPower;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) { 
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Src_HP);
                return measPower;
            }
            
            // Check Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFPINCalfactor[measurePortIndex], rfFreqUnsigned);
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH2Calfactor[measurePortIndex], rfFreqUnsigned);
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH3Calfactor[measurePortIndex], rfFreqUnsigned);
                    }
                    rfFreqMeasure = 3.0 * rfFreq;
                    break;
                default:
                    break;
            }
            
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePortIndex == 0 && HPRFPath != ECBIT_6) || (measurePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (measurePortIndex == 2 && HPRFPath != ECBIT_4) || (measurePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms || measurementType != measType) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            measurementType = measType;
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                RF.SelectSetup("Measure_Meas_A");
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_HP);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            RF.SetMeasure(Meas_A, RF_SCALAR, rf32Level, rfFreqMeasure, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Meas_A);
            RF.Wait(Meas_A);
            RF.ReadPower(Meas_A, measPower, measPower);
            measPower += rfCalFactor;
            if (timeDomain != UTL_VOID) {
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                }
            }
        }
    // RX
    } else if (measurePortType == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A);
            return measPower;
        }
    
        // Set Path
        if (((measurePortIndex == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) ||
            ((measurePortIndex == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) ||
            ((measurePortIndex == 2) && (RXPath != ECBIT_19 + ECBIT_20)) ||
            ((measurePortIndex == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) ||
            ((measurePortIndex == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) ||
            ((measurePortIndex == 5) && (RXPath != ECBIT_19 + ECBIT_13)) ||
            ((measurePortIndex == 6) && (RXPath != ECBIT_19)) ||
            ((measurePortIndex == 7) && (RXPath != ECBIT_19 + ECBIT_14)) ||
            ((measurePortIndex == 8) && (RXPath != ECBIT_15 + ECBIT_16)) ||
            ((measurePortIndex == 9) && (RXPath != ECBIT_15)) ||
            ((measurePortIndex == 10) && (RXPath.GetNumPins() > 0)) ||
            ((measurePortIndex == 11) && (RXPath != ECBIT_16)) ||
            ((measurePortIndex == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) ||
            ((measurePortIndex == 13) && (RXPath != ECBIT_20 + ECBIT_17)) ||
            ((measurePortIndex == 14) && (RXPath != ECBIT_20)) ||
            ((measurePortIndex == 15) && (RXPath != ECBIT_20 + ECBIT_18)) ||
            (measurementType != measType) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
            RF.SelectSetup("Measure_Meas_A");
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30 dB;
        } else {
            rfCalFactor = GetCalfactor(RXCalfactor[measurePortIndex], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_A);
                }
            }
            return measPower;
        }
        
        // Measurement Setup
        RF.SetMeasure(Meas_A, RF_SCALAR, rf32Level, rfFreq, resBW, average);
        RF.Prepare();

        // Start Measure
        RF.StartMeasure(Meas_A);
        RF.Wait(Meas_A);
        RF.ReadPower(Meas_A, measPower, measPower);
        measPower += rfCalFactor;
        if (timeDomain != UTL_VOID) {
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }
    // TRX
    } else if (measurePortType == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return measPower;
        }
    
        // Set Path
        if ((measurePortIndex == 0 && TRXPath != ECBIT_24) || (measurePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (measurePortIndex == 2 && TRXPath != ECBIT_23) || (measurePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_B") {
            RF.SelectSetup("Measure_Meas_B");
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0 dB;
        } else {
            rfCalFactor = GetCalfactor(TRXCalfactor[measurePortIndex], rfFreqUnsigned);    
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;

        if (rf32Level.AnyGreater(20 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_B);
                }
            }
            return measPower;
        }
        
        // Measure Setup
        RF.SetMeasure(Meas_B, RF_SCALAR, rf32Level, rfFreq, resBW, average);
        RF.Prepare();
        
        // Start Measure
        RF.StartMeasure(Meas_B);
        RF.Wait(Meas_B);
        RF.ReadPower(Meas_B, measPower, measPower);
        measPower += rfCalFactor;
        if (timeDomain != UTL_VOID) {
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_B, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_B, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return measPower;
    }
    
    return measPower;
}

FloatM1D ThorRF::MeasureUser(const ThorPortS &measurePort, const ThorMeasureTypeS &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &LOOffset, const FloatS &sampleRate, const UnsignedS &samples, const UnsignedS &average, RFDataModeS dataMode, const StringS &syncRef)
{
    ThorPortTypeS const measurePortType(GetPortType(measurePort));
    UnsignedS const measurePortIndex(GetPortIndex(measurePort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM rf32Level, rfCalFactor;
    unsigned long rfFreqUnsigned = rfFreq;
    FloatS rfFreqMeasure;
    FloatM1D timeDomain(samples);

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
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
        default:
            break;
    }

    // HPRF
    if (measurePortType == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            measurementType = SCALAR;
        
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20 dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
                return timeDomain;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePortIndex == 0 && HPRFPath != ECBIT_6) || (measurePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (measurePortIndex == 2 && HPRFPath != ECBIT_4) || (measurePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Src_LP") {
                RF.SelectSetup("Measure_Src_LP");
            }
            
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0 dB;
            } else {
                rfCalFactor = GetCalfactor(HPRFCalfactor[measurePortIndex], rfFreqUnsigned);      
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_LP);
                    }
                }
                return timeDomain;
            }
            
            // Set Measure
            RF.SetMeasureUser(Src_LP, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200 MHz);

            // Digitizer Setup
            RF.SetDigitizer(Src_LP, sampleRate, samples, average);
            
            // Trigger State
            if (syncRef != "") {
                measDataMode = dataMode;
                measThorPort = measurePort;
                RF.ConnectTrigger(Src_LP, DSP_TRIGGER_START, syncRef);
                RF.Prepare();
                digRun = true;
                digRunPort = Src_LP;
            } else {
                RF.Prepare();
                RF.StartMeasure(Src_LP);
                RF.Wait(Src_LP);
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Src_LP, RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Src_LP, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", UTL_VOID, NO_SITES, Src_LP);
                    return timeDomain;
                }
            }       
        // High Power
        } else {
            // Check Frequency
            if ((rfFreqUnsigned < minHPFreq) || (rfFreqUnsigned > maxHPFreq))  {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return timeDomain;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return timeDomain;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePortIndex == 0 && HPRFPath != ECBIT_6) || (measurePortIndex == 1 && HPRFPath != ECBIT_5) ||
                (measurePortIndex == 2 && HPRFPath != ECBIT_4) || (measurePortIndex == 3 && HPRFPath != ECBIT_3) ||
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms || measurementType != measType) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            measurementType = measType;
            
            // RF Setup
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                RF.SelectSetup("Measure_Meas_A");
            }
            
            // Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFPINCalfactor[measurePortIndex], rfFreqUnsigned);
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH2Calfactor[measurePortIndex], rfFreqUnsigned); 
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12 dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH3Calfactor[measurePortIndex], rfFreqUnsigned);
                    }
                    rfFreqMeasure = 3.0 * rfFreq;
                    break;
                default:
                    break;
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20 dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20 dBm) {
                        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                        std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_HP);
                    }
                }
                return timeDomain;
            }
            
            // Measure Setup
            RF.SetMeasureUser(Meas_A, RF_SCALAR, rf32Level, rfFreqMeasure, LOOffset, RF_FILTER_LOW_PASS, 200 MHz);
            
            // Setup Digitizer
            RF.SetDigitizer(Meas_A, sampleRate, samples, average);
            
            // Trigger State
            if (syncRef != "") {
                measDataMode = dataMode;
                measThorPort = measurePort;
                RF.ConnectTrigger(Meas_A, DSP_TRIGGER_START, syncRef);
                RF.Prepare();
                digRun = true;
                digRunPort = Meas_A;
            } else {
                RF.Prepare();
                RF.StartMeasure(Meas_A);
                RF.Wait(Meas_A);
                if (dataMode == RF_DATA_RAW) {
                    RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
                } else if (dataMode == RF_DATA_CALIBRATED) {
                    RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                    if (measurementType == PIN) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else if (measurementType == H2) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else if (measurementType == H3) {
                        timeDomain *= CONV.dBToMagRatio(rfCalFactor);
                    } else {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A);
                        return timeDomain;
                    }
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", UTL_VOID, NO_SITES, Meas_A);
                    return timeDomain;
                }
            }  
        }
    // RX
    } else if (measurePortType == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A);
            return timeDomain;
        }
    
        // Set Path
        if (((measurePortIndex == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) ||
            ((measurePortIndex == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) ||
            ((measurePortIndex == 2) && (RXPath != ECBIT_19 + ECBIT_20)) ||
            ((measurePortIndex == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) ||
            ((measurePortIndex == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) ||
            ((measurePortIndex == 5) && (RXPath != ECBIT_19 + ECBIT_13)) ||
            ((measurePortIndex == 6) && (RXPath != ECBIT_19)) ||
            ((measurePortIndex == 7) && (RXPath != ECBIT_19 + ECBIT_14)) ||
            ((measurePortIndex == 8) && (RXPath != ECBIT_15 + ECBIT_16)) ||
            ((measurePortIndex == 9) && (RXPath != ECBIT_15)) ||
            ((measurePortIndex == 10) && (RXPath.GetNumPins() > 0)) ||
            ((measurePortIndex == 11) && (RXPath != ECBIT_16)) ||
            ((measurePortIndex == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) ||
            ((measurePortIndex == 13) && (RXPath != ECBIT_20 + ECBIT_17)) ||
            ((measurePortIndex == 14) && (RXPath != ECBIT_20)) ||
            ((measurePortIndex == 15) && (RXPath != ECBIT_20 + ECBIT_18)) ||
            (measurementType != measType) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
            RF.SelectSetup("Measure_Meas_A");
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30 dB;
        } else {
            rfCalFactor = GetCalfactor(RXCalfactor[measurePortIndex], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_A);
                }
            }
            return timeDomain;
        }
        
        // Measure Setup
        RF.SetMeasureUser(Meas_A, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200 MHz);
        
        // Setup Digitizer
        RF.SetDigitizer(Meas_A, sampleRate, samples, average);
        
        // Trigger State
        if (syncRef != "") {
            measDataMode = dataMode;
            measThorPort = measurePort;
            RF.ConnectTrigger(Meas_A, DSP_TRIGGER_START, syncRef);
            RF.Prepare();
            digRun = true;
            digRunPort = Meas_A;
        } else {
            RF.Prepare();
            RF.StartMeasure(Meas_A);
            RF.Wait(Meas_A);
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }  
    // TRX
    } else if (measurePortType == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return timeDomain;
        }
    
        // Set Path
        if ((measurePortIndex == 0 && TRXPath != ECBIT_24) || (measurePortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (measurePortIndex == 2 && TRXPath != ECBIT_23) || (measurePortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_B") {
            RF.SelectSetup("Measure_Meas_B");
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0 dB;
        } else {
            rfCalFactor = GetCalfactor(TRXCalfactor[measurePortIndex], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_B);
                }
            }
            return timeDomain;
        }

        // Setup Measure
        RF.SetMeasureUser(Meas_B, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200 MHz);
        
        // Setup Digitizer
        RF.SetDigitizer(Meas_B, sampleRate, samples, average);       
        
        // Trigger State
        if (syncRef != "") {
            measDataMode = dataMode;
            measThorPort = measurePort;
            RF.ConnectTrigger(Meas_B, DSP_TRIGGER_START, syncRef);
            RF.Prepare();
            digRun = true;
            digRunPort = Meas_B;
        } else {
            RF.Prepare();
            RF.StartMeasure(Meas_B);
            RF.Wait(Meas_B);
            if (dataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_B, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (dataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_B, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(rfCalFactor);
            }
        }  
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return timeDomain;
    }
    
    return timeDomain;
}

void ThorRF::Start(const PinM &trigPin, const StringS &syncRef)
{
    if (syncRef != "" && trigPin != UTL_VOID) {
        SYS.ConnectSyncRef(trigPin, syncRef);
        TIME.Wait(1.0 ms);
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
    
    if (syncRef != "" && trigPin != UTL_VOID) {
        SYS.GenerateTrigger(trigPin);
    }
}

FloatM1D ThorRF::ReadTimeDomain()
{
    ThorPortTypeS const measThorPortType(GetPortType(measThorPort));
    UnsignedS const measThorPortIndex(GetPortIndex(measThorPort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    FloatM1D timeDomain(digitizerSampleSize);
    unsigned long rfFreqUnsigned = measureRFFreq;

    if (measDataMode != RF_DATA_RAW && measDataMode != RF_DATA_CALIBRATED) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Invalid Data Mode!", measDataMode, NO_SITES, UTL_VOID);
        return timeDomain;
    }

    // HPRF
    if (measThorPortType == HPRF) {
        if (measurementType == SCALAR) {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Src_LP, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Src_LP, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFCalfactor[measThorPortIndex], rfFreqUnsigned));
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
                return timeDomain;
            }
        } else {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                if (measurementType == PIN) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFPINCalfactor[measThorPortIndex], rfFreqUnsigned));
                } else if (measurementType == H2) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFH2Calfactor[measThorPortIndex], rfFreqUnsigned));
                } else if (measurementType == H3) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFH3Calfactor[measThorPortIndex], rfFreqUnsigned));
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A);
                    return timeDomain;
                }
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
                return timeDomain;
            }
        }
    } else if (measThorPortType == RX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
            timeDomain *= CONV.dBToMagRatio(GetCalfactor(RXCalfactor[measThorPortIndex], rfFreqUnsigned));
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
            return timeDomain;
        }
    } else if (measThorPortType == TRX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_B, RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_B, RF_DATA_CALIBRATED, timeDomain, timeDomain);
            timeDomain *= CONV.dBToMagRatio(GetCalfactor(TRXCalfactor[measThorPortIndex], rfFreqUnsigned));
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
            return timeDomain;
        }
    } else {
        std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
        std::string errorMsg = "Invalid " + instName + " Port!";
        ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), UTL_VOID, NO_SITES, UTL_VOID);
        return timeDomain;
    }
    
    return timeDomain;
}

FloatM1D ThorRF::Measure1PortVector(const ThorPortS &thorPort, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW, const UnsignedS &average)
{
    ThorPortTypeS const thorPortType(GetPortType(thorPort));
    UnsignedS const thorPortIndex(GetPortIndex(thorPort));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    SoltMath &SOLTMATH(*SoltMath::getInstance());
    FloatM1D s11Raw(2), s11Calibrated(2);
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    OnePortErrorTerms onePortErrorTerms;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();

    // RX Port
    if (thorPortType == RX) {
        ERR.ReportError(ERR_INVALID_PIN, instName + " RX Port does not support vector measurement", UTL_VOID, NO_SITES, Meas_A);
        return s11Raw;
    // HPRF Port
    } else if (thorPortType == HPRF) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
            return s11Raw;
        }
    
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((thorPortIndex == 0 && HPRFPath != ECBIT_6) || (thorPortIndex == 1 && HPRFPath != ECBIT_5) ||
            (thorPortIndex == 2 && HPRFPath != ECBIT_4) || (thorPortIndex == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (RF.GetCurrentSetup() != "OnePort_Src_LP") {
            RF.SelectSetup("OnePort_Src_LP");
        }
        
        // RF32 Level
        if (SYS.TesterSimulated()) {
            rf32Level = rfMeasureLevel;
        } else {
            rf32Level = rfMeasureLevel + GetCalfactor(HPRFCalfactor[thorPortIndex], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(10 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 10 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Src_LP);
                }
            }
            return s11Raw;
        }
        
        // Setup Measure
        unsigned long rfFreqUnsigned = rfFreq;
        RF.SetMeasure1PortVector(Src_LP, rf32Level, rfFreq, resBW, average);
        RF.Prepare();

        // Start Measure
        RF.StartMeasure(Src_LP);
        RF.Wait(Src_LP);
        RF.Read1PortVector(Src_LP, RF_VECTOR_CARTESIAN, s11Raw, s11Raw);
        
        // Obtain One Port Error Terms
        if (SYS.TesterSimulated()) {
            FloatM1D e00(2, 0.0), e11(2, 0.0), e10e01(2, 0.707);
            onePortErrorTerms.e00 = e00;
            onePortErrorTerms.e11 = e11;
            onePortErrorTerms.e10e01 = e10e01;
        } else {
            onePortErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPortIndex], rfFreqUnsigned);
        }
        
        // Deembedding
        s11Calibrated = SOLTMATH.DeembedOnePortMeasurement(s11Raw, onePortErrorTerms);
    // TRX Port
    } else if (thorPortType == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(10 dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return s11Raw;
        }
    
        // Set Path
        if ((thorPortIndex == 0 && TRXPath != ECBIT_24) || (thorPortIndex == 1 && TRXPath.GetNumPins() > 0) ||
            (thorPortIndex == 2 && TRXPath != ECBIT_23) || (thorPortIndex == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) ||
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (RF.GetCurrentSetup() != "OnePort_Meas_B") {
            RF.SelectSetup("OnePort_Meas_B");
        }
        
        // RF32 Level
        if (SYS.TesterSimulated()) {
            rf32Level = rfMeasureLevel;
        } else {
            rf32Level = rfMeasureLevel + GetCalfactor(TRXCalfactor[thorPortIndex], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(10 dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 10 dBm) {
                    std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                    std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                    ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), Meas_B);
                }
            }
            return s11Raw;
        }
        
        // Measure Setup
        unsigned long rfFreqUnsigned = rfFreq;
        RF.SetMeasure1PortVector(Meas_B, rf32Level, rfFreq, resBW, average);
        RF.Prepare();
        
        // Start Measure
        RF.StartMeasure(Meas_B);
        RF.Wait(Meas_B);
        RF.Read1PortVector(Meas_B, RF_VECTOR_CARTESIAN, s11Raw, s11Raw);
        
        // Obtain One Port Error Terms
        if (SYS.TesterSimulated()) {
            FloatM1D zero(2, 0.0), one(2, 0.707);
            onePortErrorTerms.e00 = zero;
            onePortErrorTerms.e11 = zero;
            onePortErrorTerms.e10e01 = one;
        } else {
            onePortErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPortIndex], rfFreqUnsigned);
        }
        
        // Deembedding
        s11Calibrated = SOLTMATH.DeembedOnePortMeasurement(s11Raw, onePortErrorTerms);
    }
    
    // Return Format Type
    if (resultType != RF_VECTOR_CARTESIAN) {
        s11Calibrated = CONV.CartesianToPolar(s11Calibrated);
        if (resultType == RF_VECTOR_LOG_POLAR || resultType == RF_VECTOR_RETURN_LOSS) {
            s11Calibrated.SetValue(0, CONV.MagRatioTodB(s11Calibrated[0]));
        } else if (resultType == RF_VECTOR_VSWR) {
            s11Calibrated.SetValue(0, (1 + s11Calibrated[0]) / (1 - s11Calibrated[0]));
        }
    }

    return s11Calibrated;
}

FloatM1D ThorRF::Measure2PortsVector(const ThorPortS &thorPort1, const ThorPortS &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, const FloatS &resBW, const UnsignedS &average)
{
    ThorPortTypeS const thorPort1Type(GetPortType(thorPort1));
    UnsignedS const thorPort1Index(GetPortIndex(thorPort1));
    ThorPortTypeS const thorPort2Type(GetPortType(thorPort2));
    UnsignedS const thorPort2Index(GetPortIndex(thorPort2));
    StringS instName = HPRF_AppSupport::GetHPRFInstrumentName().c_str();

    SoltMath &SOLTMATH(*SoltMath::getInstance());
    FloatM1D sParamRaw(8), sParamCalibrated(8);
    unsigned long rfFreqUnsigned = rfFreq;
    FloatM scalarCalfactor, rf32Level;
    OnePortErrorTerms port1ErrorTerms, port2ErrorTerms;
    TwoPortsErrorTerms twoPortsErrorTerms;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Port Pairs 
    if (thorPort1Type == RX || thorPort2Type == RX) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " RX Port cannot be used for vector measurement!!", UTL_VOID, NO_SITES, Meas_A);
        return sParamRaw;
    }
    if (thorPort1Type == thorPort2Type) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, instName + " Two Ports vector measurement must be across HPRF and TRX ports!!!", UTL_VOID, NO_SITES, UTL_VOID);
        return sParamRaw;
    }
    
    // Check Max Power
    if (rfMeasureLevel.AnyGreater(10 dBm)) {
        ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, instName + " Requested power level is out of range!!", rfMeasureLevel, NO_SITES, UTL_VOID);
        return sParamRaw;
    }
    
    // Set Path
    if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
        HighPowerPath.Clear();
        radiallDelay10ms = true;
    }
    if (thorPort1Type == HPRF) {
        if ((thorPort1Index == 0 && HPRFPath != ECBIT_6) || (thorPort1Index == 1 && HPRFPath != ECBIT_5) ||
            (thorPort1Index == 2 && HPRFPath != ECBIT_4) || (thorPort1Index == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
    } else if (thorPort2Type == HPRF) {
        if ((thorPort2Index == 0 && HPRFPath != ECBIT_6) || (thorPort2Index == 1 && HPRFPath != ECBIT_5) ||
            (thorPort2Index == 2 && HPRFPath != ECBIT_4) || (thorPort2Index == 3 && HPRFPath != ECBIT_3) ||
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
    }
    if (thorPort1Type == HPRF && thorPort2Type == TRX) {
        if (radiallDelay10ms || (thorPort2Index == 0 && TRXPath != ECBIT_24) ||
            (thorPort2Index == 1 && TRXPath.GetNumPins() > 0) || (thorPort2Index == 2 && TRXPath != ECBIT_23) ||
            (thorPort2Index == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(thorPort1);
            SetThorPortPath(thorPort2);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
    } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
        if (radiallDelay10ms || (thorPort1Index == 0 && TRXPath != ECBIT_24) ||
            (thorPort1Index == 1 && TRXPath.GetNumPins() > 0) || (thorPort1Index == 2 && TRXPath != ECBIT_23) ||
            (thorPort1Index == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(thorPort1);
            SetThorPortPath(thorPort2);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
    }
    
    // RF32 Level
    if (SYS.TesterSimulated()) {
        scalarCalfactor = 0.0 dB;
    } else {
        if (thorPort1Type == HPRF) {
            scalarCalfactor = GetCalfactor(HPRFCalfactor[thorPort1Index], rfFreqUnsigned);
        } else if (thorPort1Type == TRX) {
            scalarCalfactor = GetCalfactor(TRXCalfactor[thorPort1Index], rfFreqUnsigned);
        }
    }
    rf32Level = rfMeasureLevel + scalarCalfactor;
    if (rf32Level.AnyGreater(10 dBm)) {
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (rf32Level[currSite] > 10 dBm) {
                std::string instName = HPRF_AppSupport::GetHPRFInstrumentName();
                std::string errorMsg = "Calculated " + instName + " input level is too high! Redo " + instName + " Calibration!";
                ERR.ReportError(ERR_GENERIC_CRITICAL, errorMsg.c_str(), rf32Level[currSite], getEnclosureSite(currSite), UTL_VOID);
            }
        }
        return sParamRaw;
    }
    
    // Perform 2-Ports Vector Measurement based on Active Sites
    Sites activeSites = ActiveSites;
    // Two Stages
    if ((activeSites & (SITE_1 + SITE_3)).GetNumSites() == 2 || (activeSites & (SITE_2 + SITE_4)).GetNumSites() == 2) {
        // First Stage
        RunTime.SetActiveSites((activeSites & SITE_1) + (activeSites & SITE_2));
        EnableSites((activeSites & SITE_1) + (activeSites & SITE_2));
        
        // Measure S-Parameters
        if (thorPort1Type == HPRF && thorPort2Type == TRX) {
            RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
            RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
            RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Meas_B + Src_LP);
            RF.Wait(Meas_B + Src_LP);
            RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        }

        // Second Stage
        EnableSites((activeSites & SITE_3) + (activeSites & SITE_4));
        RunTime.SetActiveSites((activeSites & SITE_3) + (activeSites & SITE_4));
        
        // Measure S-Parameters
        if (thorPort1Type == HPRF && thorPort2Type == TRX) {
            RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
            RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
            RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Meas_B + Src_LP);
            RF.Wait(Meas_B + Src_LP);
            RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw); 
        }
        
        // Enable all active sites
        RunTime.SetActiveSites(activeSites);
        EnableSites(activeSites);
    // One Stage 
    } else {
        // RF Setup
        if ((activeSites & (SITE_1 + SITE_2)).GetNumSites() == 2) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site2") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site2") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
                }
            }
         } else if ((activeSites & (SITE_1 + SITE_4)).GetNumSites() == 2) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site4");
                }
            } else if (thorPort1Index == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site4");
                }
            }
        } else if ((activeSites & (SITE_2 + SITE_3)).GetNumSites() == 2) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2_Site3") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2_Site3");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2_Site3") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2_Site3");
                }
            }
        } else if ((activeSites & (SITE_3 + SITE_4)).GetNumSites() == 2) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
                }
            }
        } else if ((activeSites & SITE_1).GetNumSites() == 1) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1");
                }
            }
        } else if ((activeSites & SITE_2).GetNumSites() == 1) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2");
                }
            }
        } else if ((activeSites & SITE_3).GetNumSites() == 1) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3");
                }
            }
        } else if ((activeSites & SITE_4).GetNumSites() == 1) {
            if (thorPort1Type == HPRF && thorPort2Type == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site4");
                }
            } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site4");
                }
            }
        }
        
        // Measure S-Parameters
        if (thorPort1Type == HPRF && thorPort2Type == TRX) {
            // Measure Setup
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
            // Measure Setup
            RF.SetMeasure2PortVector(Meas_B, Src_LP, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Meas_B + Src_LP);
            RF.Wait(Meas_B + Src_LP);
            RF.Read2PortVector(Meas_B, Src_LP, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        }
    }
    
    // Obtain Error Terms
    if (SYS.TesterSimulated()) {
        FloatM1D zero(2, 0.0), one(2, 0.707);
        port1ErrorTerms.e00 = zero;
        port1ErrorTerms.e11 = zero;
        port1ErrorTerms.e10e01 = one;
        port2ErrorTerms.e00 = zero;
        port2ErrorTerms.e11 = zero;
        port2ErrorTerms.e10e01 = one;
        twoPortsErrorTerms.e30 = zero;
        twoPortsErrorTerms.e_03 = zero;
        twoPortsErrorTerms.e22 = zero;
        twoPortsErrorTerms.e10e32 = one;
        twoPortsErrorTerms.e_23e_01 = one;
        twoPortsErrorTerms.e_11 = zero;
    } else {
        if (thorPort1Type == HPRF && thorPort2Type == TRX) {
            port1ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort1Index], rfFreqUnsigned);
            port2ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort2Index], rfFreqUnsigned);
            twoPortsErrorTerms = GetCalfactor(HPRF_TRX_TwoPortsCalfactor[thorPort1Index][thorPort2Index], rfFreqUnsigned);
        } else if (thorPort1Type == TRX && thorPort2Type == HPRF) {
            port1ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort1Index], rfFreqUnsigned);
            port2ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort2Index], rfFreqUnsigned);
            twoPortsErrorTerms = GetCalfactor(TRX_HPRF_TwoPortsCalfactor[thorPort1Index][thorPort2Index], rfFreqUnsigned);
        }
    }
    
    // Deembedding
    sParamCalibrated = SOLTMATH.DeembedTwoPortsMeasurement(sParamRaw, port1ErrorTerms, port2ErrorTerms, twoPortsErrorTerms);
    
    // Return Format Type
    if (resultType == RF_VECTOR_POLAR || resultType == RF_VECTOR_LOG_POLAR) {
        sParamCalibrated = CONV.CartesianToPolar(sParamCalibrated);
        if (resultType == RF_VECTOR_LOG_POLAR) {
            sParamCalibrated.SetValue(0, CONV.MagRatioTodB(sParamCalibrated[0]));
            sParamCalibrated.SetValue(2, CONV.MagRatioTodB(sParamCalibrated[2]));
            sParamCalibrated.SetValue(4, CONV.MagRatioTodB(sParamCalibrated[4]));
            sParamCalibrated.SetValue(6, CONV.MagRatioTodB(sParamCalibrated[6]));
        }
    }
    
    return sParamCalibrated;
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
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Abnormal State!", UTL_VOID, NO_SITES, UTL_VOID);
        }
        swgRun = false;
    }
    
    if (digRun && trigPin != UTL_VOID) {
        if (digRunPort == Meas_A) {
            RF.DisconnectTrigger(Meas_A, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Meas_B) {
            RF.DisconnectTrigger(Meas_B, DSP_TRIGGER_START);
            digRun = false;
        } else if (digRunPort == Src_LP) {
            RF.DisconnectTrigger(Src_LP, DSP_TRIGGER_START);
            digRun = false;
        }
    }
    
    if(trigPin != UTL_VOID) {
        SYS.DisconnectSyncRef(trigPin);
    }
}

void ThorRF::ShutDown()
{
    if (thorPresentSites.GetNumSites() <= 0)
        return;

    // Enable Write to all sites with Thor present
    EnableSites(thorPresentSites);
    
    // Turn off all ECBITs including turning off supply to PA
    ClearAllEcbits();
    if (verbose)
        std::cout << "Shutting Down Thor for " << getSiteText(thorPresentSites.GetText()) << std::endl;
    TIME.Wait(10 ms);

    // Read latest switch count before shutdown
    ReadSwitchCounters();
}

// Since SMC+ only has one site (SITE_1), we cannot iterate through sites but we are iterating 
// through the hardware enclosures. The enclosureNum is used to determine if ThorRF object is used
// by application program of DCV so that dataloging can be handled correctly.
// We need to set the translated site string based on the enclosureNum and site string is used
// in datalogs and output messages accordingly.
void ThorRF::setOperationMode(OperationMode opMode, int encNum)
{
    operationMode = opMode;
    enclosureNum = encNum;
    switch (enclosureNum) {
    case 1:
        enclosureSite = SITE_1;
        enclosureSiteStr = "SITE_1";
        enclosureNumStr = "Rack 1 Enclosure 1";
        break;
    case 2:
        enclosureSite = SITE_2;
        enclosureSiteStr = "SITE_2";
        enclosureNumStr = "Rack 1 Enclosure 2";
        break;
    case 3:
        enclosureSite = SITE_3;
        enclosureSiteStr = "SITE_3";
        enclosureNumStr = "Rack 1 Enclosure 3";
        break;
    case 4:
        enclosureSite = SITE_4;
        enclosureSiteStr = "SITE_4";
        enclosureNumStr = "Rack 1 Enclosure 4";
        break;

   case 5:
        enclosureSite = SITE_5;
        enclosureSiteStr = "SITE_5";
        enclosureNumStr = "Rack 2 Enclosure 1";
        break;
    case 6:
        enclosureSite = SITE_6;
        enclosureSiteStr = "SITE_6";
        enclosureNumStr = "Rack 2 Enclosure 2";
        break;
    case 7:
        enclosureSite = SITE_7;
        enclosureSiteStr = "SITE_7";
        enclosureNumStr = "Rack 2 Enclosure 3";
        break;
    case 8:
        enclosureSite = SITE_8;
        enclosureSiteStr = "SITE_8";
        enclosureNumStr = "Rack 2 Enclosure 4";
        break;
    default:
        enclosureSite = NO_SITES;
        enclosureSiteStr = "NO_SITES";
        enclosureNumStr = "Enclosure 0";
        break;
   }
}

OperationMode ThorRF::getOperationMode() const
{
    return operationMode;
}

void ThorRF::setDcvCbitPins()
{
    ECBIT_1 = "CBIT_1";
    ECBIT_2 = "CBIT_2";
    ECBIT_3 = "CBIT_3";
    ECBIT_4 = "CBIT_4";
    ECBIT_5 = "CBIT_5";
    ECBIT_6 = "CBIT_6";
    ECBIT_7 = "CBIT_7";
    ECBIT_8 = "CBIT_8"; 
    ECBIT_9 = "CBIT_9";
    ECBIT_10 = "CBIT_10";
    ECBIT_11 = "CBIT_11";
    ECBIT_12 = "CBIT_12";
    ECBIT_13 = "CBIT_13";
    ECBIT_14 = "CBIT_14";
    ECBIT_15 = "CBIT_15";
    ECBIT_16 = "CBIT_16";
    ECBIT_17 = "CBIT_17";
    ECBIT_18 = "CBIT_18";
    ECBIT_19 = "CBIT_19";
    ECBIT_20 = "CBIT_20";
    ECBIT_21 = "CBIT_21";
    ECBIT_22 = "CBIT_22";
    ECBIT_23 = "CBIT_23";
    ECBIT_24 = "CBIT_24";
    ECBIT_25 = "CBIT_25";
    EEPROM_CTRL_A = "Slot2_CBIT_5";
    EEPROM_CTRL_B = "Slot2_CBIT_6";
}

void ThorRF::setDefaultPins()
{
    ECBIT_1 =  "ECBIT_1";
    ECBIT_2 =  "ECBIT_2";
    ECBIT_3 =  "ECBIT_3";
    ECBIT_4 =  "ECBIT_4";
    ECBIT_5 =  "ECBIT_5";
    ECBIT_6 =  "ECBIT_6";
    ECBIT_7 =  "ECBIT_7";
    ECBIT_8 =  "ECBIT_8"; 
    ECBIT_9 =  "ECBIT_9";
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

    ThorEnable = "ThorEnable";
    Src_HP = "Src_HP";
    Src_LP = "Src_LP";
    Meas_A = "Meas_A";
    Meas_B = "Meas_B";
}

void ThorRF::setThorEnablePins(std::string const & pins)
{
    ThorEnable = pins.c_str();
}

void ThorRF::setSrcHpPins(std::string const & pins)
{
    Src_HP = PinM(pins.c_str());
}

void ThorRF::setSrcLpPins(std::string const & pins)
{
    Src_LP = pins.c_str();
}

void ThorRF::setMeasAPins(std::string const & pins)
{
    Meas_A = pins.c_str();
}

void ThorRF::setMeasBPins(std::string const & pins)
{
    Meas_B = pins.c_str();
}

const SITE & ThorRF::getEnclosureSite(const SITE & currSite) const
{
    if (operationMode == AppMode)
        return currSite; // run from application program
    else
        return enclosureSite; // run from DCV
}

const SITE & ThorRF::getEnclosureSite() const
{
    return enclosureSite; // set by DCV SMC+
}

const StringS & ThorRF::getSiteText(const StringS & siteS) const
{
    if (operationMode == AppMode)
        return siteS; // run from application program
    else
        return enclosureNumStr; // run from DCV
}

const StringS & ThorRF::getSiteStr() const
{
    return enclosureSiteStr;
}

const StringS & ThorRF::getSiteStr(const StringS & siteS) const
{
    if (operationMode == AppMode)
        return siteS; // run from application program
    else
        return enclosureSiteStr; // run from DCV SMC
}

const StringS & ThorRF::getCalFileBasePath() const
{
    return calFileBasePath;
}

std::string ThorRF::getCalFilePath()
{
    std::string s = static_cast<const char *>(calFilePath);
    return s;
}

std::string ThorRF::getThorTIBSerialNumber()
{
    std::string s = static_cast<const char *>(thorTIBSerialNumber);
    return s;
}

std::string ThorRF::getThorSerialNumber(SITE site)
{
    if (operationMode == AppMode)
        //site =  currSite; // run from application program
        ;
    else
        site = SITE_1;
    std::string s = static_cast<const char *>(thorSerialNumber[site]);
    return s;
}

const FloatS ThorRF::getHarm3CalFactor(SITE site, unsigned long rfFreqUnsigned, UnsignedS measurePortIndex)
{
    FloatM rfCalFactor = GetCalfactor(HPRFH3Calfactor[measurePortIndex], rfFreqUnsigned);
    return rfCalFactor[site];
    
}

const FloatS ThorRF::getHarm2CalFactor(SITE site, unsigned long rfFreqUnsigned, UnsignedS measurePortIndex)
{
    FloatM rfCalFactor = GetCalfactor(HPRFH2Calfactor[measurePortIndex], rfFreqUnsigned);
    return rfCalFactor[site];
    
}

bool ThorRF::isScalarCalFactorValid(unsigned long rfFreqUnsigned, UnsignedS portIndex, StringS calFactorType)
{
ScalarCalfactor calfactor;
    if (calFactorType == "Rx")
        calfactor = RXCalfactor[portIndex]; 
    if (calFactorType == "TRx")
        calfactor = TRXCalfactor[portIndex]; 

    if (calFactorType == "HPRF")
         calfactor = TRXCalfactor[portIndex]; 

    if (calfactor[rfFreqUnsigned].exist == true)
        return true;

return false;
}


//Check Calfactors exist. For DCV
const bool ThorRF::checkHPRFCalfactorExist(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFCalfactor[port][frequency]).exist[SITE_1]) 
            return true;
    } 
    return false;

}

const bool ThorRF::checkTRXCalfactorExist(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((TRXCalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;

}

const bool ThorRF::checkRXCalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=16))
    {
        if ((RXCalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;

}


const bool ThorRF::checkHPRFPACalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFPACalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}



const bool ThorRF::checkHPRFPINCalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFPINCalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}

const bool ThorRF::checkHPRFH2CalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFH2Calfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}


const bool ThorRF::checkHPRFH3CalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFH3Calfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}
 

const bool ThorRF::checkHPRFOnePortCalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((HPRFOnePortCalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;

}

const bool ThorRF::checkTRXOnePortCalfactorExists(unsigned int port, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port >=1) && (port <=4))
    {
        if ((TRXOnePortCalfactor[port][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}

const bool ThorRF::checkTRX_HPRF_TwoPortsCalfactorExists(unsigned int port1,unsigned int port2, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port1 >=1) && (port1 <=4)  && (port2 >=1) && (port2 <=4))
    {
        if ((TRX_HPRF_TwoPortsCalfactor[port1][port2][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}

const bool ThorRF::checkHPRF_TRX_TwoPortsCalfactorExists(unsigned int port1,unsigned int port2, unsigned long frequency)
{
    if ((frequency >= 10000000) &&  (frequency <= 6000000000) && (port1 >=1) && (port1 <=4)  && (port2 >=1) && (port2 <=4))
    {
        if ((HPRF_TRX_TwoPortsCalfactor[port1][port2][frequency]).exist[SITE_1])
            return true;
    }
    return false;
}

