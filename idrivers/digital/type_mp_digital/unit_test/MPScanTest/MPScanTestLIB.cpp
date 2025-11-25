//-----------------------------------------------------------------------------
// MPScanTestLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests the scan functionality of the Tornado MP driver.
// The test requires a loopback board with finger cards.
//-----------------------------------------------------------------------------

#include <RunTimeData.hxx>

// Unison includes
#include <dev/UTLDigitalSupport.h>

#define  UNIT_TEST 
#include "MP_PatternLV.h"
#include "MP_PatternExec.h"

#include "XDB/Phoenix/derived/registers/PHX_MP1.h"

class MP_PatternLV;
using namespace std;

#include <unit_test/LtxUtso.h>

const unsigned int MAX_MP_20_BIT_COUNT = 0x000fffff + 2;

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace  {
    UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    unsigned int hut_debug_code = 0;

    unsigned int Run_MPScanTestFuncBurst  = 0x00000001;
    unsigned int Run_MPMiscTestScan2Ports = 0x00000002;
    unsigned int Run_MPMiscTestScan4Ports = 0x00000004;
    unsigned int Run_MPMiscTestScan6Ports = 0x00000008;
    unsigned int Run_MPMiscTestScan64Pins = 0x00000010;
    unsigned int Run_MPMiscTestScanFails  = 0x00000020;

    bool isSim() {
        static bool isSim = dvrMgr->isSimulator();
        return isSim;
    }
}

static StringS ActiveBurst;
static TMResultM ExecBurst ()
{
    return DIGITAL.TestPattern (ActiveBurst);
}

static unsigned int htoi(const char* s)
{
    unsigned int code;
    std::istringstream(s) >> std::hex >> code;
    return (code);
}

bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

void TestEntry(const char* test)
{
    std::cout << std::endl;
    std::cout << "******************************" << std::endl;
    std::cout << "Start of Test " << test << std::endl;
    std::cout << "******************************" << std::endl;
    std::cout << std::endl;
}

bool SkipTest(unsigned int code, const char* test)
{
    if (!IsEUT() && (hut_debug_code & code) == 0) {
        std::cout << std::endl << "Skipping Test " << test << std::endl;
        return true;
    }
    TestEntry(test);
    return false;
}

void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

bool VerifyScanResolve (const char* PatName,  int num_scan_pins) 
{
    bool status = false;
    UTL::Pattern pat(PatName);
    int patid = pat.GetIdentifier();
    UTLPatternSupport utlpat(patid);
    const UTLDigitalSlice digSlice(0,8);
    unsigned int digital_typeid = UTLPatternSupport::GetDigitalTypeId("MP");
    UTLPatternType patType(MP_PAT, digital_typeid, 8);
    UTLInstrPatVarSupport utlpatlv = utlpat.GetTranslatedPatternVar(digSlice, patType);
    MP_PatternLV* mp_patlv = MP_PatternLVManager::Instance()->GetPatternLV(utlpatlv.GetID());
    int num_3bit_pins = 0;
    int num_6bit_pins = 0;
    
    if (mp_patlv != NULL) {
        int scanid = mp_patlv->GetScanConfigId();
        MP_ScanSetup* scanSetup = MP_ScanSetup::getScanSetup(scanid);
        if (scanSetup != NULL) {
            int max_resolved_scan_pins = scanSetup->getMaxNumScanPins();
            if (max_resolved_scan_pins == num_scan_pins)
                status = true;
        }
    }
    return status;
}

