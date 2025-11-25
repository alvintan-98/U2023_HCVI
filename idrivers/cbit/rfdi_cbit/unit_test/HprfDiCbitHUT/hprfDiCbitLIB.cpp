//-----------------------------------------------------------------------------
// hprfDiCbitLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the read functionality of the hprf_di driver.
//-----------------------------------------------------------------------------

#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include <sys/utsname.h>
#include "config/xseries_hprf_di/unit_test/unitTestDebug.h"
#include "unit_test_plus_plus/CheckMacros.h"

#define wait 0

//-----------------------------------------------------------------------------
// Support functions and pins
//-----------------------------------------------------------------------------
namespace {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
    
    class SiteSetRestore {
        public:
            SiteSetRestore(Sites site) {
                SavedSites = ActiveSites;
                RunTime.SetActiveSites(site);
                if (verboseLevel() >= 1)
                    std::cout << "ActiveSites " << ActiveSites << std::endl;
            }
    
            ~SiteSetRestore() {
                RunTime.SetActiveSites(SavedSites);
                if (verboseLevel() >= 1)
                    std::cout << "~SiteSetRestore ActiveSites: " << ActiveSites << std::endl;
            }
    
        private:
            Sites SavedSites;
    };
    
    // HUT globals
    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin31("pin31");
    PinML pin32("pin32");
    
    PinML allCbitPins("allPins");
    PinML allCbitPinsReverse("allPinsReverse");
    PinML group7("sharedPG_7");
    PinML oddPins("pin1+pin3+pin5+pin7+pin9+pin11+pin13+pin15+pin17+pin19+pin21+pin23+pin25+pin27+pin29+pin31");
    PinML evenPins("pin2+pin4+pin6+pin8+pin10+pin12+pin14+pin16+pin18+pin20+pin22+pin24+pin26+pin28+pin30+pin32");
    PinML fewOdds("pin1+pin3+pin5+pin7");
    PinML subSet("pin1+pin3+pin5+pin7+pin2+pin4+pin6+pin8");
    PinML emptyPins("");
    
    PinM  pinOne("pin1");    // same as pin1, except it's a pinM
    PinM  pinTwo("pin2");
    PinM  pinThirtyOne("pin31");
    PinM  pinThirtyTwo("pin32");
    
    struct MultiPinStruct{
        std::string subTestName;
        std::string pinsToClose;
        std::string affectedPins;
    };
    typedef std::list<MultiPinStruct> MultiPinStructList;
    
    struct BitMaskStruct{
        std::string subTestName;
        PinML pinsToClose;
        PinML readPins;
        UnsignedM expected;
    };
    typedef std::list<BitMaskStruct> BitMaskStructList;
}

TEST(LoadBoardCheck)
{
    PrintTestName();

    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1822, 0, 255)+UT_LoadBoard(974, 1822, 0, 255))); // needed loadboard UILB_DI 979-1822 TODO: remove loadboard 974
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Setup Information
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// This must be the second test and can not be bypassed
TEST(SetupHUT)
{
    PrintTestName();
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
    }
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        std::cout <<   "Verbose Level = " << verboseLvl << std::endl;
    }

    SetUnitTestCheckAdvisory(true);
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// API Test Suite
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

TEST(TesterBoardInfo)
{
    PrintTestName();
    BoolS isSlotValid(true);
    BoardInfoStruct info;
    VERBOSE(info = SYS.TesterBoardInfo(TESTHEAD_CRATE,232,isSlotValid));
    VERBOSE_CHECK_EQUAL(true, isSlotValid.GetScalarValue());
    std::cout <<"Prefix: " << info.Prefix << " Part number: " << info.PartNumber << " Variation: " << info.Variation 
        << " Revision: " << info.Revision << " Part Name: " << info.PartName << std::endl;
}

