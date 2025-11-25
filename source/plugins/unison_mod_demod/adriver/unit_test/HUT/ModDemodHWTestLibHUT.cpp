/*************************************************************************\
* (c) Copyright 2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "UTL_ModDemod.h"
#include "Unison.h"
#include <chrono>


#ifdef APPS_CODE
    // verbose checks will only do something in the HUT
    #define VERBOSE(text) text
    #define VERBOSE_CHECK_CLOSE(...) { } 
    #define VERBOSE_CHECK_EQUAL(...) { }
    #define VERBOSE_CHECK_TRUE(...) { }
    #define VERBOSE_CHECK_FALSE(...) {  }
    #define NEGATIVE (...) { }
    

    // calls wrapped in this will be stripped in HUT conversion
    #define APPS(text) text

    // calls wrapped in this will be stripped in APPS conversion
    #define HUT(text) 
#endif

#ifdef HUT_CODE
    #define APPS(text)
    #define HUT(text) text
#endif

#ifdef HUT_CODE
#include <cmath>
#include <list>
#include <iomanip>
#include <sys/utsname.h>
#include "cosmos/cosmlib/numeric/EngValue.h"
#include "support_lib/rf/rfUnitTestDebug.h"
#include "include/dev/UTLRFConnectionMap.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "config/icpi_wdsp/WDSPGlobals.h"
#endif

template<typename DataType, typename LowLimitType, typename HighLimitType>
void LogResult(TMResultM& result,  DataType&& value, LowLimitType&& lowLim, HighLimitType&& highLim, const StringS& message)
{    
    result |= DLOG.Value(UTL_VOID, std::forward<DataType>(value), std::forward<LowLimitType>(lowLim), std::forward<HighLimitType>(highLim), UTL_VOID, message);
    if(result.AnyEqual(TM_FAIL) ) std::cout << message <<" Result = " << std::forward<DataType>(value) << std::endl;
}

#ifdef HUT_CODE
using namespace std;

namespace
{
    
    bool AutoCalLoadboardOpened = false;
    bool isWDSP(false);
    bool is6GHzGen(false);
    //bool REDDRAGONIsHB = false;
    bool isSaveToAwav(false);
    bool isExhaustiveTests(false);
    int  numGens(0);
    
    int rdVersion(8);
    bool isRD6(false);
    //flag to determine if system should limit tests to max freq of 6GHz (depends on if it's a 6GHz gen system, or if RD6
    bool limitTo6GHz(false);
    bool isKS(false); //Keysight AWG in config

    double const delta(2.0);
    FloatM1D cfSim(8, 0.0);

/*
    void saveToFiles(std::string const &name, int const &numPins, FloatM1D dataM1D, FloatM speriod) {
        if (!isSaveToAwav)
            return;
        std::string const wavePath(stringVar("AwavDirectory", "/tmp"));
        if (!wavePath.empty())
            IO.SetWavePath(wavePath.c_str());
        IO.WriteWave(name.c_str(), WAVE_RRECT, dataM1D, speriod);
    }

    bool GetFloatArrayBin( StringS filePathname, FloatS1D &fAry )
    {   // use this function to read a binary file with data into an array of FloatS1D 
        IntS    fileNum;
        fileNum = IO.Open(filePathname, "r");
        if (fileNum == 0) {
            StringS message;
            message = "  ERROR: Failed to open BINARY file " + filePathname;
            message.Print();
            return(false);
        }
        IO.Read(fileNum, fAry);
        //IntS sizeVec = fAry.GetSize();
        //sizeVec.Print();
        //FloatS firstVal = fAry[1];
        //firstVal.Print();
        IntS errorClosing = IO.Close(fileNum);
        if ( errorClosing != 0 ) {
            StringS message;
            message = "ERROR: Failed to close BINARY file " + filePathname;
            message.Print();
        }
        return(true);
    } 
*/
    
    
}

//------------------------------------------------------------------------------
// Must be first test and cannot be by-passed.
//------------------------------------------------------------------------------
TEST(LoadBoardCheck)
{
    PrintTestName();

    // Test variables
    bool loadBoardCheck_enableExtendedValidation(false); // Extended validation set to false, RD HUT .err file no longer supported.
    loadBoardCheck_enableExtendedValidation = boolVar("LoadBoardCheck_EnableExtendedValidation", loadBoardCheck_enableExtendedValidation);

    // Set ExtendedValidation so the driver will run Validate
    setExtendedValidation(loadBoardCheck_enableExtendedValidation);

    bool adapterBoardLoadDone(false);

    std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
    const bool isDmdxTester(testerType == "PHX");
    const char *adapterBoardName(isDmdxTester ? "ProgramAdapterBoard_2Sites_DMDx" : "ProgramAdapterBoard_2Sites_PAX");

    Adapterboard adapterBoard(adapterBoardName);
    if (adapterBoard.Valid()) {
        BaseSymbol *adapterBoardSymbol = TR_FindSymbol(adapterBoardName);
        if (adapterBoardSymbol != NULL) {
            EV_CURTP -> SetActiveLoadboard(adapterBoardSymbol);
            std::cout << "Setting Adapterboard to " << adapterBoardName << std::endl;
            adapterBoardLoadDone = true;
        }
    }
    CHECK(adapterBoardLoadDone == true);

    UT_LoadBoardInfo(); // display load board info; no pass/fail needed
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Open loadboard
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This must be the second test and can not be bypassed
TEST(SetupHUT)
{
    PrintTestName();
    PinML pwrs("pwrs");
    static int loopNo = 1, verboseLvl = -1;
    std::cout << "\n###################### Loop " << std::setw(3) << loopNo << " ################################" << std::endl;
    // TODO needed? delta = floatVar("Tolerance", 0.150);
    //std::cout << "Testing with a tolerance offset of " << Cosmos::VoltageValue(delta) << std::endl;
    PinML adapterBoardPins;
    if (loopNo == 1) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);
  
        std::cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName << std::endl;
  
        StringS adapterBoardName(TestProg.GetActiveAdapterboard().GetName());
        adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        std::cout << "\nAdapter Board = \"" << adapterBoardName << "\"" << std::endl;
        displayPins(adapterBoardPins);
        std::cout << "Simulator     = " << ((isSim()) ? "true" : "false") << std::endl;

        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (!rfConfig.isConfigValid()) return;
  
        int prevNumGens = 0;
        bool firstBoard = true;
        utl_IPinML iPins = UTL_GetInternalPinML(adapterBoardPins);
        for(Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) {
            const Core::InstrumentInfo &brickInfo(slotItr.getInstrInfo());
            if (brickInfo.getName().find("RED_DRAGON") != std::string::npos) {
                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());        
                const RFSystem::RfConnectionList &rfGens(rfConfig.getBrickGenList(slotRItem));
                //std::cout << "genListCount = " << rfGens.size() << std::endl;
                numGens = rfGens.size();
                if (firstBoard) {
                    prevNumGens = numGens;
                    firstBoard = false;
                }
                if (numGens != prevNumGens)
                    std::cout << "Error: something is wrong with number of generators" << std::endl;
            }
        }
    }
    cout << "Number of Generators (per brick) = " << numGens << std::endl;
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout <<   "Verbose Level = " << verboseLvl << std::endl;
    }
    isSaveToAwav = boolVar("SaveToAwav", false);
    if (isSaveToAwav)
        std::cout <<   "SaveToAwav = " << isSaveToAwav << std::endl;
    isExhaustiveTests = boolVar("ExhaustiveTests", false);
    if (isExhaustiveTests)
        std::cout <<   "ExhaustiveTests = " << isExhaustiveTests << std::endl;

    SetUnitTestCheckAdvisory(true);

    if (loopNo++ == 1) {
        StringS TesterType;
        VERBOSE(TesterType = SYS.GetTestHeadType());
        bool isDMDx("DMDx" == TesterType || "DxV" == TesterType);
        if (isDMDx) {
            // DMDx Turning on Pins for Autocal - Not done in XSeries
            bool isWait(false);
            int const numPins(pwrs.GetNumPins());
            SYSPowerStateM1D pwrStatusM1D(numPins, SYS_POWER_OFF);
            VERBOSE(pwrStatusM1D = SYS.ReadDUTPowerStatus(pwrs));
            if (verboseLevel() >= 5) std::cout <<   "pwrStatusM1D = " << pwrStatusM1D << std::endl;
            for (int pdx(0); pdx < numPins; ++pdx)
                if (pwrStatusM1D[pdx] == SYS_POWER_OFF) {
                    VERBOSE(SYS.EnableDUTPower(pwrs[pdx]));
                    isWait = true;
                }
            if (isWait) {
                subTestHeader("waiting 20 seconds for LoadBoard to power up ....", 1);
                TIME.Wait(20.0);
                VERBOSE_CHECK(checkEqual(pwrs, SYS_POWER_ON, SYS.ReadDUTPowerStatus(pwrs)));
            }
        }        
                
        //Check if RD6
        std::string rdResourceString;
        Core::Resource reddragon6("RED_DRAGON_6G");
        if (reddragon6.any())
        {
            rdVersion = 6;
            rdResourceString = "RED_DRAGON_6G";
            isRD6 = true;
        }
        else
        {
            rdVersion = 8;
            rdResourceString = "RED_DRAGON";
        }
 
        //Check if Keysight AWG is in config
        Core::Resource KS_AWG("AWGKS", &isKS);

   
        // Find if connected to WDSP by going thru the connection map for RED_DRAGON bricks.
        // There is an error message in the ConnectionMap for mixed digitizers so we don't need to catch that here.
        // When multiple digitizer types are allowed with reddragon then this logic will need to change.
        RFSystem::HwConfigTable &rfConfig(RFSystem::HwConfigTable::get());
        if (rfConfig.isConfigValid()) {
            Core::Resource brickRsrcs(rdResourceString.c_str());
            std::string const wdspInstIdName("WDSP"); 
            for (Core::SlotRsrcIter slotItr(brickRsrcs); !slotItr.atEnd() && !isWDSP; ++slotItr) {
                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());
                RFSystem::RfConnectionList const &digs(rfConfig.getBrickDigList(slotRItem)); // get digs associated to RedDragon brick
                for (unsigned idx(0); idx < digs.size(); ++idx) {
                    Core::InstrumentInfo const &digInfo(digs[idx]->getDest().getInstrInfo());
                    Core::InstrumentId const &digId(digInfo.getId());
                    std::string const &digInstIdName(digId.getName());
                    std::size_t const pos(digInstIdName.find(wdspInstIdName));
                    if (pos != std::string::npos) {
                        isWDSP = true;
                        break;
                    }
                }
            }
            static int gen_slots[] = { 192, 193, 194, 195, 196 };
            BoolS slot_valid;
            BoardInfoStruct bd; 
            //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;                  
            for (int ii = 0; ii < sizeof(gen_slots)/sizeof(gen_slots[0]) && !is6GHzGen; ii++)
            {
                bd = SYS.TesterBoardInfo(TESTHEAD_CRATE, gen_slots[ii], slot_valid);
              
                if (slot_valid && bd.PartName == "RFE_GEN_SGMA_6G")
                    is6GHzGen = true;
                //std::cout << "slot_valid = " << slot_valid << " genType = " << bd.PartName << std::endl;
            }
            //std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;                  
                    
            // TODO:::            
            //            Core::Resource genRsrcs("RFE_GEN_SGMA_6G");
            //            utl_IPinML iPins = UTL_GetInternalPinML(adapterBoardPins);
            //            for (Core::SlotRsrcIter slotItr(iPins.GetFilteredTesterBusResource()); !slotItr.atEnd(); ++slotItr) { 
            //                const Core::ResourceItem &slotRItem(slotItr.getFirstResourceItem());           
            //                RFSystem::RfConnectionList const &rfGens(rfConfig.getBrickGenList(slotRItem));
            //                std::cout << __LINE__ << " rfGens.size = " << rfGens.size() << std::endl;
            //                
            //                for (unsigned idx(0); idx < rfGens.size() && !is6GHzGen; ++idx) {
            //                    Core::InstrumentInfo const &iInfo(rfGens[idx]->getDest().getInstrInfo());  
            //                    std::cout << __LINE__ << " rfGens name = " << iInfo.getId().partName() << std::endl;                                     
            //                    if (iInfo.getId().partName() == "RFE_GEN_SGMA_6G")
            //                        is6GHzGen = true;
            //                }
            //                std::cout << __LINE__ << " is6GHzGen = " << is6GHzGen << std::endl;
            //            }

            //should we limit all HUTs to 6GHz max frequency?
            limitTo6GHz = is6GHzGen || isRD6;

        }
    }

    if (verboseLevel() >= 2)
    { 
        std::cout << "isWDSP = " << isWDSP << std::endl;
        std::cout << "RD Version " << rdVersion << std::endl;
    }

    // Need to start each loop with the instruments set to a consistent default state
    // so we get the same results each loop; e.g. some cleanups might not have happened
    // if an error was detected.
    VERBOSE(RF.Initialize());

   // open autocal LB
    AutoCalLoadboardOpened = false;
    RFAutoCalTypeS lbType(RF_AUTOCAL_NONE);
    VERBOSE(lbType = RF.GetAutoCalLoadBoardType());
    if (lbType == RF_AUTOCAL_NONE) {
        std::cout << "------------------------------------------------------------\n"
                  << "-----                                                  -----\n"
                  << "----- REQUIRES AUTOCAL LOAD BOARD TO RUN REDDRAGON HUT -----\n"
                  << "-----                                                  -----\n"
                  << "------------------------------------------------------------" << std::endl;
    }
    else {
        // open loadboard
        VERBOSE_CHECK(checkEqual(RF_AUTOCAL_OK, RF.OpenAutoCalLoadBoard(false)));
        AutoCalLoadboardOpened = true;
    }
}


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//----------------------------------------------------------------------------
class KillCout
{
public:
    KillCout() { std::cout.setstate(std::ios_base::badbit); }
    ~KillCout() { std::cout.clear(); }
};

