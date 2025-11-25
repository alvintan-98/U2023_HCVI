//-----------------------------------------------------------------------------
// cbitHprfDiLIB.cpp
//-----------------------------------------------------------------------------
/* This unit tests all the functionality of the cbit_hprf_di driver.

* This program uses a 4-site adapterboard.  For test descriptions, refer to
* http://pdeng.ltx.com/projects/ThorRF_Dock/Phase_4_-_DesignVerify/Software/CBIT_EUT_TestPlan.docx
*/

//-----------------------------------------------------------------------------

#include <sys/utsname.h>
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "config/xseries_hprf_di/unit_test/unitTestDebug.h"

//-----------------------------------------------------------------------------
// Support functions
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

    // Given a list of 1 or more test pins, and another list of all pins in
    // adapterboard, this will return a UnsignedML (i.e. a list) of integer pin
    // indices into allPins that represents the selected test pins.  Note that
    // the indices are zero-based.
    // Example:  allPins = Pin1...Pin32, testPins = Pin3,Pin4.
    // The return value will be a list containing 2,3.
    UnsignedML convertTestPinsToList(const PinML &testPins, const PinML &allPins)
    {
        UnsignedML returnList;
        for (int tpi = 0; tpi < testPins.GetNumPins(); ++tpi) {
            for (int api = 0; api < allPins.GetNumPins(); ++api) {
                if (allPins[api] == testPins[tpi]) {
                    returnList.PushBack(api);
                    break; // out of api loop, continue with next tpi loop
                }
            }
        }
        return returnList;
    }
    
    UnsignedM convertTestPinsToMask(const PinML &testPins, const PinML &allPins)
    {
        unsigned int returnMask(0x0);
        if(allPins.HasIntersection(testPins)){
            int totalPins = allPins.GetNumPins();
            for(int index = 0; index < totalPins; ++index){
                if(testPins.HasIntersection(PinML(allPins[index])))
                    returnMask |= (0x1 << (totalPins-index-1));
            }
        }
        return UnsignedM(returnMask);
    }
    void processEvent(UTL_DRIVER_EVENT event) {
        static UTL_DRIVER_MANAGER *drvMgr(UTL_DRIVER_MANAGER::GetDriverManager());
        drvMgr->GetDriver("rfdi_cbit")->ProcessEvent(event);
    }

    // EUT globals
    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");
    PinML pin5("pin5");
    PinML pin6("pin6");
    PinML pin7("pin7");
    PinML pin32("pin32");
    PinML extra1("extra1");
    PinML extra2("extra2");
    PinML extra3("extra3");
    PinML extra4("extra4");
    PinML allCbitPins("allPins");
    PinML allCbitPinsShared("sharedPG_0+sharedPG_1+sharedPG_2+sharedPG_3+sharedPG_4+sharedPG_5+sharedPG_6+sharedPG_7");
    PinML extraPins("extraPins");                                                                        
    PinML group1_2("pin1+pin2");
    PinML group3_4("pin3+pin4");
    PinML pins33("allPins+extra1");
    PinML emptyPins("");
    PinM  pinOne("pin1");    // same as pin1, except it's a pinM
    PinM  pinThree("pin3");
    bool isExhaustiveTests(false);

}

TEST(SetupEUT)
{
    using namespace std;
    PrintTestName();
    static int loopNum = 1, verboseLvl = -1;
    cout << "\n###################### Loop " << setw(3) << loopNum << " ################################" << endl;
    PinML adapterBoardPins;
    if (loopNum == 1) {
        time_t tm(time(NULL));
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        cout <<   "Date          = " << asctime(localtime(&tm))
                  <<   "Build         = " << getenv("TARGET_NAME")
                  << "\nSystem        = " << uts.sysname << " " << uts.release
                  << "\nHost          = " << hostName
                  << "\nUser          = " << userName << endl;
  
        StringS adapterBoardName(TestProg.GetActiveAdapterboard().GetName());
        adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << "\nAdapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
  
        cout << "Simulator     = " << ((isSim()) ? "true" : "false") << endl;
    }
    if (verboseLvl != verboseLevel()) {
        verboseLvl = verboseLevel();
        cout <<   "Verbose Level = " << verboseLvl << endl;
    }
    isExhaustiveTests = boolVar("ExhaustiveTests", false);
    if (isExhaustiveTests)
        cout <<   "ExhaustiveTests = " << isExhaustiveTests << endl;

    SetUnitTestCheckAdvisory(true);
    ++loopNum;

}

TEST(TesterBoardInfo)
{
    PrintTestName();
    BoolS isSlotValid(false);
    BoardInfoStruct info;
    VERBOSE(info = SYS.TesterBoardInfo(TESTHEAD_CRATE,232,isSlotValid));
    VERBOSE_CHECK_EQUAL(true, isSlotValid.GetScalarValue());
    std::cout <<"    Prefix: " << info.Prefix << " Part number: " << info.PartNumber << " Variation: " << info.Variation 
              << " Revision: " << info.Revision << " Part Name: " << info.PartName << std::endl;
}

TEST(GetHardwareType)
{
    PrintTestName();
    BoolS isSlotValid(false);
    StringS1D hardwaretype;
    VERBOSE(hardwaretype = SYS.GetHardwareType(232,isSlotValid));
    
    VERBOSE_CHECK_EQUAL(true, isSlotValid.GetScalarValue());
    VERBOSE_CHECK_EQUAL(   2, hardwaretype.GetSize());
    VERBOSE_CHECK_EQUAL(true, hardwaretype.AnyEqual("THOR_RF"));
    VERBOSE_CHECK_EQUAL(true, hardwaretype.AnyEqual("HPRFDICBIT"));
}