TEST(GetHardwareType)
{
    PrintTestName();
    BoolS isSlotValid(true);
    StringS1D hardwaretype;
    VERBOSE(hardwaretype = SYS.GetHardwareType(232,isSlotValid));
    
    VERBOSE_CHECK_EQUAL(true, isSlotValid.GetScalarValue());
    VERBOSE_CHECK_EQUAL(   2, hardwaretype.GetSize());
    VERBOSE_CHECK_EQUAL(true, hardwaretype.AnyEqual("THOR_RF"));
    VERBOSE_CHECK_EQUAL(true, hardwaretype.AnyEqual("HPRFDICBIT"));
}

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Input Status Test Suite
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//Simple Pin Test
//Test the MSB and LSB pins
TEST(PinMTest)
{

    PrintTestName();
    {
        subTestHeader("Open All", 1);
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {//Pin 1 test
        subTestHeader("Close Pin 1", 1);
        CBIT.Close(pin1);
        BoolM statusM(true);
        CBIT.ReadBooleanStatus(pinOne,statusM,statusM);
        VERBOSE_CHECK_EQUAL(pinOne, true, statusM);
        BoolM1D statusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins-(pin1+pin2),statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins-(pin1+pin2), false, statusM1D);
        
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {//Pin 2 test
        subTestHeader("Close Pin 2", 1);
        CBIT.Close(pin2);
        BoolM statusM(true);
        CBIT.ReadBooleanStatus(pinTwo,statusM,statusM);
        VERBOSE_CHECK_EQUAL(pinTwo, true, statusM);
        BoolM1D statusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins-(pin1+pin2),statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins-(pin1+pin2), false, statusM1D);
        
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {//Pin 31 test
        subTestHeader("Close Pin 31", 1);
        CBIT.Close(pin31);
        BoolM statusM(true);
        CBIT.ReadBooleanStatus(pinThirtyOne,statusM,statusM);
        VERBOSE_CHECK_EQUAL(pinThirtyOne, true, statusM);
        BoolM1D statusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins-(pin31+pin32),statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins-(pin31+pin32), false, statusM1D);
        
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {//Pin 32 test
        subTestHeader("Close Pin 32", 1);    
        CBIT.Close(pin32);
        BoolM statusM(true);
        CBIT.ReadBooleanStatus(pinThirtyTwo,statusM,statusM);
        VERBOSE_CHECK_EQUAL(pinThirtyTwo, true, statusM);
        BoolM1D statusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins-(pin31+pin32),statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins-(pin31+pin32), false, statusM1D);
    }
    {
        subTestHeader("All Open", 1);
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }   
}

//Complex Pin Test
//Test pins as defined in the list below
TEST(MultiPinTest)
{
    PrintTestName();  
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    
    MultiPinStructList TestPins = {
    //  Test Name           Pins to close                       Pins that will read back closed
        {"LowerOdds",       ("pin1+pin3+pin5+pin7"),            ("pin1+pin3+pin5+pin7+pin2+pin4+pin6+pin8")},
        {"HighAndLow",      ("pin1+pin3+pin29+pin31"),          ("pin1+pin3+pin29+pin31+pin2+pin4+pin30+pin32")},
        {"SpreadOut",       ("pin8+pin15+pin22"),               ("pin8+pin15+pin22+pin7+pin16+pin21")},
        {"BothBitsInAPair", ("pin9+pin12+pin13+pin14+pin24"),   ("pin9+pin12+pin13+pin14+pin24+pin10+pin11+pin23")},
        {"UpperEvens",      ("pin32+pin30+pin28+pin26"),        ("pin32+pin30+pin28+pin26+pin31+pin29+pin27+pin25")}
    };
    for(MultiPinStructList::iterator itr = TestPins.begin(); itr != TestPins.end(); ++itr)
    {
        subTestHeader(itr->subTestName, 1);

        PinML pinsToClose(itr->pinsToClose.c_str());
        PinML affectedPins(itr->affectedPins.c_str());

        CBIT.Close(pinsToClose);
        BoolM1D Teststatus(affectedPins.GetNumPins(), true);
        CBIT.ReadBooleanStatus(affectedPins,Teststatus,Teststatus);
        VERBOSE_CHECK_EQUAL(affectedPins, true, Teststatus);
        
        BoolM1D statusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins-(affectedPins),statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins-(affectedPins), false, statusM1D);
        
        for(int i = 0; i < allCbitPins.GetNumPins(); ++i){
            BoolM statusM(true);
            bool expected = false;
            PinM currentPin = allCbitPins[i];
            if(isSim()){
                if(pinsToClose.HasIntersection(PinML(currentPin)))
                    expected = true;
            }else{  //hardware
                if(affectedPins.HasIntersection(PinML(currentPin)))
                    expected = true;
            }
            CBIT.ReadBooleanStatus(currentPin,statusM,CBIT.GetBooleanStatus(currentPin));
            VERBOSE_CHECK_EQUAL(currentPin, expected, statusM);
        }
        
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
}