//----------------------------------------------------------------------------
void ClearEvents()
{
    KillCout kc;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
}
#endif

#ifdef APPS_CODE
///////////////////////////////////////////////////////////////
// AutoCal connections code needed in app
// There is separate code to do this in the HUT
///////////////////////////////////////////////////////////////

void OpenAutoCal_PAX()
{
    RF.OpenAutoCalLoadBoard();
}
void ConnectAutoCal()
{
    
    RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU);
}

void ConnectAutoCalPowerMeter()
{
    RF.ConnectAutoCalLoadBoard("RfSource", RF_AUTOCAL_POWER_SENSOR);
}

void OpenAutoCal_DMDx()
{
  StringS testHead = SYS.GetTestHeadType();
  if(testHead == StringS("DMDx"))
  {
  PinM DutPowerPin;
  DutPowerPin = "Slot0_P48V_1"; // "SDUP48V1";
  if (DutPowerPin.Valid())  
    SYS.EnableDUTPower(DutPowerPin);
  else
      std::cout << "Error: Slot0_P48V_1 not Valid." << std::endl;

  DutPowerPin = "Slot0_P15V_1"; // "SDUP15V1";
  if (DutPowerPin.Valid())  
    SYS.EnableDUTPower(DutPowerPin);
  else
      std::cout << "Error: Slot0_P15V_1 not Valid." << std::endl;

  DutPowerPin = "Slot0_P12V_1"; // "SDUP12V1";
  if (DutPowerPin.Valid())  
    SYS.EnableDUTPower(DutPowerPin); 
  else
      std::cout << "Error: Slot0_P12V_1 not Valid." << std::endl;
      
  DutPowerPin = "Slot0_P5V_1"; // "SDUP5V1";
  if (DutPowerPin.Valid())
  {
    SYS.EnableDUTPower(DutPowerPin);
    double powerUpWait = 10.0;
    std::cout << "\t\tWaiting " << powerUpWait << " seconds....."<< std::endl;  
    TIME.Wait(powerUpWait);
  }
  else
      std::cout << "Error: Slot0_P5V_1 not Valid." << std::endl;
    }
  RF.OpenAutoCalLoadBoard(false); 

    
}

void OpenAutocal()
{
    StringS testerType = SYS.GetTestHeadType();
    
    if(testerType == "DMDx")
    {
        OpenAutoCal_DMDx();
    }
    else
    {
        OpenAutoCal_PAX();
    }
}

#endif
///////////////////////////////////////////////////////////////////////////////////////
// Test Routines master source
//////////////////////////////////////////////////////////////////////////////////////
APPS(namespace)
HUT(TEST(Test_RfPowerSweep))
{
    HUT(PrintTestName());

    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));

    HUT(UnitTestSetupObjects setupObjects("RFSync"));

HUT(subTestHeader("RfPowerSweep_Envelope"));
APPS(void RfPowerSweep_Envelope())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    

    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -10, -15, -20};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest_env");

    mySweep.ClearMeasurePoints();
    
    FloatS par(0);

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    //VERBOSE(mySweep.OptimizeConverterClock(true));
    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());


    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        
        APPS(std::cout << power << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //2.5
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), powers[i], FloatM(1.0)); //2.5

    }
    VERBOSE(mySweep.Cleanup());

    
}

HUT(subTestHeader("RfPowerSweep_Groups_1"));
APPS(void RfPowerSweep_Groups_1())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { 2e9, 2.1e9, 1.9e9, 400e6, 5e9, 1e9, 1.1e9, 2e9 };
    std::vector<FloatS> levels { 0, -5, -10, -15, -20, -25, -30, -35};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest_groups1");

    mySweep.ClearMeasurePoints();
    
    FloatS par(0);

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    VERBOSE(mySweep.OptimizeMeasurePoints(false));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    
    StringS1D measTags;
    VERBOSE(mySweep.ReadMeasurePoints(measTags));
    APPS(std::cout << "unsorted tags = " << measTags << std::endl;)
    
    APPS( std::cout<< mySweep<< std::endl; )
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());


    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        
        APPS(std::cout << powers[i] << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //2.5
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), powers[i], FloatM(1.0)); //2.5

    }
    VERBOSE(mySweep.Cleanup());
    
    // second run of this sweep but this time points are optimized
    std::vector<FloatS> sortedLevels { -15, -25,  -30, -10, 0, -35, -5, -20 };
    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    VERBOSE(mySweep.Prepare());
    
    VERBOSE(mySweep.Prepare());
    
    VERBOSE(mySweep.ReadMeasurePoints(measTags));
    VERBOSE_CHECK_EQUAL("0", measTags[4]);
    APPS(std::cout << "sorted tags = " << measTags << std::endl;)
    
    trig.ExecAfterPrepare();
    
    sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    
    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));
    
    APPS(std::cout << " Sorted Powers: " << std::endl;)
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        
        APPS(std::cout << powers[i] << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(2.5));
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(sortedLevels[i]), powers[i], FloatM(2.5));

    }
    VERBOSE(mySweep.Cleanup());
}

HUT(subTestHeader("RfPowerSweep_Groups_2"));
APPS(void RfPowerSweep_Groups_2())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { 2e9, 2.1e9, 1.9e9, 600e6, 5e9, 1e9, 1.1e9, 2e9 };
    std::vector<UnsignedS> userGroups     { 1,    1,      1,      1,      0,    0,    0,      0    };
    std::vector<FloatS> levels { 0, -5, -10, -15, -20, -25, -30, -35};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest_groups1");

    mySweep.ClearMeasurePoints();
    
    FloatS par(0);

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), userGroups[i], levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    
    StringS1D measTags;
    VERBOSE(mySweep.ReadMeasurePoints(measTags));
    APPS(std::cout << "sorted tags = " << measTags << std::endl;)
    
    APPS( std::cout<< mySweep<< std::endl; )
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());

    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));

    std::vector<FloatM> sortedLevels = { -25, -30, -35, -20, -15, -10, 0, -5 };
    
    APPS(std::cout << " Sorted Powers: " << std::endl;)
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        // std::cout << "i"<< i <<" " <<powers[i] << " levels[i] " << levels[i])<< std::endl;
        APPS(std::cout << powers[i] << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.5));        //3.0
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(sortedLevels[i]), powers[i], FloatM(1.5)); //3.0

    }
    VERBOSE(mySweep.Cleanup());
}

HUT(subTestHeader("RfPowerSweep_Spectrum"));
APPS( void RfPowerSweep_Spectrum() )
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -7, -9, -11};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTestSpec");

    mySweep.ClearMeasurePoints();
    
    FloatS par(0);

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::SPECTRUM));
    VERBOSE(mySweep.SetupBandMeasure("bandMeas", 10e6));
    VERBOSE(mySweep.SpectrumSetRbw(15e3));

    //VERBOSE(mySweep.OptimizeConverterClock(true));
    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i), "bandMeas"));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        APPS( std::cout << "Power = " << power << std::endl; )
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.0

    }
    VERBOSE(mySweep.Cleanup());
} 

// test added to run RfPowerSweep with a modulated waveform and higher bandwidth then the BW of the waveform
HUT(subTestHeader("RfPowerSweep_Spectrum_Modulated_HigherBW"));
APPS( void RfPowerSweep_Spectrum_Modulated_HighBW() )
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels            { -5,         -7,             -9,             -11};
    std::vector<FloatS> bwList            {  70MHz,     60MHz,          20MHz,          10MHz};
    StringS1D tagsStringS(sourceFrequencies.size());

    PinM    MeasurePin      = "RfMeasure";
    FloatS  utpAverages     = 1;
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTestSpecMod_HigherBW");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::MODULATED));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::SPECTRUM));
    VERBOSE(mySweep.SetupBandMeasure("bandMeas", 40e6));    // a higher BW then the one selected for a typical power measurement for 10MHz. 
    VERBOSE(mySweep.SpectrumSetRbw(15e3));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    
    RfModulation::RfWaveformInfo wave("lte-ul_fdd_10MHz_cell0_rb50_rboff0_HBW"); // HBW added for a different name
    StringS wavePath = "./waveforms/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf";
    
    APPS(wavePath = SYS.GetProgramPath() +"../" + wavePath;)
    wave.LoadWaveform(wavePath);
    
    mySweep.SetSourceWaveform(wave);
    FloatS par = wave.GetPeakToAverage()[*ActiveSites.Begin()];
    FloatS period = wave.GetPeriod()[*ActiveSites.Begin()];
    StringS bwString (CONV.FloatToString(bwList[0]));

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        FloatS bw = bwList[i];
        bwString    = "bw"+CONV.FloatToString(bwList[i]/1MHz)+"_freq_"+CONV.FloatToString(sourceFrequencies[i]);
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages)); 
        VERBOSE(mySweep.SetupBandMeasure(bwString, bw));
        tagsStringS[i] = bwString; 
    }
    
    
    
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    TIME.Wait(2e-3);
    trig.Generate();
    TIME.Wait(period*3);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i), tagsStringS[i]));
        //std::cout<< "Power [" << i<< "]"<< power << std ::endl;
        //power.Print();
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        //std::cout<< "Power [" << i<< "]"<< power << std ::endl;
        APPS( std::cout << "Power = " << power << std::endl; )
        VERBOSE_CHECK_CLOSE(MeasurePin, levels[i], power[0], FloatM(2.0));
        //mySweep.Print();
    }
    VERBOSE(mySweep.Cleanup());
}

    
HUT(subTestHeader("RfPowerSweep_Envelope_Modulated"));
APPS(void RfPowerSweep_Envelope_Modulated())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    

    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -10, -15, -20};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  utpAverages     = 1;

    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTest_env_mod");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::MODULATED));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    RfModulation::RfWaveformInfo wave("lte-ul_fdd_10MHz_cell0_rb50_rboff0");
    StringS wavePath = "./waveforms/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf";
    
    APPS(wavePath = SYS.GetProgramPath() +"../" + wavePath;)
    wave.LoadWaveform(wavePath);
    FloatS par = wave.GetPeakToAverage()[*ActiveSites.Begin()];
    FloatS period = wave.GetPeriod()[*ActiveSites.Begin()];
    
    VERBOSE(mySweep.SetSourceWaveform(wave));
    
    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    trig.Generate();
    TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());


    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        
        APPS(std::cout << power << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.0
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0

    }
    VERBOSE(mySweep.Cleanup());
}

HUT(subTestHeader("RfPowerSweep_Spectrum_Modulated");)
APPS( void RfPowerSweep_Spectrum_Modulated() )
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    
    
    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -7, -9, -11};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  utpAverages     = 1;
    
    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

    RfPowerSweep mySweep("sweepTestSpecMod");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::MODULATED));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::SPECTRUM));
    VERBOSE(mySweep.SetupBandMeasure("bandMeas", 10e6));
    VERBOSE(mySweep.SpectrumSetRbw(15e3));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    
    RfModulation::RfWaveformInfo wave("lte-ul_fdd_10MHz_cell0_rb50_rboff0");
    StringS wavePath = "./waveforms/lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf";
    
    APPS(wavePath = SYS.GetProgramPath() +"../" + wavePath;)
    wave.LoadWaveform(wavePath);
    
    mySweep.SetSourceWaveform(wave);
    FloatS par = wave.GetPeakToAverage()[*ActiveSites.Begin()];
    FloatS period = wave.GetPeriod()[*ActiveSites.Begin()];

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0+par, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    TIME.Wait(2e-3);
    trig.Generate();
    TIME.Wait(period*3);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i), "bandMeas"));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        APPS( std::cout << "Power = " << power << std::endl; )
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.0

    }
    VERBOSE(mySweep.Cleanup());
} 

