#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include "UtlDatalogMethod.h" // for GetDatalogEnable
#include <unit_test/LtxUtso.h>


#include "MP_DSPCAPT_Common.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterBusIf.h"


////////////////////////////////////////////////////////////////////////////////
#include "MP1Globals.h"
#include <XDB/Phoenix/derived/registers/PHX_MP1.h>
#include <assert.h>


using namespace std;
using namespace MP_DSPCAPT;
using namespace LTXC;
using namespace Core;
using namespace Cosmos;

#undef tr_info
#undef tr_note
#undef tr_warn
#undef tr_err

#define PRINT_BREAKPOINTS 0

#undef DEBUG

#define RUN_FUNC 1      // runs functional patterns
#define RUN_DSP_FUNC 1  // runs dsp patterns as functional patterns (without StartCapture())
#define RUN_DSP 1       // runs dsp patterns with capture
#define RUN_CONFIG_A 1  // runs tests that exercise config_A pins
#define RUN_CONFIG_B 1  // runs tests that exercise config_B pins 

namespace MP_DSPCAPT {
    extern void Dump(const UTL::UnsignedM1D& resultData, size_t sizePerVector);
    extern void Dump(const SortMapEntryVector& sortMapEntryVector);
}

namespace {
    //----------------------------------------------------------------------------
    DIGITAL_COLLECT_MODE GetDigitalCollectMode(DIGITAL_COLLECT_MODE datalogOffCollectMode)
    {
        bool is_on = false, is_fail = false;
        UTLDatalogMethod::GetDatalogEnable(is_on, is_fail);
        if(is_fail) 
            return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_PIN_FAILS;
        else if(is_on)
            return DIGITAL_COLLECT_MODE::DIGITAL_COLLECT_ALL_PINS;
        else
            return datalogOffCollectMode;
    }

    int GetMP1HwType()
    {
        static int mpHwType = -1;
        if (mpHwType < 0)
            mpHwType = UTL_RESOURCE_MANAGER::instance()->GetHardwareType(LTXC::UTL_PHX_HWTYPE_MP1);
        return mpHwType;
    }

    bool IsOnTester() {
        static bool onTester = evc_RunTime::ConnectedToTester();
        return onTester;
    }

    int32 GetMP1CycleCount(const PinML& pins)
    {
        LTXC::Core::Register &reg(LTXC::Core::TesterBusIf().getThreadInfo().getHWContext().getRegister());

        utl_IPinML iPins = UTL_GetInternalPinML(pins);
        iPins.SetFilter(utl_HWAttr(GetMP1HwType()));
        const LTXC::Core::Resource myRsrcs(iPins.GetFilteredTesterBusResource());
        LTXC::Core::SegmentRsrcIter segItr(myRsrcs);
        reg.setResource(*segItr);
        int32 cycleCount = reg.read(LTXC::PHX_MP1::SEG1::PAT::FCC_TSTCB) * 8;
        return cycleCount;
    }

    inline std::string className(const std::string& prettyFunction)
    {
        size_t colons = prettyFunction.find("::");
        if (colons == std::string::npos)
            return "::";
        size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
        size_t end = colons - begin;

        return prettyFunction.substr(begin, end);
    }

    inline UTL_PROPERTY_MANAGER* GetDigitalPropertyManager()
    {
        return UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("digital");
    }

