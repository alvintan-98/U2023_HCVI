//#include "thor.h"
#include "thor.h"
#include "ecbit.h"
#include "HPRF_AppSupport.h" // for HPRF_HWSupport

using namespace LTXC;
using namespace HPRF_APPSUPPORT; // for HPRF_HWSupport
 

StringS thorDriverVersion = "20220201 - PingPong";
const unsigned maxFreqInterpolation = 100000000;

// Enclosure 1 maps to sites 1,2
// Enclosure 2 maps to sites 3,4
// Enclosure 3 maps to sites 5,6
// Enclosure 4 maps to sites 7,8
// J1 on probecard maps to sites 1,3,5,7 (HPRF1, HPRF2, TRX1, TRX2, RX1-RX4, RX9, RX10, RX13, RX14)
// J2 on probecard maps to sites 2,4,6,8 (HPRF3, HPRF4, TRX3, TRX4, RX5-RX8, RX11, RX12, RX15, RX16)

static bool forceSetupLP1357J1 = true;
static bool forceSetupHP1357J1 = true;
static bool forceSetupLP2468J2 = true;
static bool forceSetupHP2468J2 = true;

namespace {
    bool hp46_license_exist(false);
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

BoolM ThorRF::Initialize()
{   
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
    ThorEnable = "ThorEnable";
    Src_HP = "Src_HP";
    Src_LP = "Src_LP";
    Meas_A = "Meas_A";
    Meas_B = "Meas_B";
    sw1LastState = "UTL_VOID";
    sw2LastState = "UTL_VOID";
    sw3LastState = "UTL_VOID";
    
    std::cout << std::endl << "Thor Driver Version: " << thorDriverVersion << std::endl;
    
    DualSites = NO_SITES;
    firstFourSites = NO_SITES;
    secondFourSites = NO_SITES;
    if(LoadedSites.GetNumSites() > 4) {
        IntM rfChan = Src_HP.GetSlotChannel();
        if(rfChan[SITE_1] == rfChan[SITE_2]) {
            DualSiteMode = true;   
            firstFourSites = LoadedSites & (SITE_1 + SITE_3 + SITE_5 + SITE_7);
            secondFourSites = LoadedSites & (SITE_2 + SITE_4 + SITE_6 + SITE_8);
        }
    // TODO: Error to user, saying library expects SITE1/2, 3/4, 5/6, 7/8 to match in Package Tool
    }
    
    
    RunTime.SetActiveSites(LoadedSites & firstFourSites);
    
    // RF Setups
    SetupRF();

    // Thor Inventory
    std::cout << std::endl << "Thor Inventory:" << std::endl;
    // Read Thor TIB Serial Number
    thorTIBSerialNumber = ReadThorTIBSerialNumber();
    if (thorTIBSerialNumber.Length() == 0){
        return initDone;
    }
    
    // Read Thor Module Serial Number
    thorSerialNumber = ReadThorModuleSerialNumber();
    
    if(DualSiteMode) {
        CurrentActiveSites = LoadedSites;
        DualSites = LoadedSites & firstFourSites;
        RunTime.SetActiveSites(DualSites);
    }
    
    
    //for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
    for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        if (thorSerialNumber[currSite].Length() > 0) {
            thorPresentSites += currSite;
        }
    }
    //RunTime.SetActiveSites(thorPresentSites);
    RunTime.SetActiveSites(LoadedSites & (SITE_1 + SITE_3 + SITE_5 + SITE_7));
    
    // Read Switch Counters
    ReadSwitchCounters();

    // Enable Write to all Thor
    EnableSites(ActiveSites);
    TIME.Wait(10ms);

    // Initialize ECBIT Module
    ResetEcbit();
    TIME.Wait(5ms);