HUT(subTestHeader("RfPowerSweep_Envelope_SoftwareTrig"));
APPS(void RfPowerSweep_Envelope_SoftwareTrig())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    

    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -10, -15, -20};

    PinM    MeasurePin      = "RfMeasure";
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;


    RfPowerSweep mySweep("sweepTest_env");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(MeasurePin));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
    VERBOSE(mySweep.GetNextPoint());
    VERBOSE(mySweep.StartNextPoint());
    TIME.Wait(period);
    
    }

    VERBOSE(mySweep.StartProcessing());
    

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());


    // 1st way to read power
    VERBOSE(mySweep.ReadPower(MeasurePin, tags, powers));
    
    // 2nd way to read power
    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {   
        FloatM1D power;
        VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power = power - autoCfDb;
        powers.SetValue(i,  powers[i] - autoCfDb);
        
        APPS(std::cout << power << std::endl;)
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.9
        VERBOSE_CHECK_CLOSE(MeasurePin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0   

    }
    VERBOSE(mySweep.Cleanup());
}


HUT(subTestHeader("RfPowerSweep_PinML"));
APPS(void RfPowerSweep_PinML())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    

    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -10, -15, -20};

    PinM    MeasurePin      = "RfMeasure";
    PinM MeasurePinAux = "RfMeasureAux";
    PinML dualPins = MeasurePin + MeasurePinAux;
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");
    RfPowerSweep mySweep("sweepTest_trig");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(dualPins));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS));
    VERBOSE(mySweep.SetSyncTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    trig.ExecAfterPrepare();
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        if(i%2 == 0)
            RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
        else
            RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePinAux, RF_AUTOCAL_THRU);
        
        VERBOSE(mySweep.GetNextPoint());
        VERBOSE(mySweep.StartNextPoint());
        trig.Generate();
        TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());

    for(PinMLIter pinIter = dualPins.Begin(); !pinIter.End(); ++pinIter)
    {
        PinM currentPin = (*pinIter);
        // 1st way to read power
        VERBOSE(mySweep.ReadPower(currentPin, tags, powers));
        
        // 2nd way to read power
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
            FloatM1D power;
            VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
            
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, currentPin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power = power - autoCfDb;
            powers.SetValue(i,  powers[i] - autoCfDb);
            
            APPS(std::cout << power << std::endl;)
            
            // because of autocal single connection restriction we alternate which meas pin
            // is connected during sweep, so pins will only have valid power on alternating 
            // measure points
            if( (currentPin == MeasurePin) && (i%2 == 0) )
            {
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.0
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0
            }
            else if( (currentPin == MeasurePinAux) && (i%2 == 1) )
            {
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), power[1], FloatM(1.0));  //3.0
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0
            }

        }
    }
    VERBOSE(mySweep.Cleanup());
    
    // make sure we reconnect the main loopback connection
    RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
}

HUT(subTestHeader("RfPowerSweep_PinML_SW_Trig"));
APPS(void RfPowerSweep_PinML_SW_Trig())
{
    //================================================================================
    //                  Source Setup                
    //================================================================================
    PinM   SourcePin        = "RfSource";
    FloatS frequency        = 5e9;
    

    //================================================================================
    //                   Measure Setup                
    //================================================================================

    std::vector<FloatS> sourceFrequencies { frequency, frequency+10e6, frequency+30e6, frequency+50e6 };
    std::vector<FloatS> levels { -5, -10, -15, -20};

    PinM    MeasurePin      = "RfMeasure";
    PinM MeasurePinAux = "RfMeasureAux";
    PinML dualPins = MeasurePin + MeasurePinAux;
    FloatS  period          = 40e-6;
    FloatS  utpAverages     = 1;

    RfPowerSweep mySweep("sweepTest_trig");

    mySweep.ClearMeasurePoints();
    

    VERBOSE(mySweep.SetMeasurePins(dualPins));
    VERBOSE(mySweep.SetSourcePin(SourcePin));
    VERBOSE(mySweep.SetSourceMode(RfSourceMode::CW));
    VERBOSE(mySweep.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE));
    VERBOSE(mySweep.SetSourceSplitMode(true));
    VERBOSE(mySweep.SetBasebandHardware(SYSTEM_AWG));
    
    VERBOSE(mySweep.SetMeasureType(MeasurePower::ENVELOPE));

    VERBOSE(mySweep.OptimizeMeasurePoints(true));
    

    for(int i = 0; i < sourceFrequencies.size(); ++i)
    {
        VERBOSE(mySweep.AddMeasurePoint(CONV.IntToString(i), levels[i], 3.0, sourceFrequencies[i], sourceFrequencies[i], period, utpAverages));  
    }
    
    
    VERBOSE(mySweep.Prepare());
    
    auto sweepSize = mySweep.GetSize();
    for(int i = 0; i < sweepSize; ++i)
    {
        if(i%2 == 0)
            RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
        else
            RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePinAux, RF_AUTOCAL_THRU);
        
        VERBOSE(mySweep.GetNextPoint());
        VERBOSE(mySweep.StartNextPoint());

        TIME.Wait(period);
    
    }
    
    VERBOSE(mySweep.StartProcessing());
    

    FloatM1D powers(sourceFrequencies.size());
    StringS1D tags(sourceFrequencies.size());

    for(PinMLIter pinIter = dualPins.Begin(); !pinIter.End(); ++pinIter)
    {
        PinM currentPin = (*pinIter);
        // 1st way to read power
        VERBOSE(mySweep.ReadPower(currentPin, tags, powers));
        
        // 2nd way to read power
        for(int i = 0; i < sourceFrequencies.size(); ++i)
        {   
            FloatM1D power;
            VERBOSE(power = mySweep.GetPower(CONV.IntToString(i)));
            
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, currentPin, RF_AUTOCAL_THRU, sourceFrequencies[i], autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power = power - autoCfDb;
            powers.SetValue(i,  powers[i] - autoCfDb);
            
            APPS(std::cout << power << std::endl;)
            
            // because of autocal single connection restriction we alternate which meas pin
            // is connected during sweep, so pins will only have valid power on alternating 
            // measure points
            if( (currentPin == MeasurePin) && (i%2 == 0) )
            {
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), power[0], FloatM(1.0));  //3.0
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0
            }
            else if( (currentPin == MeasurePinAux) && (i%2 == 1) )
            {
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), power[1], FloatM(1.0));  //3.0
                VERBOSE_CHECK_CLOSE(currentPin, FloatM(levels[i]), powers[i], FloatM(1.0)); //3.0
            }

        }
    }
    VERBOSE(mySweep.Cleanup());
    
    // make sure we reconnect the main loopback connection
    RF.ConnectAutoCalLoadBoard(SourcePin, MeasurePin, RF_AUTOCAL_THRU);
}

    //Restoring original active sites
    RunTime.SetActiveSites(allSites);
}


APPS(namespace)
HUT(TEST(Test_GetDigitizerType))
{
    HUT(PrintTestName());
    
    HUT(subTestHeader("GetDigitizerType_Test");)
    APPS( void GetDigitizerType_Test() )
    {
        std::map<IntS, StringS> digMap;
        digMap[3] = "WDSP";
        digMap[2] = "HB";
        digMap[1] = "HSB";

        StringS testerName = SYS.GetTesterName();
        std::cout << "Tester: " << testerName << std::endl;
        IntS retVal = VSA.HW.GetDigitizerType();
        std::cout << "GetDigitizerType :: " << retVal << " (" << digMap[retVal] << ")" << std::endl;
    }
}

TMResultM ModulatedMultitone(FloatS LoOffset, FloatS DdcFreq)
{

    FloatS frequency = 5e9;
    FloatS level = 0.0;
    FloatS avg = 1;
    
    StringS waveName("multitone_ramp");
    HUT(StringS wavePath("./waveforms/multitone_ramp.urf");)
    APPS(StringS wavePath = SYS.GetProgramPath() +"../waveforms/multitone_ramp.urf";)
    
    BasicRfWaveform widebandWaveform;
    widebandWaveform.LoadFromFile(waveName, wavePath);
    
    APPS(widebandWaveform.Plot();)
    PinM   Source          ("RfSource");

    ////////////////////////////////////////////////////
    //                      Source Setup              //
    /////////////////////////////////////////////////// 
    VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
    VSA.HW.SetSourceSplitMode(false);
    VSA.HW.SetSourceRangingMode(RF_RANGE_HIGH_SNR);
    
    VSA.HW.SourceWaveform(Source, widebandWaveform.waveIdString , frequency, level, widebandWaveform.iArray, widebandWaveform.qArray, widebandWaveform.bbSampleRate, 100e6, true);
   
    ////////////////////////////////////////////////////
    //                   Measure Setup                //
    ///////////////////////////////////////////////////
    PinM Measure("RfMeasure");  
    FloatS measSampleRate      = widebandWaveform.bbSampleRate/10; 
    FloatS period              = widebandWaveform.bbSamples/widebandWaveform.bbSampleRate;
    FloatS samples             = MATH.Round(measSampleRate*period)*3;
    FloatS utpAverages         (avg);
    FloatS digFilter           (900e6);
    FloatS ifFilter            (1000e6);
    VSA.HW.SetMeasureTimeDomainCorrection(false);
    VSA.HW.MeasureSetup(Measure, level+2, frequency+5e6, LoOffset, measSampleRate, samples, utpAverages, digFilter, DSPFilterTypeS(DSP_FILTER_LOW_PASS), ifFilter, DdcFreq);

    TIME.Wait(2e-3);
    VSA.HW.Measure(2.0);

    RfPowerSpectrum spec = VSA.HW.GetMeasurePowerSpectrum();
    RfPowerSpectrum spec2 = VSA.HW.GetMeasurePowerSpectrum(10e3, true); // test both overloads

    FloatM toneFreq = spec.GetPeakFrequency();
    FloatM toneFreq2 = spec2.GetPeakFrequency();
    APPS(spec.Plot();)
    
    TMResultM result = DLOG.Value(toneFreq, 4.998e9 - 10e3, 4.998e9 + 10e3); 
    result |= DLOG.Value(toneFreq2, 4.998e9 - 10e3, 4.998e9 + 10e3); 
    result |= DLOG.Value(toneFreq2, 4.998e9 - 10e3, 4.998e9 + 10e3); 

    
    return result;
}