    /////////////////////////////////////////////////////////////////////////////////
    //
    // BreakPoint
    //
    /////////////////////////////////////////////////////////////////////////////////
    void Breakpoint(const char* file, int line, const char* func, const char* label)
    {
        char msg[512];
        char name[512];

        //snprintf(name, 512, "%s:%i: %s:\"%s\"", file, line, className(func).c_str(),label);
        snprintf(name, 512, "%s:%s", className(func).c_str(),label);

        snprintf(msg, 512, "%s: break\n", name);

        if (RunTime.BreakpointActive(name))
        {
            RunTime.Breakpoint(name, msg);
        }
#if PRINT_BREAKPOINTS
        printf(msg);
#endif
    }
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

#define tr_info(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": info: "   <<__CLASS_NAME__<<": "<< (x) << "\n"; } while (0)
#define tr_note(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": note: "   <<__CLASS_NAME__<<": "<< (x) << "\n"; } while (0)
#define tr_warn(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": warning: "<<__CLASS_NAME__<<": "<< (x) << "\n"; } while (0)
#define tr_err(x) do { std::cout << __FILE__ << ":" << __LINE__ << ": error: "  <<__CLASS_NAME__<<": "<< (x) << "\n"; } while (0)

#define info  __FILE__ << ":" << __LINE__ << ": info: "   <<__CLASS_NAME__<<": "
#define note  __FILE__ << ":" << __LINE__ << ": note: "   <<__CLASS_NAME__<<": "
#define warn  __FILE__ << ":" << __LINE__ << ": warning: "<<__CLASS_NAME__<<": "
#define err   __FILE__ << ":" << __LINE__ << ": error: "  <<__CLASS_NAME__<<": "

#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__PRETTY_FUNCTION__,(name))


/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_CAPTURE
//
/////////////////////////////////////////////////////////////////////////////////
TMResultM BurstPattern(const StringS& patternBurst)
{
    IMPORT_UT_CONTEXT();

    TMResultM result = DIGITAL.TestPattern(patternBurst,  DigitalBurstModes(), true);

    CHECK_EQUAL(TM_PASS, result);

    if (result != TM_PASS)
    {
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            cout << err << "Site " << *siteItr << " Pass/Fail status = "
            << ((result[*siteItr] == TM_PASS) ? "TM_PASS" : ((result[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
            << ".  Expected = TM_PASS"
            << endl;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////////
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_SINGLE_FUNC_TEST)
{
    std::cout << std::endl << "PARALLEL_SINGLE_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_A_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_A_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");

}

/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_SINGLE_DSP_FUNC_TEST)
{
    std::cout << std::endl << "PARALLEL_SINGLE_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_A_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_A_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////


    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");

}

const size_t bits_per_int = 8 * sizeof(uint32_t);
const size_t num_mp_channels = 84;

const size_t parallel_single_capture_expect_data_num_words = 24;

const uint32_t parallel_single_capture_expect_data[] =
{
                //    PPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP
                //    111 1111 1112 2222 2222 2666 6665 5556
                //    DDD DDDD DDCD DDDD DDDD CDDD DDDD DDDC
                //    012 3456 78P0 1234 5678 P012 3454 520P
                //                                      
    0x20000000, //0  *LHL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x40200803, //1  *HLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
    0x00000000, //2  *LLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x00200803, //3  *LLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
    0x00000000, //4  *LLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x00201803, //5  *LLL LLLL LLHL LLLL LLLH HLLL LLLL LLHH*
    0x00002000, //6  *LLL LLLL LLLL LLLL LLHL LLLL LLLL LLLL*
    0x00204803, //7  *LLL LLLL LLHL LLLL LHLL HLLL LLLL LLHH*
    0x00008000, //8  *LLL LLLL LLLL LLLL HLLL LLLL LLLL LLLL*
    0x00210803, //9  *LLL LLLL LLHL LLLH LLLL HLLL LLLL LLHH*
    0x00020000, //10 *LLL LLLL LLLL LLHL LLLL LLLL LLLL LLLL*
    0x00240803, //11 *LLL LLLL LLHL LHLL LLLL HLLL LLLL LLHH*
    0x00080000, //12 *LLL LLLL LLLL HLLL LLLL LLLL LLLL LLLL*
    0x00300803, //13 *LLL LLLL LLHH LLLL LLLL HLLL LLLL LLHH*
    0x00000000, //14 *LLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x00200803, //15 *LLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
    0x00000000, //16 *LLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x00200823, //17 *LLL LLLL LLHL LLLL LLLL HLLL LLHL LLHH*
    0x00000040, //18 *LLL LLLL LLLL LLLL LLLL LLLL LHLL LLLL*
    0x00200883, //19 *LLL LLLL LLHL LLLL LLLL HLLL HLLL LLHH*
    0x00000100, //20 *LLL LLLL LLLL LLLL LLLL LLLH LLLL LLLL*
    0x00200a03, //21 *LLL LLLL LLHL LLLL LLLL HLHL LLLL LLHH*
    0x00000400, //22 *LLL LLLL LLLL LLLL LLLL LHLL LLLL LLLL*
    0x00200803, //23 *LLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
};


/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_SINGLE_CAPTURE_TEST)
{
    std::cout << std::endl << "PARALLEL_SINGLE_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(parallel_single_capture_expect_data_num_words);
    PinML execPins("PG_A_SE");


    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_A_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    PinML capturePins("cpins0_patA_se");
    StringS captureRef("cref0_patA_se");
    StringS1D captureNames(1, "cname0_patA_se");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    for (int ii=0; ii<3; ii++) // Repeat 3 times to check if Define once and reuse works (SPR157962)
    {
        StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
        unsigned int num_captures = rtnCaptureNames.GetSize();

        for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
        {
            CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
        }

        DIGITAL.StartCapture(captureNames);

        TMResultM result = BurstPattern(patternBurst);
        DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);


        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);
        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM   wordCount;
        UnsignedM simWordCount(maxWords);
        DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        UnsignedM1D simResultData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
            {
                simResultData[site_no][result_idx] =  parallel_single_capture_expect_data[result_idx];
            }
        }

        DIGITAL.ReadCapture(captureNames[0], resultData, simResultData);

        size_t num_capture_pins = capturePins.GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;
            CHECK_EQUAL(false, isTimeOut[site_no]);
            CHECK_EQUAL(maxWords, wordCount[site_no]);

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(parallel_single_capture_expect_data[result_idx], resultData[site_no][result_idx]);

                if (parallel_single_capture_expect_data[result_idx] != resultData[site_no][result_idx])
                    std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }

        BREAKPOINT("AfterCapture");
    }
    DIGITAL.ClearAllCaptures();
    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain
}