//------------------------------------------------------------------------------
//  Tests start here.
//------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------
//  Scan Test Initialize
//-----------------------------------------------------------------------------------
TEST(MPScanTestInit)
{
    if(IsEUT())
        return;

    hut_debug_code = 0;
    const char *HUT_DEBUG_STRING = getenv("MP_SCAN_TEST_DEBUG");
    if (HUT_DEBUG_STRING != NULL) {
        // If environment variable is set, use it to define the debug setting
        hut_debug_code = htoi(HUT_DEBUG_STRING);
        std::cout << "HUT_DEBUG (input string) : " << HUT_DEBUG_STRING << " - hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
    else {
        // If environment variable is NOT set, use the OperatorVariable setting
        struct opvar_hut_debug_struct {
            const char* OpVarName;
            unsigned int HutDebugValue;
        } opvar_hut_debug_array[] = {

            { "Run_MPScanTestFuncBurst",  Run_MPScanTestFuncBurst  },
            { "Run_MPMiscTestScan2Ports", Run_MPMiscTestScan2Ports },
            { "Run_MPMiscTestScan4Ports", Run_MPMiscTestScan4Ports },
            { "Run_MPMiscTestScan6Ports", Run_MPMiscTestScan6Ports },
            { "Run_MPMiscTestScan64Pins", Run_MPMiscTestScan64Pins },
            { "Run_MPMiscTestScanFails",  Run_MPMiscTestScanFails  }
        };
        const int opvar_hut_debug_array_size = sizeof(opvar_hut_debug_array) / sizeof(opvar_hut_debug_array[0]);
        for (int ii = 0; ii < opvar_hut_debug_array_size; ++ii) {
            OpVar OpVar = OpVar::Find(opvar_hut_debug_array[ii].OpVarName);
            if (OpVar.Valid()) {
                const Expression expr = OpVar.GetContent();
                if ((expr.GetType() == SV_BOOL) && (expr.GetBoolValue() == true)) {
                    hut_debug_code |= opvar_hut_debug_array[ii].HutDebugValue;
                }
            }
            else {
                std::cout << "WARNING: OpVar: " << opvar_hut_debug_array[ii].OpVarName << " is NOT defined, but used." << std::endl;
            }
        }
        std::cout << "HUT_DEBUG (OpVar) : hut_debug_code = " << hut_debug_code << " (0x" << hex << hut_debug_code << dec << ")" << std::endl;
    }
}

//-----------------------------------------------------------------------------------
//   Basic test with no micro instructions.
//-----------------------------------------------------------------------------------
TEST(MPScanTestFuncBurst)
{
    if(SkipTest(Run_MPScanTestFuncBurst, "MPScanTestFuncBurst"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan");
    CHECK(setupObjects.Valid());

    CallbackFunction CB(ExecBurst);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);  // set timeout

    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D0+P1D1", DIGITAL_CMP_MODE_PATTERN);

    //-----------------------------------------------------------------------------------------------------------------
    int expectedSequencerCount;
    unsigned int sequencerCount;

    cout << "----------------------------------------------" << endl;
    cout << " Running original patterns w/o microinstructions (expected to pass )" << endl;
    cout << "----------------------------------------------" << endl;

    ActiveBurst = "ThreadPat0";
    resultsM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }

    UnsignedM count;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 968);
    CHECK_EQUAL (count, 968);

    Breakpoint("AfterBurstExecute");
}