HUT(TEST(Test_ModDemodHw_RfPowerSpectrum))
APPS( TMResultM Test_ModDemodHw_RfPowerSpectrum() )
{
    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));

    HUT(PrintTestName());
    TMResultM result(TM_FAIL);
    
    VERBOSE(result = ModulatedMultitone(-250e6, 250e6));
    HUT(CHECK(result ==  TM_PASS);)
    
    VERBOSE(result |= ModulatedMultitone( 250e6, -250e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone(-250e6, -250e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone( 250e6, 250e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone( -250e6, 247.5e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone(-250e6, 252.5e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone(-250e6, -247.5e6));
    HUT(CHECK(result ==  TM_PASS);)

    VERBOSE(result |= ModulatedMultitone(-250e6, -252.5e6));
    HUT(CHECK(result ==  TM_PASS);)

    //Restoring original active sites
    RunTime.SetActiveSites(allSites);

    APPS(return result);
}


APPS(namespace)
HUT(TEST(Test_LteMeasurements))
{
    HUT(PrintTestName());

    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));


    HUT(UnitTestSetupObjects setupObjects("RFSync"));
    
    /*
        Tests basic standalone lte evm functionality
    */
    HUT(subTestHeader("LteMeasurement_EVM");)
    APPS(TMResultM LteMeasurement_EVM())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_EVM";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);
        meas.SignalSetPeriod(2*wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
        meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
        meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
        
        meas.EnableEVMResult(true);
        meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_ON);
        meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
        // free run with freq correction enabled needs to have 2 cycles of period to guarantee sync
        meas.DemodSetTimeGate(0.0, 2*wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableIqImbalanceResult(true);

        meas.EnableOverrangeResult(true);
        
        meas.EnableConstellationResult(true);
        meas.EnableTimeDomainResult(true);
        meas.EnablePowerResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);

        meas.StartProcessing();
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        FloatM gainImbalance   = meas.GetGainImbalance(MeasurePin);
        FloatM iqOffset        = meas.GetIQOffset(MeasurePin);
        FloatM quadError       = meas.GetQuadratureError(MeasurePin);
        FloatM freqOffset      = meas.GetCarrierFrequencyOffset(MeasurePin);

        FloatM magErrHi        = meas.GetMagErrorHiWindow(MeasurePin);
        FloatM magErrLo        = meas.GetMagErrorLoWindow(MeasurePin);
        FloatM magErrRms       = meas.GetRmsMagError(MeasurePin);

        FloatM evmMax          = meas.GetMaxDataEvm(MeasurePin);
        FloatM evmMaxLoc       = meas.GetMaxDataEvmLocation(MeasurePin);

        FloatM phaseHi         = meas.GetPhaseErrorHiWindow(MeasurePin);
        FloatM phaseLo         = meas.GetPhaseErrorLoWindow(MeasurePin);
        FloatM phaseRms        = meas.GetRmsPhaseError(MeasurePin);

        FloatM evmDb           = meas.GetRmsEvmDb(MeasurePin);
        FloatM evmPercent      = meas.GetRmsEvmPercent(MeasurePin);
        FloatM evmHi           = meas.GetRmsEvmHiWindow(MeasurePin);
        FloatM evmLo           = meas.GetRmsEvmLoWindow(MeasurePin);

        meas.GetConstellation(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.3,       1.0,       MeasureLabel + " " + StringS("Data Evm"));
        LogResult(localTMResult, power,          -11.2,     -8.9, MeasureLabel + " " + StringS("Power"));
        LogResult(localTMResult, gainImbalance, -6.1,     5.9,       MeasureLabel + " " + StringS("Gain Imbalance"));
        LogResult(localTMResult, iqOffset,      -60.0,    -35.6,      MeasureLabel + " " + StringS("Iq Offset"));
        LogResult(localTMResult, quadError,     0.0,       0.27,       MeasureLabel + " " + StringS("Quadrature Err"));
        LogResult(localTMResult, freqOffset,    -3.0,       3.0,       MeasureLabel + " " + StringS("Frequency Offset"));
        LogResult(localTMResult, magErrHi,       0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err High"));
        LogResult(localTMResult, magErrLo,       0.18,       0.68,       MeasureLabel + " " + StringS("Mag Err Low"));
        LogResult(localTMResult, magErrRms,      0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err RMS"));
        LogResult(localTMResult, evmMax,        0.0,     1.3,       MeasureLabel + " " + StringS("Evm Max"));
        LogResult(localTMResult, evmMaxLoc,      11,         13, MeasureLabel + " " + StringS("Evm Max Location"));
        LogResult(localTMResult, phaseHi,       0.1,     0.4,     MeasureLabel + " " + StringS("Phase High"));
        LogResult(localTMResult, phaseLo,       0.0,     0.4,     MeasureLabel + " " + StringS("Phase Low"));
        LogResult(localTMResult, phaseRms,      0.1,     0.4,     MeasureLabel + " " + StringS("Phase RMS"));
        LogResult(localTMResult, evmDb,         -48.6,    -38.9,      MeasureLabel + " " + StringS("Evm DB"));
        LogResult(localTMResult, evmPercent,    0.29,     1.0,       MeasureLabel + " " + StringS("Evm Percent"));
        LogResult(localTMResult, evmHi,         0.29,     1.0,       MeasureLabel + " " + StringS("Evm High"));
        LogResult(localTMResult, evmLo,         0.18,     1.0,       MeasureLabel + " " + StringS("Evm Low"));
        
        #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif

    }
    
    HUT(subTestHeader("LteMeasurement_EVM_USER");)
    APPS(TMResultM LteMeasurement_EVM_USER())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_EVM_USER";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        RfModulation::LteWaveformInfo lteInfo(wave);
        meas.SignalLoadReferenceData(lteInfo.GetRefArray(), lteInfo.GetRefSampleRate(), true);
        meas.SignalSetPeriod(2*wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.SignalSetChannelBandwidth(lteInfo.GetChannelBandwidth());
        meas.SignalSetCyclicPrefixType(lteInfo.GetCpType());
        meas.SignalSetFrameType(lteInfo.GetFrameStructure());
        meas.SignalSetLinkDirection(lteInfo.GetLinkDirection());
        meas.SignalSetUplinkDownlinkConfiguration(lteInfo.GetUdConfig());

        meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
        meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
        meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
        
        meas.EnableEVMResult(true);
        meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_ON);
        meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
        // free run with freq correction enabled needs to have 2 cycles of period to guarantee sync
        meas.DemodSetTimeGate(0.0, 2*wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableIqImbalanceResult(true);

        meas.EnableOverrangeResult(true);
        
        meas.EnableConstellationResult(true);
        meas.EnableTimeDomainResult(true);
        meas.EnablePowerResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);

        meas.StartProcessing();
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        FloatM gainImbalance   = meas.GetGainImbalance(MeasurePin);
        FloatM iqOffset        = meas.GetIQOffset(MeasurePin);
        FloatM quadError       = meas.GetQuadratureError(MeasurePin);
        FloatM freqOffset      = meas.GetCarrierFrequencyOffset(MeasurePin);

        FloatM magErrHi        = meas.GetMagErrorHiWindow(MeasurePin);
        FloatM magErrLo        = meas.GetMagErrorLoWindow(MeasurePin);
        FloatM magErrRms       = meas.GetRmsMagError(MeasurePin);

        FloatM evmMax          = meas.GetMaxDataEvm(MeasurePin);
        FloatM evmMaxLoc       = meas.GetMaxDataEvmLocation(MeasurePin);

        FloatM phaseHi         = meas.GetPhaseErrorHiWindow(MeasurePin);
        FloatM phaseLo         = meas.GetPhaseErrorLoWindow(MeasurePin);
        FloatM phaseRms        = meas.GetRmsPhaseError(MeasurePin);

        FloatM evmDb           = meas.GetRmsEvmDb(MeasurePin);
        FloatM evmPercent      = meas.GetRmsEvmPercent(MeasurePin);
        FloatM evmHi           = meas.GetRmsEvmHiWindow(MeasurePin);
        FloatM evmLo           = meas.GetRmsEvmLoWindow(MeasurePin);

        meas.GetConstellation(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.3,       1.0,       MeasureLabel + " " + StringS("Data Evm"));
        LogResult(localTMResult, power,          -11.2,     -8.9, MeasureLabel + " " + StringS("Power"));
        LogResult(localTMResult, gainImbalance, -6.1,     5.9,       MeasureLabel + " " + StringS("Gain Imbalance"));
        LogResult(localTMResult, iqOffset,      -60.0,    -35.6,      MeasureLabel + " " + StringS("Iq Offset"));
        LogResult(localTMResult, quadError,     0.0,       0.27,       MeasureLabel + " " + StringS("Quadrature Err"));
        LogResult(localTMResult, freqOffset,    -3.0,       3.0,       MeasureLabel + " " + StringS("Frequency Offset"));
        LogResult(localTMResult, magErrHi,       0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err High"));
        LogResult(localTMResult, magErrLo,       0.18,       0.68,       MeasureLabel + " " + StringS("Mag Err Low"));
        LogResult(localTMResult, magErrRms,      0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err RMS"));
        LogResult(localTMResult, evmMax,        0.0,     1.3,       MeasureLabel + " " + StringS("Evm Max"));
        LogResult(localTMResult, evmMaxLoc,      11,         13, MeasureLabel + " " + StringS("Evm Max Location"));
        LogResult(localTMResult, phaseHi,       0.1,     0.4,     MeasureLabel + " " + StringS("Phase High"));
        LogResult(localTMResult, phaseLo,       0.0,     0.4,     MeasureLabel + " " + StringS("Phase Low"));
        LogResult(localTMResult, phaseRms,      0.1,     0.4,     MeasureLabel + " " + StringS("Phase RMS"));
        LogResult(localTMResult, evmDb,         -48.6,    -38.9,      MeasureLabel + " " + StringS("Evm DB"));
        LogResult(localTMResult, evmPercent,    0.29,     1.0,       MeasureLabel + " " + StringS("Evm Percent"));
        LogResult(localTMResult, evmHi,         0.29,     1.0,       MeasureLabel + " " + StringS("Evm High"));
        LogResult(localTMResult, evmLo,         0.18,     1.0,       MeasureLabel + " " + StringS("Evm Low"));
        
        #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif

    }
    
    /*
        Tests basic standalone lte Power functionality
    */
    HUT(subTestHeader("LteMeasurement_POWER"));
    APPS(TMResultM LteMeasurement_POWER())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_Power";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);
        meas.EnablePowerResult(true);
        meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        FloatM powerPreProcessing =  meas.GetEnvelopePower(MeasurePin);

        meas.StartProcessing();
        FloatM powerPostProcessing = meas.GetEnvelopePower(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            powerPreProcessing -= autoCfDb;
            powerPostProcessing -= autoCfDb;
        }

        LogResult(localTMResult, powerPreProcessing,        -11.3,       -9.0,       MeasureLabel + " " + StringS("Power Pre Processing"));
        LogResult(localTMResult, powerPostProcessing,        -11.3,       -9.0,       MeasureLabel + " " + StringS("Power Post Processing"));

        #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    /*
        Tests basic standalone lte Aclr functionality, using all bands, EUTRA, UTRA 1 and 2
    */
    HUT(subTestHeader("LteMeasurement_ACLR_ALL"));
    APPS(TMResultM LteMeasurement_ACLR_ALL())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_Aclr_all";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);

        meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        
        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();
        
        

        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);

        FloatM eutraUp_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            centerPower -= autoCfDb;
            
            
            centerPower -= autoCfDb;
            eutraUp_Abs -= autoCfDb;
            eutraLow_Abs -= autoCfDb;
            eutraLow_Abs -= autoCfDb;
            utra1Up_Abs -= autoCfDb;
            utra1Low_Abs -= autoCfDb;
            utra2Up_Abs -= autoCfDb;
            utra2Low_Abs -= autoCfDb;
        }


        LogResult(localTMResult, centerPower,        -11.3,  -9.0,  MeasureLabel + " " + StringS("Center Chan Power"));     //-8.0
        LogResult(localTMResult, eutraUp,            -58.5,       -51.0,        MeasureLabel + " " + StringS("EUTRA UPPER DB"));
        LogResult(localTMResult, eutraLow,           -58.5,       -51.0,        MeasureLabel + " " + StringS("EUTRA LOWER DB"));
        LogResult(localTMResult, utra1Up,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));
        LogResult(localTMResult, utra2Up,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));
        LogResult(localTMResult, utra2Low,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));

        LogResult(localTMResult, eutraUp_Abs,            -68,     -62,       MeasureLabel + " " + StringS("EUTRA UPPER DBm"));  //-68,-60
        LogResult(localTMResult, eutraLow_Abs,           -68,     -62,       MeasureLabel + " " + StringS("EUTRA LOWER DBm"));  //-68,-60
        LogResult(localTMResult, utra1Up_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 UPPER DBm")); //-70,60
        LogResult(localTMResult, utra1Low_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 LOWER DBm"));//-70,-60
        LogResult(localTMResult, utra2Up_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 UPPER DBm"));
        LogResult(localTMResult, utra2Low_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 LOWER DBm"));

        #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    HUT(subTestHeader("LteMeasurement_ACLR_EUTRA"));
    APPS(TMResultM LteMeasurement_EUTRA())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_Eutra";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);

        meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableAclrEUTRAResult(true);
        
        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();

        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);

        FloatM eutraUp_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            centerPower -= autoCfDb;
            eutraUp_Abs -= autoCfDb;
            eutraLow_Abs -= autoCfDb;
        }


        LogResult(localTMResult, centerPower,        -11.3,  -9.0,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, eutraUp,            -59,       -51,        MeasureLabel + " " + StringS("EUTRA UPPER DB"));
        LogResult(localTMResult, eutraLow,           -59,       -51,        MeasureLabel + " " + StringS("EUTRA LOWER DB"));

        LogResult(localTMResult, eutraUp_Abs,            -68,     -62,       MeasureLabel + " " + StringS("EUTRA UPPER DBm"));
        LogResult(localTMResult, eutraLow_Abs,           -68,     -62,       MeasureLabel + " " + StringS("EUTRA LOWER DBm"));

         #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();
    }
    
    HUT(subTestHeader("LteMeasurement_ACLR_UTRA1"));
    APPS(TMResultM LteMeasurement_ACLR_UTRA1())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_Utra1";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);

        meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        
        
        meas.EnableAclrUTRA1Result(true);
        
        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();

        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);

        FloatM utra1Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);

        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            centerPower -= autoCfDb;
            utra1Up_Abs -= autoCfDb;
            utra1Low_Abs -= autoCfDb;
        }

        LogResult(localTMResult, centerPower,        level - 5,  level + 5,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, utra1Up,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));

        LogResult(localTMResult, utra1Up_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 UPPER DBm"));
        LogResult(localTMResult, utra1Low_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 LOWER DBm"));

         #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    HUT(subTestHeader("LteMeasurement_ACLR_UTRA2"));
    APPS(TMResultM LteMeasurement_ACLR_UTRA2())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_Utra";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);

        meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        
        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();

        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);

        FloatM utra2Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            centerPower -= autoCfDb;
            utra2Up_Abs -= autoCfDb;
            utra2Low_Abs -= autoCfDb;
        }


        LogResult(localTMResult, centerPower,        -11.3,  -9.0,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, utra2Up,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));
        LogResult(localTMResult, utra2Low,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));

        LogResult(localTMResult, utra2Up_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 UPPER DBm"));
        LogResult(localTMResult, utra2Low_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 LOWER DBm"));

         #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    
    HUT(subTestHeader("LteMeasurement_ALL"));
    APPS(TMResultM LteMeasurement_ALL())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_All";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, -10, wave, false);

        LteRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);
        meas.SignalSetPeriod(2*wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.DemodSetSyncMode(LTE_SYNC_MODE::FREE_RUN);
        meas.DemodSetResamplingMode(ResamplingMode::RESAMPLE_REFERENCE);
        meas.DemodSetDataEqualizer(LTE_EQ_MODE::DMRS);
        meas.DemodSetDcOffsetCorrection(LTE_DC_CORRECTION::DC_CORRECTION_ON);
        
        meas.EnableEVMResult(true);
        meas.DemodSetCFOCorrection(LTE_CFO_MODE::CFO_ON);
        meas.DemodSetEvmWindow(LTE_EVM_WINDOW::WINDOW_MODE_ON);
        // free run with freq correction enabled needs to have 2 cycles of period to guarantee sync
        meas.DemodSetTimeGate(0.0, 2*wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableIqImbalanceResult(true);

        meas.EnableOverrangeResult(true);

        meas.EnablePowerResult(true);
        meas.PowerSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.ACLRSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        
        
        meas.EnableConstellationResult(true);
        meas.EnableTimeDomainResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();
        
        

        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);
        
        

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        FloatM gainImbalance   = meas.GetGainImbalance(MeasurePin);
        FloatM iqOffset        = meas.GetIQOffset(MeasurePin);
        FloatM quadError       = meas.GetQuadratureError(MeasurePin);
        FloatM freqOffset      = meas.GetCarrierFrequencyOffset(MeasurePin);

        FloatM magErrHi        = meas.GetMagErrorHiWindow(MeasurePin);
        FloatM magErrLo        = meas.GetMagErrorLoWindow(MeasurePin);
        FloatM magErrRms       = meas.GetRmsMagError(MeasurePin);

        FloatM evmMax          = meas.GetMaxDataEvm(MeasurePin);
        FloatM evmMaxLoc       = meas.GetMaxDataEvmLocation(MeasurePin);

        FloatM phaseHi         = meas.GetPhaseErrorHiWindow(MeasurePin);
        FloatM phaseLo         = meas.GetPhaseErrorLoWindow(MeasurePin);
        FloatM phaseRms        = meas.GetRmsPhaseError(MeasurePin);

        FloatM evmDb           = meas.GetRmsEvmDb(MeasurePin);
        FloatM evmPercent      = meas.GetRmsEvmPercent(MeasurePin);
        FloatM evmHi           = meas.GetRmsEvmHiWindow(MeasurePin);
        FloatM evmLo           = meas.GetRmsEvmLoWindow(MeasurePin);
        
        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);

        FloatM eutraUp_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low_Abs = meas.GetAclrResultAbs(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);

        meas.GetConstellation(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
            
            centerPower -= autoCfDb;
            eutraUp_Abs -= autoCfDb;
            eutraLow_Abs -= autoCfDb;
            eutraLow_Abs -= autoCfDb;
            utra1Up_Abs -= autoCfDb;
            utra1Low_Abs -= autoCfDb;
            utra2Up_Abs -= autoCfDb;
            utra2Low_Abs -= autoCfDb;

        }
        
        LogResult(localTMResult, dataEvm,        0.3,       1.0,       MeasureLabel + " " + StringS("Data Evm"));
        LogResult(localTMResult, power,          -11.2,     -8.9, MeasureLabel + " " + StringS("Power"));
        LogResult(localTMResult, gainImbalance, -6.1,     5.9,       MeasureLabel + " " + StringS("Gain Imbalance"));
        LogResult(localTMResult, iqOffset,      -60.0,    -35.6,      MeasureLabel + " " + StringS("Iq Offset"));       // -60.0, 0
        LogResult(localTMResult, quadError,     0.0,       0.27,       MeasureLabel + " " + StringS("Quadrature Err"));
        LogResult(localTMResult, freqOffset,    -3.0,       3.0,       MeasureLabel + " " + StringS("Frequency Offset"));
        LogResult(localTMResult, magErrHi,       0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err High"));
        LogResult(localTMResult, magErrLo,       0.18,       0.68,       MeasureLabel + " " + StringS("Mag Err Low"));
        LogResult(localTMResult, magErrRms,      0.22,       0.70,       MeasureLabel + " " + StringS("Mag Err RMS"));
        LogResult(localTMResult, evmMax,        0.0,     1.3,       MeasureLabel + " " + StringS("Evm Max"));
        LogResult(localTMResult, evmMaxLoc,      11,         13, MeasureLabel + " " + StringS("Evm Max Location"));
        LogResult(localTMResult, phaseHi,       0.1,     0.4,     MeasureLabel + " " + StringS("Phase High"));
        LogResult(localTMResult, phaseLo,       0.0,     0.4,     MeasureLabel + " " + StringS("Phase Low"));
        LogResult(localTMResult, phaseRms,      0.1,     0.4,     MeasureLabel + " " + StringS("Phase RMS"));
        LogResult(localTMResult, evmDb,         -48.6,    -38.9,      MeasureLabel + " " + StringS("Evm DB"));
        LogResult(localTMResult, evmPercent,    0.29,     1.0,       MeasureLabel + " " + StringS("Evm Percent"));
        LogResult(localTMResult, evmHi,         0.29,     1.0,       MeasureLabel + " " + StringS("Evm High"));
        LogResult(localTMResult, evmLo,         0.18,     1.0,       MeasureLabel + " " + StringS("Evm Low"));

        
        LogResult(localTMResult, centerPower,        -11.3,  -9.0,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, utra1Up,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -60,       -52,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));
        LogResult(localTMResult, utra2Up,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));
        LogResult(localTMResult, utra2Low,            -67,       -59,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));

        LogResult(localTMResult, eutraUp_Abs,            -68,     -62,       MeasureLabel + " " + StringS("EUTRA UPPER DBm"));  //-68,-61
        LogResult(localTMResult, eutraLow_Abs,           -68,     -62,       MeasureLabel + " " + StringS("EUTRA LOWER DBm"));  //-68,-61
        LogResult(localTMResult, utra1Up_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 UPPER DBm"));
        LogResult(localTMResult, utra1Low_Abs,            -70,     -63,       MeasureLabel + " " + StringS("UTRA 1 LOWER DBm"));
        LogResult(localTMResult, utra2Up_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 UPPER DBm"));
        LogResult(localTMResult, utra2Low_Abs,            -77,     -69,       MeasureLabel + " " + StringS("UTRA 2 LOWER DBm"));

         #ifdef APPS_CODE
        meas.PlotResults(MeasurePin);
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();
    }
    
    /*
        Tests functionality when using same measurement setup multiple times, by setting up
        measurement once and cycling through various options
    */
    HUT(subTestHeader("LteMeasurement_MULTI_MEAS"));
    APPS(TMResultM LteMeasurement_MULTI_MEAS())
    {
        VSA.HW.ClearCalcs();
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_MULTI";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, level, wave, false);

        LteRFMeasurement meas(MeasureLabel);
        meas.Initialize();

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);
        meas.SignalSetPeriod(wave.GetPeriod()[*ActiveSites.Begin()]);

        meas.DemodSetTimeGate(0.0, wave.GetPeriod()[*ActiveSites.Begin()]);
        meas.EnableEVMResult(true);
        meas.EnableConstellationResult(true);
        meas.EnableTimeDomainResult(true);

        meas.EnableOverrangeResult(true);
        
        meas.Prepare();
        meas.StartMeasurement();



        meas.StartProcessing();

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.2,       1.3,       MeasureLabel + " " + StringS("Meas 2 Data Evm")); // 0, 4


        LteRFMeasurement meas2(MeasureLabel);

        meas2.SetCalibrationMode(RF_DATA_RAW, false);
        meas2.SetDynamicRangeEnhancement(4);

        meas2.EnableAclrEUTRAResult(true);

        meas2.Prepare();
        meas2.StartMeasurement();
        meas2.StartProcessing();

        dataEvm = meas2.GetDataEvm(MeasurePin);
       

        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        

        

        // exercising raw readback here, center channel pow could be anything
        LogResult(localTMResult, centerPower,        level - 50,  level + 50,  MeasureLabel + " " + StringS("Meas 2 Center Chan Power"));
        LogResult(localTMResult, eutraUp,            -59,       -52,        MeasureLabel + " " + StringS("Meas 2 EUTRA UPPER DB"));     //-59, -50
        LogResult(localTMResult, eutraLow,           -59,       -52,        MeasureLabel + " " + StringS("Meas 2 EUTRA LOWER DB"));     //-59, -50
        
        LteRFMeasurement meas3(MeasureLabel);
        meas3.EnableEVMResult(false);
        meas3.EnableAclrEUTRAResult(false);
        meas3.EnablePowerResult(true);
        
        meas3.Prepare();
        meas3.StartMeasurement();
        meas3.StartProcessing();
        
        

        FloatM power =  meas3.GetEnvelopePower(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        LogResult(localTMResult, power,          -11.3, -9.0, MeasureLabel + " " + StringS("Power"));

        #ifdef APPS_CODE
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();

    }
    
    HUT(subTestHeader("LteMeasurement_TRIG"));
    APPS(TMResultM LteMeasurement_TRIG())
    {
        VSA.HW.ClearCalcs();
        SYS.DisconnectAll();
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_TRIG";
        
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1_qpsk_SourceFs_184320000_RefFs_11520000_ref1stBurst.urf");
        StringS waveName("lte_tdd_10MHz_rb1_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }

        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, level, wave, false, trig);

        LteRFMeasurement meas(MeasureLabel);
        meas.SetPins(MeasurePin);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()], RF_PERFORMANCE_HIGH_SNR);
        meas.SetCenterFrequency(frequency);
        meas.SignalDescribeFromWaveform(wave);
        
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_HIGH, 0.0);
        
        
        meas.EnableEVMResult(true);
        FloatS waveStart = 2e-3;
        FloatS waveDuration = 2e-3;
        meas.DemodSetTimeGate(waveStart-1e-6, waveDuration+2e-6);
        
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        meas.ACLRSetTimeGate(waveStart, waveDuration);
        
        meas.EnablePowerResult(true);
        meas.PowerSetTimeGate(waveStart, waveDuration);
        
        meas.EnableTimeDomainResult(true);
        meas.EnableConstellationResult(true);
        
        meas.Prepare();
        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG");
        
        VSA.HW.StartSource();
        meas.StartMeasurement();
        
        trig.Generate();
        meas.StartProcessing();
        
        
        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        meas.GetConstellation(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.15,       0.45,       MeasureLabel + " " + StringS("Data Evm"));
        LogResult(localTMResult, power,          -12, -10, MeasureLabel + " " + StringS("Power"));
        
        
        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);


        LogResult(localTMResult, centerPower,        -13.5,  -11.1,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, eutraUp,            -63,       -56,        MeasureLabel + " " + StringS("EUTRA UPPER DB"));
        LogResult(localTMResult, eutraLow,           -63,       -56,        MeasureLabel + " " + StringS("EUTRA LOWER DB"));
        LogResult(localTMResult, utra1Up,            -65,       -58,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -65,       -58,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));
        LogResult(localTMResult, utra2Up,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));
        LogResult(localTMResult, utra2Low,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));
        
        meas.PlotResults(MeasurePin);
        
        #ifdef APPS_CODE
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();
        
    }
    
    // Excercise the automatic time gate functions using newer waveform that has burst info
    HUT(subTestHeader("LteMeasurement_TRIG_2"));
    APPS(TMResultM LteMeasurement_TRIG_2())
    {
        VSA.HW.ClearCalcs();
        SYS.DisconnectAll();
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_TRIG_2";
        
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }

        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, level, wave, false, trig);

        LteRFMeasurement meas(MeasureLabel);
        meas.SetPins(MeasurePin);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()] + 3.0, RF_PERFORMANCE_HIGH_SNR);
        meas.SetCenterFrequency(frequency);
        meas.SignalDescribeFromWaveform(wave);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, true);
        meas.DemodSetSyncMode(LTE_SYNC_MODE::TRIGGERED_BURST);
        
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_HIGH, 1.5e-6);
        
        
        meas.EnableEVMResult(true);
        meas.DemodSetTimeGate(wave);
        
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        meas.ACLRSetTimeGate(wave);
        
        meas.EnablePowerResult(true);
        meas.PowerSetTimeGate(wave);
        
        meas.EnableTimeDomainResult(true);
        meas.EnableConstellationResult(true);
        
        meas.Prepare();
        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG");
        
        VSA.HW.StartSource();
        meas.StartMeasurement();
        
        trig.Generate();
        meas.WaitForCapture();
        meas.StartProcessing();
        
        
        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        meas.GetConstellation(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.15,       0.7,       MeasureLabel + " " + StringS("Data Evm")); // 0, 1
        LogResult(localTMResult, power,          -12, -9, MeasureLabel + " " + StringS("Power"));
        
        
        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);


        LogResult(localTMResult, centerPower,        -13.5,  -9,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, eutraUp,            -63,       -50,        MeasureLabel + " " + StringS("EUTRA UPPER DB"));
        LogResult(localTMResult, eutraLow,           -63,       -50,        MeasureLabel + " " + StringS("EUTRA LOWER DB"));
        LogResult(localTMResult, utra1Up,            -65,       -50,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -65,       -50,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));
        LogResult(localTMResult, utra2Up,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));   // -70, -58
        LogResult(localTMResult, utra2Low,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));  // -70, -58
        
        meas.PlotResults(MeasurePin);
        meas.Cleanup(true, false);
        
        #ifdef APPS_CODE
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();
    }
    /* //did not work had to comment out
    HUT(subTestHeader("LteMeasurement_TRIG_ENV"));
    APPS(TMResultM LteMeasurement_TRIG_ENV())
    {
        VSA.HW.ClearCalcs();
        SYS.DisconnectAll();
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "LteMeasurement_TRIG_ENV";
        
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1.8e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lteUplink_bw_10MHz_CP_NCP_RB_1_RBOffset_0_SF_4_TDD_UDC1_qpsk_SourceFs_184320000_RefFs_11520000_ref1stBurst.urf");
        StringS waveName("lte_tdd_10MHz_rb1_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }

        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, level, wave, false, trig);

        LteRFMeasurement meas(MeasureLabel);
        
        meas.SetPins(MeasurePin);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()], RF_PERFORMANCE_HIGH_SNR);
        meas.SetCenterFrequency(frequency);
        meas.SignalDescribeFromWaveform(wave);
        
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_ENVELOPE);
        meas.SetEnvelopeTrigger(level-10, DSP_TRIGGER_RISING, -10e-6);
        
        
        meas.EnableEVMResult(true);

        FloatS waveDuration = 2.1e-3; // 100us buffer
        FloatS waveStart = 0;
        meas.DemodSetTimeGate(waveStart, waveDuration);
        
        meas.EnableAclrEUTRAResult(true);
        meas.EnableAclrUTRA1Result(true);
        meas.EnableAclrUTRA2Result(true);
        meas.ACLRSetTimeGate(waveStart, waveDuration);
        
        meas.EnablePowerResult(true);
        meas.PowerSetTimeGate(waveStart, waveDuration);
        
        meas.EnableTimeDomainResult(true);
        meas.EnableConstellationResult(true);

        meas.Prepare();
        
        VSA.HW.StartSource();
        meas.StartMeasurement();
        
        trig.Generate();
        meas.WaitForCapture();
        meas.StartProcessing();
        
        
        FloatM power;
        power = meas.GetEnvelopePower(MeasurePin);
        
        if(!SYS.TesterSimulated())
        {
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power -= autoCfDb;
        }

        FloatM dataEvm         = meas.GetDataEvm(MeasurePin);

        meas.GetConstellation(MeasurePin);
        
        LogResult(localTMResult, dataEvm,        0.15,       0.45,       MeasureLabel + " " + StringS("Data Evm"));
        LogResult(localTMResult, power,          -12, -10, MeasureLabel + " " + StringS("Power"));
        
        
        FloatM centerPower = meas.GetAclrCenterChannelPower(MeasurePin);
        FloatM eutraUp = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, UPPER_CHANNEL);
        FloatM eutraLow = meas.GetAclrResult(MeasurePin, LTE_ACLR_EUTRA, LOWER_CHANNEL);
        FloatM utra1Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, UPPER_CHANNEL);
        FloatM utra1Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_1, LOWER_CHANNEL);
        FloatM utra2Up = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, UPPER_CHANNEL);
        FloatM utra2Low = meas.GetAclrResult(MeasurePin, LTE_ACLR_UTRA_2, LOWER_CHANNEL);


        LogResult(localTMResult, centerPower,        -13.5,  -11.1,  MeasureLabel + " " + StringS("Center Chan Power"));
        LogResult(localTMResult, eutraUp,            -63,       -56,        MeasureLabel + " " + StringS("EUTRA UPPER DB"));
        LogResult(localTMResult, eutraLow,           -63,       -56,        MeasureLabel + " " + StringS("EUTRA LOWER DB"));
        LogResult(localTMResult, utra1Up,            -65,       -58,        MeasureLabel + " " + StringS("UTRA 1 UPPER DB"));
        LogResult(localTMResult, utra1Low,            -65,       -58,        MeasureLabel + " " + StringS("UTRA 1 LOWER DB"));
        LogResult(localTMResult, utra2Up,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 UPPER DB"));
        LogResult(localTMResult, utra2Low,            -70,       -60,        MeasureLabel + " " + StringS("UTRA 2 LOWER DB"));
        
        meas.PlotResults(MeasurePin);
        meas.Cleanup();
        
        #ifdef APPS_CODE
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
        meas.Cleanup();
    }
    */
        
    //Restoring original active sites
    RunTime.SetActiveSites(allSites);
}