    // Check ECBIT Revision and powering up Thor
    std::cout << std::endl << "Powering up Thor...." << std::endl;
    Sites sitesToRemove;
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        EnableSites(currSite);
        // Context based switching to indentified bus for enclosure access based on last EnableSites()
        HPRF_AppSupport::HPRF_HWAccessDUTBusContext BBCxt;
        TIME.Wait(10ms);
        UnsignedS ecbitRev = ECBIT_BUS0.GetRev();
        if (ecbitRev >= 9) {
            ECBIT_BUS0.Set(ECBIT_25);
            TIME.Wait(10ms);
            if(DualSiteMode) {
                if(currSite == SITE_1) std::cout << siteIter.GetText() << "/SITE_2 is powered up" << std::endl;
                if(currSite == SITE_3) std::cout << siteIter.GetText() << "/SITE_4 is powered up" << std::endl;
                if(currSite == SITE_5) std::cout << siteIter.GetText() << "/SITE_6 is powered up" << std::endl;
                if(currSite == SITE_7) std::cout << siteIter.GetText() << "/SITE_8 is powered up" << std::endl;
            }
            else {
                std::cout << siteIter.GetText() << " is powered up" << std::endl;
            }
        } else {
            if(DualSiteMode) {
                if(currSite == SITE_1) {
                    std::cout << "Thor " << siteIter.GetText() << "/SITE_2 driver is outdated! " << siteIter.GetText() << "/SITE_2 will be disabled!" << std::endl;
                    std::cout << "Please check communication line between TIB and Thor ecbit board." << std::endl;
                    sitesToRemove += currSite + SITE_2;
                }
                if(currSite == SITE_3) { 
                    std::cout << "Thor " << siteIter.GetText() << "/SITE_4 driver is outdated! " << siteIter.GetText() << "/SITE_4 will be disabled!" << std::endl;
                    std::cout << "Please check communication line between TIB and Thor ecbit board." << std::endl;
                    sitesToRemove += currSite + SITE_4;
                }
                if(currSite == SITE_5) {
                    std::cout << "Thor " << siteIter.GetText() << "/SITE_6 driver is outdated! " << siteIter.GetText() << "/SITE_6 will be disabled!" << std::endl;
                    std::cout << "Please check communication line between TIB and Thor ecbit board." << std::endl;
                    sitesToRemove += currSite + SITE_6;
                }
                if(currSite == SITE_7) { 
                    std::cout << "Thor " << siteIter.GetText() << "/SITE_8 driver is outdated! " << siteIter.GetText() << "/SITE_8 will be disabled!" << std::endl;
                    std::cout << "Please check communication line between TIB and Thor ecbit board." << std::endl;
                    sitesToRemove += currSite + SITE_8;
                }
            }
            else {
                std::cout << "Thor " << siteIter.GetText() << " driver is outdated! " << siteIter.GetText() << " will be disabled!" << std::endl;
                std::cout << "Please check communication line between TIB and Thor ecbit board." << std::endl;
                sitesToRemove += currSite;
            }
        }
    }
    thorPresentSites -= sitesToRemove;
    RunTime.SetActiveSites(thorPresentSites);
    PowerSupplyEnable = ECBIT_25;

    // Enable Write to all Thor
    EnableSites(ActiveSites);
    
    if(DualSiteMode) {
        RunTime.SetActiveSites(LoadedSites);
    }
    
    // Loading Thor Calfactor
    if (loadCalfiles) {
        initDone = ReadCalfactor();
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();          
            if (!initDone[currSite]) {
                thorPresentSites -= currSite;
            }
        }
        RunTime.SetActiveSites(thorPresentSites);
        EnableSites(ActiveSites);
    } else {
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            initDone[currSite] = true;
            if(DualSiteMode) {
                if (currSite == SITE_1) initDone[SITE_2] = true;
                if (currSite == SITE_3) initDone[SITE_4] = true;
                if (currSite == SITE_5) initDone[SITE_6] = true;
                if (currSite == SITE_7) initDone[SITE_8] = true;
            }
        }
    }
    
    // Initialization Done
    std::cout << "Thor initialization completed for " << ActiveSites << std::endl;
    RunTime.SetActiveSites(LoadedSites);
    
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
                hp46_license_exist = true;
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

    if (DualSiteMode) {
        RunTime.SetActiveSites(firstFourSites);
        // Source Src_HP
        RF.DefineSetup("Source_Src_HP", Src_HP, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_HP");
        RF.SelectSetup("Source_Src_HP");
        // CW Pulse Waveform for Src_HP
        RF.DefineWaveform("CWPulse_Src_HP", Src_HP, 10MHz, 500MHz, RF_MODULATION_I_Q);
        RF.SetWaveformFilterFrequency("CWPulse_Src_HP", 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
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
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1 Enclosure 2
        if ((firstFourSites & (SITE_1 + SITE_3)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_1 + SITE_3);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1_Site3", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1_Site3");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3 Enclosure 4 
        if ((firstFourSites & (SITE_5 + SITE_7)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_5 + SITE_7);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site5_Site7", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site5_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1 Enclosure 4 
        if ((firstFourSites & (SITE_1 + SITE_7)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_1 + SITE_7);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1_Site7", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2 Enclosure 3
        if ((firstFourSites & (SITE_3 + SITE_5)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_3 + SITE_5);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site3_Site5", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site3_Site5");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1
        if ((firstFourSites & SITE_1).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_1);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site1", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site1"); 
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2
        if ((firstFourSites & SITE_3).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_3);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site3", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site3");
            RunTime.SetActiveSites(LoadedSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3
        if ((firstFourSites & SITE_5).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_5);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site5", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site5");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 4
        if ((firstFourSites & SITE_7).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_7);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site7", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1 Enclosure 2 
        if ((firstFourSites & (SITE_1 + SITE_3)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_1 + SITE_3);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1_Site3", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1_Site3");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 3 Enclosure 4 
        if ((firstFourSites & (SITE_5 + SITE_7)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_5 + SITE_7);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site5_Site7", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site5_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1 Enclosure 4 
        if ((firstFourSites & (SITE_1 + SITE_7)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_1 + SITE_7);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1_Site7", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 2 Enclosure 3
        if ((firstFourSites & (SITE_3 + SITE_5)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_3 + SITE_5);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site3_Site5", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site3_Site5");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1
        if ((firstFourSites & SITE_1).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_1);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site1", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site1");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2
        if ((firstFourSites & SITE_3).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_3);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site3", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site3");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3
        if ((firstFourSites & SITE_5).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_5);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site5", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site5");
            RunTime.SetActiveSites(firstFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 4
        if ((firstFourSites & SITE_7).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_7);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site7", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site7");
            RunTime.SetActiveSites(firstFourSites);
        }
        
        RunTime.SetActiveSites(secondFourSites);
        RF.DefineSetup("Source_Src_HP_UpSites", Src_HP, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_HP_UpSites");
        RF.SelectSetup("Source_Src_HP_UpSites");
        // CW Pulse Waveform for Src_HP
        RF.DefineWaveform("CWPulse_Src_HP_UpSites", Src_HP, 10MHz, 500MHz, RF_MODULATION_I_Q);
        RF.SetWaveformFilterFrequency("CWPulse_Src_HP_UpSites", 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
        //FloatS1D iData(ARRAY_SIZE, 1.0), qData(ARRAY_SIZE, 0.0);
        RF.LoadWaveform("CWPulse_Src_HP_UpSites", iData, qData, false, RF_TONE_1);
        // Source Src_LP
        RF.DefineSetup("Source_Src_LP_UpSites", Src_LP, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_LP_UpSites");
        // Source Src_LP_Mod
        RF.DefineSetup("Source_Src_LP_Mod_UpSites", Src_LP, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_LP_Mod_UpSites");
        if (secondGenPresent) {
            // Source Src_LP_Two_Tones
            RF.DefineSetup("Source_Src_LP_Two_Tones_UpSites", Src_LP, RF_SOURCE_2TONE, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Src_LP_Two_Tones_UpSites");
            // Source Src_LP_Two_Tones_CW_Mod
            RF.DefineSetup("Source_Src_LP_Two_Tones_CW_Mod_UpSites", Src_LP, RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Src_LP_Two_Tones_CW_Mod_UpSites");
            // Source Src_LP_Two_Tones_Mod
            if (secondSWGPresent) {
                RF.DefineSetup("Source_Src_LP_Two_Tones_Mod_UpSites", Src_LP, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
                RF.ResolveSetup("Source_Src_LP_Two_Tones_Mod_UpSites");
            }
        }
        // Source Meas_B
        RF.DefineSetup("Source_Meas_B_UpSites", Meas_B, RF_SOURCE_CW, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Meas_B_UpSites");
        // Source Meas_B_Mod
        RF.DefineSetup("Source_Meas_B_Mod_UpSites", Meas_B, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Meas_B_Mod_UpSites");
        if (secondGenPresent) {
            // Source Meas_B_Two_Tones
            RF.DefineSetup("Source_Meas_B_Two_Tones_UpSites", Meas_B, RF_SOURCE_2TONE, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Meas_B_Two_Tones_UpSites");
            // Source Meas_B_Two_Tones_CW_Mod
            RF.DefineSetup("Source_Meas_B_Two_Tones_CW_Mod_UpSites", Meas_B, RF_SOURCE_2TONE_CW_MOD, RF_GEN_SPLIT);
            RF.ResolveSetup("Source_Meas_B_Two_Tones_CW_Mod_UpSites");
            // Source Meas_B_Two_Tones_Mod
            if (secondSWGPresent) {
                RF.DefineSetup("Source_Meas_B_Two_Tones_Mod_UpSites", Meas_B, RF_SOURCE_2TONE_MOD, RF_GEN_SPLIT);
                RF.ResolveSetup("Source_Meas_B_Two_Tones_Mod_UpSites");
            }
        }
        // Measure Src_LP
        RF.DefineSetup("Measure_Src_LP_UpSites", Src_LP, RF_MEASURE);
        RF.ResolveSetup("Measure_Src_LP_UpSites");
        // Measure Meas_A
        RF.DefineSetup("Measure_Meas_A_UpSites", Meas_A, RF_MEASURE);
        RF.ResolveSetup("Measure_Meas_A_UpSites");
        // Measure Meas_B
        RF.DefineSetup("Measure_Meas_B_UpSites", Meas_B, RF_MEASURE);
        RF.ResolveSetup("Measure_Meas_B_UpSites");
        // 1-Port Vector Src_LP
        RF.DefineSetup("OnePort_Src_LP_UpSites", Src_LP, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup("OnePort_Src_LP_UpSites");
        // 1-Port Vector Meas_B
        RF.DefineSetup("OnePort_Meas_B_UpSites", Meas_B, RF_MEASURE_VECTOR, RF_GEN_SPLIT);
        RF.ResolveSetup("OnePort_Meas_B_UpSites");
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1 Enclosure 2
        if ((secondFourSites & (SITE_2 + SITE_4)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_2 + SITE_4);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site2_Site4", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site2_Site4");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3 Enclosure 4 
        if ((secondFourSites & (SITE_6 + SITE_8)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_6 + SITE_8);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site6_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site6_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1 Enclosure 4 
        if ((secondFourSites & (SITE_2 + SITE_8)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_2 + SITE_8);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site2_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site2_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2 Enclosure 3
        if ((secondFourSites & (SITE_4 + SITE_6)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_4 + SITE_6);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site4_Site6", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site4_Site6");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 1
        if ((secondFourSites & SITE_2).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_2);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site2", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site2"); 
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2
        if ((secondFourSites & SITE_4).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_4);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site4", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site4");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3
        if ((secondFourSites & SITE_6).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_6);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site6", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site6");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 4
        if ((secondFourSites & SITE_8).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_8);
            RF.DefineSetup("TwoPorts_Src_LP_Meas_B_Site8", Src_LP, Meas_B, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Src_LP_Meas_B_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1 Enclosure 2 
        if ((secondFourSites & (SITE_2 + SITE_4)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_2 + SITE_4);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site2_Site4", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site2_Site4");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 3 Enclosure 4 
        if ((secondFourSites & (SITE_6 + SITE_8)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_6 + SITE_8);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site6_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site6_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1 Enclosure 4 
        if ((secondFourSites & (SITE_2 + SITE_8)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_2 + SITE_8);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site2_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site2_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 2 Enclosure 3
        if ((secondFourSites & (SITE_4 + SITE_6)).GetNumSites() == 2) {
            RunTime.SetActiveSites(SITE_4 + SITE_6);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site4_Site6", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site4_Site6");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Meas_B to Src_LP Enclosure 1
        if ((secondFourSites & SITE_2).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_2);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site2", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site2");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 2
        if ((secondFourSites & SITE_4).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_4);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site4", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site4");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 3
        if ((secondFourSites & SITE_6).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_6);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site6", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site6");
            RunTime.SetActiveSites(secondFourSites);
        }
        // 2-Ports Vector Src_LP to Meas_B Enclosure 4
        if ((secondFourSites & SITE_8).GetNumSites() == 1) {
            RunTime.SetActiveSites(SITE_8);
            RF.DefineSetup("TwoPorts_Meas_B_Src_LP_Site8", Meas_B, Src_LP, RF_MEASURE_VECTOR, (RF_RESOURCE_MODE)(RF_GEN_SPLIT | RF_GEN_SHARED | RF_DIG_SAME_BOARD));
            RF.ResolveSetup("TwoPorts_Meas_B_Src_LP_Site8");
            RunTime.SetActiveSites(secondFourSites);
        }
        
        RunTime.SetActiveSites(firstFourSites + secondFourSites);
    }
    else {
        // Source Src_HP
        RF.DefineSetup("Source_Src_HP", Src_HP, RF_SOURCE_MOD, RF_GEN_SPLIT);
        RF.ResolveSetup("Source_Src_HP");
        RF.SelectSetup("Source_Src_HP");
        // CW Pulse Waveform for Src_HP
        RF.DefineWaveform("CWPulse_Src_HP", Src_HP, 10MHz, 500MHz, RF_MODULATION_I_Q);
        RF.SetWaveformFilterFrequency("CWPulse_Src_HP", 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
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
    unsigned int enclosure_mask = 0;
    unsigned int enclosure_offset = 0;
    for (SiteIter siteIter = sites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        // currSite        enclosure_mask
        // SITE_7, SITE_8      0x1
        // SITE_1, SITE_2      0x2
	      // SITE_5, SITE_6      0x4
	      // SITE_3, SITE_4      0x8
	      if((currSite == SITE_1) || (currSite == SITE_2)) enclosure_offset = 0;
	      if((currSite == SITE_3) || (currSite == SITE_4)) enclosure_offset = 1;
	      if((currSite == SITE_5) || (currSite == SITE_6)) enclosure_offset = 2;
	      if((currSite == SITE_7) || (currSite == SITE_8)) enclosure_offset = 3;
	      enclosure_mask |= ((0x1) << enclosure_offset); // Limit to 4 enclosures
        //enclosure_mask |= ((0x1) << ((currSite - SITE_1) & 0x3)); // Limit to 4 enclosures
    }
    // ENCLOSURE_SELECT(16) with enclosure bit-field for braodcasting
    // with Bit#n = 0 to deselect the #n enclosure and
    //      Bit#n = 1 to select   the #n enclosure
    // NOTE: On ThorRF TIB1/2, this will write site selction to CBIT 1..4
    //       On ThorRF DI, this writes to MainCpld.Reg1 (0x1, ThorRF Box Selection, 0-7)
    HPRF_AppSupport::EnclosureSelect(enclosure_mask);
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
            std::cout << "Unable to run " << ((ActiveSites|thorPresentSites) - thorPresentSites) << " without Thor initialization!" << std::endl;
            std::cout << "Setting active sites to " << (ActiveSites & thorPresentSites) << std::endl;
            RunTime.SetActiveSites(ActiveSites & thorPresentSites);
        }
        thorActiveSites = ActiveSites;
        EnableSites(thorActiveSites);
        TIME.Wait(3ms);
    }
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
            thorTIBVersion = "TIB1";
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
        
    return serialNumber;
}

StringM ThorRF::ReadThorModuleSerialNumber()
{
    StringM serialNumber;
    DualSites = NO_SITES;
    
    if(DualSiteMode) {
        CurrentActiveSites = LoadedSites;
        DualSites = LoadedSites & (SITE_1 + SITE_3 + SITE_5 + SITE_7);
        RunTime.SetActiveSites(DualSites);
    }

    // Read Thor EEPROM Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    //for (SiteIter siteIter = LoadedSites.Begin(); !siteIter.End(); ++siteIter) {
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();

        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        //int enclosure_index = (currSite - SITE_1) & 0x3;
        int enclosure_index;
        if((currSite == SITE_1) || (currSite == SITE_2)) enclosure_index = 0;
        if((currSite == SITE_3) || (currSite == SITE_4)) enclosure_index = 1;
        if((currSite == SITE_5) || (currSite == SITE_6)) enclosure_index = 2;
        if((currSite == SITE_7) || (currSite == SITE_8)) enclosure_index = 3;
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
            std::cout << "No Thor detected on " << siteIter.GetText() << ". " << siteIter.GetText() << " will be disabled!" << std::endl;
            if(DualSiteMode) {
                SITE printSite;
                if (currSite == SITE_1) printSite = SITE_2;
                if (currSite == SITE_3) printSite = SITE_4;
                if (currSite == SITE_5) printSite = SITE_6;
                if (currSite == SITE_7) printSite = SITE_8;
                std::cout << "No Thor detected on " << printSite << ". " << printSite << " will be disabled!" << std::endl;               
            }
        } else {
            serialNumber[currSite] = boardInfo.SerialNumber;
            if (SYS.TesterSimulated()) {
                UnsignedS thorModule;
                if ((currSite == SITE_1) || (currSite == SITE_2)) thorModule = 1;
                if ((currSite == SITE_3) || (currSite == SITE_4)) thorModule = 2;
                if ((currSite == SITE_5) || (currSite == SITE_6)) thorModule = 3;
                if ((currSite == SITE_7) || (currSite == SITE_8)) thorModule = 4;
                serialNumber[currSite] = "0000000" + thorModule;
            }
            if(DualSiteMode) {
                if(currSite == SITE_1) std::cout << siteIter.GetText() << "/SITE_2: S/N " << serialNumber[currSite] << std::endl;
                if(currSite == SITE_3) std::cout << siteIter.GetText() << "/SITE_4: S/N " << serialNumber[currSite] << std::endl;
                if(currSite == SITE_5) std::cout << siteIter.GetText() << "/SITE_6: S/N " << serialNumber[currSite] << std::endl;
                if(currSite == SITE_7) std::cout << siteIter.GetText() << "/SITE_8: S/N " << serialNumber[currSite] << std::endl;
            }
            else {
                std::cout << siteIter.GetText() << ": S/N " << serialNumber[currSite] << std::endl;
            }
        }
    }
    
    if(DualSiteMode) {
        RunTime.SetActiveSites(CurrentActiveSites);
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();          
            if (currSite == SITE_1) serialNumber[SITE_2] = serialNumber[currSite];
            if (currSite == SITE_3) serialNumber[SITE_4] = serialNumber[currSite];
            if (currSite == SITE_5) serialNumber[SITE_6] = serialNumber[currSite];
            if (currSite == SITE_7) serialNumber[SITE_8] = serialNumber[currSite];            
        }
    }
    
    return serialNumber;
}

void ThorRF::ReadSwitchCounters()
{
    // Read Switch Counters Sequentially
    UnsignedS1D sw1Read(4), sw2Read(4), sw3Read(4);
    for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        IntS thorModule;
        if ((currSite == SITE_1) || (currSite == SITE_2)) thorModule = 1;
        if ((currSite == SITE_3) || (currSite == SITE_4)) thorModule = 2;
        if ((currSite == SITE_5) || (currSite == SITE_6)) thorModule = 3;
        if ((currSite == SITE_7) || (currSite == SITE_8)) thorModule = 4;
        
        if(DualSiteMode) {
            if((currSite == SITE_2) || (currSite == SITE_4) || (currSite == SITE_6) || (currSite == SITE_8)) {
                continue;
            }
        }
        
        // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
        //int enclosure_index = (currSite - SITE_1) & 0x3;
        int enclosure_index;
        if((currSite == SITE_1) || (currSite == SITE_2)) enclosure_index = 0;
        if((currSite == SITE_3) || (currSite == SITE_4)) enclosure_index = 1;
        if((currSite == SITE_5) || (currSite == SITE_6)) enclosure_index = 2;
        if((currSite == SITE_7) || (currSite == SITE_8)) enclosure_index = 3;
        HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
        TIME.Wait(10ms);
        
        // Read Switch Counters
        if (DualSiteMode) {
            if(currSite == SITE_1) {
                std::cout << std::endl << siteIter.GetText() << "/SITE_2 switch counts: " << std::endl;
            }
            if(currSite == SITE_3) {
                std::cout << std::endl << siteIter.GetText() << "/SITE_4 switch counts: " << std::endl;
            }
            if(currSite == SITE_5) {
                std::cout << std::endl << siteIter.GetText() << "/SITE_6 switch counts: " << std::endl;
            }
            if(currSite == SITE_7) {
                std::cout << std::endl << siteIter.GetText() << "/SITE_8 switch counts: " << std::endl;
            }
        }
        else {
            std::cout << std::endl << siteIter.GetText() << " switch counts: " << std::endl;
        }
        // SW1
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Read);
        sw1Count[currSite] = (sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0];
        std::cout << "SW1 Count = " << sw1Count[currSite] << std::endl;
        if (sw1Count[currSite] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW1 on Thor Module #" << thorModule << " has switched " << sw1Count[currSite] << " times and ";
            if (sw1Count[currSite] < relayLifeCount) {
                std::cout << "is nearing ";
            } else {
                std::cout << "has exceeded ";
            }
            std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
            std::cout << "Please replace it as soon as possible!" << std::endl;
        }
        // SW2
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Read);
        sw2Count[currSite] = (sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0];
        std::cout << "SW2 Count = " << sw2Count[currSite] << std::endl;
        if (sw2Count[currSite] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW2 on Thor Module #" << thorModule << " has switched " << sw2Count[currSite] << " times and ";
            if (sw2Count[currSite] < relayLifeCount) {
                std::cout << "is nearing ";
            } else {
                std::cout << "has exceeded ";
            }
            std::cout << "the recommended switch count maximum of " << relayLifeCount << "." << std::endl;
            std::cout << "Please replace it as soon as possible!" << std::endl;
        }
        // SW3
        SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Read);
        sw3Count[currSite] = (sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0];
        std::cout << "SW3 Count = " << sw3Count[currSite] << std::endl;
        if (sw3Count[currSite] > relayWarningCount) {
            std::cout << "NOTICE! Relay SW3 on Thor Module #" << thorModule << " has switched " << sw3Count[currSite] << " times and ";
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

void ThorRF::SetThorPortPath(ThorRFPort &rfPort)
{
    // RX Path
    if (rfPort.GetPortType() == RX) {
        switch (rfPort.GetPortIndex()) {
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
        switch (rfPort.GetPortIndex()) {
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
        switch (rfPort.GetPortIndex()) {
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
    StringS sw1State, sw2State, sw3State;
    if (DualSiteMode) {    
        Sites switchSites = ActiveSites & (SITE_1 + SITE_3 + SITE_5 + SITE_7);
        Sites currentActiveSites = ActiveSites;
        
        if ((ActiveSites & secondFourSites).GetNumSites() > 0) {
            switchSites = NO_SITES;
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();          
                if (currSite == SITE_2) switchSites += SITE_1;
                if (currSite == SITE_4) switchSites += SITE_3;
                if (currSite == SITE_6) switchSites += SITE_5;
                if (currSite == SITE_8) switchSites += SITE_7;
            }
            RunTime.SetActiveSites(switchSites);
        }
            
        // SW1
        sw1State = ((ECBITSets * ECBIT_1)[0]).GetName();
        for (SiteIter siteIter = switchSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw1LastState[currSite] != sw1State) {
                ++sw1Count[currSite];
            }
            sw1LastState[currSite] = sw1State;
        }
        // SW2
        sw2State = ((ECBITSets * ECBIT_2)[0]).GetName();
        for (SiteIter siteIter = switchSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw2LastState[currSite] != sw2State) {
                ++sw2Count[currSite];
            }
            sw2LastState[currSite] = sw2State;
        }
        // SW3
        sw3State = ((ECBITSets * (ECBIT_3 + ECBIT_4 + ECBIT_5 + ECBIT_6))[0]).GetName();
            //std::cout << ActiveSites << std::endl;
            //std::cout << sw3State << std::endl;
            //std::cout << radiallDelay10ms << std::endl;
        for (SiteIter siteIter = switchSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw3LastState[currSite] != sw3State) {
                ++sw3Count[currSite];
            }
            sw3LastState[currSite] = sw3State;
        }
        
        RunTime.SetActiveSites(currentActiveSites);
    }
    else {
        // SW1
        sw1State = ((ECBITSets * ECBIT_1)[0]).GetName();
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw1LastState[currSite] != sw1State) {
                ++sw1Count[currSite];
            }
            sw1LastState[currSite] = sw1State;
        }
        // SW2
        sw2State = ((ECBITSets * ECBIT_2)[0]).GetName();
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw2LastState[currSite] != sw2State) {
                ++sw2Count[currSite];
            }
            sw2LastState[currSite] = sw2State;
        }
        // SW3
        sw3State = ((ECBITSets * (ECBIT_3 + ECBIT_4 + ECBIT_5 + ECBIT_6))[0]).GetName();
            std::cout << ActiveSites << std::endl;
            std::cout << sw3State << std::endl;
            std::cout << radiallDelay10ms << std::endl;
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (sw3LastState[currSite] != sw3State) {
                ++sw3Count[currSite];
            }
            sw3LastState[currSite] = sw3State;
        }
    }
      
    // Write to EEPROM if forced or relay write time interval lapsed
    if (forceRelayCounterWrite || (TIME.GetTimer() > relayWriteTimeInterval)) {
        for (SiteIter siteIter = thorPresentSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            // Skip secondary sites for each module
            if (DualSiteMode) {
                if ((currSite == SITE_2) || (currSite == SITE_4) || (currSite == SITE_6) || (currSite == SITE_8)) {
                    continue;
                }
            }

            // Switch context object which maps to ThorEnclosure EEBus (based on site) and upon going out of scope, restores it back to ThorRF DUT Loadboard area.
            //int enclosure_index = (currSite - SITE_1) & 0x3;
            int enclosure_index;
            if((currSite == SITE_1) || (currSite == SITE_2)) enclosure_index = 0;
            if((currSite == SITE_3) || (currSite == SITE_4)) enclosure_index = 1;
            if((currSite == SITE_5) || (currSite == SITE_6)) enclosure_index = 2;
            if((currSite == SITE_7) || (currSite == SITE_8)) enclosure_index = 3;
            HPRF_AppSupport::HPRF_HWAccessI2CBusContext I2CBusCxt(enclosure_index);
            TIME.Wait(10ms);
            
            // SW1
            UnsignedS1D sw1Write(4), sw1Read(4);
            sw1Write[3] = (sw1Count[currSite] & 0xFF000000) >> 24;
            sw1Write[2] = (sw1Count[currSite] & 0x00FF0000) >> 16;
            sw1Write[1] = (sw1Count[currSite] & 0x0000FF00) >> 8;
            sw1Write[0] = (sw1Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x80, sw1Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x80, 4, sw1Read, sw1Write);
            if (sw1Count[currSite] != ((sw1Read[3] << 24) + (sw1Read[2] << 16) + (sw1Read[1] << 8) + sw1Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, currSite, UTL_VOID);
            }
            
            // SW2
            UnsignedS1D sw2Write(4), sw2Read(4);
            sw2Write[3] = (sw2Count[currSite] & 0xFF000000) >> 24;
            sw2Write[2] = (sw2Count[currSite] & 0x00FF0000) >> 16;
            sw2Write[1] = (sw2Count[currSite] & 0x0000FF00) >> 8;
            sw2Write[0] = (sw2Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x84, sw2Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x84, 4, sw2Read, sw2Write);
            if (sw2Count[currSite] != ((sw2Read[3] << 24) + (sw2Read[2] << 16) + (sw2Read[1] << 8) + sw2Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW2 on EEPROM", UTL_VOID, currSite, UTL_VOID);
            }
            
            // SW3
            UnsignedS1D sw3Write(4), sw3Read(4);
            sw3Write[3] = (sw3Count[currSite] & 0xFF000000) >> 24;
            sw3Write[2] = (sw3Count[currSite] & 0x00FF0000) >> 16;
            sw3Write[1] = (sw3Count[currSite] & 0x0000FF00) >> 8;
            sw3Write[0] = (sw3Count[currSite] & 0x000000FF);
            SYS.WriteDUTBoardInfo(DUT_BOARD_AUX1, 0x88, sw3Write);
            TIME.Wait(10ms);
            SYS.ReadDUTBoardInfo(DUT_BOARD_AUX1, 0x88, 4, sw3Read, sw3Write);
            if (sw3Count[currSite] != ((sw3Read[3] << 24) + (sw3Read[2] << 16) + (sw3Read[1] << 8) + sw3Read[0])) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Error Updating Relay Count SW1 on EEPROM", UTL_VOID, currSite, UTL_VOID);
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
    BoolM status;
    BoolM newHPPACalFound(false);
    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
        SITE currSite = siteIter.GetValue();
        StringS fileName; // = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[currSite] + "_" + siteIter.GetText();
        if (DualSiteMode) {
            if(currSite == SITE_1) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_1] + "_SITE_1";
            if(currSite == SITE_2) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_2] + "_SITE_1";
            if(currSite == SITE_3) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_3] + "_SITE_2";
            if(currSite == SITE_4) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_4] + "_SITE_2";
            if(currSite == SITE_5) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_5] + "_SITE_3";
            if(currSite == SITE_6) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_6] + "_SITE_3";
            if(currSite == SITE_7) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_7] + "_SITE_4";
            if(currSite == SITE_8) fileName = calFilePath + thorTIBSerialNumber + "_" + thorSerialNumber[SITE_8] + "_SITE_4";
        }
        // Extract Binary file to ASCII
        status[currSite] = ExtractBinaryToASCII(fileName);
            
        if (!status[currSite]) {
            continue;
        }
        IO.ClearError();
        if (!IO.Exist(fileName + ".txt")) { 
            ERR.ReportError(ERR_GENERIC_CRITICAL, "File " + fileName + ".txt does not exist!", IO.GetErrorNumber(), currSite, UTL_VOID);
            continue;
        }
        IntS fileHandle = IO.Open(fileName + ".txt", "r");
        if (fileHandle == 0) {
            IntS errorNum = IO.GetErrorNumber();
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Unable to open file " + fileName +".txt;" + IO.GetErrorText(errorNum), errorNum, currSite, UTL_VOID);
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
                                            if ((newHPPACalFound[currSite] == false) && ((freqUnsigned != 900000000))) {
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
  
        std::cout << "Thor calfactors loaded for " << siteIter.GetText() << std::endl;
       
        
        TIME.Wait(100ms);
        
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
    unsigned searchResolution = 100000, lowerDistance = 0, upperDistance = 0;
    unsigned long lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
        return interpolatedLoss;
    }
    
    // Search for Lower Calfactor
    for (unsigned distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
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
    for (unsigned distance = searchResolution; distance < maxFreqInterpolation; distance += searchResolution) {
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
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
    }
    
    return interpolatedLoss;
}

OnePortErrorTerms ThorRF::GetCalfactor(OnePortCalfactorsList &calfactor, const unsigned long &rfFreqUnsigned) const
{
    OnePortErrorTerms lowerOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), upperOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms), \
        interpolatedOnePortErrorTerms(calfactor[rfFreqUnsigned].onePortErrorTerms);
    unsigned lowerDistance = 0, upperDistance = 0, lowerFreq, upperFreq;
    BoolS lowerCalfactorFound(false), upperCalfactorFound(false);
    
    // Search for On The Spot Calfactor
    if (calfactor[rfFreqUnsigned].exist == true) {
        return interpolatedOnePortErrorTerms;
    }
    
    // Search for Lower Calfactor
    for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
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
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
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
    for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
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
    for (unsigned distance = 1000000; distance < maxFreqInterpolation; distance += 1000000) {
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
        ERR.ReportError(ERR_GENERIC_WARNING, "Interpolation failed! No calfactor found within " + CONV.UnsignedToString(maxFreqInterpolation) + "Hz distance.", UTL_VOID, NO_SITES, UTL_VOID);
    }
    
    return interpolatedTwoPortsErrorTerms;
}