//-----------------------------------------------------------------------------------
//   Basic scan test with patterns that use 2 ports
//-----------------------------------------------------------------------------------
TEST(MPMiscTestScan2Ports)
{
    if(SkipTest(Run_MPMiscTestScan2Ports, "MPMiscTestScan2Ports"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan");
    CHECK(setupObjects.Valid());

    CallbackFunction CB(ExecBurst);
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);  // set timeout

    DIGITAL.SetCompareMode (allPins, DIGITAL_CMP_MODE_MASK);
    DIGITAL.SetCompareMode ("P1D0+P1D1", DIGITAL_CMP_MODE_PATTERN);

    //-----------------------------------------------------------------------------------------------------------------
    int expectedSequencerCount;
    unsigned int sequencerCount;

    // First execute all the 2 pin scan patterns by them selves (1 pattern only at a time)

    cout << "----------------------------------------------" << endl;
    cout << " Running ScanPat2Small expected to pass " << endl;
    cout << "----------------------------------------------" << endl;

    ActiveBurst = "ThreadScanPat_2PinsSmall";
    resultsM = DIGITAL.TestPattern(ActiveBurst, true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_PASS);
    if (resultsM != TM_PASS) {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
            cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
        }
    }

    UnsignedM count;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1088);
    CHECK_EQUAL (count, 1088);

    Breakpoint("AfterScanPat2PinsSmall");

    int Pat0Count = 968;
    int ScanPat_2PinsSmallCount = 1088;
    int ScanPat_2PinsCount = 0;
    int ScanPat_2PinsBigChainCount = 0;
    int ScanPat_2PinsBigChain2Count = 0;
    int ScanPat_2PinsDiffChainLengthsCount = 0;

    bool execute_extened_tests = true;
    if (execute_extened_tests || isSim()) {

        cout << "-------------------------------------------------------" << endl;
        cout << " Running ScanPat_2Pins_DiffChainLengths expected to pass " << endl;
        cout << "--------------------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_2PinsDiffChainLengths"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)    {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterScanPat2PinsDiffChainLengths");
        
        ScanPat_2PinsDiffChainLengthsCount = 217936;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, ScanPat_2PinsDiffChainLengthsCount);
        CHECK_EQUAL (count, ScanPat_2PinsDiffChainLengthsCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat2 expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_2Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        ScanPat_2PinsCount = 236200;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, ScanPat_2PinsCount);
        CHECK_EQUAL (count, ScanPat_2PinsCount);

        Breakpoint("AfterScanPat2Pins");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_2PinsBigChain expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_2PinsBigChain"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        ScanPat_2PinsBigChainCount = 120480;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, ScanPat_2PinsBigChainCount);
        CHECK_EQUAL (count, ScanPat_2PinsBigChainCount);

        Breakpoint("AfterScanPat2BigChainPins");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_2PinsBigChain2 expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_2PinsBigChain2"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        ScanPat_2PinsBigChain2Count = 200480;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, ScanPat_2PinsBigChain2Count);
        CHECK_EQUAL (count, ScanPat_2PinsBigChain2Count);

        Breakpoint("AfterScanPat2BigChain2Pins");

        UnsignedM count;
        
        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_4Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_4Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterScanPat4Pins");

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1376);
        CHECK_EQUAL (count, 1376);

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_6Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_6Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)    {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterScanPat6Pins");

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1488);
        CHECK_EQUAL (count, 1488);

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_8Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_8Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1192);
        CHECK_EQUAL (count, 1192);

        Breakpoint("AfterScanPat8Pins");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_16Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_16Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1272);
        CHECK_EQUAL (count, 1272);

        Breakpoint("AfterScanPat16Pins");
        
        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat20_Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
        
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_20Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1144);
        CHECK_EQUAL (count, 1144);

        Breakpoint("AfterScanPat20Pins");

        // Test theads of small scan patterns (3 scan patterns)

        int ScanPat_2PinsSmall2Count = 856;
        int ScanPat_2PinsSmall3Count = 1360;

        cout << "----------------------------------------------" << endl;
        cout << " Running Thread_Small_Thread, expected to pass" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Thread_Small_Thread"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);

        unsigned int expectedCount = ScanPat_2PinsSmall2Count + ScanPat_2PinsSmall3Count + ScanPat_2PinsSmallCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running Thread_Small_Thread2, expected to pass" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Thread_Small_Thread2"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);

        expectedCount = ScanPat_2PinsSmall2Count + ScanPat_2PinsSmall3Count + ScanPat_2PinsSmallCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running Thread_Small_Thread3, expected to pass" << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("Thread_Small_Thread3"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);

        expectedCount = ScanPat_2PinsSmall2Count + ScanPat_2PinsSmall3Count + ScanPat_2PinsSmallCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        // bursts with one scan and 1 parallel pattern

        cout << "----------------------------------------------" << endl;
        cout << " Running ThreadA_Scan expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadA_Scan"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterThreadA_Scan");

        expectedCount = Pat0Count+ScanPat_2PinsSmallCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running ThreadB_Scan expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadB_Scan"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterThreadB_Scan");

        expectedCount = Pat0Count+ScanPat_2PinsSmallCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running ThreadC_Scan expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadC_Scan"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterThreadC_Scan");

        expectedCount = Pat0Count+ScanPat_2PinsDiffChainLengthsCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        // execute bursts with only scan patterns (2 scan patterns)

        cout << "----------------------------------------------" << endl;
        cout << " Running ThreadD_Scan expected to pass " << endl;
        cout << "----------------------------------------------" << endl;
    
        resultsM = DIGITAL.TestPattern(StringS("ThreadD_Scan"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)    {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterThreadD_Scan");

        expectedCount = ScanPat_2PinsSmallCount + ScanPat_2PinsCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);

        cout << "----------------------------------------------" << endl;
        cout << " Running ThreadE_Scan expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadE_Scan"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)    {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }
        Breakpoint("AfterThreadE_Scan");

        expectedCount = Pat0Count + ScanPat_2PinsDiffChainLengthsCount + ScanPat_2PinsSmallCount + ScanPat_2PinsCount;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, expectedCount);
        CHECK_EQUAL (count, expectedCount);
    }

    if (execute_extened_tests || isSim()) {
        bool scan_resolve_good = VerifyScanResolve("ScanPat_2PinsSmall", 2);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_2Pins", 2);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_2Pins_DiffChainLengths", 2);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_2PinsBigChain", 2);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_2PinsBigChain2", 2);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_4Pins", 4);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_6Pins", 8);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_8Pins", 8);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_16Pins", 16);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_20Pins", 32);
        CHECK(scan_resolve_good == true);
    }
}