// Call all supported CBIT APIs and make sure they do not fault, throw
// exception, etc.  Do not check the return value, just execute each API.
TEST(SyntaxCheck)
{
    PrintTestName();

    subTestHeader("Close", 1);
    VERBOSE(CBIT.Close("pin1"));  // single pin usage, with string name
    VERBOSE(CBIT.Close(pin1+pin2));  // multiple pin usage, pin expression
    
    subTestHeader("Open", 1);
    VERBOSE(CBIT.Open(pin1));
    VERBOSE(CBIT.Open(pin1+pin2));
    
    subTestHeader("Set", 1);
    {
        UnsignedML indices(1, 1);
        VERBOSE(CBIT.Set(pin1+pin2, indices));
    }
    VERBOSE(CBIT.Set(pin1+pin2, pin1));
    {
        UnsignedM mask(0x1);
        VERBOSE(CBIT.Set(pin1+pin2, mask));
    }
    
    subTestHeader("GetBooleanStatus", 1);
    BoolM1D bM1D = (CBIT.GetBooleanStatus(pin1+pin2));
    for (PinMLIter pItr = pin1.Begin(); !pItr.End(); ++pItr) {
        PinM p = *pItr;
        BoolM bM = (CBIT.GetBooleanStatus(p));
        break;
    }
    
    subTestHeader("GetUnsignedStatus", 1);
    {
        UnsignedM mask = (CBIT.GetUnsignedStatus(pin1+pin2));
    }
    
    subTestHeader("ReadBooleanStatus", 1);
    BoolM1D statusM1D;
    VERBOSE(CBIT.ReadBooleanStatus(pin1+pin2, statusM1D, UTL_VOID /*simVal*/));
    for (PinMLIter pItr = pin1.Begin(); !pItr.End(); ++pItr) {
        BoolM statusM;
        VERBOSE(CBIT.ReadBooleanStatus(*pItr, statusM, UTL_VOID /*simVal*/));
        break;
    }
    
    subTestHeader("ReadUnsignedStatus", 1);
    UnsignedM statusUM;
    VERBOSE(CBIT.ReadUnsignedStatus(pin1+pin2, statusUM, UTL_VOID /*simVal*/));

    VERBOSE(CBIT.Open(allCbitPins));
}

// Negative test of CBIT APIs
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   TestEut.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
    // run on simulator only 
    if (!isSim())            
        return;
    PrintTestName();

    subTestHeader("33 Pin Test", 1);
    // Call CBIT.Set(PinML, UnsignedM) where the pin list contains at least 33
    // pins (the bit mask is only 32 pins wide).  Verify that an error is
    // generated.
    {
        NEGATIVE(CBIT.Set(pins33, 1));
    }

    // Call CBIT.GetUnsignedStatus(PinML) where the pin list contains at least
    // 33 pins, and assign the return value to an UnsignedM.  Verify that an
    // error is generated
    {
        NEGATIVE(CBIT.GetUnsignedStatus(pins33));
    }

    // Call CBIT.ReadUnsignedStatus (PinML, UnsignedM & status, UnsignedM(0))
    // where the pin list contains at least 33 pins.  Verify that an error is
    // generated
    {
        UnsignedM statusM;
        NEGATIVE(CBIT.ReadUnsignedStatus(pins33, statusM, 0));
    }
    
    //repeat with all 128 CBITs
    subTestHeader("128 Pin Test", 1);
    {
        UnsignedM mask(1);
        NEGATIVE(CBIT.Set(allCbitPinsShared, mask));
    }
    {
        NEGATIVE(CBIT.GetUnsignedStatus(allCbitPinsShared));
    }
    {
        UnsignedM statusM;
        NEGATIVE(CBIT.ReadUnsignedStatus(allCbitPinsShared, statusM, 0));
    }
}