APPS(namespace)
HUT(TEST(Test_HarmonicMeasurements))
{
    HUT(PrintTestName());

    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));
    

    HUT(UnitTestSetupObjects setupObjects("RFSync"));
    
    HUT(subTestHeader("HarmMeasurement_LTE"));
    APPS(TMResultM HarmMeasurement_LTE())
    {
        TMResultM localTMResult = TM_PASS;
        StringS MeasureLabel = "HarmMeasurement_LTE";
        //================================================================================
        //                  Source Setup                
        //================================================================================
        PinM   SourcePin        = "RfSource";
        FloatS frequency        = 1e9;
        
        
        //================================================================================
        //                   Measure Setup                
        //================================================================================
        PinM    MeasurePin      = "RfMeasure";
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        FloatS level(-10);
        VSA.HW.SetSourcePowerMode(RF_POWER_AVERAGE);
        VSA.HW.SourceWaveform(SourcePin, frequency, level, wave, false);

        HarmonicRFMeasurement meas(MeasureLabel);

        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(-10);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE);
        meas.SetCalibrationMode(RF_DATA_CALIBRATED, false);
        meas.SetDynamicRangeEnhancement(1);
        

        meas.SignalDescribeFromWaveform(wave);

        meas.SetHarmonicNum(2);
        meas.EnablePowerResult(true);

        meas.Prepare();
        meas.StartMeasurement();

        meas.StartProcessing();

        FloatM power;
        power = meas.GetSpectrumPower(MeasurePin);
        
        LogResult(localTMResult, power,        -100.0,  level -40.0,  StringS("Harmonic 2"));
        
        meas.SetHarmonicNum(3);

        meas.Prepare();
        meas.StartMeasurement();
        meas.StartProcessing();
        power = meas.GetSpectrumPower(MeasurePin);
        
        LogResult(localTMResult, power,        -100.0,  level -40.0,  StringS("Harmonic 3"));
        
        meas.SetHarmonicNum(4);

        meas.Prepare();
        meas.StartMeasurement();
        meas.StartProcessing();
        power = meas.GetSpectrumPower(MeasurePin);
        
        LogResult(localTMResult, power,        -100.0,  level -40.0,  StringS("Harmonic 4"));
        
        meas.SetHarmonicNum(5);

        meas.Prepare();
        meas.StartMeasurement();
        meas.StartProcessing();
        power = meas.GetSpectrumPower(MeasurePin);
        
        LogResult(localTMResult, power,        -100.0,  level -40.0,  StringS("Harmonic 5"));

        #ifdef APPS_CODE
        
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << meas << std::endl;
        }
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    

    //Restoring original active sites
    RunTime.SetActiveSites(allSites);
}