//Simple bitmask test
TEST(StatusBitMask)
{
    PrintTestName();
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {
        CBIT.Close(fewOdds);
        UnsignedM statMask(0x00000000);
        CBIT.ReadUnsignedStatus(allCbitPins,statMask,0xFF000000);
        VERBOSE_CHECK_EQUAL(allCbitPins, 0xFF000000, statMask);
    
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
}

//Complex Bitmask Test
//Test pins based on the List below
TEST(StatusBitMaskMSB)
{
    PrintTestName();  
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    
    BitMaskStructList TestPins = {
    //  |<---                                   Inputs                                                                 --->||<---   Outputs   --->|
    //  Test Name               Pins to close           Read Back Pins                                                      Expected Result
        {"Ascending",           PinML("pin32"),         allCbitPins,                                                        UnsignedM(0x00000003)},
        {"Descending",          PinML("pin32"),         allCbitPinsReverse,                                                 UnsignedM(0xC0000000)},
        {"UpperDescending",     PinML("pin32"),         PinML("pin32+pin31+pin30+pin29+pin28+pin27+pin26+pin25+pin24"),     UnsignedM(0x00000180)},
        {"UpperAscending",      PinML("pin32"),         PinML("pin24+pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32"),     UnsignedM(0x00000003)},
        {"Pin24",               PinML("pin32"),         PinML("pin24"),                                                     UnsignedM(0x00000000)},
        {"Stress Test Failure", PinML("sharedpin113+sharedpin114+sharedpin119+sharedpin121+sharedpin124+sharedpin128"), group7, UnsignedM(0x0000c3f3)},
        {"Pin32",               PinML("pin32"),         PinML("pin32"),                                                     UnsignedM(0x00000001)}
    };
    for(BitMaskStructList::iterator itr = TestPins.begin(); itr != TestPins.end(); ++itr)
    {
        subTestHeader(itr->subTestName, 1);
        
        CBIT.Close(itr->pinsToClose);
        UnsignedM statMask(0x00000000);
        CBIT.ReadUnsignedStatus(itr->readPins,statMask,itr->expected);
        VERBOSE_CHECK_EQUAL(itr->readPins, itr->expected, statMask);
    
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
}

//Simple cache test
//Test to see if the cashe is up to date and reading the corect value
TEST(CacheUpdate)
{
    PrintTestName();  

    {
        subTestHeader("Open All", 1);
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    {
        subTestHeader("Close All", 1);
        CBIT.Close(allCbitPins);
        BREAKPOINT("AfterTest", "CacheUpdate1", 1);//breakpoint for debugging failures
        BoolM1D statusM1D(allCbitPins.GetNumPins(), true);
        CBIT.ReadBooleanStatus(allCbitPins,statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, true, statusM1D);
    }
    {
        subTestHeader("Open odd", 1);
        CBIT.Open(oddPins);
        BoolM1D statusM1D = CBIT.GetBooleanStatus(oddPins);
        VERBOSE_CHECK_EQUAL(oddPins, false, statusM1D);
    }
    {   
        subTestHeader("Get Even", 1);
        BoolM1D statusM1D = CBIT.GetBooleanStatus(evenPins);
        VERBOSE_CHECK_EQUAL(evenPins, true, statusM1D);
    }
    {    
        subTestHeader("Read All", 1);
        BoolM1D statusM1D(allCbitPins.GetNumPins(), true);
        CBIT.ReadBooleanStatus(allCbitPins,statusM1D,statusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, true, statusM1D);
    }
    {    
        subTestHeader("Get Odd", 1);
        BoolM1D statusM1D = CBIT.GetBooleanStatus(oddPins);
        VERBOSE_CHECK_EQUAL(oddPins, false, statusM1D);
    }
    {    
        subTestHeader("Get Even", 1);
        BoolM1D statusM1D = CBIT.GetBooleanStatus(evenPins);
        VERBOSE_CHECK_EQUAL(evenPins, true, statusM1D);
    }
    {   
        subTestHeader("Open All", 1);
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        BREAKPOINT("AfterTest", "CacheUpdate1", 1);//breakpoint for debugging failures
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
        BREAKPOINT("AfterTest", "CacheUpdate2", 1);//breakpoint for debugging failures
    }
}

//Stress test
//designed to see if there is enough delay
//between write and read opperations
TEST(ReadStressTest)
{
    PrintTestName();
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    
    // Get Seed value
    unsigned int seed = intVar("StressTestSeed", 0);
    if (seed == 0) {
        seed = std::time(0);
    }
    std::srand(seed);
    
    // Get TestPins
    std::string testPins = stringVar("StressTestPins", "sharedPG_7");
    PinML stressTestPins(testPins.c_str());
    
    // Get Delay
    double timeDelay = floatVar("StressTestDelay", 1.0);
    
    BoolM1D ReadBack(stressTestPins.GetNumPins(), false);
    BoolM1D ReadBackConfirm(stressTestPins.GetNumPins(), false);

    std::cout << "Random Seed: " << seed
	      << ", TestPins: " << stressTestPins
	      << ", TimeDelay: " << timeDelay << std::endl;

    {
        subTestHeader("Stress Test", 1);
        SiteSetRestore testSite(ActiveSites.GetLargestSite());
        UnsignedM randVal(0);
        for(int i=0; i < 100; ++i){
            randVal = (rand() % 0xFFFF);
            CBIT.Set(stressTestPins, randVal);
            if(i>90)
                std::cout<< "rand Value: " << std::hex << randVal << std::dec << std::endl;
        }
        
        CBIT.ReadBooleanStatus(stressTestPins,ReadBack,ReadBack);
        BoolM1D statusM1D = CBIT.GetBooleanStatus(stressTestPins);
        for(int i=0; i < statusM1D.GetSize()-1; i+=2){
            if(statusM1D[i]!=statusM1D[i+1]){
                statusM1D.SetValue(i,true);
                statusM1D.SetValue(i+1,true);
            }
        }
        VERBOSE_CHECK_EQUAL(stressTestPins, statusM1D, (isSim() ? statusM1D : ReadBack));
        
        subTestHeader("Confirmation", 1);
        TIME.Wait(timeDelay);
        CBIT.ReadBooleanStatus(stressTestPins,ReadBackConfirm,ReadBackConfirm);
        VERBOSE_CHECK_EQUAL(stressTestPins, statusM1D, (isSim() ? statusM1D : ReadBackConfirm));
    }

    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
}

TEST(GDT_Test){
    PrintTestName();
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
    PinML pair1("pin1+pin2");
    PinML pair2("pin31+pin32");
    PinML pinPairs(pair1+pair2);
    {
        subTestHeader("Both pairs of pins should read back open", 1);
        BREAKPOINT("GDT", "Both pairs of pins should read back open", 1);//breakpoint for debugging
        subTestHeader("pin1 has been closed, expect pin2 to read closed", 1);
        CBIT.Close("pin1");
        BREAKPOINT("GDT", "pin1 has been closed, expect pin2 to read closed, but have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin32 has been closed, expect pin31 to read closed", 1);
        CBIT.Set(pinPairs,"pin32");
        BREAKPOINT("GDT", "pin32 has been closed, expect pin31 to read closed, but have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin2 and pin31 have been closed, expect pin1 and pin32 to read closed", 1);
        CBIT.Set(pinPairs,0x6);
        BREAKPOINT("GDT", "pin2 and pin31 have been closed, expect pin1 and pin32 to read closed, but have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin1 and pin2 have been closed", 1);
        CBIT.Set(pinPairs,0xc);
        BREAKPOINT("GDT", "pin1 and pin2 have been closed", 1);//breakpoint for debugging
        subTestHeader("pin31 and pin32 have been closed", 1);
        CBIT.Set(pinPairs,0x3);
        BREAKPOINT("GDT", "pin31 and pin32 have been closed", 1);//breakpoint for debugging
        subTestHeader("All pins have been Closed", 1);
        CBIT.Close(pinPairs);
        BREAKPOINT("GDT", "All pins have been Closed", 1);//breakpoint for debugging

        //Active Site
        subTestHeader("pin1 and pin2 have been open on one site only(one Active site)", 1);
        {
            SiteSetRestore testSite(ActiveSites.GetLargestSite());
            CBIT.Open("pin1+pin2");
        }
        BREAKPOINT("GDT", "pin1 and pin2 have been open on one site only(one Active site)", 1);//breakpoint for debugging
        subTestHeader("pin1 has been opened, expect all pins to read back closed", 1);
        CBIT.Set(pinPairs,0x7);
        BREAKPOINT("GDT", "pin1 has been opened, expect all pins to read back closed, but pin1 should have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin2 has been opened, expect all pins to read back closed", 1);
        CBIT.Set(pinPairs,0xb);
        BREAKPOINT("GDT", "pin2 has been opened, expect all pins to read back closed, but pin2 should have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin31 has been opened, expect all pins to read back closed", 1);
        CBIT.Set(pinPairs,0xd);
        BREAKPOINT("GDT", "pin31 has been opened, expect all pins to read back closed, but pin31 should have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin32 has been opened, expect all pins to read back closed", 1);
        CBIT.Set(pinPairs,0xe);
        BREAKPOINT("GDT", "pin32 has been opened, expect all pins to read back closed, but pin32 should have a get status of open", 1);//breakpoint for debugging
        subTestHeader("pin31 has been opened in addition to pin32, expect both pins in pair 1 to read back closed", 1);
        CBIT.Set(pinPairs,0xc);
        BREAKPOINT("GDT", "pin31 has been opened in addition to pin32, expect both pins in pair 1 to read back closed", 1);//breakpoint for debugging
        
        subTestHeader("All pins have been open", 1);
        CBIT.Open(pinPairs);
        BREAKPOINT("GDT", "All pins have been open", 1);//breakpoint for debugging
    }
    {
        CBIT.Open(allCbitPins);
        BoolM1D OpenstatusM1D(allCbitPins.GetNumPins(), false);
        CBIT.ReadBooleanStatus(allCbitPins,OpenstatusM1D,OpenstatusM1D);
        VERBOSE_CHECK_EQUAL(allCbitPins, false, OpenstatusM1D);
    }
}