/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_WAIT_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_SINGLE_WAIT_CAPTURE_TEST)
{
    std::cout << std::endl << "PARALLEL_SINGLE_WAIT_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(320);
    PinML execPins("PG_A_SE");


    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_A_SE_All_Wait");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    PinML capturePins("wait_patA_se");
    StringS captureRef("cref_patA_se_wait");
    StringS1D captureNames(1, "cname_patA_se_wait");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    for (int ii=0; ii<3; ii++) // Repeat 3 times to check if Define once and reuse works (SPR157962)
    {
        StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
        unsigned int num_captures = rtnCaptureNames.GetSize();

        for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
        {
            CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
        }

        DIGITAL.StartCapture(captureNames);

        DIGITAL.StartPattern(patternBurst,  DigitalBurstModes(), true);
        TMResultM result = DIGITAL.WaitForPatternResult(TM_NOTEST);
        CHECK_EQUAL(TM_NOTEST, result);

        if (result != TM_NOTEST)
        {
            for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
            {
                cout << err << "Site " << *siteItr << " Pass/Fail status = "
                << ((result[*siteItr] == TM_PASS) ? "TM_PASS" : ((result[*siteItr] == TM_FAIL) ? "TM_FAIL" : "TM_TIMEOUT"))
                << ".  Expected = TM_NOTEST"
                << endl;
            }
        }
        DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

        // wait for the first CPU flag to be set, then clear it
        IntS MinorId (100);
        BoolM expected_time_out (false);        
        BoolM actual_time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        StringS DlogComment = "Wait for CPU flag (1:4)";
        result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        CHECK_EQUAL(TM_PASS, result);
        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);
        if (IsOnTester()) {
            CHECK_EQUAL(true, isTimeOut.AnyEqual(true));     // Captured Count <> Defined Count, should Timeout
        }
        UnsignedM   wordCount;
        UnsignedM simWordCount(maxWords);
        DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
        if (IsOnTester()) {
            CHECK(maxWords != wordCount);
        }
        UTL::UnsignedM1D resultData;
        UnsignedM1D simResultData(maxWords);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
            {
                simResultData[site_no][result_idx] =  parallel_single_capture_expect_data[result_idx];
            }
        }
        // commented out because HUT.err is not working properly at this time.
        //DIGITAL.ReadCapture(captureNames[0], resultData, simResultData); // ReadCapture while PatternBusy not allowed, should fault 
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        // wait for the first CPU flag to be set, then clear it
        actual_time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        DlogComment = "Wait for CPU flag (2:4)";
        result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        CHECK_EQUAL(TM_PASS, result);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        // wait for the first CPU flag to be set, then clear it
        actual_time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        DlogComment = "Wait for CPU flag (3:4)";
        result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        CHECK_EQUAL(TM_PASS, result);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        // wait for the first CPU flag to be set, then clear it
        actual_time_out = DIGITAL.WaitForFlag(DIGITAL_FLAG_CPU, true);
        DlogComment = "Wait for CPU flag (4:4)";
        result = DLOG.Value (actual_time_out, expected_time_out, expected_time_out, UTL_VOID, DlogComment, UTL_VOID, UTL_VOID, MinorId);
        CHECK_EQUAL(TM_PASS, result);
        DIGITAL.SetFlag(DIGITAL_FLAG_CPU, false);

        isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);
        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));     // finished capture, Captured Count == Defined Count, No Timeout
        DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
        CHECK_EQUAL(maxWords, wordCount);
        DIGITAL.ReadCapture(captureNames[0], resultData, simResultData); // Pattern not busy, should be able to read

        size_t num_capture_pins = capturePins.GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        // test for dsp capture time out
        UnsignedM1D expected_data(maxWords);
        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
           UTL::SITE site_no = *siteItr;
           int counter = 0;
           for (int ii=0; ii<expected_data.GetSize(); ii++) {
               if (ii == 32)        // location of a RPT_CPU
                   counter = 40;    // instead of 32 (i.e. +8)

               if (ii == 56)        // location of a RPT_CPU
                   counter = 72;    // instead of 64 (i.e. +8)

               if (ii == 64)        // location of a RPT 2
                   counter = 72;    // instead of 80 (i.e. -8)

               if (ii == 112)       // location of a RPT_CPU
                   counter = 128;   // instead of 120 (i.e. +8)

               if (ii == 120)       // location of a RPT 10
                   counter = 128;   // instead of 136 (i.e. -8)
               if (ii == 128)
                   counter = 128;
               if (ii == 136)
                   counter = 128;
               if (ii == 144)
                   counter = 128;
               if (ii == 152)
                   counter = 128;
               if (ii == 160)
                   counter = 128;
               if (ii == 168)
                   counter = 128;
               if (ii == 176)
                   counter = 128;
               if (ii == 184)
                   counter = 128;

               if (ii == 216)       // location of a RPT 3
                   counter = 152;   // instead of 160 (i.e. -8)
               if (ii == 224)       // location of a RPT 3
                   counter = 152;   // instead of 160 (i.e. -8)

               if (ii == 240)       // location of a RPT_CPU
                   counter = 176;   // instead of 168 (i.e. +8)

               expected_data[site_no][ii] = counter++;
           }
        }

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;
            CHECK_EQUAL(false, isTimeOut[site_no]);
            CHECK_EQUAL(maxWords, wordCount[site_no]);

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(expected_data[site_no][result_idx], resultData[site_no][result_idx]);

                if (expected_data[site_no][result_idx] != resultData[site_no][result_idx])
                    std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << expected_data[site_no][result_idx] << "]:  Expected " << std::hex << expected_data << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (expected_data[site_no][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }

        BREAKPOINT("AfterCapture");
    }
    DIGITAL.ClearAllCaptures();
    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain
}


/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_SINGLE_CAPTURE_AND_FAIL_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_SINGLE_CAPTURE_AND_FAIL_TEST)
{
    std::cout << std::endl << "PARALLEL_SINGLE_CAPTURE_AND_FAIL_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(parallel_single_capture_expect_data_num_words);
    PinML execPins("PG_A_SE");


    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_A_SE_All_Fail");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    PinML capturePins("cpins0_patA_se");
    StringS captureRef("cref0_patA_se");
    StringS1D captureNames(1, "cname0_patA_se");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    unsigned int num_captures = rtnCaptureNames.GetSize();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    const int maxFails = 100;
    const bool enableDlog = true;
    TMResultM result = DIGITAL.TestPattern(patternBurst, DigitalBurstModes(DIGITAL_COLLECT_PIN_FAILS, maxFails), enableDlog, TM_FAIL);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);
    CHECK(result == TM_FAIL);

    BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);
    CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

    UnsignedM   wordCount;
    UnsignedM simWordCount(maxWords);
    DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
    CHECK_EQUAL(maxWords, wordCount);

    UTL::UnsignedM1D resultData;
    UnsignedM1D simResultData(maxWords);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;

        for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
        {
            simResultData[site_no][result_idx] =  parallel_single_capture_expect_data[result_idx];
        }
    }

    DIGITAL.ReadCapture(captureNames[0], resultData, simResultData);

    size_t num_capture_pins = capturePins.GetNumPins();
    size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(maxWords, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(parallel_single_capture_expect_data[result_idx], resultData[site_no][result_idx]);

            if (parallel_single_capture_expect_data[result_idx] != resultData[site_no][result_idx])
                std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
        }
    }

    const int expCycleCount = 112;
    if (IsOnTester()) {
        int32 MP1cycleCount = GetMP1CycleCount(execPins);
        CHECK(MP1cycleCount == expCycleCount);
        if (MP1cycleCount != expCycleCount) {
            std::cout << "    ERROR: MP1 cycle count = " << MP1cycleCount << ".  Expected = " << expCycleCount << "." << std::endl;
        }
    }

    const int numFailCycles = 8;
    IntM numPatInfoRecs = DIGITAL.GetNumPatternInfoRecs();
    if (IsOnTester()) {
        CHECK(numPatInfoRecs == numFailCycles);
        if (numPatInfoRecs != numFailCycles)
            cout << "numPatInfoRecs = " << numPatInfoRecs << ".  Expected = " << numFailCycles << "." << std::endl;
    }

    DigitalPatternInfoStruct patternInfo = DIGITAL.GetPatternInfo();
    CHECK(patternInfo.Burst != UTL_VOID);
    CHECK(patternInfo.Setup != UTL_VOID);
    CHECK(patternInfo.BurstName == patternBurst);
    CHECK(patternInfo.Mode == GetDigitalCollectMode(DIGITAL_COLLECT_PIN_FAILS));

    DigitalPatternPinStruct patternPinInfo = DIGITAL.GetPatternPinInfo();
    CHECK(patternPinInfo.Pins != UTL_VOID);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        if (IsOnTester()) {
            CHECK(patternInfo.Result[*siteItr] == TM_FAIL);
            CHECK_EQUAL(numFailCycles, patternInfo.NumRecords[*siteItr]);
        }
        if (patternInfo.NumRecords[*siteItr] == numFailCycles) {
            int expPatternInfoCountArray[numFailCycles]      = {   25,32,41,48,57,64,73,80 };
            for (int ii = 0; ii < patternInfo.NumRecords[*siteItr]; ++ii) {
                CHECK_EQUAL(expPatternInfoCountArray[ii], patternInfo.Count[*siteItr][ii]);
                if (expPatternInfoCountArray[ii] != patternInfo.Count[*siteItr][ii]) {
                    std::cout << "    ERROR: patternInfo.Count[" << *siteItr << "][" << ii << "] = " << patternInfo.Count[*siteItr][ii] 
                              << ".  Expected = " << expPatternInfoCountArray[ii] << "." << std::endl;
                }
            }
        }
        if (IsOnTester()) {
            CHECK_EQUAL(numFailCycles, patternPinInfo.NumRecords[*siteItr]);
        }
        if (patternPinInfo.NumRecords[*siteItr] == numFailCycles) {
            CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][0]);
            CHECK_EQUAL(1, patternPinInfo.FailingPinsCount[*siteItr][1]);

            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][0][50]); // true: pass
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][1][61]); 
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][2][50]);
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][3][61]);           
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][4][50]); 
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][5][61]);           
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][6][50]);
            CHECK_EQUAL(false, patternPinInfo.PinStatus[*siteItr][7][61]);                   
        }
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain
}