APPS(namespace)
HUT(TEST(Test_RFSource))
{
    HUT(PrintTestName());

    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));

    HUT(UnitTestSetupObjects setupObjects("RFSync"));
    
    HUT(subTestHeader("Source_CW"));
    APPS(TMResultM Source_CW())
    {
        TMResultM localTMResult;

        StringS label("Source_CW");
        PinM SourcePin("RfSource");
        FloatS frequency(2e9);
        FloatM level(-5);
        FloatS maxLevel(-2);
        
        RFSource src(label);
        src.SetPins(SourcePin);
        src.SetSourceMode(RfSourceMode::CW);
        src.SetRangingMode(RF_PERFORMANCE_HIGH_LINEARITY);
        src.SetLevel(level, maxLevel);
        src.SetFrequency(frequency);
        
        src.Prepare();
        
        PinM MeasurePin("RfMeasure");
        FloatS loOffset(-250e6);
        FloatS sampleRate(3.2e6);
        FloatS samples(3200);
        UnsignedS avg(1);
        MeasureFilterCombo filters(900e6, 1e9, 400e6);
        
        VSA.HW.MeasureSetup(MeasurePin, level+3.0, frequency, loOffset, sampleRate, samples, avg, filters, -loOffset);
        VSA.HW.Measure(1s);
        auto power1 = VSA.HW.GetMeasureEnvelopePower();
        
        // second measure change level and frequency
        src.SetLevel(level - 5, maxLevel);
        src.SetFrequency(frequency + 50e6);
        src.UpdateRF();
        
        VSA.HW.MeasureSetup(MeasurePin, level+3.0, frequency + 50e6, loOffset, sampleRate, samples, avg, filters, -loOffset);
        VSA.HW.Measure(1s);
        auto power2 = VSA.HW.GetMeasureEnvelopePower();
        
        // change only level this time
        src.SetLevel(level - 10, maxLevel);
        src.UpdateRF();
        VSA.HW.Measure(1s);
        auto power3 = VSA.HW.GetMeasureEnvelopePower();
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));

        power1 -= autoCfDb;
        power2 -= autoCfDb;
        power3 -= autoCfDb;
        
        APPS(AnalyzerLink::SendTimeDomain("cw source hut", MeasurePin, RF_DATA_CALIBRATED, sampleRate);)
        
        LogResult(localTMResult, power1,        level-1 ,  level+1,  label + "_" + "Power");
        LogResult(localTMResult, power2,        level-6 ,  level+4,  label + "_" + "Power");
        LogResult(localTMResult, power3,        level-11 ,  level+9,  label + "_" + "Power");
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
    }
    
    HUT(subTestHeader("Source_MODULATED"));
    APPS(TMResultM Source_MODULATED())
    {
        TMResultM localTMResult;

        StringS label("Source_MODULATED");
        PinM SourcePin("RfSource");
        FloatS frequency(5e9);
        FloatS level(-10);
        
        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        
        RFSource src(label);
        src.Initialize();
        src.SetPins(SourcePin);
        src.SetWaveform(SourcePin, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.EnableIQCal(true);
        src.SetLevel(level);
        src.SetFrequency(frequency);
        
        src.Prepare();
        
        PinM MeasurePin("RfMeasure");
        LteRFMeasurement meas(label);
        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SignalDescribeFromWaveform(wave);
        
        meas.EnableEVMResult(true);
        meas.Prepare();
        
        src.StartBasebandSource();
       meas.StartMeasurement();
       meas.StartProcessing();
        src.StopBasebandSource();
       
       auto evm1 = meas.GetRmsEvmPercent(MeasurePin);
       
       LogResult(localTMResult, evm1,        0 ,  1,  label + "_" + "evm1");
       
       // make sure we can start the baseband again when it is free running
       // behaves differently then when triggered
       src.StartBasebandSource();
       meas.StartMeasurement();
       meas.StartProcessing();
       src.StopBasebandSource();
       
       auto evm2 = meas.GetRmsEvmPercent(MeasurePin);
       
       LogResult(localTMResult, evm2,        0 ,  1,  label + "_" + "evm2");
       
       meas.Cleanup();
       src.Cleanup();
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
        
        
    }

    HUT(subTestHeader("Source_MODULATED_EXT"));
    APPS(TMResultM Source_MODULATED_EXT())
    {
        TMResultM localTMResult;

        StringS label("Source_MOD_EXT");
        PinM SourcePin("RfSource");
        FloatS frequency(5e9);
        FloatS level(-10);
        
        StringS waveName("dot11be_ehtbeta_mcs13_bw320MHz_ltf4x_gi0p8us_fs390MHz_ref400MHz_seed1_298.4us_600us_cp40");
        StringS path = "./waveforms/" + waveName + ".urf";
        APPS(path = "../waveforms/" + waveName + ".urf";)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        wave.Plot();
        RFSource src(label);
        //src.Initialize();
        src.SetPins(SourcePin);
        src.SetBasebandSource(EXTERNAL_AWG);
        src.SetWaveform(SourcePin, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetLevel(level);
        src.SetFrequency(frequency);
        
        src.Prepare();
        src.StartBasebandSource();

        PinM MeasurePin("RfMeasure");
        FloatS loOffset(-450e6);
        FloatS sampleRate = wave.GetSampleRate();
        FloatS samples = wave.GetSamples();
        UnsignedS avg(1);
        MeasureFilterCombo filters(900e6, 1e9, 800e6);
        VSA.HW.MeasureSetup(MeasurePin, level + wave.GetPeakToAverage()[*ActiveSites.Begin()] , frequency, loOffset, sampleRate, samples, avg, filters, -loOffset);
        VSA.HW.Measure(1s);
        auto spec = VSA.HW.GetMeasurePowerSpectrum();
        auto results = spec.GetObw();
        auto bw = results.OccupiedBandwidth;
        
        auto env = VSA.HW.GetMeasureEnvelope();
        auto power = env.GetAveragePower();
        AnalyzerLink::SendTimeDomain("320MHz", MeasurePin, RF_DATA_CALIBRATED, sampleRate);
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        
        power -= autoCfDb;
        
        LogResult(localTMResult, bw,        300e6 ,  340e6,  label + "_" + "bandwidth");
        LogResult(localTMResult, power,        -14 ,  -12,  label + "_" + "power"); // wavefor is 50% DC, power should be -13
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
        
        
    }
    
    HUT(subTestHeader("Source_Trigger"));
    APPS(TMResultM Source_Trigger())
    {
        TMResultM localTMResult;
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS label("Source_Trigger");
        PinM SourcePin("RfSource");
        FloatS frequency(5e9);
        FloatS level(-10);
        
        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        
        RFSource src(label);
        src.SetPins(SourcePin);
        src.SetWaveform(SourcePin, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetLevel(level);
        src.SetFrequency(frequency);
        src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
        src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
        
        
        src.Prepare();
        
        PinM MeasurePin("RfMeasure");
        LteRFMeasurement meas(label);
        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SignalDescribeFromWaveform(wave);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0);
        
        meas.EnableEVMResult(true);
        meas.Prepare();
        
        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG", SYNC_REF_SOURCE_CPU);
        
        src.StartBasebandSource();
        meas.StartMeasurement();
        
        trig.Generate();
        meas.StartProcessing();
        
        auto evm = meas.GetRmsEvmPercent(MeasurePin);
        
        LogResult(localTMResult, evm,        0 ,  1,  label + "_" + "evm");
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
        
        
    }
    
    HUT(subTestHeader("Source_Trigger_2"));
    APPS(TMResultM Source_Trigger_2())
    {
        TMResultM localTMResult;

        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS label("Source_Trigger_2");
        PinM SourcePin("RfSource");
        FloatS frequency(5e9);
        FloatS level(-10);
        
        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        
        RFSource src(label);
        src.SetPins(SourcePin);
        src.SetWaveform(SourcePin, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetLevel(level);
        src.SetFrequency(frequency);
        src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
        src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
        src.SetSplitMode(true);
        src.SetLoops(8);
        src.EnableIQCal(true);
        
        src.Prepare(true);
        
        PinM MeasurePin("RfMeasure");
        LteRFMeasurement meas(label);
        meas.Initialize();
        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SignalDescribeFromWaveform(wave);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0);
        meas.SetDynamicRangeEnhancement(8);
        
        meas.EnableEVMResult(true);
        meas.EnablePowerResult(true);
        meas.Prepare();
        
        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG", SYNC_REF_SOURCE_CPU);
        
        src.StartBasebandSource();
        meas.StartMeasurement();
        
        trig.Generate();
        meas.WaitForCapture();
        FloatM power1 = meas.GetEnvelopePower(MeasurePin);
        
        src.StopBasebandSource();
        
        // make sure we can start the waveform again
        src.SetLevel(level - 10);
        src.UpdateRF();
        
        src.StartBasebandSource();
        meas.StartMeasurement();
        trig.Generate();
        
        meas.WaitForCapture();
        FloatM power2 = meas.GetEnvelopePower(MeasurePin);
        
        
        src.StopBasebandSource();
        src.Cleanup(true, true);
        
        meas.StartProcessing();
        
        auto evm = meas.GetRmsEvmPercent(MeasurePin);
        
        FloatM1D autocf;
        RF.ReadAutoCalLoadBoardFactors(SourcePin, MeasurePin, RF_AUTOCAL_THRU, frequency, autocf, UTL_VOID); 
        FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
        
        power1 -= autoCfDb;
        power2 -= autoCfDb;
        
        LogResult(localTMResult, power1,        -11 ,  -9,  label + "_" + "power1");      // -11.5, -9
        LogResult(localTMResult, power2,        -21 ,  -19,  label + "_" + "power2");     // -21.5, -19
        LogResult(localTMResult, evm,        0 ,  0.5,  label + "_" + "evm");                 // 0, 1
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
        
        
    }
    
    HUT(subTestHeader("Source_MULTI"));
    APPS(TMResultM Source_MULTI())
    {
        TMResultM localTMResult;
        
        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS label("Source_MULTI");
        PinM SourcePin("RfSource");
        FloatS frequency(5e9);
        FloatS level(-10);
        
        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }
        
        RFSource src(label);
        //src.Initialize();
        src.SetPins(SourcePin);
        src.SetWaveform(SourcePin, wave);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetLevel(level);
        src.SetFrequency(frequency);
        src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
        src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
        
        
        src.Prepare();
        
        PinM MeasurePin("RfMeasure");
        LteRFMeasurement meas(label);
        meas.SetPins(MeasurePin);
        meas.SetCenterFrequency(frequency);
        meas.SetReferenceLevel(level + wave.GetPeakToAverage()[*ActiveSites.Begin()]);
        meas.SignalDescribeFromWaveform(wave);
        meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
        meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, 0.0);
        
        meas.EnableEVMResult(true);
        meas.EnablePowerResult(true);
        meas.Prepare();
        
        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG", SYNC_REF_SOURCE_CPU);
        
        src.StartBasebandSource();
        meas.StartMeasurement();
        
        trig.Generate();
        
        meas.StartProcessing();
        
       src.SetLevel(level-10);
       src.Prepare();
       src.StartBasebandSource();
       meas.StartMeasurement();
       trig.Generate();
        
        
        auto power = meas.GetEnvelopePower(MeasurePin);
        
        auto evm = meas.GetRmsEvmPercent(MeasurePin);
        
        LogResult(localTMResult, evm,        0 ,  1,  StringS(label + "_" + "evm"));
        
        #ifdef APPS_CODE
            return localTMResult;
        #endif
        
        
    }
    //Restoring original active sites
    RunTime.SetActiveSites(allSites);
}