void ThorRF::Source(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const FloatS &pulseWidth)
{   
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    DetectActiveSites();
    
    // HPRF
    if (sourcePort.GetPortType() == HPRF) {
        if (rfSourceLevel < 10dBm) {
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Source_Src_LP_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP") {
                    RF.SelectSetup("Source_Src_LP");
                }
            }
            
            // Source CW
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel;
            } else {
                rf32Level = rfSourceLevel + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned);
            }
            if (rf32Level.AnyGreater(15dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 15dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
                        return;
                    }
                }
                return;
            }
            RF.SetSource(Src_LP, rf32Level, rfFreq);
        } else {
            // High Power
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP);
                return;
            }
            
            // Check Max Power
            if (rfSourceLevel.AnyGreater(maxHPRFLevel) && AcquireHighPowerLicense(rfSourceLevel) && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }

            // RF Setup           
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Source_Src_HP_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_HP") {
                    RF.SelectSetup("Source_Src_HP");
                }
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
            UnsignedS pulseWidthUnsigned = pulseWidth*1e6; // To cater for microseconds pulsewidth
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectWaveform("CWPulse_Src_HP_UpSites", Src_HP, RF_MODULATION_I_Q, RF_TONE_1);                
                if (lastPulseWidth != pulseWidthUnsigned) {
                    UnsignedS loopCount = (pulseWidth*10MHz)/ARRAY_SIZE;
                    FloatS sampleRate = (loopCount*ARRAY_SIZE)/pulseWidth;
                    RF.SetWaveformLoopCount("CWPulse_Src_HP_UpSites", loopCount, RF_MODULATION_I_Q, RF_TONE_1);
                    RF.SetWaveformSampleRate("CWPulse_Src_HP_UpSites", sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            else {
                RF.SelectWaveform("CWPulse_Src_HP", Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
                if (lastPulseWidth != pulseWidthUnsigned) {
                    UnsignedS loopCount = (pulseWidth*10MHz)/ARRAY_SIZE;
                    FloatS sampleRate = (loopCount*ARRAY_SIZE)/pulseWidth;
                    RF.SetWaveformLoopCount("CWPulse_Src_HP", loopCount, RF_MODULATION_I_Q, RF_TONE_1);
                    RF.SetWaveformSampleRate("CWPulse_Src_HP", sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                }
            }
            
            RF.Prepare();
            lastPulseWidth = pulseWidthUnsigned;
            
            // Sourcing
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel - 44dB;
            } else {
                rf32Level = GetCalfactorPA(HPRFPACalfactor[sourcePort.GetPortIndex()], rfSourceLevel);      
            }
            if (rf32Level.AnyGreater(5dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP);
                    }
                }
                return;
            }
            RF.SetSource(Src_HP, rf32Level, rfFreq);
            RF.StartAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            swgRunPort = Src_HP;
        }
    // RX
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    // TRX
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Meas_B_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B") {
                RF.SelectSetup("Source_Meas_B");
            }
        }

        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level = rfSourceLevel;
        } else {
            rf32Level = rfSourceLevel + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned);       
        }
        if (rf32Level.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
                }
            }
            return;
        }
        RF.SetSource(Meas_B, rf32Level, rfFreq);
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTones(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const FloatM &level2, const FloatS &freq2)
{
    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    DetectActiveSites();
    
    // HPRF
    if (sourcePort.GetPortType() == HPRF) {
        // Check requested level
        if (level1 > 10dBm || level2 > 10dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
            return;
        }

        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Src_LP_Two_Tones_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones") {
                RF.SelectSetup("Source_Src_LP_Two_Tones");
            }
        }
        
        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP);
                    return;
                }
            }
            return;
        }
        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2);
    // RX
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    // TRX
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Meas_B_Two_Tones_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones") {
                RF.SelectSetup("Source_Meas_B_Two_Tones");
            }
        }

        // Source CW
        if (SYS.TesterSimulated()) {
            rf32Level1 = level1;
            rf32Level2 = level2;
        } else {
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);      
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B);
                }
            }
            return;
        }
        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2);
    } else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceMod(ThorRFPort &sourcePort, const FloatM &rfSourceLevel, const FloatS &rfFreq, const StringS &waveName, \
    const FloatM1D &iData, const FloatM1D &qData, const FloatS &sampleRate, const UnsignedS &loop, const StringS &syncRef)
{
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    StringS waveNamePort;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePort.GetPortType() == HPRF) {
        if (rfSourceLevel < 10dBm) {
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Source_Src_LP_Mod_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Mod") {
                    RF.SelectSetup("Source_Src_LP_Mod");
                }
            }
            
            // Waveform
            waveNamePort = waveName + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
            StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
            if (definedWaveforms.AllNotEqual(waveNamePort) || forceSetupLP1357J1 || forceSetupLP2468J2) {
                if ((ActiveSites & firstFourSites).GetNumSites() > 0) {
                    if (forceSetupLP1357J1) {
                        RF.DefineWaveform(waveNamePort, Src_LP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                        RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
                        //std::cout << std::endl << "Initialize LP waveforms for odd sites" << std::endl;
                    }    
                    if(ActiveSites == firstFourSites)
                        forceSetupLP1357J1 = false;
                }
                if ((ActiveSites & secondFourSites).GetNumSites() > 0) {
                    if (forceSetupLP2468J2) {
                        RF.DefineWaveform(waveNamePort, Src_LP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                        RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
                        //std::cout << std::endl << "Initialize LP waveforms for even sites" << std::endl;
                    }
                    if(ActiveSites == secondFourSites)
                        forceSetupLP2468J2 = false;
                }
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
                rf32Level = rfSourceLevel + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned);         
            }
            if (rf32Level.AnyGreater(15dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 15dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
                        return;
                    }
                }
                return;
            }
            RF.SetSource(Src_LP, rf32Level, rfFreq);
            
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
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfFreq, NO_SITES, Src_HP);
                return;
            }
            
            // Check Max Power
            if (rfSourceLevel.AnyGreater(maxHPRFLevel) && AcquireHighPowerLicense(rfSourceLevel) && rfSourceLevel.AnyGreater(maxHPRFLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to source beyond " + maxHPRFLevel + "dBm!!", rfSourceLevel, NO_SITES, Src_HP);
                return;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(sourcePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Source_Src_HP_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_HP") {
                    RF.SelectSetup("Source_Src_HP");
                }
            }
            
            // Waveform
            waveNamePort = waveName + "Src_HP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
            StringS1D definedWaveforms = RF.GetWaveforms(Src_HP);
            if (definedWaveforms.AllNotEqual(waveNamePort) || forceSetupHP1357J1 || forceSetupHP2468J2) {
                if ((ActiveSites & firstFourSites).GetNumSites() > 0) {
                    if (forceSetupHP1357J1) {
                        RF.DefineWaveform(waveNamePort, Src_HP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                        RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
                        //std::cout << std::endl << "Initialize HP waveforms for odd sites" << std::endl;
                    }
                    if(ActiveSites == firstFourSites)
                        forceSetupHP1357J1 = false;
                }
                if ((ActiveSites & secondFourSites).GetNumSites() > 0) {
                    if (forceSetupHP2468J2) {
                        RF.DefineWaveform(waveNamePort, Src_HP, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
                        RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
                        RF.SetWaveformLoopCount(waveNamePort, loop, RF_MODULATION_I_Q, RF_TONE_1);
                        //std::cout << std::endl << "Initialize HP waveforms for even sites" << std::endl;
                    }
                    if(ActiveSites == secondFourSites)
                        forceSetupHP2468J2 = false;
                }
            } 
            RF.SelectWaveform(waveNamePort, Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // AWG Connection
            RF.ConnectAWG(Src_HP, RF_MODULATION_I_Q, RF_TONE_1);
            
            // Modulation State
            RF.EnableModulation(Src_HP);
            
            // Source Signal
            if (SYS.TesterSimulated()) {
                rf32Level = rfSourceLevel - 44dB;
            } else {
                rf32Level = GetCalfactorPA(HPRFPACalfactor[sourcePort.GetPortIndex()], rfSourceLevel);         
            }
            if (rf32Level.AnyGreater(5dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 5dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP);
                    }
                }
                return;
            }
            RF.SetSource(Src_HP, rf32Level, rfFreq);
            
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
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfSourceLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfSourceLevel, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Meas_B_Mod_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Mod") {
                RF.SelectSetup("Source_Meas_B_Mod");
            }
        }
        
        // Waveform
        waveNamePort = waveName + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Meas_B, sampleRate, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData, qData, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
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
            rf32Level = rfSourceLevel + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
                }
            }
            return;
        }
        RF.SetSource(Meas_B, rf32Level, rfFreq);
        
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
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTonesCWMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
    const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &syncRef)
{
    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    StringS waveNamePort;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePort.GetPortType() == HPRF) {
        // Check requested level
        if (level1 > 10dBm || level2 > 10dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
            return;
        }
        
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Src_LP_Two_Tones_CW_Mod_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_CW_Mod") {
                RF.SelectSetup("Source_Src_LP_Two_Tones_CW_Mod");
            }
        }
        
        // Waveform
        waveNamePort = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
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
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);     
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP);
                    return;
                }
            }
            return;
        }
        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2);        
 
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
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Meas_B_Two_Tones_CW_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_CW_Mod") {
                RF.SelectSetup("Source_Meas_B_Two_Tones_CW_Mod");
            }
        }
        
        // Waveform
        waveNamePort = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort)) {
            RF.DefineWaveform(waveNamePort, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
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
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B);
                }
            }
            return;
        }
        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2);
        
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
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