TEST(Connections1)
{
    PrintTestName();
    // CBIT.Close(Pin1+Pin2).  Read status using each of the 3 status APIs, and
    // verify that Pin1 and Pin2 are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    // Repeat the above test using the three flavors of CBIT.Set().
    const char *subTestName = "Simple_Cbit_close";
    subTestHeader(subTestName,1);
    {
        PinML testPins((pin1));
        // Setup
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        // Test
        VERBOSE(CBIT.Close(testPins));

        // Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK(checkEqual(testPins, true, statusM1D));
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-(testPins)));
        VERBOSE_CHECK_EQUAL(allCbitPins-testPins, false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        // Clean up
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins((pin32));
        // Setup
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        // Test
        VERBOSE(CBIT.Close(testPins));

        // Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK(checkEqual(testPins, true, statusM1D));
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-(testPins)));
        VERBOSE_CHECK_EQUAL(allCbitPins-testPins, false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        // Clean up
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins("pin17");
        // Setup
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        // Test
        VERBOSE(CBIT.Close(testPins));

        // Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK(checkEqual(testPins, true, statusM1D));
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-(testPins)));
        VERBOSE_CHECK_EQUAL(allCbitPins-testPins, false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        // Clean up
        VERBOSE(CBIT.Open(allCbitPins));
    }

    // Set using list (UnsignedML).  The indices in the list specify pin1,
    // assuming that allCbitPins is in ascending numerical order.
    // Index zero (0) refers to the first pin in the list.  The Unison user
    // manual isn't very clear about this.
    subTestName = "Set_using_indices";
    subTestHeader(subTestName,1);
    {
        PinML testPins((pin1));
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        UnsignedML pinsToClose = convertTestPinsToList(testPins, allCbitPins);
        VERBOSE(CBIT.Set(allCbitPins, pinsToClose));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL((testPins), true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins((pin32));
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        UnsignedML pinsToClose = convertTestPinsToList(testPins, allCbitPins);
        VERBOSE(CBIT.Set(allCbitPins, pinsToClose));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL((testPins), true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins("pin17");
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        UnsignedML pinsToClose = convertTestPinsToList(testPins, allCbitPins);
        VERBOSE(CBIT.Set(allCbitPins, pinsToClose));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL((testPins), true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            // Test the PinM API, one pin at a time.
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }

    // Set using reference pins.
    subTestName = "Set_using_ref_pins";
    subTestHeader(subTestName);
    {
        PinML testPins(pin1);
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        VERBOSE(CBIT.Set(allCbitPins, testPins));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        UnsignedM expectMask(convertTestPinsToMask(testPins,allCbitPins));
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(expectMask, statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins(pin32);
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        VERBOSE(CBIT.Set(allCbitPins, testPins));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        UnsignedM expectMask(convertTestPinsToMask(testPins,allCbitPins));
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(expectMask, statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins("pin17");
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        
        //Test
        VERBOSE(CBIT.Set(allCbitPins, testPins));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        UnsignedM expectMask(convertTestPinsToMask(testPins,allCbitPins));
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(expectMask, statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }

    // Set using mask
    subTestName = "Set_using_mask";
    subTestHeader(subTestName);
    {
        PinML testPins(pin1);
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        //Test
        UnsignedM expectmask(0x80000000);//Pin1
        VERBOSE(CBIT.Set(allCbitPins, expectmask));

        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins(pin32);
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        //Test
        UnsignedM expectmask(0x00000001);//pin32
        VERBOSE(CBIT.Set(allCbitPins, expectmask));

        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }
    {
        PinML testPins("pin17");
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);

        //Test
        UnsignedM expectmask(0x00008000);//pin17
        VERBOSE(CBIT.Set(allCbitPins, expectmask));

        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
        VERBOSE_CHECK_EQUAL(testPins, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins-testPins));
        VERBOSE_CHECK_EQUAL((allCbitPins-testPins), false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, true, statusM);
        }
        UnsignedM statMask;
        VERBOSE(statMask = CBIT.GetUnsignedStatus(allCbitPins));
        CHECK_EQUAL(convertTestPinsToMask(testPins,allCbitPins), statMask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }

    // TODO:  Update the test plan to include this one.
    // Close CBITS using CBIT.Set(Pins, RefPins).  Choose Reference pins that
    // are not included in "Pins," and verify that the Reference pins are not
    // acted upon.
    subTestName = "Set_disjoint_ref_pins";
    subTestHeader(subTestName);
    {
        // pe-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
                
        //Test
        PinML pinsA("pin1+pin2");
        PinML pinsB("pin3+pin4");
        VERBOSE(CBIT.Set(pinsA, pinsB));
        
        //Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        BoolM statusM;
        for (PinMLIter pItr=pinsB.Begin(); !pItr.End(); ++pItr) {
            VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
            VERBOSE_CHECK_EQUAL(*pItr, false, statusM);
        }
        UnsignedM mask;
        VERBOSE(mask = CBIT.GetUnsignedStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, convertTestPinsToMask(pinsA,pinsB), mask);
        BREAKPOINT("AfterTest", subTestName, 1);
        VERBOSE(CBIT.Open(allCbitPins));
    }

    // CBIT.Close(Extra1+Extra3).  Read status using CBIT.GetBooleanStatus(), and
    // verify that Extra1 and Extra3 is closed for all sites.  Verify that Extra2
    // is closed for sites 1 - 2 (due to shared resource), and open for sites 3 -
    // 4.  Verify that Extra3 and Extra4 is closed for all sites.
    subTestName = "Close_shared_resource";
    subTestHeader("subTestName");
    {
        // Setup - precondition
        // pre-condition, open all pins
        VERBOSE(CBIT.Open(allCbitPins));
        BoolM1D statusM1D;
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(allCbitPins));
        VERBOSE_CHECK_EQUAL(allCbitPins, false, statusM1D);
        // Test
        VERBOSE(CBIT.Close(extra1+extra3));
        // Measure
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(extra1+extra3));
        VERBOSE_CHECK_EQUAL((extra1+extra3), true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(extra2));
        BoolM1D expectM1D(extra2.GetNumPins(), true);
        expectM1D[SITE_3] = false;
        expectM1D[SITE_4] = false;
        VERBOSE_CHECK_EQUAL(extra2, expectM1D,  statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(extra3));
        VERBOSE_CHECK_EQUAL(extra3, true, statusM1D);
        VERBOSE(statusM1D = CBIT.GetBooleanStatus(extra4));
        VERBOSE_CHECK_EQUAL(extra4, true, statusM1D);
        BREAKPOINT("AfterTest", subTestName, 1);
        // Cleanup
        VERBOSE(CBIT.Open(allCbitPins));
    }
    
    // CBIT.Open(Extra1+Extra3).  Read status using CBIT.GetBooleanStatus(),
    // and verify that Extra1 and Extra3 is open for all sites.  Verify that
    // Extra2 is open for sites 1 - 2 (due to shared resource), and closed for
    // sites 3 - 4.  Verify that Extra3 and Extra4 is open for all sites.
    subTestName = "Extra_Pins";
    subTestHeader(subTestName);
    {
        VERBOSE(CBIT.Close(extraPins));
        VERBOSE(CBIT.Open(extra1+extra3));
        BoolM1D statusM1D = CBIT.GetBooleanStatus(extra1+extra3);
        VERBOSE_CHECK_EQUAL((extra1+extra3), false, statusM1D);
        statusM1D = CBIT.GetBooleanStatus(extra2);
        BoolM1D expectM1D(extra2.GetNumPins(), false);
        expectM1D[SITE_3] = true;
        expectM1D[SITE_4] = true;
        VERBOSE_CHECK_EQUAL(extra2, expectM1D,  statusM1D);
        statusM1D = CBIT.GetBooleanStatus(extra3);
        VERBOSE_CHECK_EQUAL(extra3, false, statusM1D);
        statusM1D = CBIT.GetBooleanStatus(extra4);
        VERBOSE_CHECK_EQUAL(extra4, false, statusM1D);
        CBIT.Open(allCbitPins);
        CBIT.Open(extraPins);
    }

    CBIT.Open(allCbitPins);
}

namespace {
    struct ConnectionsTestParams {
        std::string testName;
        std::string testPins;
        std::string referencePins;
        bool        testPinsExpect;
        bool        otherPinsExpect;
        UnsignedM   expectMask;
    };
    typedef std::list<ConnectionsTestParams> ConnectionsTestParamsList;
};

TEST(Complex_Cbit_close)
{
    ConnectionsTestParamsList tParams = {
        //|<---               Input                              --->| |<---                 output                --->|
        //testName  TestPins                               Reference    pinsExpect   OthesExpect expectMask
        {"pin1",    "pin1",                                "allPins",   true,        false,      UnsignedM(0x80000000)},
        {"pin32",   "pin32",                               "allPins",   true,        false,      UnsignedM(0x00000001)},
        {"2 pins",  "pin1+pin32",                          "allPins",   true,        false,      UnsignedM(0x80000001)},
        {"3 pins",  "pin15+pin16+pin27",                   "allPins",   true,        false,      UnsignedM(0x00030020)},
        {"4 pins",  "pin1+pin4+pin12+pin23",               "allPins",   true,        false,      UnsignedM(0x90100200)},
        {"6 pins",  "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   true,        false,      UnsignedM(0x20080207)},
    };                                                                  

    PrintTestName();
    // CBIT.Close.  Read status using each of the 3 status APIs, and
    // verify that Pin[s] are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    {
        for (ConnectionsTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
            subTestHeader(itr->testName,1);
            PinML testPins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            bool testPinExpect(itr->testPinsExpect);
            bool otherPinExpect(itr->otherPinsExpect);
            // Setup

            // pre-condition, open all pins
            VERBOSE(CBIT.Open(referencePins));
            BoolM1D statusM1D;
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, false, statusM1D);
            
            //Test
            VERBOSE(CBIT.Close(testPins));
            
            // Measure
            //Test all 3 output APIs
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
            VERBOSE_CHECK_EQUAL(testPins, testPinExpect, statusM1D);
            BoolM1D status2M1D;
            VERBOSE(status2M1D = CBIT.GetBooleanStatus(referencePins-(testPins)));
            VERBOSE_CHECK_EQUAL(referencePins-(testPins), otherPinExpect, status2M1D);
            BoolM statusM;
            for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
                // Test the PinM API, one pin at a time.
                VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
                VERBOSE_CHECK_EQUAL(*pItr, testPinExpect, statusM);
            }
            UnsignedM statMask;
            VERBOSE(statMask = CBIT.GetUnsignedStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, itr->expectMask, statMask);
            BREAKPOINT("AfterTest", itr->testName.c_str(), 1);

            // Clean up
            VERBOSE(CBIT.Open(referencePins));
        }
    }
    CBIT.Open(allCbitPins);
}