APPS(namespace)
HUT(TEST(Test_MeasureGroup))
{
    HUT(PrintTestName());

    // This test was designed to run in Single Site, will restore at the end of the test
    Sites allSites = ActiveSites;
    RunTime.SetActiveSites(SITE_1);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));
    

    HUT(UnitTestSetupObjects setupObjects("RFSync"));
    
    HUT(subTestHeader("MeasureGroup_Basic"));
    APPS(TMResultM MeasureGroup_Basic())
    {
        TMResultM localTMResult = TM_PASS;
        StringS TestLabel("GroupMeasureTest");
        std::vector<FloatS> freqs = { 1e9,  2e9,   3e9,   4e9,   5e9,  6e9  };
        std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }

        PinM Source("RfSource");
        FloatS initFreq(*freqs.begin());
        FloatM initLvl(*lvls.begin());
        RFSource src(TestLabel + "grpSrc");
        src.SetPins(Source);
        src.SetFrequency(initFreq);
        src.SetBasebandSource(SYSTEM_AWG);
        src.SetLevel(initLvl);
        src.SetLoops(2);
        src.SetWaveform(Source, wave);
        src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
        src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetSplitMode(true);
        src.SetWaveform(Source, wave);


        PinM Measure("RfMeasure");
        std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(TestLabel + msrNames[i]);
            meas.SetPins(Measure);
            meas.SetCenterFrequency(freqs[i]);
            FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
            meas.SetReferenceLevel(msrRange[*ActiveSites.Begin()]);
            meas.SetDynamicRangeEnhancement(1);
            meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
            FloatS msrTriggerDelay (0.0us);
            meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, msrTriggerDelay);
            

            meas.DemodSetTimeGate(wave);
            
            meas.EnableEVMResult(true);
            meas.EnableOverrangeResult(true);
            meas.EnablePowerResult(true);
            
            meas.SignalDescribeFromWaveform(wave);
        }

        MeasureGroup grp(TestLabel + "grpTest");
        grp.SetSourceSetup(TestLabel + "grpSrc");
        
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            grp.AddMeasureSetup( TestLabel + msrNames[i]);
        }

        grp.Prepare();
        grp.EnableSourceDynamicRangeEnhancement(false);
        grp.EnableMeasureDynamicRangeEnhancement(false);

        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG");
        
        for(int i = 0; i < grp.GetSize(); ++i)
        {
            grp.SourceUpdateRF(lvls[i], freqs[i]);
            grp.StartBaseband();
            grp.StartMeasurement();
            trig.Generate();
            grp.WaitForCapture();
            auto power1 = grp.GetEnvelopePower(Measure);

            grp.EnableSourceDynamicRangeEnhancement(true);
            grp.EnableMeasureDynamicRangeEnhancement(true);

            grp.SourceUpdateRF(lvls[i] - 2.0, freqs[i]);
            grp.StartBaseband();
            grp.StartMeasurement();
            trig.Generate();
            grp.WaitForCapture();
            auto power2 = grp.GetEnvelopePower(Measure);

            grp.StartProcessing();
            
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(Source, Measure, RF_AUTOCAL_THRU, freqs[i], autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power1 -= autoCfDb;
            power2 -= autoCfDb;
            
            LogResult(localTMResult, power1, lvls[i] -1.0, lvls[i] + 1.0, TestLabel + "_Power1_" + CONV.IntToString(i));    // -2.0, +2.0
            LogResult(localTMResult, power2, lvls[i] -3.0, lvls[i] -1.0, TestLabel + "_Power2_" + CONV.IntToString(i));     // -3.5, +2.0
            
            
            grp.MoveToNextSetup();
        }
        
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(TestLabel + msrNames[i]);
            auto evm = meas.GetRmsEvmPercent(Measure);
            
            LogResult(localTMResult, evm, 0.0, 1.0, TestLabel + msrNames[i] + "_EVM");
        }
        

        #ifdef APPS_CODE
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    
    HUT(subTestHeader("MeasureGroup_withIqCal"));
    APPS(TMResultM MeasureGroup_IqCalc())
    {
        TMResultM localTMResult = TM_PASS;
        StringS TestLabel("GroupMeasureTestwIq");
        std::vector<FloatS> freqs = { 2.4e9,  2.35e9,   2.25e9,   2.45e9,   2.55e9,  2.59e9  };
        std::vector<FloatM> lvls =  { 0.0, -5.0, -10.0, -15.0, -20.0, -30.0 };

        CpuTriggerSource trig("SystemTrigger1", "LOOP_TRIG");

        StringS urfName("lte-ul_fdd_10MHz_cell0_rb50_rboff0_seed1_ncp_filt-wide_fs76.8MHz_ref9.6MHz.urf");
        StringS waveName("lte_fdd_10MHz_rb50_rboff0_ncp");
        StringS path = "./waveforms/" + urfName;
        APPS(path = "../waveforms/" + urfName;)

        RfModulation::RfWaveformInfo wave(waveName);
        // only load once per unit test run
        if(!wave.IsWaveformLoaded()) {
            wave.LoadWaveform(path);
        }

        PinM Source("RfSource");
        FloatS initFreq(*freqs.begin());
        FloatM initLvl(*lvls.begin());
        RFSource src(TestLabel + "grpSrc");
        src.SetPins(Source);
        src.SetFrequency(initFreq);
        src.SetBasebandSource(SYSTEM_AWG);
        src.SetLevel(initLvl);
        src.SetLoops(2);
        src.SetWaveform(Source, wave);
        src.SetTriggerMode(SourceTriggerMode::TRIGGER_BUS);
        src.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING);
        src.SetSourceMode(RfSourceMode::MODULATED);
        src.SetSplitMode(true);
        src.SetWaveform(Source, wave);
        src.EnableIQCal(true);


        PinM Measure("RfMeasure");
        std::vector<StringS> msrNames = { "grpMsr_0", "grpMsr_1", "grpMsr_2", "grpMsr_3", "grpMsr_4", "grpMsr_5"};
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(TestLabel + msrNames[i]);
            meas.SetPins(Measure);
            meas.SetCenterFrequency(freqs[i]);
            FloatM msrRange (lvls[i] + wave.GetPeakToAverage() + 3.0);
            meas.SetReferenceLevel(msrRange[*ActiveSites.Begin()]);
            meas.SetDynamicRangeEnhancement(1);
            meas.SetTriggerMode(MeasureTriggerMode::TRIGGER_BUS);
            FloatS msrTriggerDelay (0.0us);
            meas.SetSyncBusTrigger("LOOP_TRIG", DSP_TRIGGER_RISING, msrTriggerDelay);
            

            meas.DemodSetTimeGate(wave);
            
            meas.EnableEVMResult(true);
            meas.EnableOverrangeResult(true);
            meas.EnablePowerResult(true);
            
            meas.SignalDescribeFromWaveform(wave);
        }

        MeasureGroup grp(TestLabel + "grpTest");
        grp.SetSourceSetup(TestLabel + "grpSrc");
        
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            grp.AddMeasureSetup( TestLabel + msrNames[i]);
        }

        grp.Prepare();
        grp.EnableSourceDynamicRangeEnhancement(false);
        grp.EnableMeasureDynamicRangeEnhancement(false);

        SYS.ConnectSyncRef("SystemTrigger1", "LOOP_TRIG");
        
        for(int i = 0; i < grp.GetSize(); ++i)
        {
            grp.SourceUpdateRF(lvls[i], freqs[i]);
            grp.StartBaseband();
            grp.StartMeasurement();
            trig.Generate();
            grp.WaitForCapture();
            auto power1 = grp.GetEnvelopePower(Measure);

            grp.EnableSourceDynamicRangeEnhancement(true);
            grp.EnableMeasureDynamicRangeEnhancement(true);

            grp.SourceUpdateRF(lvls[i] - 2.0, freqs[i]);
            grp.StartBaseband();
            grp.StartMeasurement();
            trig.Generate();
            grp.WaitForCapture();
            auto power2 = grp.GetEnvelopePower(Measure);

            grp.StartProcessing();
            
            FloatM1D autocf;
            RF.ReadAutoCalLoadBoardFactors(Source, Measure, RF_AUTOCAL_THRU, freqs[i], autocf, UTL_VOID); 
            FloatM autoCfDb =  20*MATH.Log(MATH.Sqrt(autocf[2]*autocf[2] + autocf[3]*autocf[3]));
            
            power1 -= autoCfDb;
            power2 -= autoCfDb;
            
            LogResult(localTMResult, power1, lvls[i] -1.0, lvls[i] + 1.0, TestLabel + "_Power1_" + CONV.IntToString(i));
            LogResult(localTMResult, power2, lvls[i] -3.0, lvls[i] -1.0, TestLabel + "_Power2_" + CONV.IntToString(i));
            
            
            grp.MoveToNextSetup();
        }
        
        
        for(int i = 0; i < msrNames.size(); ++i)
        {
            LteRFMeasurement meas(TestLabel + msrNames[i]);
            auto evm = meas.GetRmsEvmPercent(Measure);
            
            LogResult(localTMResult, evm, 0.0, 1.0, TestLabel + msrNames[i] + "_EVM");
        }
        
        
        // the initial frequecy is the frequency on which the Iq Calibration was performed and should match the first frequency in the freqs vector
        // if it does not match, the Iq Calibration was not performed correctly or the MeasureGroup was not set up correctly.
        // This is a basic check to ensure that the Iq Calibration is working as expected.
        FloatS retrievedInitFreq = grp.GetInitFrequency();
        if (retrievedInitFreq != initFreq)
        {
            localTMResult = TM_FAIL;
            std::cout<< "Test_MeasureGroupWithIqCal:: Initial frequency mismatch. Expected: " + CONV.FloatToString(initFreq) + ", Retrieved: " + CONV.FloatToString(retrievedInitFreq) << std::endl;
        
        }

        #ifdef APPS_CODE
        return localTMResult;
        #endif
        
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }
    
    //Restoring original active sites
    RunTime.SetActiveSites(allSites);
}