//-----------------------------------------------------------------------------------
//   Basic scan test with patterns that use 4 ports
//-----------------------------------------------------------------------------------
TEST(MPMiscTestScan4Ports)
{
    if(SkipTest(Run_MPMiscTestScan4Ports, "MPMiscTestScan4Ports"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan");
    CHECK(setupObjects.Valid());

    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);  // set timeout

    //-----------------------------------------------------------------------------------------------------------------
    int expectedSequencerCount;
    unsigned int sequencerCount;

    bool execute_extened_tests = false;
    if (execute_extened_tests || isSim()) {
        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_4Pins4Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_4Pins4Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        UnsignedM count;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1176);
        CHECK_EQUAL (count, 1176);

        Breakpoint("AfterScanPat4Pins4Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_6Pins4Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_6Pins4Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)    {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1208);
        CHECK_EQUAL (count, 1208);

        Breakpoint("AfterScanPat6Pins4Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_8Pins4Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_8Pins4Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1256);
        CHECK_EQUAL (count, 1256);

        Breakpoint("AfterScanPat8Pins4Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_16Pins4Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_16Pins4Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1152);
        CHECK_EQUAL (count, 1152);

        Breakpoint("AfterScanPat16Pins4Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_32Pins4Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_32Pins4Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1272);
        CHECK_EQUAL (count, 1272);

        Breakpoint("AfterScanPat32Pins4Ports");

        bool scan_resolve_good = false;
        scan_resolve_good = VerifyScanResolve("ScanPat_4Pins4Ports", 4);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_6Pins4Ports", 8);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_8Pins4Ports", 8);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_16Pins4Ports", 16);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_32Pins4Ports", 32);
        CHECK(scan_resolve_good == true);
    }
}

//-----------------------------------------------------------------------------------
//   Basic scan test with patterns that use 4 ports
//-----------------------------------------------------------------------------------
TEST(MPMiscTestScan6Ports)
{
    if(SkipTest(Run_MPMiscTestScan6Ports, "MPMiscTestScan6Ports"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan");
    CHECK(setupObjects.Valid());

    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);  // set timeout

    //-----------------------------------------------------------------------------------------------------------------
    int expectedSequencerCount;
    unsigned int sequencerCount;
    
    bool execute_extened_tests = false;
    if (execute_extened_tests || isSim()) {
        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_6Pins6Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_6Pins6Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)    {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        UnsignedM count;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1336);
        CHECK_EQUAL (count, 1336);

        Breakpoint("AfterScanPat6Pins6Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_16Pins6Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_16Pins6Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS) {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1264);
        CHECK_EQUAL (count, 1264);

        Breakpoint("AfterScanPat16Pins6Ports");

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_32Pins6Ports expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_32Pins6Ports"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)  {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1272);
        CHECK_EQUAL (count, 1272);

        Breakpoint("AfterScanPat32Pins6Ports");

        bool scan_resolve_good = false;
        scan_resolve_good = VerifyScanResolve("ScanPat_6Pins6Ports", 8);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_16Pins6Ports", 16);
        CHECK(scan_resolve_good == true);

        scan_resolve_good = VerifyScanResolve("ScanPat_32Pins6Ports", 32);
        CHECK(scan_resolve_good == true);
    }
}

//-----------------------------------------------------------------------------------
//   Basic scan test with 64 scan pins
//-----------------------------------------------------------------------------------
TEST(MPMiscTestScan64Pins)
{
    if(SkipTest(Run_MPMiscTestScan64Pins, "MPMiscTestScan64Pins"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan2");
    CHECK(setupObjects.Valid());

    const unsigned int ScanPat2SmallCount = 59;  
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);

    bool execute_extened_tests = false;
    if (execute_extened_tests || isSim()) {
        //-----------------------------------------------------------------------------------------------------------------
        int expectedSequencerCount;
        unsigned int sequencerCount;

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_64Pins expected to pass " << endl;
        cout << "----------------------------------------------" << endl;

        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_64Pins"), true, TM_PASS);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
        CHECK(resultsM == TM_PASS);
        if (resultsM != TM_PASS)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT")) << ".  Expected = TM_PASS" << endl;
            }
        }

        UnsignedM count;
        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, count, 1352);
        CHECK_EQUAL (count, 1352);

        Breakpoint("AfterScanPat64Pins");

        bool scan_resolve_good = false;
        scan_resolve_good = VerifyScanResolve("ScanPat_64Pins", 64);
        CHECK(scan_resolve_good == true);
    }
}

//-----------------------------------------------------------------------------------
//   Basic scan test with 64 scan pins
//-----------------------------------------------------------------------------------
TEST(MPMiscTestScanFails)
{
    if(SkipTest(Run_MPMiscTestScanFails, "MPMiscTestScanFails"))
       return;

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan");
    CHECK(setupObjects.Valid());
    const unsigned int ScanPat2SmallCount = 59;  
    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;
    DIGITAL.SetTimeout(2.0);  // set timeout
    // 788 cycles total in pattern

    bool execute_extened_tests = false;
    if (execute_extened_tests || isSim()) {
        //-----------------------------------------------------------------------------------------------------------------
        int expectedSequencerCount;
        unsigned int sequencerCount;

        cout << "----------------------------------------------" << endl;
        cout << " Running ScanPat_2PinsSmaillFails expected to fail " << endl;
        cout << "----------------------------------------------" << endl;

        bool enableDlog = true;
        const int maxFails = 100;
        resultsM = DIGITAL.TestPattern(StringS("ThreadScanPat_2PinsSmallFail"), DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
        DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_FAIL);
        CHECK(resultsM == TM_FAIL);
        if (resultsM != TM_FAIL)  {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
                cout << "Site " << *siteItr << " Pass/Fail status = " << ((resultsM[*siteItr] == TM_PASS) ? "TM_PASS" : ((resultsM[*siteItr] == TM_FAIL) ? "TM_PASS" : "TM_TIMEOUT")) << ".  Expected = TM_FAIL" << endl;
            }
        }
        Breakpoint("AfterScanPat2PinsFail");

        if (!isSim()) {

            struct expected_fail_data_t {
                int num_pins;
                const char* failing_pin[4];
                int fail_count;
                int vec_offset;
                int source_line;
                int scan_register;
                int scan_bit;
            };

            expected_fail_data_t expected_fails[] = {
                { 1, {"P1D2", NULL, NULL, NULL}, 24, 2, 50, -1, -1},
                { 1, {"P1D6", NULL, NULL, NULL}, 59, 7, 55, -1, -1},
                { 1, {"P1D6", NULL, NULL, NULL}, 61, 7, 55, -1, -1},
                { 1, {"P1D0", NULL, NULL, NULL}, 117, 10, 59, 1, 37},
                { 1, {"P1D0", NULL, NULL, NULL}, 142, 10, 59, 1, 62},
                { 1, {"P1D0", NULL, NULL, NULL}, 157, 10, 59, 1, 77},
                { 2, {"P1D0", "P1D3", NULL },400, 32, 87, 3, 0},
                { 1, {"P1D3", NULL, NULL, NULL},  401, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  408, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  409, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  416, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  417, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  424, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  425, 32, 87, -1, -1},
                { 1, {"P1D0", NULL, NULL, NULL},  429, 32, 87, 3, 29},
                { 1, {"P1D3", NULL, NULL, NULL},  432, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  433, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  440, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  441, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  448, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  449, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  456, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  457, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  464, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  465, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  472, 32, 87, -1, -1},
                { 1, {"P1D3", NULL, NULL, NULL},  473, 32, 87, -1, -1},
                { 1, {"P1D0", NULL, NULL, NULL},  479, 32, 87, 3, 79},
                { 1, {"P1D2", NULL, NULL, NULL},  483, 33, 90, -1, -1},
                { 3, {"P1D0","P1D1", "P1D2", NULL}, 484, 33, 90, -1, -1},
                { 3, {"P1D2", NULL, NULL, NULL}, 496, 35, 94, -1, -1},
                { 3, {"P1D3", NULL, NULL, NULL}, 497, 35, 94, -1, -1},
                { 3, {"P1D4", NULL, NULL, NULL}, 498, 35, 94, -1, -1},
                { 3, {"P1CP", NULL, NULL, NULL}, 548, 41, 94, -1, -1},
                { 1, {"P1D0", NULL, NULL, NULL}, 592, 43, 101, 4, 32},
                { 1, {"P1D0", NULL, NULL, NULL}, 593, 43, 101, 4, 33},
                { 1, {"P1D0", NULL, NULL, NULL}, 594, 43, 101, 4, 34},
                { 1, {"P1D0", NULL, NULL, NULL}, 595, 43, 101, 4, 35},
                { 1, {"P1D0", NULL, NULL, NULL}, 596, 43, 101, 4, 36},
                { 1, {"P1D0", NULL, NULL, NULL}, 597, 43, 101, 4, 37},
                { 1, {"P1D0", NULL, NULL, NULL}, 598, 43, 101, 4, 38},
                { 1, {"P1D0", NULL, NULL, NULL}, 599, 43, 101, 4, 39},
                { 3, {"P1CP", NULL, NULL, NULL}, 892, 66, 115, -1, -1},
                { 1, {"P1D0", NULL, NULL, NULL}, 936, 43, 101, 4, 32},
                { 1, {"P1D0", NULL, NULL, NULL}, 937, 43, 101, 4, 33},
                { 1, {"P1D0", NULL, NULL, NULL}, 938, 43, 101, 4, 34},
                { 1, {"P1D0", NULL, NULL, NULL}, 939, 43, 101, 4, 35},
                { 1, {"P1D0", NULL, NULL, NULL}, 940, 43, 101, 4, 36},
                { 1, {"P1D0", NULL, NULL, NULL}, 941, 43, 101, 4, 37},
                { 1, {"P1D0", NULL, NULL, NULL}, 942, 43, 101, 4, 38},
                { 1, {"P1D0", NULL, NULL, NULL}, 943, 43, 101, 4, 39},
            };

            IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
            int num_expected_fails = EV_DIM(expected_fails);
            CHECK(numPatInfoRecs == num_expected_fails);
            cout << numPatInfoRecs<<endl;

            // 10 paellwl fails
            // 33 scan vec fails

            DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
            CHECK(patternInfo.Burst != UTL_VOID);
            CHECK(patternInfo.Setup != UTL_VOID);
            CHECK(patternInfo.Mode == DIGITAL_COLLECT_PIN_FAILS);
            CHECK(patternInfo.Result[SITE_1] == TM_FAIL);       
            CHECK(patternInfo.NumRecords[SITE_1] == numPatInfoRecs);

            DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();   
            for (int index=0; index < patternInfo.NumRecords[SITE_1]; ++index)   {
                cout <<  patternPinInfo.DatalogChar[SITE_1][index] << endl;
                CHECK(patternInfo.PatternObject[SITE_1][index] != UTL_VOID);
                CHECK(patternInfo.SourceFile[SITE_1][index] == "ScanPat_2PinsSmallFail");

                CHECK(patternPinInfo.FailingPinsCount[SITE_1][0] == expected_fails[index].num_pins);
                for (int pin_index = 0; pin_index < expected_fails[index].num_pins; pin_index++) {
                    // check pin fails.
                }
                CHECK(patternInfo.Count[SITE_1][index] == expected_fails[index].fail_count);
                CHECK(patternInfo.VecOffset[SITE_1][index] == expected_fails[index].vec_offset);
                CHECK(patternInfo.SourceLine[SITE_1][index] == expected_fails[index].source_line);
                if (expected_fails[index].scan_register > 0) {
                    CHECK(patternInfo.ScanRegister[SITE_1][index] == expected_fails[index].scan_register);
                    CHECK(patternInfo.ScanBit[SITE_1][index] == expected_fails[index].scan_bit);
                }
            }
        }
    }
}