//namespace {
//    struct ConnectionsTestParams {
//        std::string testName;
//        std::string testPins;
//        std::string referencePins;
//        bool        testPinsExpect;
//        bool        otherPinsExpect;
//        UnsignedM   expectMask;
//    };
//    typedef std::list<ConnectionsTestParams> ConnectionsTestParamsList;
//};

TEST(Set_using_indices)
{
    ConnectionsTestParamsList tParams = {
        //|<---               Input                              --->| |<---                 output                --->|
        //testName  TestPins                               Reference    pinsExpect   OthesExpect expectMask
        {"pin1",    "pin1",                                "allPins",   true,        false,      UnsignedM(0x80000000)},
        {"pin32",   "pin32",                               "allPins",   true,        false,      UnsignedM(0x00000001)},
        {"2 pins",  "pin1+pin32",                          "allPins",   true,        false,      UnsignedM(0x80000001)},
        {"3 pins",  "pin15+pin16+pin27",                   "allPins",   true,        false,      UnsignedM(0x00030020)},
        {"4 pins",  "pin1+pin4+pin12+pin23",               "allPins",   true,        false,      UnsignedM(0x90100200)},
        {"6 pins",  "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   true,        false,      UnsignedM(0x20080207)},
    };

    PrintTestName();
    // CBIT.Close(Pin1+Pin2).  Read status using each of the 3 status APIs, and
    // verify that Pin1 and Pin2 are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    // Repeat the above test using the three flavors of CBIT.Set().
    {
        for (ConnectionsTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
            subTestHeader(itr->testName,1);
            PinML testPins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            bool testPinExpect(itr->testPinsExpect);
            bool otherPinExpect(itr->otherPinsExpect);
            // Setup
           
            // pre-condition, open all pins
            VERBOSE(CBIT.Open(referencePins));
            BoolM1D statusM1D;
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, false, statusM1D);
            
            //test
            UnsignedML pinsToClose = convertTestPinsToList(testPins, referencePins);
            VERBOSE(CBIT.Set(referencePins, pinsToClose));
            
            // Measure
            //Test the 2 boolean status APIs
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
            VERBOSE_CHECK_EQUAL(testPins, testPinExpect, statusM1D);
            BoolM1D status2M1D;
            VERBOSE(status2M1D = CBIT.GetBooleanStatus(referencePins-(testPins)));
            VERBOSE_CHECK_EQUAL(referencePins-(testPins), otherPinExpect, status2M1D);
            BoolM statusM;
            for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
                // Test the PinM API, one pin at a time.
                VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
                VERBOSE_CHECK_EQUAL(*pItr, testPinExpect, statusM);
            }
            
//            UnsignedM statMask;
//            VERBOSE(statMask = CBIT.GetUnsignedStatus(referencePins));
//            VERBOSE_CHECK_EQUAL(referencePins, itr->expectMask, statMask);
            BREAKPOINT("AfterTest", itr->testName.c_str(), 1);
            
            // Clean up
            VERBOSE(CBIT.Open(referencePins));
        }
    }
    CBIT.Open(allCbitPins);
}