void ThorRF::SourceTwoTonesMod(ThorRFPort &sourcePort, const FloatM &level1, const FloatS &freq1, const StringS &waveName1, \
    const FloatM1D &iData1, const FloatM1D &qData1, const FloatS& sampleRate1, const UnsignedS &loop1, const FloatM &level2, const FloatS &freq2, const StringS &waveName2, \
    const FloatM1D &iData2, const FloatM1D &qData2, const FloatS& sampleRate2, const UnsignedS &loop2, const StringS &syncRef)
{
    FloatM rf32Level1, rf32Level2;
    unsigned long rfFreqUnsigned1 = freq1;
    unsigned long rfFreqUnsigned2 = freq2;
    StringS waveNamePort1, waveNamePort2;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Thor Port Type
    if (sourcePort.GetPortType() == HPRF) {
        // Check requested level
        if (level1 > 10dBm || level2 > 10dBm) {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Requested power level is out of range!!", UTL_VOID, NO_SITES, UTL_VOID);
            return;
        }
        
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((sourcePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (sourcePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (sourcePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (sourcePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Src_LP_Two_Tones_Mod_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Src_LP_Two_Tones_Mod") {
                RF.SelectSetup("Source_Src_LP_Two_Tones_Mod");
            }
        }
        
        // Waveform
        // Waveform 1
        waveNamePort1 = waveName1 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort1)) {
            RF.DefineWaveform(waveNamePort1, Src_LP, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort1, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }
        RF.SelectWaveform(waveNamePort1, Src_LP, RF_MODULATION_I_Q, RF_TONE_1);
        // Waveform 2
        waveNamePort2 = waveName2 + "Src_LP" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        definedWaveforms = RF.GetWaveforms(Src_LP);
        if (definedWaveforms.AllNotEqual(waveNamePort2)) {
            RF.DefineWaveform(waveNamePort2, Src_LP, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
            RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformFilterFrequency(waveNamePort2, 100MHz, RF_MODULATION_I_Q, RF_TONE_2);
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
            rf32Level1 = level1 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(HPRFCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2);
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level1[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Src_LP);
                    return;
                }
            }
            return;
        }
        RF.SetSource(Src_LP, rf32Level1, freq1, rf32Level2, freq2);        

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
    } else if (sourcePort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "Unable to source from RX ports", UTL_VOID, NO_SITES, Meas_A);
        return;
    } else if (sourcePort.GetPortType() == TRX) {
        // Check Max Power
        if (level1.AnyGreater(10dBm)|| level2.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", UTL_VOID, NO_SITES, Meas_B);
            return;
        }
    
        // Set Path
        if ((sourcePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (sourcePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (sourcePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (sourcePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || 
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(sourcePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Source_Meas_B_Two_Tones_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_SRC) != "Source_Meas_B_Two_Tones_Mod") {
                RF.SelectSetup("Source_Meas_B_Two_Tones_Mod");
            }
        }
        
        // Waveform
        // Waveform 1
        waveNamePort1 = waveName1 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        StringS1D definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort1)) {
            RF.DefineWaveform(waveNamePort1, Meas_B, sampleRate1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.LoadWaveform(waveNamePort1, iData1, qData1, false, RF_TONE_1);
            RF.SetWaveformSampleRate(waveNamePort1, sampleRate1, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformFilterFrequency(waveNamePort1, 100MHz, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SetWaveformLoopCount(waveNamePort1, loop1, RF_MODULATION_I_Q, RF_TONE_1);
        }    
        RF.SelectWaveform(waveNamePort1, Meas_B, RF_MODULATION_I_Q, RF_TONE_1);
        // Waveform 2
        waveNamePort2 = waveName2 + "Meas_B" + CONV.UnsignedToString(sourcePort.GetPortIndex());
        definedWaveforms = RF.GetWaveforms(Meas_B);
        if (definedWaveforms.AllNotEqual(waveNamePort2)) {
            RF.DefineWaveform(waveNamePort2, Meas_B, sampleRate2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.LoadWaveform(waveNamePort2, iData2, qData2, false, RF_TONE_2);
            RF.SetWaveformSampleRate(waveNamePort2, sampleRate2, RF_MODULATION_I_Q, RF_TONE_2);
            RF.SetWaveformFilterFrequency(waveNamePort2, 100MHz, RF_MODULATION_I_Q, RF_TONE_2);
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
            rf32Level1 = level1 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned1);
            rf32Level2 = level2 + GetCalfactor(TRXCalfactor[sourcePort.GetPortIndex()], rfFreqUnsigned2); 
        }
        if (rf32Level1.AnyGreater(15dBm) || rf32Level2.AnyGreater(15dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level1[currSite] > 15dBm || rf32Level2[currSite] > 15dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", UTL_VOID, currSite, Meas_B);
                }
            }
            return;
        }
        RF.SetSource(Meas_B, rf32Level1, freq1, rf32Level2, freq2);
        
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
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid ThorRF Port!", UTL_VOID, NO_SITES, UTL_VOID);
        return;
    }
}

FloatM ThorRF::Measure(ThorRFPort &measurePort, const MEASUREMENTTYPE &measType, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const FloatS &resBW, const UnsignedS &average, RFDataModeS dataMode, FloatM1D &timeDomain)
{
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
    }

    // HPRF
    if (measurePort.GetPortType() == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
                return measPower;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
        
            // RF Setup
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Measure_Src_LP_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Src_LP") {
                    RF.SelectSetup("Measure_Src_LP");
                }
            }
        
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0dB;
            } else {
                rfCalFactor = GetCalfactor(HPRFCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
            }
        
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP);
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
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return measPower;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Src_HP);
                return measPower;
            }
            
            // Check Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFPINCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH2Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH3Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
                    }
                    rfFreqMeasure = 3.0 * rfFreq;
                    break;
            }
            
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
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
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Measure_Meas_A_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                    RF.SelectSetup("Measure_Meas_A");
                }
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP);
                    }
                }
                return measPower;
            }
            
            // Measurement Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A)[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_A);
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
    } else if (measurePort.GetPortType() == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A);
            return measPower;
        }
    
        // Set Path
        if (((measurePort.GetPortIndex() == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) || \
            ((measurePort.GetPortIndex() == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) || \
            ((measurePort.GetPortIndex() == 2) && (RXPath != ECBIT_19 + ECBIT_20)) || \
            ((measurePort.GetPortIndex() == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) || \
            ((measurePort.GetPortIndex() == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) || \
            ((measurePort.GetPortIndex() == 5) && (RXPath != ECBIT_19 + ECBIT_13)) || \
            ((measurePort.GetPortIndex() == 6) && (RXPath != ECBIT_19)) || \
            ((measurePort.GetPortIndex() == 7) && (RXPath != ECBIT_19 + ECBIT_14)) || \
            ((measurePort.GetPortIndex() == 8) && (RXPath != ECBIT_15 + ECBIT_16)) || \
            ((measurePort.GetPortIndex() == 9) && (RXPath != ECBIT_15)) || \
            ((measurePort.GetPortIndex() == 10) && (RXPath.GetNumPins() > 0)) || \
            ((measurePort.GetPortIndex() == 11) && (RXPath != ECBIT_16)) || \
            ((measurePort.GetPortIndex() == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) || \
            ((measurePort.GetPortIndex() == 13) && (RXPath != ECBIT_20 + ECBIT_17)) || \
            ((measurePort.GetPortIndex() == 14) && (RXPath != ECBIT_20)) || \
            ((measurePort.GetPortIndex() == 15) && (RXPath != ECBIT_20 + ECBIT_18)) || \
            (measurementType != measType) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Measure_Meas_A_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                RF.SelectSetup("Measure_Meas_A");
            }
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30dB;
        } else {
            rfCalFactor = GetCalfactor(RXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_A);
                }
            }
            return measPower;
        }
        
        // Measurement Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A)[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_A);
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
    } else if (measurePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return measPower;
        }
    
        // Set Path
        if ((measurePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (measurePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (measurePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (measurePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Measure_Meas_B_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_B") {
                RF.SelectSetup("Measure_Meas_B");
            }
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0dB;
        } else {
            rfCalFactor = GetCalfactor(TRXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);    
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
                }
            }
            return measPower;
        }
        
        // Measure Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B);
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
    }

    // HPRF
    if (measurePort.GetPortType() == HPRF) {
        // Low Power
        if (measType == SCALAR) {
            measurementType = SCALAR;

            // Check Max Power
            if (rfMeasureLevel.AnyGreater(20dBm)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
                return timeDomain;
            }
            
            // Low Power Path
            if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
                HighPowerPath.Clear();
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
                lastThorActiveSites != thorActiveSites) {
                radiallDelay10ms = true;
            }
            if (radiallDelay10ms) {
                SetThorPortPath(measurePort);
                UpdateThorPath();
                radiallDelay10ms = false;
            }
            
            // RF Setup
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Measure_Src_LP_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Src_LP") {
                    RF.SelectSetup("Measure_Src_LP");
                }
            }
            
            // Obtain calfactor
            if (SYS.TesterSimulated()) {
                rfCalFactor = 0dB;
            } else {
                rfCalFactor = GetCalfactor(HPRFCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);      
            }
            
            // RF32 Level
            rf32Level = rfMeasureLevel - rfCalFactor;
            if (rf32Level.AnyGreater(20dBm)) {
                for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                    SITE currSite = siteIter.GetValue();
                    if (rf32Level[currSite] > 20dBm) {
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
                    }
                }
                return timeDomain;
            }
            
            // Set Measure
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntS loOffsetUnsigned = LOOffset;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
            IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Src_LP);
            RF.SetMeasureUser(Src_LP, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);

            // Digitizer Setup
            UnsignedS sampleRateUnsigned = sampleRate;
            UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Src_LP);
            UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Src_LP);
            UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Src_LP);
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
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", UTL_VOID, NO_SITES, Src_LP);
                    return timeDomain;
                }
            }       
        // High Power
        } else {
            // Check Frequency
            if (rfFreqUnsigned != 900000000) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested frequency is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return timeDomain;
            }
            
            // Check Max Power
            if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
                ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_HP);
                return timeDomain;
            }
        
            // High Power Path
            if (HighPowerPath != ECBIT_2 || lastThorActiveSites != thorActiveSites) {
                HighPowerPath = ECBIT_2;
                radiallDelay10ms = true;
            }
            if ((measurePort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (measurePort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
                (measurePort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (measurePort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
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
            if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
                RF.SelectSetup("Measure_Meas_A_UpSites");
            }
            else {
                if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                    RF.SelectSetup("Measure_Meas_A");
                }
            }
            
            // Measurement Type
            switch (measType) {
                case PIN:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 45dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFPINCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
                    }
                    rfFreqMeasure = rfFreq;
                    break;
                case H2:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH2Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned); 
                    }
                    rfFreqMeasure = 2.0 * rfFreq;
                    break;
                case H3:
                    // Obtain calfactor
                    if (SYS.TesterSimulated()) {
                        rfCalFactor = 12dB;
                    } else {
                        rfCalFactor = GetCalfactor(HPRFH3Calfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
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
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_HP);
                    }
                }
                return timeDomain;
            }
            
            // Measure Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            IntS loOffsetUnsigned = LOOffset;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A)[ActiveSites.GetLargestSite()];
            IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_A);
            RF.SetMeasureUser(Meas_A, RF_SCALAR, rf32Level, rfFreqMeasure, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
            
            // Setup Digitizer
            UnsignedS sampleRateUnsigned = sampleRate;
            UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_A);
            UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_A);
            UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_A);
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
                        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A);
                        return timeDomain;
                    }
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", UTL_VOID, NO_SITES, Meas_A);
                    return timeDomain;
                }
            }  
        }
    // RX
    } else if (measurePort.GetPortType() == RX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(maxMsrLevel)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Unable to measure beyond " + maxMsrLevel + "dBm!!", rfMeasureLevel, NO_SITES, Meas_A);
            return timeDomain;
        }
    
        // Set Path
        if (((measurePort.GetPortIndex() == 0) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11 + ECBIT_12)) || \
            ((measurePort.GetPortIndex() == 1) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_11)) || \
            ((measurePort.GetPortIndex() == 2) && (RXPath != ECBIT_19 + ECBIT_20)) || \
            ((measurePort.GetPortIndex() == 3) && (RXPath != ECBIT_19 + ECBIT_20 + ECBIT_12)) || \
            ((measurePort.GetPortIndex() == 4) && (RXPath != ECBIT_19 + ECBIT_13 + ECBIT_14)) || \
            ((measurePort.GetPortIndex() == 5) && (RXPath != ECBIT_19 + ECBIT_13)) || \
            ((measurePort.GetPortIndex() == 6) && (RXPath != ECBIT_19)) || \
            ((measurePort.GetPortIndex() == 7) && (RXPath != ECBIT_19 + ECBIT_14)) || \
            ((measurePort.GetPortIndex() == 8) && (RXPath != ECBIT_15 + ECBIT_16)) || \
            ((measurePort.GetPortIndex() == 9) && (RXPath != ECBIT_15)) || \
            ((measurePort.GetPortIndex() == 10) && (RXPath.GetNumPins() > 0)) || \
            ((measurePort.GetPortIndex() == 11) && (RXPath != ECBIT_16)) || \
            ((measurePort.GetPortIndex() == 12) && (RXPath != ECBIT_20 + ECBIT_17 + ECBIT_18)) || \
            ((measurePort.GetPortIndex() == 13) && (RXPath != ECBIT_20 + ECBIT_17)) || \
            ((measurePort.GetPortIndex() == 14) && (RXPath != ECBIT_20)) || \
            ((measurePort.GetPortIndex() == 15) && (RXPath != ECBIT_20 + ECBIT_18)) || \
            (measurementType != measType) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        measurementType = measType;
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Measure_Meas_A_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_A") {
                RF.SelectSetup("Measure_Meas_A");
            }
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 30dB;
        } else {
            rfCalFactor = GetCalfactor(RXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_A);
                }
            }
            return timeDomain;
        }
        
        // Measure Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        IntS loOffsetUnsigned = LOOffset;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_A);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_A)[ActiveSites.GetLargestSite()];
        IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_A);
        RF.SetMeasureUser(Meas_A, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
        
        // Setup Digitizer
        UnsignedS sampleRateUnsigned = sampleRate;
        UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_A);
        UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_A);
        UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_A);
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
    } else if (measurePort.GetPortType() == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(20dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return timeDomain;
        }
    
        // Set Path
        if ((measurePort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (measurePort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (measurePort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (measurePort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(measurePort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("Measure_Meas_B_UpSites");
        }
        else {
            if (RF.GetCurrentSetup(RF_SETUP_MSR) != "Measure_Meas_B") {
                RF.SelectSetup("Measure_Meas_B");
            }
        }
        
        // Obtain calfactor
        if (SYS.TesterSimulated()) {
            rfCalFactor = 0dB;
        } else {
            rfCalFactor = GetCalfactor(TRXCalfactor[measurePort.GetPortIndex()], rfFreqUnsigned);
        }
        
        // RF32 Level
        rf32Level = rfMeasureLevel - rfCalFactor;
        if (rf32Level.AnyGreater(20dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 20dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
                }
            }
            return timeDomain;
        }

        // Setup Measure
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        IntS loOffsetUnsigned = LOOffset;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
        IntM rfMeasureLOOffsetUnsigned = RF.GetMeasureLOOffset(Meas_B);
        RF.SetMeasureUser(Meas_B, RF_SCALAR, rf32Level, rfFreq, LOOffset, RF_FILTER_LOW_PASS, 200MHz);
        
        // Setup Digitizer
        UnsignedS sampleRateUnsigned = sampleRate;
        UnsignedM rfMeasureSampleRateUnsigned = RF.GetMeasureSampleRate(Meas_B);
        UnsignedM rfMeasureSamplesUnsigned = RF.GetMeasureSamples(Meas_B);
        UnsignedM rfMeasureAverage = RF.GetMeasureAverages(Meas_B);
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

    if (measDataMode != RF_DATA_RAW && measDataMode != RF_DATA_CALIBRATED) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Data Mode!", measDataMode, NO_SITES, UTL_VOID);
        return timeDomain;
    }

    // HPRF
    if (measThorPort.GetPortType() == HPRF) {
        if (measurementType == SCALAR) {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Src_LP, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Src_LP, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
                return timeDomain;
            }
        } else {
            if (measDataMode == RF_DATA_RAW) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
            } else if (measDataMode == RF_DATA_CALIBRATED) {
                RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
                if (measurementType == PIN) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFPINCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
                } else if (measurementType == H2) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFH2Calfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
                } else if (measurementType == H3) {
                    timeDomain *= CONV.dBToMagRatio(GetCalfactor(HPRFH3Calfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
                } else {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Invalid Measurement Type!", UTL_VOID, NO_SITES, Meas_A);
                    return timeDomain;
                }
            } else {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
                return timeDomain;
            }
        }
    } else if (measThorPort.GetPortType() == RX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_A, RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_A, RF_DATA_CALIBRATED, timeDomain, timeDomain);
            timeDomain *= CONV.dBToMagRatio(GetCalfactor(RXCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
            return timeDomain;
        }
    } else if (measThorPort.GetPortType() == TRX) {
        if (measDataMode == RF_DATA_RAW) {
            RF.ReadTimeDomain(Meas_B, RF_DATA_RAW, timeDomain, timeDomain);
        } else if (measDataMode == RF_DATA_CALIBRATED) {
            RF.ReadTimeDomain(Meas_B, RF_DATA_CALIBRATED, timeDomain, timeDomain);
            timeDomain *= CONV.dBToMagRatio(GetCalfactor(TRXCalfactor[measThorPort.GetPortIndex()], rfFreqUnsigned));
        } else {
            ERR.ReportError(ERR_GENERIC_CRITICAL, "Incorrect Data Mode!", measDataMode, NO_SITES, Src_LP);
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
    FloatM1D s11Raw(2), s11Calibrated(2);
    FloatM rf32Level;
    unsigned long rfFreqUnsigned = rfFreq;
    OnePortErrorTerms onePortErrorTerms;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();

    // RX Port
    if (thorPort.GetPortType() == RX) {
        ERR.ReportError(ERR_INVALID_PIN, "RX Port does not support vector measurement", UTL_VOID, NO_SITES, Meas_A);
        return s11Raw;
    // HPRF Port
    } else if (thorPort.GetPortType() == HPRF) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Src_LP);
            return s11Raw;
        }
    
        // Low Power Path
        if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
            HighPowerPath.Clear();
            radiallDelay10ms = true;
        }
        if ((thorPort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (thorPort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
        if (radiallDelay10ms) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("OnePort_Src_LP_UpSites");
        }
        else {
            if (RF.GetCurrentSetup() != "OnePort_Src_LP") {
                RF.SelectSetup("OnePort_Src_LP");
            }
        }

        // RF32 Level
        if (SYS.TesterSimulated()) {
            rf32Level = rfMeasureLevel;
        } else {
            rf32Level = rfMeasureLevel + GetCalfactor(HPRFCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(10dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 10dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Src_LP);
                }
            }
            return s11Raw;
        }
        
        // Setup Measure
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP);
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
            onePortErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
        }
        
        // Deembedding
        s11Calibrated = SOLTMATH.DeembedOnePortMeasurement(s11Raw, onePortErrorTerms);
    // TRX Port
    } else if (thorPort.GetPortType() == TRX) {
        // Check Max Power
        if (rfMeasureLevel.AnyGreater(10dBm)) {
            ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, Meas_B);
            return s11Raw;
        }
    
        // Set Path
        if ((thorPort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (thorPort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (thorPort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (thorPort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(thorPort);
            UpdateThorPath();
        }
        
        // RF Setup
        if (DualSiteMode && ((ActiveSites & secondFourSites).GetNumSites() > 0)) {
            RF.SelectSetup("OnePort_Meas_B_UpSites");
        }
        else {
            if (RF.GetCurrentSetup() != "OnePort_Meas_B") {
                RF.SelectSetup("OnePort_Meas_B");
            }
        }

        // RF32 Level
        if (SYS.TesterSimulated()) {
            rf32Level = rfMeasureLevel;
        } else {
            rf32Level = rfMeasureLevel + GetCalfactor(TRXCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
        }
        if (rf32Level.AnyGreater(10dBm)) {
            for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
                SITE currSite = siteIter.GetValue();
                if (rf32Level[currSite] > 10dBm) {
                    ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, Meas_B);
                }
            }
            return s11Raw;
        }
        
        // Measure Setup
        IntM rf32LevelUnsigned = rf32Level;
        unsigned long rfFreqUnsigned = rfFreq;
        UnsignedS resBWUnsigned = resBW;
        IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
        unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
        UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B);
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
            onePortErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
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

FloatM1D ThorRF::Measure2PortsVector(ThorRFPort &thorPort1, ThorRFPort &thorPort2, const FloatM &rfMeasureLevel, const FloatS &rfFreq, const RFVectorResultTypeS &resultType, \
    const FloatS &resBW, const UnsignedS &average)
{
    FloatM1D sParamRaw(8), sParamCalibrated(8);
    unsigned long rfFreqUnsigned = rfFreq;
    FloatM scalarCalfactor, rf32Level;
    OnePortErrorTerms port1ErrorTerms, port2ErrorTerms;
    TwoPortsErrorTerms twoPortsErrorTerms;

    // Ensure Thor Active Sites is equal to BinTool Active Sites
    DetectActiveSites();
    
    // Check Port Pairs 
    if (thorPort1.GetPortType() == RX || thorPort2.GetPortType() == RX) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "RX Port cannot be used for vector measurement!!", UTL_VOID, NO_SITES, Meas_A);
        return sParamRaw;
    }
    if (thorPort1.GetPortType() == thorPort2.GetPortType()) {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "Two Ports vector measurement must be across HPRF and TRX ports!!!", UTL_VOID, NO_SITES, UTL_VOID);
        return sParamRaw;
    }
    
    // Check Max Power
    if (rfMeasureLevel.AnyGreater(10dBm)) {
        ERR.ReportError(ERR_PARAMETER_OUT_OF_RANGE, "Requested power level is out of range!!", rfMeasureLevel, NO_SITES, UTL_VOID);
        return sParamRaw;
    }
    
    // Set Path
    if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
        HighPowerPath.Clear();
        radiallDelay10ms = true;
    }
    if (thorPort1.GetPortType() == HPRF) {
        if ((thorPort1.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort1.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (thorPort1.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort1.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
    } else if (thorPort2.GetPortType() == HPRF) {
        if ((thorPort2.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort2.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (thorPort2.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort2.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
            radiallDelay10ms = true;
        }
    }
    if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
        if (radiallDelay10ms || (thorPort2.GetPortIndex() == 0 && TRXPath != ECBIT_24) || \
            (thorPort2.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || (thorPort2.GetPortIndex() == 2 && TRXPath != ECBIT_23) || \
            (thorPort2.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) { 
            SetThorPortPath(thorPort1);
            SetThorPortPath(thorPort2);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
    } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
        if (radiallDelay10ms || (thorPort1.GetPortIndex() == 0 && TRXPath != ECBIT_24) || \
            (thorPort1.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || (thorPort1.GetPortIndex() == 2 && TRXPath != ECBIT_23) || \
            (thorPort1.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || lastThorActiveSites != thorActiveSites) {
            SetThorPortPath(thorPort1);
            SetThorPortPath(thorPort2);
            UpdateThorPath();
            radiallDelay10ms = false;
        }
    }
    
    // RF32 Level
    if (SYS.TesterSimulated()) {
        scalarCalfactor = 0.0dB;
    } else {
        if (thorPort1.GetPortType() == HPRF) {
            scalarCalfactor = GetCalfactor(HPRFCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
        } else if (thorPort1.GetPortType() == TRX) {
            scalarCalfactor = GetCalfactor(TRXCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
        }
    }
    rf32Level = rfMeasureLevel + scalarCalfactor;
    if (rf32Level.AnyGreater(10dBm)) {
        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter) {
            SITE currSite = siteIter.GetValue();
            if (rf32Level[currSite] > 10dBm) {
                ERR.ReportError(ERR_GENERIC_CRITICAL, "Calculated Thor input level is too high! Redo Thor Calibration!", rf32Level[currSite], currSite, UTL_VOID);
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
        if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
            RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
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
        if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
            RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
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
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site2") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site2");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site2") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site2");
                }
            }
         } else if ((activeSites & (SITE_1 + SITE_4)).GetNumSites() == 2) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1_Site4");
                }
            } else if (thorPort1.GetPortIndex() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1_Site4");
                }
            }
        } else if ((activeSites & (SITE_2 + SITE_3)).GetNumSites() == 2) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2_Site3") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2_Site3");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2_Site3") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2_Site3");
                }
            }
        } else if ((activeSites & (SITE_3 + SITE_4)).GetNumSites() == 2) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3_Site4");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3_Site4");
                }
            }
        } else if ((activeSites & SITE_1).GetNumSites() == 1) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site1") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site1");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site1") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site1");
                }
            }
        } else if ((activeSites & SITE_2).GetNumSites() == 1) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site2") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site2");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site2") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site2");
                }
            }
        } else if ((activeSites & SITE_3).GetNumSites() == 1) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site3") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site3");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site3") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site3");
                }
            }
        } else if ((activeSites & SITE_4).GetNumSites() == 1) {
            if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
                if (RF.GetCurrentSetup() != "TwoPorts_Src_LP_Meas_B_Site4") {
                    RF.SelectSetup("TwoPorts_Src_LP_Meas_B_Site4");
                }
            } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
                if (RF.GetCurrentSetup() != "TwoPorts_Meas_B_Src_LP_Site4") {
                    RF.SelectSetup("TwoPorts_Meas_B_Src_LP_Site4");
                }
            }
        }
        
        // Measure S-Parameters
        if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
            // Measure Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            UnsignedS resBWUnsigned = resBW;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Src_LP);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Src_LP)[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Src_LP);
            RF.SetMeasure2PortVector(Src_LP, Meas_B, rf32Level, rfFreq, resBW, average);
            RF.Prepare();
            
            // Start Measure
            RF.StartMeasure(Src_LP + Meas_B);
            RF.Wait(Src_LP + Meas_B);
            RF.Read2PortVector(Src_LP, Meas_B, RF_VECTOR_CARTESIAN, sParamRaw, sParamRaw);
        } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
            // Measure Setup
            IntM rf32LevelUnsigned = rf32Level;
            unsigned long rfFreqUnsigned = rfFreq;
            UnsignedS resBWUnsigned = resBW;
            IntM rfMeasureLevelUnsigned = RF.GetMeasureLevel(Meas_B);
            unsigned long rfMeasureFreqUnsigned = RF.GetMeasureFrequency(Meas_B)[ActiveSites.GetLargestSite()];
            UnsignedM rfMeasureResBWUnsigned = RF.GetMeasureResolutionBandwidth(Meas_B);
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
        if (thorPort1.GetPortType() == HPRF && thorPort2.GetPortType() == TRX) {
            port1ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
            port2ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort2.GetPortIndex()], rfFreqUnsigned);
            twoPortsErrorTerms = GetCalfactor(HPRF_TRX_TwoPortsCalfactor[thorPort1.GetPortIndex()][thorPort2.GetPortIndex()], rfFreqUnsigned);
        } else if (thorPort1.GetPortType() == TRX && thorPort2.GetPortType() == HPRF) {
            port1ErrorTerms = GetCalfactor(TRXOnePortCalfactor[thorPort1.GetPortIndex()], rfFreqUnsigned);
            port2ErrorTerms = GetCalfactor(HPRFOnePortCalfactor[thorPort2.GetPortIndex()], rfFreqUnsigned);
            twoPortsErrorTerms = GetCalfactor(TRX_HPRF_TwoPortsCalfactor[thorPort1.GetPortIndex()][thorPort2.GetPortIndex()], rfFreqUnsigned);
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
    // Enable Write to all sites with Thor present
    EnableSites(thorPresentSites);
    
    // Turn off all ECBITs including turning off supply to PA
    ClearAllEcbits();
    std::cout << "Shutting Down Thor modules on sites: " << thorPresentSites << std::endl;
    TIME.Wait(10ms);
    
    // Read latest switch count before shutdown
    ReadSwitchCounters();
}