//--------------------------------------------------------
//  Scan Negative tests
//--------------------------------------------------------
TEST(MPScanNegativeTests)
{
    if ( !IsEUT() ) return;

    TestEntry("MPScanNegativeTests");

    UnitTestSetupObjects setupObjects("PWTFlow_OnStart_0_0__0", "Mask1", "pwt_levels1", "SetupScan4");
    CHECK(setupObjects.Valid());
    DIGITAL.SetTimeout(10);

    PinML allPins =  RunTime.GetActivePatternSetup().GetPatternPins();
    DIGITAL.Connect(allPins, DIGITAL_DCL_TO_DUT);
    TMResultM resultsM;

    cout << "----------------------------------------------" << endl;
    cout << " Running Thread_BadThread_PinsDoNotMatch (scan patterns with different pins in thread) " << endl;
    cout << "----------------------------------------------" << endl;
    resultsM = DIGITAL.TestPattern(StringS("Thread_BadThread_PinsDoNotMatch"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_FAIL);
      
    cout << "----------------------------------------------" << endl;
    cout << " Running Thread_BadThread_PinsDoNotMatch2 (scan patterns with different pins in thread) " << endl;
    cout << "----------------------------------------------" << endl;
    resultsM = DIGITAL.TestPattern(StringS("Thread_BadThread_PinsDoNotMatch2"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_FAIL);

    cout << "----------------------------------------------" << endl;
    cout << " Running Thread_BadThread_PinsDoNotMatch3 (scan patterns with different pins in thread) " << endl;
    cout << "----------------------------------------------" << endl;
    resultsM = DIGITAL.TestPattern(StringS("Thread_BadThread_PinsDoNotMatch3"), true, TM_PASS);
    DLOG.Functional (allPins, resultsM, UTL_VOID,UTL_VOID,UTL_VOID,RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(resultsM == TM_FAIL);
}