//namespace {
//    struct ConnectionsTestParams {
//        std::string testName;
//        std::string testPins;
//        std::string referencePins;
//        bool        testPinsExpect;
//        bool        otherPinsExpect;
//        UnsignedM   expectMask;
//    };
//    typedef std::list<ConnectionsTestParams> ConnectionsTestParamsList;
//};

TEST(Set_using_ref_pins)
{
    ConnectionsTestParamsList tParams = {
        //|<---                       Input                              --->| |<---                 output                --->|
        //testName        TestPins                               Reference     pinsExpect   OthesExpect expectMask
        {"pin1 all",      "pin1",                                "allPins",    true,        false,      UnsignedM(0x80000000)},
        {"pin1 reduced",  "pin1",                                "ReducedPins",true,        false,      UnsignedM(0x00800000)},
        {"pin32",         "pin32",                               "allPins",    true,        false,      UnsignedM(0x00000001)},
        {"2 pins",        "pin1+pin32",                          "allPins",    true,        false,      UnsignedM(0x80000001)},
        {"3 pins",        "pin15+pin16+pin27",                   "allPins",    true,        false,      UnsignedM(0x00030020)},
        {"4 pins",        "pin1+pin4+pin12+pin23",               "allPins",    true,        false,      UnsignedM(0x90100200)},
        {"4 pins reduced","pin1+pin4+pin12+pin23",               "ReducedPins",true,        false,      UnsignedM(0x00901002)},
        {"6 pins",        "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",    true,        false,      UnsignedM(0x20080207)},
    };

    PrintTestName();
    // CBIT.Close(Pin1+Pin2).  Read status using each of the 3 status APIs, and
    // verify that Pin1 and Pin2 are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    // Repeat the above test using the three flavors of CBIT.Set(). ReducedPins
    {
        for (ConnectionsTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
            subTestHeader(itr->testName,1);
            PinML testPins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            bool testPinExpect(itr->testPinsExpect);
            bool otherPinExpect(itr->otherPinsExpect);
            // Setup

            // pre-condition, open all pins
            VERBOSE(CBIT.Open(referencePins));
            BoolM1D statusM1D;
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, false, statusM1D);
            
            //Test
            VERBOSE(CBIT.Set(referencePins, testPins));
            
            // Measure
            //Test the 2 boolean status APIs
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
            VERBOSE_CHECK_EQUAL(testPins, testPinExpect, statusM1D);
            BoolM1D status2M1D;
            VERBOSE(status2M1D = CBIT.GetBooleanStatus(referencePins-(testPins)));
            VERBOSE_CHECK_EQUAL(referencePins-(testPins), otherPinExpect, status2M1D);
            BoolM statusM;
            for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
                // Test the PinM API, one pin at a time.
                VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
                VERBOSE_CHECK_EQUAL(*pItr, testPinExpect, statusM);
            }
//            UnsignedM statMask;
//            VERBOSE(statMask = CBIT.GetUnsignedStatus(referencePins));
//            VERBOSE_CHECK_EQUAL(referencePins, itr->expectMask, statMask);
            BREAKPOINT("AfterTest", itr->testName.c_str(), 1);

            // Clean up
            VERBOSE(CBIT.Open(referencePins));
        }
    }
    CBIT.Open(allCbitPins);
}

namespace {
    struct MaskTestParams {
        std::string testName;
        std::string testPins;
        std::string referencePins;
        UnsignedM   expectMask;
        bool        testPinsExpect;
        bool        otherPinsExpect;
    };
    typedef std::list<MaskTestParams> MaskTestParamsList;
};