void ThorRF::SetUserThorPortPath(ThorRFPort &thorPort)
{
    // Ensure Thor Active Sites is equal to RunTime Active Sites
    DetectActiveSites();

    // ONLY USE Low Power Path
    if (HighPowerPath != UTL_VOID || lastThorActiveSites != thorActiveSites) {
        HighPowerPath.Clear();
        radiallDelay10ms = true;
    }

    if (thorPort.GetPortType() == HPRF) {
        if ((thorPort.GetPortIndex() == 0 && HPRFPath != ECBIT_6) || (thorPort.GetPortIndex() == 1 && HPRFPath != ECBIT_5) || \
            (thorPort.GetPortIndex() == 2 && HPRFPath != ECBIT_4) || (thorPort.GetPortIndex() == 3 && HPRFPath != ECBIT_3) || \
            lastThorActiveSites != thorActiveSites) {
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
        if ((thorPort.GetPortIndex() == 0 && TRXPath != ECBIT_24) || (thorPort.GetPortIndex() == 1 && TRXPath.GetNumPins() > 0) || \
            (thorPort.GetPortIndex() == 2 && TRXPath != ECBIT_23) || (thorPort.GetPortIndex() == 3 && TRXPath != (ECBIT_23 + ECBIT_24)) || \
            lastThorActiveSites != thorActiveSites) {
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
    unsigned long rfFreqUnsigned = rfFreq;

    if (thorPort.GetPortType() == HPRF) {
        return GetCalfactor(HPRFCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);
    }
    else if (thorPort.GetPortType() == TRX) {
        return GetCalfactor(TRXCalfactor[thorPort.GetPortIndex()], rfFreqUnsigned);       
    }
    else {
        ERR.ReportError(ERR_GENERIC_CRITICAL, "RX Thor ports are not supported.", UTL_VOID, NO_SITES, UTL_VOID);
    }

    return 0.0;
}

ThorDriverConfigS ThorRF::GetThorDriverConfig()
{

    return PINGPONG;
    
}

ThorRF THORRF;
ThorRFPort HPRF1(HPRF, 0), HPRF2(HPRF, 1), HPRF3(HPRF, 2), HPRF4(HPRF, 3), RX1(RX, 0), RX2(RX, 1), RX3(RX, 2), RX4(RX, 3), RX5(RX, 4), RX6(RX, 5), RX7(RX, 6), RX8(RX, 7), \
    RX9(RX, 8), RX10(RX, 9), RX11(RX, 10), RX12(RX, 11), RX13(RX, 12), RX14(RX, 13), RX15(RX, 14), RX16(RX, 15), TRX1(TRX, 0), TRX2(TRX, 1), TRX3(TRX, 2), TRX4(TRX, 3);