/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_MULTI_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_MULTI_FUNC_TEST)
{
    std::cout << std::endl << "PARALLEL_MULTI_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;       
          return;
      }
    } // release semaphore


    PinML execPins("PG_B_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_B_SE";
    StringS patternBurst("PatBurst_B_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_MULTI_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_MULTI_DSP_FUNC_TEST)
{
    std::cout << std::endl << "PARALLEL_MULTI_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore


    PinML execPins("PG_B_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_B_SE";
    StringS patternBurst("PatBurst_B_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

const size_t parallel_multi_capture_load_data_num_words = 16;

const size_t num_captures = 3;

const uint32_t parallel_multi_capture_expect_data[num_captures][parallel_multi_capture_load_data_num_words] =
{
   // Capture cname0_patB_se
   {
                 //    PPPP PPPP PPPP PPPP PPPP PPPP
                 //    0000 0000 0033 3333 3333 4444
                 //    DDDD DDDD DCDD DDDD DDDC DDDC
                 //    0123 4567 8P01 2345 678P 678P
                 //   
       0x400000, //0  *LHLL LLLL LLLL LLLL LLLL LLLL*  
       0x804013, //1  *HLLL LLLL LHLL LLLL LLLH LLHH*  
       0x000004, //2  *LLLL LLLL LLLL LLLL LLLL LHLL*  
       0x004019, //3  *LLLL LLLL LHLL LLLL LLLH HLLH*  
       0x000004, //4  *LLLL LLLL LLLL LLLL LLLL LHLL*  
       0x004033, //5  *LLLL LLLL LHLL LLLL LLHH LLHH* 
       0x000044, //6  *LLLL LLLL LLLL LLLL LHLL LHLL*  
       0x004099, //7  *LLLL LLLL LHLL LLLL HLLH HLLH*  
       0x000108, //8  *LLLL LLLL LLLL LLLH LLLL HLLL*  
       0x004215, //9  *LLLL LLLL LHLL LLHL LLLH LHLH*  
       0x000402, //10 *LLLL LLLL LLLL LHLL LLLL LLHL*  
       0x004815, //11 *LLLL LLLL LHLL HLLL LLLH LHLH*  
       0x001008, //12 *LLLL LLLL LLLH LLLL LLLL HLLL*  
       0x006015, //13 *LLLL LLLL LHHL LLLL LLLH LHLH*  
       0x000002, //14 *LLLL LLLL LLLL LLLL LLLL LLHL*  
       0x004015, //15 *LLLL LLLL LHLL LLLL LLLH LHLH*  
   },
   // Capture cname1_patB_se
   {
            //    PP
            //    66
            //    DD
            //    67
            //  
       0x0, //0  *LL*
       0x0, //1  *LL*
       0x0, //2  *LL*
       0x1, //3  *LH*
       0x2, //4  *HL*
       0x1, //5  *LH*
       0x0, //6  *LL*
       0x0, //7  *LL*
       0x0, //8  *LL*
       0x1, //9  *LH*
       0x2, //10 *HL*
       0x1, //11 *LH*
       0x0, //12 *LL*
       0x0, //13 *LL*
       0x0, //14 *LL*
       0x1, //15 *LH*
   },
   // Capture cname2_patB_se
   {        //    P
            //    6
            //    C
            //    P
            //  
       0x0, //0  *L*
       0x1, //1  *H*
       0x0, //2  *L*
       0x1, //3  *H*
       0x0, //4  *L*
       0x1, //5  *H*
       0x0, //6  *L*
       0x1, //7  *H*
       0x0, //8  *L*
       0x1, //9  *H*
       0x0, //10 *L*
       0x1, //11 *H*
       0x0, //12 *L*
       0x1, //13 *H*
       0x0, //14 *L*
       0x1, //15 *H*
   }
};


/////////////////////////////////////////////////////////////////////////////////
//
// PARALLEL_MULTI_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(PARALLEL_MULTI_CAPTURE_TEST)
{
    std::cout << std::endl << "PARALLEL_MULTI_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // check adapter board against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb1 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_1site_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb1 != NULL);
      Loadboard* expected_lb2 = (Loadboard *)TR_FindSymbol("lb_MP1_2sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb2 != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if (((active_lb != expected_lb1) && (active_lb != expected_lb2)) || (!RUN_DSP) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(parallel_multi_capture_load_data_num_words);

    PinML execPins("PG_B_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_B_SE";
    StringS patternBurst("PatBurst_B_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    const char* capture_pins[num_captures]  = { "cpins0_patB_se", "cpins1_patB_se", "cpins2_patB_se" };
    const char* capture_names[num_captures] = { "cname0_patB_se", "cname1_patB_se", "cname2_patB_se" };
    const char* capture_refs[num_captures] =  { "cref0_patB_se",  "cref1_patB_se",  "cref2_patB_se"  };

    PinML capturePins[num_captures];
    StringS1D captureNames(num_captures);
    StringS1D captureRefs(num_captures);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        capturePins[capture_idx]  = capture_pins[capture_idx];
        captureNames[capture_idx] = capture_names[capture_idx];
        captureRefs[capture_idx]  = capture_refs[capture_idx];
        DIGITAL.DefineParallelCapture(capturePins[capture_idx], captureNames[capture_idx], captureRefs[capture_idx], maxWords);
    }

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[capture_idx]);

        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM wordCount;
        UnsignedM simWordCount(maxWords);
        DIGITAL.ReadCaptureWordCount(captureNames[capture_idx], wordCount, simWordCount);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        UnsignedM1D simResultData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
            {
                simResultData[site_no][result_idx] =  parallel_multi_capture_expect_data[capture_idx][result_idx];
            }
        }

        DIGITAL.ReadCapture(captureNames[capture_idx], resultData, simResultData);

        size_t num_capture_pins = capturePins[capture_idx].GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(parallel_multi_capture_expect_data[capture_idx][result_idx], resultData[site_no][result_idx]);

                if (parallel_multi_capture_expect_data[capture_idx][result_idx] != resultData[site_no][result_idx])
                    std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << parallel_multi_capture_expect_data[capture_idx][result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (parallel_multi_capture_expect_data[capture_idx][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.
}

/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_SINGLE_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_SINGLE_FUNC_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_SINGLE_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variation of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_C_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_C_SE";
    StringS patternBurst("PatBurst_C_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_SINGLE_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_SINGLE_DSP_FUNC_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_SINGLE_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variation of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_C_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_C_SE";
    StringS patternBurst("PatBurst_C_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

const size_t large_parallel_single_capture_expect_data_num_words = 24;

const uint32_t large_parallel_single_capture_expect_data[] =
{
                            //    PP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP
                            //    11 1111 1111 2222 2222 2266 6666 5555, 6888 8888 8889 9999 9999 9111 1111 1111
                            //    DD DDDD DDDC DDDD DDDD DCDD DDDD DDDD, CDDD DDDD DDCD DDDD DDDD C333 3332 2223
                            //    01 2345 678P 0123 4567 8P01 2345 4520, P012 3456 78P0 1234 5678 PDDD DDDD DDDC
                            //                                                                     012 3454 520P
                            //                                                                            
    0x20000000, 0x10000000, //0  *LH LLLL LLLL LLLL LLLL LLLL LLLL LLLL, LLHL LLLL LLLL LLLL LLLL LLLL LLLL LLLL* 
    0xc0200803, 0x20100401, //1  *HL LLLL LLLH LLLL LLLL LHLL LLLL LLLH, HHLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH* 
    0x00000000, 0x00000000, //2  *LL LLLL LLLL LLLL LLLL LLLL LLLL LLLL, LLLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL* 
    0x80200803, 0x00100401, //3  *LL LLLL LLLH LLLL LLLL LHLL LLLL LLLH, HLLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH* 
    0x00000000, 0x00000000, //4  *LL LLLL LLLL LLLL LLLL LLLL LLLL LLLL, LLLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL* 
    0x80201803, 0x00100c01, //5  *LL LLLL LLLH LLLL LLLL HHLL LLLL LLLH, HLLL LLLL LLHL LLLL LLLH HLLL LLLL LLHH* 
    0x00002000, 0x00001000, //6  *LL LLLL LLLL LLLL LLLH LLLL LLLL LLLL, LLLL LLLL LLLL LLLL LLHL LLLL LLLL LLLL* 
    0x80204803, 0x00102401, //7  *LL LLLL LLLH LLLL LLHL LHLL LLLL LLLH, HLLL LLLL LLHL LLLL LHLL HLLL LLLL LLHH* 
    0x00008000, 0x00004000, //8  *LL LLLL LLLL LLLL LHLL LLLL LLLL LLLL, LLLL LLLL LLLL LLLL HLLL LLLL LLLL LLLL*
    0x80210803, 0x00108401, //9  *LL LLLL LLLH LLLL HLLL LHLL LLLL LLLH, HLLL LLLL LLHL LLLH LLLL HLLL LLLL LLHH*
    0x00020000, 0x00010000, //10 *LL LLLL LLLL LLLH LLLL LLLL LLLL LLLL, LLLL LLLL LLLL LLHL LLLL LLLL LLLL LLLL*
    0x80240803, 0x00120401, //11 *LL LLLL LLLH LLHL LLLL LHLL LLLL LLLH, HLLL LLLL LLHL LHLL LLLL HLLL LLLL LLHH*
    0x00080000, 0x00040000, //12 *LL LLLL LLLL LHLL LLLL LLLL LLLL LLLL, LLLL LLLL LLLL HLLL LLLL LLLL LLLL LLLL*
    0x80300803, 0x00180401, //13 *LL LLLL LLLH HLLL LLLL LHLL LLLL LLLH, HLLL LLLL LLHH LLLL LLLL HLLL LLLL LLHH*
    0x00000000, 0x00000000, //14 *LL LLLL LLLL LLLL LLLL LLLL LLLL LLLL, LLLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x80200803, 0x00100401, //15 *LL LLLL LLLH LLLL LLLL LHLL LLLL LLLH, HLLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
    0x00000000, 0x00000000, //16 *LL LLLL LLLL LLLL LLLL LLLL LLLL LLLL, LLLL LLLL LLLL LLLL LLLL LLLL LLLL LLLL*
    0x80200823, 0x00100411, //17 *LL LLLL LLLH LLLL LLLL LHLL LLLH LLLH, HLLL LLLL LLHL LLLL LLLL HLLL LLHL LLHH*
    0x00000040, 0x00000020, //18 *LL LLLL LLLL LLLL LLLL LLLL LLHL LLLL, LLLL LLLL LLLL LLLL LLLL LLLL LHLL LLLL*
    0x80200883, 0x00100441, //19 *LL LLLL LLLH LLLL LLLL LHLL LHLL LLLH, HLLL LLLL LLHL LLLL LLLL HLLL HLLL LLHH*
    0x00000100, 0x00000080, //20 *LL LLLL LLLL LLLL LLLL LLLL HLLL LLLL, LLLL LLLL LLLL LLLL LLLL LLLH LLLL LLLL*
    0x80200a03, 0x00100501, //21 *LL LLLL LLLH LLLL LLLL LHLH LLLL LLLH, HLLL LLLL LLHL LLLL LLLL HLHL LLLL LLHH*
    0x00000400, 0x00000200, //22 *LL LLLL LLLL LLLL LLLL LLHL LLLL LLLL, LLLL LLLL LLLL LLLL LLLL LHLL LLLL LLLL*
    0x80200803, 0x00100401  //23 *LL LLLL LLLH LLLL LLLL LHLL LLLL LLLH, HLLL LLLL LLHL LLLL LLLL HLLL LLLL LLHH*
};

/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_SINGLE_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_SINGLE_CAPTURE_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_SINGLE_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variation of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(large_parallel_single_capture_expect_data_num_words);
    PinML execPins("PG_C_SE");


    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_C_SE";
    StringS patternBurst("PatBurst_C_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    PinML capturePins("cpins0_patC_se");
    StringS captureRef("cref0_patC_se");
    StringS1D captureNames(1, "cname0_patC_se");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    unsigned int num_captures = rtnCaptureNames.GetSize();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);

    CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

    UnsignedM   wordCount;
    UnsignedM simWordCount(maxWords);
    DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
    CHECK_EQUAL(maxWords, wordCount);

    UTL::UnsignedM1D resultData;
    UnsignedM1D simResultData(maxWords);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;

        for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
        {
            simResultData[site_no][result_idx] =  large_parallel_single_capture_expect_data[result_idx];
        }
    }

    DIGITAL.ReadCapture(captureNames[0], resultData, simResultData);

    size_t num_capture_pins = capturePins.GetNumPins();
    size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(maxWords, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(large_parallel_single_capture_expect_data[result_idx], resultData[site_no][result_idx]);

            if (large_parallel_single_capture_expect_data[result_idx] != resultData[site_no][result_idx])
                std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << large_parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (large_parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
        }
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.
}

/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_MULTI_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_MULTI_FUNC_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_MULTI_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variations of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_D_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_D_SE";
    StringS patternBurst("PatBurst_D_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);


    BREAKPOINT("AfterBurst");
}

/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_MULTI_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_MULTI_DSP_FUNC_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_MULTI_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variations of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_D_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_D_SE";
    StringS patternBurst("PatBurst_D_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

const size_t large_parallel_multi_capture_load_data_num_words = 16;

const uint32_t large_parallel_multi_capture_expect_data[num_captures][large_parallel_multi_capture_load_data_num_words * 2] =
{
   // Capture cname0_patD_se
   {
                   //    PP PPPP PPPP PPPP PPPP PPPP PPPP PPPP
                   //    00 0000 0000 3333 3333 3344 4466 6777
                   //    DD DDDD DDDD DDDD DDDD DCDD DCDD CDDD
                   //    01 2345 678P 0123 4567 8P67 8P67 P012
                   //                                
       0x10000002, //0  *LH LLLL LLLL LLLL LLLL LLLL LLLL LLHL*
       0x201004cc, //1  *HL LLLL LLLH LLLL LLLL LHLL HHLL HHLL*
       0x00000100, //2  *LL LLLL LLLL LLLL LLLL LLLH LLLL LLLL*
       0x00100648, //3  *LL LLLL LLLH LLLL LLLL LHHL LHLL HLLL*
       0x00000100, //4  *LL LLLL LLLL LLLL LLLL LLLH LLLL LLLL*
       0x00100cc8, //5  *LL LLLL LLLH LLLL LLLL HHLL HHLL HLLL*
       0x00001100, //6  *LL LLLL LLLL LLLL LLLH LLLH LLLL LLLL*
       0x00102648, //7  *LL LLLL LLLH LLLL LLHL LHHL LHLL HLLL*
       0x00004200, //8  *LL LLLL LLLL LLLL LHLL LLHL LLLL LLLL*
       0x00108548, //9  *LL LLLL LLLH LLLL HLLL LHLH LHLL HLLL*
       0x00010080, //10 *LL LLLL LLLL LLLH LLLL LLLL HLLL LLLL*
       0x00120548, //11 *LL LLLL LLLH LLHL LLLL LHLH LHLL HLLL*
       0x00040200, //12 *LL LLLL LLLL LHLL LLLL LLHL LLLL LLLL*
       0x00180548, //13 *LL LLLL LLLH HLLL LLLL LHLH LHLL HLLL*
       0x00000080, //14 *LL LLLL LLLL LLLL LLLL LLLL HLLL LLLL*
       0x00100548, //15 *LL LLLL LLLH LLLL LLLL LHLH LHLL HLLL*
   },                
   // Capture cname1_patD_se
   {
                  //    PPP PPPP PPPP PPPP PPPP PPPP
                  //    777 7777 1111 1111 1111 1111
                  //    DDD DDDC 0000 0000 0011 1133
                  //    345 678P DDDD DDDD DCDD DCDD
                  //             0123 4567 8P67 8P67
                  //                              
       0x0000000, //0  *LLL LLLL LLLL LLLL LLLL LLLL*
       0x001004c, //1  *LLL LLLH LLLL LLLL LHLL HHLL*
       0x0000010, //2  *LLL LLLL LLLL LLLL LLLH LLLL*
       0x0010064, //3  *LLL LLLH LLLL LLLL LHHL LHLL*
       0x0000010, //4  *LLL LLLL LLLL LLLL LLLH LLLL*
       0x00100cc, //5  *LLL LLLH LLLL LLLL HHLL HHLL*
       0x0000110, //6  *LLL LLLL LLLL LLLH LLLH LLLL*
       0x0010264, //7  *LLL LLLH LLLL LLHL LHHL LHLL*
       0x0000420, //8  *LLL LLLL LLLL LHLL LLHL LLLL*
       0x0010854, //9  *LLL LLLH LLLL HLLL LHLH LHLL*
       0x0001008, //10 *LLL LLLL LLLH LLLL LLLL HLLL*
       0x0012054, //11 *LLL LLLH LLHL LLLL LHLH LHLL*
       0x0004020, //12 *LLL LLLL LHLL LLLL LLHL LLLL*
       0x0018054, //13 *LLL LLLH HLLL LLLL LHLH LHLL*
       0x0000008, //14 *LLL LLLL LLLL LLLL LLLL HLLL*
       0x0010054, //15 *LLL LLLH LLLL LLLL LHLH LHLL*
   },
   // Capture cname2_patD_se
   {
            //    P
            //    1
            //    3
            //    C
            //    P
            //  
       0x0, //0  *L*
       0x1, //1  *H*
       0x0, //2  *L*
       0x1, //3  *H*
       0x0, //4  *L*
       0x1, //5  *H*
       0x0, //6  *L*
       0x1, //7  *H*
       0x0, //8  *L*
       0x1, //9  *H*
       0x0, //10 *L*
       0x1, //11 *H*
       0x0, //12 *L*
       0x1, //13 *H*
       0x0, //14 *L*
       0x1, //15 *H*
   }
};


/////////////////////////////////////////////////////////////////////////////////
//
// LARGE_PARALLEL_MULTI_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(LARGE_PARALLEL_MULTI_CAPTURE_TEST)
{
    std::cout << std::endl << "LARGE_PARALLEL_MULTI_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0) // Executes for Single Site variations of the HUT only (for efficiency)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_1site_2slots_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(large_parallel_multi_capture_load_data_num_words);

    PinML execPins("PG_D_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_D_SE";
    StringS patternBurst("PatBurst_D_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    const char* capture_pins[num_captures]  = { "cpins0_patD_se", "cpins1_patD_se", "cpins2_patD_se" };
    const char* capture_names[num_captures] = { "cname0_patD_se", "cname1_patD_se", "cname2_patD_se" };
    const char* capture_refs[num_captures] =  { "cref0_patD_se",  "cref1_patD_se",  "cref2_patD_se"  };

    PinML capturePins[num_captures];
    StringS1D captureNames(num_captures);
    StringS1D captureRefs(num_captures);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        capturePins[capture_idx]  = capture_pins[capture_idx];
        captureNames[capture_idx] = capture_names[capture_idx];
        captureRefs[capture_idx]  = capture_refs[capture_idx];
        DIGITAL.DefineParallelCapture(capturePins[capture_idx], captureNames[capture_idx], captureRefs[capture_idx], maxWords);
    }

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    bool breakFail = false;

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        //std::cout << "Capture" << captureNames[capture_idx] << " with capture pins " << capture_pins[capture_idx]  << " and capture ref " <<  capture_refs[capture_idx] << std::endl;

        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[capture_idx]);

        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM wordCount;
        UnsignedM simWordCount(maxWords);
        DIGITAL.ReadCaptureWordCount(captureNames[capture_idx], wordCount, simWordCount);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        UnsignedM1D simResultData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
            {
                simResultData[site_no][result_idx] =  large_parallel_multi_capture_expect_data[capture_idx][result_idx];
            }
        }

        DIGITAL.ReadCapture(captureNames[capture_idx], resultData, simResultData);

        size_t num_capture_pins = capturePins[capture_idx].GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(large_parallel_multi_capture_expect_data[capture_idx][result_idx], resultData[site_no][result_idx]);

                if (large_parallel_multi_capture_expect_data[capture_idx][result_idx] != resultData[site_no][result_idx]) {
                    std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << large_parallel_multi_capture_expect_data[capture_idx][result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (large_parallel_multi_capture_expect_data[capture_idx][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
                    breakFail = true;
                }
            }
        }
    }

    if (breakFail) {
       BREAKPOINT("AfterCaptureOnFail");
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.
}

/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_SINGLE_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_SINGLE_FUNC_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_SINGLE_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_E_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_E_SE";
    StringS patternBurst("PatBurst_E_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_SINGLE_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_SINGLE_DSP_FUNC_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_SINGLE_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_E_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_E_SE";
    StringS patternBurst("PatBurst_E_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

const size_t small_parallel_single_capture_expect_data_num_words = 24;

const uint32_t small_parallel_single_capture_expect_data[] =
{
           //    PP PPPP PPPP
           //    11 1111 1111
           //    DD DDDD DDDC
           //    01 2345 678P
           //            
    0x100, //0  *LH LLLL LLLL*
    0x201, //1  *HL LLLL LLLH*
    0x200, //2  *HL LLLL LLLL*
    0x101, //3  *LH LLLL LLLH*
    0x080, //4  *LL HLLL LLLL*
    0x041, //5  *LL LHLL LLLH*
    0x020, //6  *LL LLHL LLLL*
    0x011, //7  *LL LLLH LLLH*
    0x008, //8  *LL LLLL HLLL*
    0x005, //9  *LL LLLL LHLH*
    0x002, //10 *LL LLLL LLHL*
    0x005, //11 *LL LLLL LHLH*
    0x008, //12 *LL LLLL HLLL*
    0x011, //13 *LL LLLH LLLH*
    0x020, //14 *LL LLHL LLLL*
    0x041, //15 *LL LHLL LLLH*
    0x080, //16 *LL HLLL LLLL*
    0x101, //17 *LH LLLL LLLH*
    0x200, //18 *HL LLLL LLLL*
    0x201, //19 *HL LLLL LLLH*
    0x100, //20 *LH LLLL LLLL*
    0x081, //21 *LL HLLL LLLH*
    0x040, //22 *LL LHLL LLLL*
    0x021, //23 *LL LLHL LLLH*

};

/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_SINGLE_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_SINGLE_CAPTURE_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_SINGLE_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP) || (!RUN_CONFIG_A)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(small_parallel_single_capture_expect_data_num_words);
    PinML execPins("PG_E_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_E_SE";
    StringS patternBurst("PatBurst_E_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    PinML capturePins("cpins0_patE_se");
    StringS captureRef("cref0_patE_se");
    StringS1D captureNames(1, "cname0_patE_se");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    unsigned int num_captures = rtnCaptureNames.GetSize();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);
    CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

    UnsignedM   wordCount;
    UnsignedM simWordCount(maxWords);
    DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, simWordCount);
    CHECK_EQUAL(maxWords, wordCount);

    UTL::UnsignedM1D resultData;
    UnsignedM1D simResultData(maxWords);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;

        for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
        {
            simResultData[site_no][result_idx] =  small_parallel_single_capture_expect_data[result_idx];
        }
    }

    DIGITAL.ReadCapture(captureNames[0], resultData, simResultData);

    size_t num_capture_pins = capturePins.GetNumPins();
    size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
    MP_DSPCAPT::Dump(resultData, size_per_vector);

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        UTL::SITE site_no = *siteItr;
        CHECK_EQUAL(false, isTimeOut[site_no]);
        CHECK_EQUAL(maxWords, wordCount[site_no]);

        for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
        {
            CHECK_EQUAL(small_parallel_single_capture_expect_data[result_idx], resultData[site_no][result_idx]);

            if (small_parallel_single_capture_expect_data[result_idx] != resultData[site_no][result_idx])
                std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << small_parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (small_parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
        }
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain
}

/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_MULTI_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_MULTI_FUNC_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_MULTI_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_F_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_F_SE";
    StringS patternBurst("PatBurst_F_SE_All_Func");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_MULTI_DSP_FUNC_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_MULTI_DSP_FUNC_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_MULTI_DSP_FUNC_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP_FUNC) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    PinML execPins("PG_F_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_F_SE";
    StringS patternBurst("PatBurst_F_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////

    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    BREAKPOINT("AfterBurst");
}

const size_t small_parallel_multi_capture_load_data_num_words = 16;

const uint32_t small_parallel_multi_capture_expect_data[num_captures][small_parallel_multi_capture_load_data_num_words] =
{
   // Capture cname0_patF_se
   {
             //    PPP PPPP
             //    000 0000
             //    DDD DDDD
             //    012 3456
             //        
       0x20, //0  *LHL LLLL*
       0x40, //1  *HLL LLLL*
       0x20, //2  *LHL LLLL*
       0x10, //3  *LLH LLLL*
       0x08, //4  *LLL HLLL*
       0x04, //5  *LLL LHLL*;
       0x02, //6  *LLL LLHL*
       0x01, //7  *LLL LLLH*
       0x00, //8  *LLL LLLL*
       0x00, //9  *LLL LLLL*
       0x00, //10 *LLL LLLL*
       0x01, //11 *LLL LLLH*
       0x02, //12 *LLL LLHL*
       0x04, //13 *LLL LHLL*
       0x08, //14 *LLL HLLL*
       0x10, //15 *LLH LLLL*
   },
   // Capture cname1_patF_se
   {
             //    PP
             //    00
             //    DD
             //    78
             //  
        0x0, //0  *LL*
        0x0, //1  *LL*
        0x0, //2  *LL*
        0x0, //3  *LL*
        0x0, //4  *LL*
        0x0, //5  *LL*;
        0x0, //6  *LL*
        0x0, //7  *LL*
        0x2, //8  *HL*
        0x1, //9  *LH*
        0x2, //10 *HL*
        0x0, //11 *LL*
        0x0, //12 *LL*
        0x0, //13 *LL*
        0x0, //14 *LL*
        0x0, //15 *LL*
   },
   // Capture cname2_patF_se
   {
            //    P
            //    0
            //    C
            //    P
            //  
       0x0, //0  *L*
       0x1, //1  *H*
       0x0, //2  *L*
       0x1, //3  *H*
       0x0, //4  *L*
       0x1, //5  *H*
       0x0, //6  *L*
       0x1, //7  *H*
       0x0, //8  *L*
       0x1, //9  *H*
       0x0, //10 *L*
       0x1, //11 *H*
       0x0, //12 *L*
       0x1, //13 *H*
       0x0, //14 *L*
       0x1, //15 *H*
   }
};


/////////////////////////////////////////////////////////////////////////////////
//
// SMALL_PARALLEL_MULTI_CAPTURE_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(SMALL_PARALLEL_MULTI_CAPTURE_TEST)
{
    std::cout << std::endl << "SMALL_PARALLEL_MULTI_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    { // Check AdapteBoard against expected
      SharedMemory::lock shmLock; // get semaphore to access shared memory
      Loadboard* expected_lb = (Loadboard *)TR_FindSymbol("lb_MP1_4sites_2sites_per_slot_generic", EV_LOADBOARD);
      assert(expected_lb != NULL);
      Loadboard* active_lb = (Loadboard*) EV_CURTP->GetActiveLoadboard();
      assert(active_lb != NULL);

      if ((active_lb != expected_lb) || (!RUN_DSP) || (!RUN_CONFIG_B)) {
          std::cout << std::endl << ".....skipped, invalid Adapter Board!" << std::endl;
          return;
      }
    } // release semaphore

    UnsignedS maxWords(small_parallel_multi_capture_load_data_num_words);

    PinML execPins("PG_F_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_F_SE";
    StringS patternBurst("PatBurst_F_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;    
    ///////////////////////////////////////////////////////////////////////////////////
    bool onTester = evc_RunTime::ConnectedToTester();
    ///////////////////////////////////////////////////////////////////////////////////
    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    ///////////////////////////////////////////////////////////////////////////////////

    const char* capture_pins[num_captures]  = { "cpins0_patF_se", "cpins1_patF_se", "cpins2_patF_se" };
    const char* capture_names[num_captures] = { "cname0_patF_se", "cname1_patF_se", "cname2_patF_se" };
    const char* capture_refs[num_captures] =  { "cref0_patF_se",  "cref1_patF_se",  "cref2_patF_se"  };

    PinML capturePins[num_captures];
    StringS1D captureNames(num_captures);
    StringS1D captureRefs(num_captures);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        capturePins[capture_idx]  = capture_pins[capture_idx];
        captureNames[capture_idx] = capture_names[capture_idx];
        captureRefs[capture_idx]  = capture_refs[capture_idx];
        DIGITAL.DefineParallelCapture(capturePins[capture_idx], captureNames[capture_idx], captureRefs[capture_idx], maxWords);
    }

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = BurstPattern(patternBurst);
    DLOG.Functional(execPins, result, UTL_VOID, UTL_VOID, UTL_VOID, RunTime.GetActiveTestBlockIndex() * 10000, ER_PASS);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[capture_idx]);

        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM wordCount;
        UnsignedM simWordCount(maxWords);
        DIGITAL.ReadCaptureWordCount(captureNames[capture_idx], wordCount, simWordCount);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        UnsignedM1D simResultData(maxWords);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < simResultData.GetSize(); result_idx++)
            {
                simResultData[site_no][result_idx] =  small_parallel_multi_capture_expect_data[capture_idx][result_idx];
            }
        }

        DIGITAL.ReadCapture(captureNames[capture_idx], resultData, simResultData);

        size_t num_capture_pins = capturePins[capture_idx].GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(small_parallel_multi_capture_expect_data[capture_idx][result_idx], resultData[site_no][result_idx]);

                if (small_parallel_multi_capture_expect_data[capture_idx][result_idx] != resultData[site_no][result_idx])
                    std::cout << "    WordIdx " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << small_parallel_multi_capture_expect_data[capture_idx][result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (small_parallel_multi_capture_expect_data[capture_idx][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }
    }

    BREAKPOINT("AfterCapture");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

}

//////////////////////////////////////////////////////// Done /////////////////////////////////////////////////