TEST(Set_using_mask)
{
    MaskTestParamsList tParams = {
        //|<---                               Input                                      --->| |<---   output     --->|
        //testName  TestPins                               Reference    expectMask              pinsExpect  OthesExpect 
        {"pin1",    "pin1",                                "allPins",   UnsignedM(0x80000000),  true,       false},
        {"pin32",   "pin32",                               "allPins",   UnsignedM(0x00000001),  true,       false},
        {"2 pins",  "pin1+pin32",                          "allPins",   UnsignedM(0x80000001),  true,       false},
        {"3 pins",  "pin15+pin16+pin27",                   "allPins",   UnsignedM(0x00030020),  true,       false},
        {"4 pins",  "pin1+pin4+pin12+pin23",               "allPins",   UnsignedM(0x90100200),  true,       false},
        {"6 pins",  "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   UnsignedM(0x20080207),  true,       false},
    };

    PrintTestName();
    // CBIT.Close(Pin1+Pin2).  Read status using each of the 3 status APIs, and
    // verify that Pin1 and Pin2 are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    // Repeat the above test using the three flavors of CBIT.Set().
    {
        for (MaskTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
            subTestHeader(itr->testName,1);
            PinML testPins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            bool testPinExpect(itr->testPinsExpect);
            bool otherPinExpect(itr->otherPinsExpect);
            // Setup

            // pre-condition, open all pins
            VERBOSE(CBIT.Open(referencePins));
            BoolM1D statusM1D;
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, false, statusM1D);
            
            //Test
            VERBOSE(CBIT.Set(referencePins, itr->expectMask));
            
            // Measure
            // Check the Unsigned status API
//            VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
//            VERBOSE_CHECK_EQUAL(testPins, testPinExpect, statusM1D);
//            BoolM1D status2M1D;
//            VERBOSE(status2M1D = CBIT.GetBooleanStatus(referencePins-(testPins)));
//            VERBOSE_CHECK_EQUAL(referencePins-(testPins), otherPinExpect, status2M1D);
//            BoolM statusM;
//            for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
//                // Test the PinM API, one pin at a time.
//                VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
//                VERBOSE_CHECK_EQUAL(*pItr, testPinExpect, statusM);
//            }
            UnsignedM statMask;
            VERBOSE(statMask = CBIT.GetUnsignedStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, convertTestPinsToMask(testPins,referencePins), statMask);
            BREAKPOINT("AfterTest", itr->testName.c_str(), 1);

            // Clean up
            VERBOSE(CBIT.Open(referencePins));
        }
    }
    CBIT.Open(allCbitPins);
}

//namespace {
//    struct ConnectionsTestParams {
//        std::string testName;
//        std::string testPins;
//        std::string referencePins;
//        bool        testPinsExpect;
//        bool        otherPinsExpect;
//        UnsignedM   expectMask;
//    };
//    typedef std::list<ConnectionsTestParams> ConnectionsTestParamsList;
//};

TEST(Complex_Cbit_open)
{
    ConnectionsTestParamsList tParams = {
        //|<---               Input                              --->| |<---                 output                --->|
        //testName  TestPins                               Reference    pinsExpect   OthesExpect expectMask
        {"pin1",    "pin1",                                "allPins",   false,       true,       UnsignedM(~0x80000000)},
        {"pin32",   "pin32",                               "allPins",   false,       true,       UnsignedM(~0x00000001)},
        {"2 pins",  "pin1+pin32",                          "allPins",   false,       true,       UnsignedM(~0x80000001)},
        {"3 pins",  "pin15+pin16+pin27",                   "allPins",   false,       true,       UnsignedM(~0x00030020)},
        {"4 pins",  "pin1+pin4+pin12+pin23",               "allPins",   false,       true,       UnsignedM(~0x90100200)},
        {"6 pins",  "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   false,       true,       UnsignedM(~0x20080207)},
    };

    PrintTestName();
    // CBIT.Close(Pin1+Pin2).  Read status using each of the 3 status APIs, and
    // verify that Pin1 and Pin2 are closed for all sites.  Verify that all other
    // pins are open.  Open all Pins.
    // Repeat the above test using the three flavors of CBIT.Set().
    {
        for (ConnectionsTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
            subTestHeader(itr->testName,1);
            PinML testPins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            bool testPinExpect(itr->testPinsExpect);
            bool otherPinExpect(itr->otherPinsExpect);
            // Setup
            
            // pre-condition, open all pins
            VERBOSE(CBIT.Close(referencePins));
            BoolM1D statusM1D;
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, otherPinExpect, statusM1D);
            
            //Test
            VERBOSE(CBIT.Open(testPins));
            
            // Measure
            VERBOSE(statusM1D = CBIT.GetBooleanStatus(testPins));
            VERBOSE_CHECK_EQUAL(testPins, testPinExpect, statusM1D);
            BoolM1D status2M1D;
            VERBOSE(status2M1D = CBIT.GetBooleanStatus(referencePins-(testPins)));
            VERBOSE_CHECK_EQUAL(referencePins-(testPins), otherPinExpect, status2M1D);
            BoolM statusM;
            for (PinMLIter pItr=testPins.Begin(); !pItr.End(); ++pItr) {
                // Test the PinM API, one pin at a time.
                VERBOSE(statusM = CBIT.GetBooleanStatus(*pItr));
                VERBOSE_CHECK_EQUAL(*pItr, testPinExpect, statusM);
            }
            UnsignedM statMask;
            VERBOSE(statMask = CBIT.GetUnsignedStatus(referencePins));
            VERBOSE_CHECK_EQUAL(referencePins, itr->expectMask, statMask);
            BREAKPOINT("AfterTest", itr->testName.c_str(), 1);
            
            // Clean up
            VERBOSE(CBIT.Close(referencePins));
        }
    }
    CBIT.Open(allCbitPins);
}