APPS(namespace)
HUT(TEST(Test_BasicWlanSourceAndMeasure))
{
    HUT(PrintTestName());

    // HUT Description:
    //This HUT uses 2 SITES (one at a time) and tests the capability of having the last site (SITE_2) in the Adapter Board to be disabled in the first run without affecting the measurements at the other sites (SITE_1).
    //To focus on the main issue, we leave IQCal turned off, so the expected EVM at SITE_1 is a bit higher than usual but we still get the signal (~-25dB) and the expected EVM at SITE_2 is bad due to the disabled site (above 0dB).

    //This is a multisite HUT, so we need to enforce all Loaded Sites in the Autocal LB are active, before connecting the AutoCal LB.
    SitesContext cxt(LOADED_SITES_TYPE);
    HUT(VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU)));
    
    HUT(UnitTestSetupObjects setupObjects("RFSync"));

    HUT(subTestHeader("BasicWlanSourceAndMeasureEvm"));
    APPS(TMResultM BasicWlanSourceAndMeasureEvm())
    {
        TMResultM localTMResult = TM_PASS;
        bool anyTestFailed = false;
        StringS MeasureLabel = "BasicWlanSourceAndMeasureEvm";
        CpuTriggerSource trigger("SystemTrigger1", "LOOP_TRIG");
        PinM SourcePin  = "RfSource";
        PinM MeasurePin = "RfMeasure";
        
        //Waveform paths
        StringS urfWaveName = "dot11ax_hesu_mcs11_bw160MHz_ltf2x_gi0p8us_fs250MHz_ref160MHz_seed1_84us_84us_cp40_ModifiedDutyCycle.urf";
        StringS wavePath = "./waveforms/" + urfWaveName; 
        APPS(wavePath = SYS.GetProgramPath() +"../" + wavePath + urfWaveName;)

        StringS waveID = "myWvf_WlanWave";

        BasicRfWaveform data;
        data.LoadFromFile(waveID, wavePath);

        FloatM1D refArray;
        VSA.Math.InterleaveComplex(data.iArray, data.qArray, refArray);
        IntS DigN = data.bbSamples*2;
        FloatS  sampleRate = data.bbSampleRate;
        FloatS  measSampleRate = sampleRate;
        
        WlanCalc mcalc(waveID, MeasurePin); 
        mcalc.DemodEnable(true); 
        mcalc.DemodSetSynchronizationMode(DOT11_FREE_RUN);
        mcalc.SignalSetSampleRate(sampleRate);
        mcalc.SignalSetPpduFormat(HE_SU); 
        mcalc.SignalSetBandwidth(BW_160);
        mcalc.SignalSetDataCyclicPrefix(CP_1_16TH);
        mcalc.SignalSetLtfLegnth(HE_LTF_2X); 
        mcalc.DemodLoadReferenceData(refArray, measSampleRate, true);
        mcalc.DemodSetMagTracking(false);
        mcalc.DemodSetPhaseTracking(true);
        mcalc.DemodSetTimingTracking(false);
        mcalc.DemodEnableEvmVsSymbolResult(false);
        mcalc.DemodEnableConstellationResult(false);
        mcalc.DemodEnableChannelMagResponseResult(false);
        mcalc.DemodEnableMeasuredTimeDomainResult(false);
        mcalc.DemodEnablePilotMagVsSymbolResult(false);
        mcalc.DemodEnablePilotPhaseVsSymbolResult(false);
        
        WlanResults mresults(waveID, MeasurePin);
        mresults.SetDataTimeOut(1s);

        FloatS frequency(2.4GHz);
        FloatS level(0);
        FloatS LOOffset= -250MHz;
        UnsignedS utpAverages(1);
        FloatS digFilter(900MHz);
        FloatS ifFilter(1000MHz);
        FloatS digLO(MATH.Abs(LOOffset));

        VSA.HW.SetBasebandHardware(SYSTEM_AWG);
        VSA.HW.SetMeasureTimeDomainCorrection(true);
        VSA.HW.SetSourceSplitMode(true);
        VSA.HW.SetSourcePowerMode(RF_POWER_PEAK);
        
        //This emulates SITE_2 being deactivated by the user in BinTool (or a bad part flagged at SITE_2)
        //only SITE_1 is active (the last site is deactivated)
        // Do not remove this line, this tests the fix for SPR193114 where SITE_1 can be tested normally by making sure SITE_2 is not active by the time we 
        //are sourcing a waveform that will need to be 'resized' with zeros and using the overloaded API that relies on the waveform object.
        RunTime.SetActiveSites(SITE_1);

        //Because we are using the Autocal LB, we need to "serialize" multisite tests by running one site at a time (source-measure). 
        //For this HUT we only need to run SITE_1 (the last site is deactivated) since we need to make sure the data is sourced and measured correctly on 
        //all sites, even if one of them is deactivated (in this case, the last site) and to make sure that by having some sites deactivated, that will not interfere 
        //with the results for the active sites.
        //For each site we run the source->measure, we need to make sure the active site is the one we are running the test for, and connect the Autocal LB. In this case, the site
        //we want to run is the latest site we made active above (SITE_1), so no need to enforce the same active site here again.
        VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU));
        
        // #### SITE_1 Active Begin ####
        //
        //We need to source with SITE_1 active and SITE_2 disabled
        VSA.HW.SourceWaveform(SourcePin,waveID,data,frequency,level,true,trigger,1);

        StringS setup("rfSetup");
        RF.DefineSetup(setup, MeasurePin, RF_MEASURE);
        RF.ResolveSetup(setup);
        RF.SelectSetup(setup);
        RF.SetDigitizer(MeasurePin, measSampleRate, DigN, digFilter, RF_HIGH_PRECISION, utpAverages,RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
        RF.SetMeasureUser(MeasurePin, RF_SCALAR, level+data.bbPeakToAverage, frequency, LOOffset, RF_FILTER_LOW_PASS,1GHz, 400MHz, RF_PERFORMANCE_HIGH_SNR);
        trigger.ExecBeforeMeasurePrepare(MeasurePin);
        RF.Prepare();
        trigger.ExecAfterMeasurePrepare(MeasurePin);
        RF.SetTimeout(1s);

        VSA.HW.StartSource();
        RF.StartMeasure(MeasurePin);
        trigger.Generate();
        RF.Wait(MeasurePin);

        VSA.HW.StartCalcs(mcalc, RF_DATA_CALIBRATED, UTL_VOID);
        FloatM resultValue = mresults.DemodGetRmsEvmDb();
        //Check results
        FloatM highLimit = -25.0;
        FloatM lowLimit = -100.0;
        //std::cout<< "EVM_SITE1Active_Site2Deactivated : "<< resultValue <<std::endl;
        LogResult(localTMResult, resultValue, lowLimit,  highLimit,  StringS("EVM_SITE1Active_Site2Deactivated"));
        if(localTMResult == TM_FAIL) anyTestFailed = true;
        //FYI... Apparently SetActiveSites() resets the TMResultM variable, so we need to keep track of it in a boolean.
        // #### end of SITE_1 ####

        // #### SITE_2 Active Begin ####
        //
        //Now let's check the EVM for SITE_2 active and SITE_1 deactivated (EVM for SITE_2 should be poor/high)
        RunTime.SetActiveSites(SITE_2);
        VERBOSE(RF.ConnectAutoCalLoadBoard("RfSource", "RfMeasure", RF_AUTOCAL_THRU));

        RF.DefineSetup(setup, MeasurePin, RF_MEASURE);
        RF.ResolveSetup(setup);
        RF.SelectSetup(setup);
        RF.SetDigitizer(MeasurePin, measSampleRate, DigN, digFilter, RF_HIGH_PRECISION, utpAverages,RF_AVERAGE_UTP, 1, MATH.Abs(digLO), RF_LO_FREQUENCY, digLO);
        RF.SetMeasureUser(MeasurePin, RF_SCALAR, level+data.bbPeakToAverage, frequency, LOOffset, RF_FILTER_LOW_PASS,1GHz, 400MHz, RF_PERFORMANCE_HIGH_SNR);
        trigger.ExecBeforeMeasurePrepare(MeasurePin);
        RF.Prepare();
        trigger.ExecAfterMeasurePrepare(MeasurePin);
        RF.SetTimeout(50s);

        VSA.HW.StartSource();
        RF.StartMeasure(MeasurePin);
        trigger.Generate();
        RF.Wait(MeasurePin);

        VSA.HW.StartCalcs(mcalc, RF_DATA_CALIBRATED, UTL_VOID);
        resultValue = mresults.DemodGetRmsEvmDb();
        //Check results
        highLimit = +5.0;
        lowLimit  = -5.0;
        LogResult(localTMResult, resultValue, lowLimit,  highLimit,  StringS("EVM_Site1Deactivated_Site2Active"));
        if(localTMResult == TM_FAIL) anyTestFailed = true;
        // #### end of SITE_2 ####

        //Please do not remove lines below!
        if(anyTestFailed) localTMResult = TM_FAIL;

        #ifdef APPS_CODE
        if(localTMResult.AnyEqual(TM_FAIL))
        {
            std::cout << "resultValue" << std::endl;
            resultValue.Print();
        }
        return localTMResult;
        #endif
        
        #ifdef HUT_CODE
        CHECK(localTMResult == TM_PASS);
        #endif
    }    
}



#ifdef HUT_CODE
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Clean up after hut
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
TEST(CleanUP)
{
    PrintTestName();

    if (AutoCalLoadboardOpened)
    {
        VERBOSE(RF.CloseAutoCalLoadBoard(false));
        AutoCalLoadboardOpened = false;
    }
 
    // Set ExtendedValidation back to false
    setExtendedValidation(false);
}
#endif