TEST(ActiveSites)
{
    PrintTestName();
    using namespace std;

    // The site selection test is intended to verify that the proper CBITs are
    // opened or closed when one or more sites are disabled (not active).  The
    // test procedure is to repeat the tests of section 6 (Connections) with one
    // or more sites disabled.  In case there is only one selected site, this test
    // will be skipped.

    // ActiveSites1:  Disabled and Open
    // Enable all sites
    // Open all Cbits
    // Disable site 2 (or second active site)
    // Execute all Connections Tests.  However, change the expect data:
    // expect site 2 to be open at all times.
    
    if (ActiveSites.GetNumSites() < 1) {
       std::cout << "Skipping ActiveSites Test, Not enough active sites";
       return;
    }
    SITE site_to_disable = ActiveSites.GetLargestSite();
    
    //SetUp
    CBIT.Open(allCbitPins);
    BoolM1D setUpStatus = CBIT.GetBooleanStatus(allCbitPins);
    VERBOSE_CHECK_EQUAL(allCbitPins,false,setUpStatus);
        
        // CBIT.Close(Pin1+Pin2).  Read satus using each of the 3 status APIs, and
        // verify that Pin1 and Pin2 are losed for all sites.  Verify that all other
        // pins are open.  Open all Pins.
        subTestHeader("CBIT_Close");
        {
            PinML testPins(group1_2);
            PinML referencePins(allCbitPins);
            
            //Test
            {
                SiteSetRestore testSites(ActiveSites-site_to_disable);
                VERBOSE(CBIT.Close(testPins));
            }

            BoolM1D statusM1D = CBIT.GetBooleanStatus(testPins);
            BoolM expectM = true;
            expectM[site_to_disable] = false;
            BoolM1D expectM1D(testPins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(testPins, expectM1D,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-testPins);
            VERBOSE_CHECK_EQUAL(referencePins-testPins, false, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(false);
                if(testPins.HasIntersection(PinML(pin))){
                    expectM = true;
                    expectM[site_to_disable] = false;
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(convertTestPinsToMask(testPins,referencePins));
            expectMaskM[site_to_disable] = 0x00000000;
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(testPins);
        }
    
        // Repeat the above test using the three flavors of CBIT.Set().
        // Set using list.  The indices specify pin1+pin2, assuming that allCbitPins
        // is in ascending numerical order.
        subTestHeader("Set_using_indices");
        {
                
            PinML testPins(group1_2);
            PinML referencePins(allCbitPins);
            
            {
                //Test
                SiteSetRestore testSites(ActiveSites-site_to_disable);
                UnsignedML pinsToClose = convertTestPinsToList(testPins, allCbitPins);
                VERBOSE(CBIT.Set(allCbitPins, pinsToClose));
            }
            
            BoolM1D statusM1D = CBIT.GetBooleanStatus(testPins);
            BoolM expectM = true;
            expectM[site_to_disable] = false;
            BoolM1D expectM1D(testPins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(testPins, expectM1D,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-testPins);
            VERBOSE_CHECK_EQUAL(referencePins-testPins, false, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(false);
                if(testPins.HasIntersection(PinML(pin))){
                    expectM = true;
                    expectM[site_to_disable] = false;
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(convertTestPinsToMask(testPins,referencePins));
            expectMaskM[site_to_disable] = 0x00000000;
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(testPins);
        }
    
        // Set using reference pins.
        subTestHeader("Set_ref_pins");
        {
        
            PinML testPins(group1_2);
            PinML referencePins(allCbitPins);
            
            {
                //Test
                SiteSetRestore testSites(ActiveSites-site_to_disable);
                VERBOSE(CBIT.Set(referencePins, testPins));
            }
            
            BoolM1D statusM1D = CBIT.GetBooleanStatus(testPins);
            BoolM expectM = true;
            expectM[site_to_disable] = false;
            BoolM1D expectM1D(testPins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(testPins, expectM1D,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-testPins);
            VERBOSE_CHECK_EQUAL(referencePins-testPins, false, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(false);
                if(testPins.HasIntersection(PinML(pin))){
                    expectM = true;
                    expectM[site_to_disable] = false;
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(convertTestPinsToMask(testPins,referencePins));
            expectMaskM[site_to_disable] = 0x00000000;
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(testPins);
        }
    
        // Set using mask
        subTestHeader("Set_using_mask");
        {
                
            PinML testPins(group1_2);
            PinML referencePins(allCbitPins);
            
            {
                //Test
                SiteSetRestore testSites(ActiveSites-site_to_disable);
                VERBOSE(CBIT.Set(referencePins, 0xC0000000));
            }
            
            BoolM1D statusM1D = CBIT.GetBooleanStatus(testPins);
            BoolM expectM = true;
            expectM[site_to_disable] = false;
            BoolM1D expectM1D(testPins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(testPins, expectM1D,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-testPins);
            VERBOSE_CHECK_EQUAL(referencePins-testPins, false, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(false);
                if(testPins.HasIntersection(PinML(pin))){
                    expectM = true;
                    expectM[site_to_disable] = false;
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(convertTestPinsToMask(testPins,referencePins));
            expectMaskM[site_to_disable] = 0x00000000;
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(testPins);
        }
        
        // CBIT.Close(Pin3+Pin4).  Read status using each of the 3 status APIs, and
        // verify that Pin3 and Pin4 are closed for all sites.  Verify that all other
        // pins are open.  Open all Pins.
        // Open all for Extra1 - Extra4.
        subTestHeader("Cbit_open");
        {
                
            PinML testPins(group1_2);
            PinML referencePins(allCbitPins);
            
            CBIT.Close(referencePins);
            BoolM1D setUpStatus = CBIT.GetBooleanStatus(referencePins);
            VERBOSE_CHECK_EQUAL(referencePins,true,setUpStatus);
            
            {
                //Test
                SiteSetRestore testSites(ActiveSites-site_to_disable);
                VERBOSE(CBIT.Open(testPins));
            }
            
            BoolM expectM = false;
            BoolM1D expectM1DTestPins(testPins.GetNumPins(), expectM);
            expectM1DTestPins[site_to_disable] = true;
            BoolM1D statusM1D = CBIT.GetBooleanStatus(testPins);
            VERBOSE_CHECK_EQUAL(testPins, expectM1DTestPins,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-testPins);
            expectM = true;
            BoolM1D expectM1D(referencePins.GetNumPins()-testPins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(referencePins-testPins, expectM1D, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(true);
                if(testPins.HasIntersection(PinML(pin))){
                    expectM = false;
                    expectM[site_to_disable] = true;
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(~convertTestPinsToMask(testPins,referencePins));
            expectMaskM[site_to_disable] = 0xffffffff;
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(referencePins);
        }

    CBIT.Open(allCbitPins);
}

namespace {
    struct ActiveSitesTestParams {
        std::string testName;
        std::string testPins;
        std::string referencePins;
        Sites       disabledSites;
        bool        testPinsExpect;
        bool        otherPinsExpect;
    };
    typedef std::list<ActiveSitesTestParams> ActiveSitesTestParamsList;
};

TEST(Complex_ActiveSites)
{
    PrintTestName();
    using namespace std;
    
    if (ActiveSites.GetNumSites() < 4) {
       std::cout << "Skipping Complex ActiveSites Test, All Sites Must be active to Run";
       return;
    }
    
    ActiveSitesTestParamsList tParams = {
        //|<---                                      Input                                          --->||<---   output    --->|
        //testName             TestPins                               Reference    Site                  pinsExpect  OthesExpect
        {"pin1",               "pin1",                                "allPins",   SITE_1,               true,       false},
        {"pin32",              "pin32",                               "allPins",   SITE_2,               true,       false},
        {"2 pins",             "pin1+pin32",                          "allPins",   SITE_3,               true,       false},
        {"3 pins",             "pin15+pin16+pin27",                   "allPins",   SITE_4,               true,       false},
        {"4 pins",             "pin1+pin4+pin12+pin23",               "allPins",   SITE_2,               true,       false},
        {"6 pins one site",    "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   SITE_2,               true,       false},
        {"6 pins two site",    "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   SITE_2+SITE_3,        true,       false},
        {"6 pins three site",  "pin3+pin13+pin23+pin30+pin31+pin32",  "allPins",   SITE_2+SITE_3+SITE_4, true,       false},
    };                                                                             
    for (ActiveSitesTestParamsList::iterator itr = tParams.begin(); itr != tParams.end(); ++itr) {
        subTestHeader(itr->testName, 1);
        {
        
            PinML pins(itr->testPins.c_str());
            PinML referencePins(itr->referencePins.c_str());
            
            {
                //Test
                SiteSetRestore testSites(ActiveSites-itr->disabledSites);
                VERBOSE(CBIT.Set(referencePins, pins));
            }
            
                
            BoolM1D statusM1D = CBIT.GetBooleanStatus(pins);
            BoolM expectM = itr->testPinsExpect;
            for (SiteIter sItr=itr->disabledSites.Begin(); !sItr.End(); ++sItr) {
                expectM[*sItr] = false;
            }
            BoolM1D expectM1D(pins.GetNumPins(), expectM);
            VERBOSE_CHECK_EQUAL(pins, expectM1D,  statusM1D);
            statusM1D = CBIT.GetBooleanStatus(referencePins-pins);
            VERBOSE_CHECK_EQUAL(referencePins-pins, itr->otherPinsExpect, statusM1D);
    
            // Test the PinM version of GetBooleanStatus, one pin at a time.
            for (PinMLIter pItr=referencePins.Begin(); !pItr.End(); ++pItr) {
                PinM pin(*pItr);
                BoolM statusM = CBIT.GetBooleanStatus(pin);
                BoolM expectM(itr->otherPinsExpect);
                if(pins.HasIntersection(PinML(pin))){
                    expectM = itr->testPinsExpect;
                    for (SiteIter sItr=itr->disabledSites.Begin(); !sItr.End(); ++sItr) {
                        expectM[*sItr] = false;
                    }
                }
                VERBOSE_CHECK_EQUAL(pin, BoolM1D(1,expectM), BoolM1D(1,statusM));
            }
            UnsignedM statMaskM = CBIT.GetUnsignedStatus(referencePins);
            UnsignedM expectMaskM(convertTestPinsToMask(pins,referencePins));
            for (SiteIter sItr=itr->disabledSites.Begin(); !sItr.End(); ++sItr) {
                expectMaskM[*sItr] = 0x00000000;
            }
            VERBOSE_CHECK_EQUAL(referencePins, expectMaskM, statMaskM);
            CBIT.Open(pins);
        }
    }
    //Clean Up
    CBIT.Open(allCbitPins);
}

TEST(GCOV){
    if(isGcov()){
        PrintTestName();
        for(int i = 0; i < 8; ++i){
            CBIT.Open(allCbitPins);
            switch (i){
                case 0:  processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);   break;
                case 1:  processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_LOAD);  break;
                case 2:  processEvent(UTL_DRIVER_EVENT_PROGRAM_PINMAP);     break;
                case 3:  processEvent(UTL_DRIVER_EVENT_PROGRAM_START);      break;
                case 4:  processEvent(UTL_DRIVER_EVENT_END_OF_TEST);        break;
                case 5:  processEvent(UTL_DRIVER_EVENT_POWER_CYCLED);       break;
                case 6:  processEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD); break;
                case 7:  processEvent(UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD);break;
                default: break;
            }
        }
    }
}

