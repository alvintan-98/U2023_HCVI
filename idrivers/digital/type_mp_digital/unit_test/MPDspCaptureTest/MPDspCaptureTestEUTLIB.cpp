#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <unit_test/LtxUtso.h>
#include "MP_DSPCAPT_SegmentAccess.h"


////////////////////////////////////////////////////////////////////////////////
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

namespace MP_DSPCAPT {
    extern void Dump(const UTL::UnsignedM1D& resultData, size_t sizePerVector);
    extern void Dump(const SortMapEntryVector& sortMapEntryVector);
}

namespace {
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

        snprintf(name, 512, "%s:%i: %s:\"%s\"", file, line, className(func).c_str(),label);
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
TMResultM TestPattern(const StringS& patternBurst)
{
    IMPORT_UT_CONTEXT();

    TMResultM result = DIGITAL.TestPattern(patternBurst, false, TM_PASS);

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




const size_t bits_per_int = 8 * sizeof(uint32_t);

typedef std::map<uint32_t, LoadCaptureData*> LoadCaptureDataMap;

const size_t num_mp_channels = 84;

uint32_t board_channel_to_mem_channel[num_mp_channels] =
{
   0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, //  0 - 11
  10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19, // 12 - 23
  20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, // 24 - 35
  30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39, // 36 - 47
  40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, // 48 - 59
  50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60, // 60 - 71
  61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71  // 72 - 83
};

/////////////////////////////////////////////////////////////////////////////////
//
// loadSimData
//
/////////////////////////////////////////////////////////////////////////////////
void loadSimData(const PinML& pins, const uint32_t* simData, size_t numWords)

{

    const size_t channels_per_segment = 72;
    const size_t size_per_segment = (channels_per_segment + bits_per_int - 1) / bits_per_int;

    size_t numPins = pins.GetNumPins();
    size_t size_per_vector = (numPins + bits_per_int - 1) / bits_per_int;
    size_t dest_size = numWords * size_per_segment;

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    LoadCaptureDataMap loadCaptureDataMap;

    utl_IPinML iPins = UTL_GetInternalPinML(pins);

        for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
        {


        //for (utl_IPinMLIter pinIter = iPins.Begin(); !pinIter.End(); ++pinIter)
        for (int pinIndex = 0; pinIndex < numPins; pinIndex++)
        {
            //const utl_PinSRec& pinSRec = *pinIter;
            const utl_PinSRec pinSRec = iPins.GetFilteredPinRec(siteIter.GetValue(), pinIndex);

            assert(pinSRec.Valid());
            UTL::SITE siteNo = pinSRec.GetSite();
            size_t pinIndex2 = (numPins - 1 - pinSRec.GetPinIndex()) ;
            RegisterBus& registerBus = pinSRec.GetTesterBusResourceItem().getRegisterBus();
            uint32_t segmentNo = GetSegmentNo(&registerBus);
            size_t src_shift = pinIndex2 % bits_per_int;
            size_t memChannelNo = board_channel_to_mem_channel[pinSRec.GetBoardChannel()];
            size_t dest_shift = memChannelNo % bits_per_int;

#ifdef DEBUG
            std::cout << "PinSRec {" << std::endl;
            std::cout << "  Site = SITE_" << siteNo << std::endl;
            std::cout << "  pinIndex = " << pinIndex << std::endl;
            std::cout << "  segmentNo = " << segmentNo << std::endl;
            std::cout << "  boardChannel = " << pinSRec.GetBoardChannel() << std::endl;
            std::cout << "  memChannelNo = " << memChannelNo << std::endl;
            std::cout << "  src_shift = " << src_shift << std::endl;
            std::cout << "  dest_shift = " << dest_shift << std::endl;
            std::cout << "}" << std::endl;
#endif

            if (loadCaptureDataMap.count(segmentNo) <= 0) {
               loadCaptureDataMap[segmentNo] = new LoadCaptureData(numWords);
            }

            size_t src_idx = 0;
            for (size_t dest_idx = 0; dest_idx < dest_size; dest_idx += size_per_segment, src_idx += size_per_vector)
            {
                LoadCaptureData* loadCaptureData = loadCaptureDataMap[segmentNo];
                (*loadCaptureData)[dest_idx + (memChannelNo / bits_per_int)] |= ((simData[src_idx + (pinIndex2 / bits_per_int)] & (1 << src_shift)) >> src_shift) << dest_shift;
            }

        }
        }

    for (SegmentAccessMgr::iterator segmentAccessIter = segmentAccessMgr->begin(); segmentAccessIter != segmentAccessMgr->end(); ++segmentAccessIter)
    {
        uint32_t segmentNo = segmentAccessIter->first;
        SegmentAccess* segmentAccess = segmentAccessIter->second;
        LoadCaptureData* loadCaptureData = loadCaptureDataMap[segmentNo];
        loadCaptureData->Dump();
        segmentAccess->LoadData(*loadCaptureData);
        delete loadCaptureData;
    }

    loadCaptureDataMap.clear();
}


/////////////////////////////////////////////////////////////////////////////////
//
// DEFAULTS_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(DEFAULTS_TEST)
{
    std::cout << std::endl << "DEFAULTS_TEST" << std::endl;
    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    CHECK_EQUAL(0, segmentAccessMgr->size());

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();

    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());   // No capture should be present.
}

/////////////////////////////////////////////////////////////////////////////////
//
// CONSTRAINTS_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(CONSTRAINTS_TEST)
{
    std::cout << std::endl << "CONSTRAINTS_TEST" << std::endl;


    const unsigned int capture_word_size_min(1);
    const unsigned int capture_word_size_max(128);
    const unsigned int send_word_size_min(1);
    const unsigned int send_word_size_max(128);

    PinML pins("cpins0_patD1_se");
    UnsignedS1D imin(0);
    UnsignedS1D imax(0);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_CAPTURE_WORD_SIZE, imax, imin);
    CHECK_EQUAL(capture_word_size_min, imin);
    CHECK_EQUAL(capture_word_size_max, imax);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_DSP_SEND_WORD_SIZE, imax, imin);

    DIGITAL.GetConstraints(pins, DIGITAL_CONSTR_REG_SEND_WORD_SIZE, imax, imin);
}

/////////////////////////////////////////////////////////////////////////////////
//
// UNSUPPORTED_APIS_TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(UNSUPPORTED_APIS_TEST)
{
    std::cout << std::endl << "UNSUPPORTED_APIS_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    PinML sendPins("cpins0_patD1_se");
    StringS sendName("sname0_patD1_se");
    StringS sendRef("sref0_patD1_se");
    UnsignedS wordCount(16);
    UnsignedS wordSize(32);
    WordOrientationS wordOrientation(WORD_MSB_FIRST);
    StringS groupName("mySendGroup");
    StringS1D rtnSendNames;
    StringS1D rtnCaptureNames;

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_B_SE";
    StringS patternBurst("PatBurst_B_SE_All");

    //    const char* patternSetup = "PatternSetup_D1_SE";
    //    StringS patternBurst("PatBurst_D1_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   
    ///////////////////////////////////////////////////////////////////////////////////


    DIGITAL.DefineParallelSend(sendPins, sendName, wordCount);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, wordCount);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    DIGITAL.DefineParallelSend(sendPins, sendName, sendRef, groupName, wordCount);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    PinML serialSendPins("cpins2_patD1_se");
    StringS serialSendName("sname2_patD1_se");
    StringS serialSendRef("sref2_patD1_se");
    StringS serialGroupName("mySerialGroup");

    DIGITAL.DefineSerialSend(serialSendPins, serialSendName, wordCount, wordSize, wordOrientation);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    DIGITAL.DefineSerialSend(serialSendPins, serialSendName, serialSendRef, wordCount, wordSize, wordOrientation);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    DIGITAL.DefineSerialSend(serialSendPins, serialSendName, serialSendRef, serialGroupName, wordCount, wordSize, wordOrientation);
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should have been added.

    // Pure NOOPs with no errors
    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    DIGITAL.ClearAllSends();
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK(rtnSendNames.Valid());
    rtnSendNames = DIGITAL.GetSendNames();
    CHECK_EQUAL(0, rtnSendNames.GetSize());            // No sends should remain.

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}

/////////////////////////////////////////////////////////////////////////////////
//
// NEGATIVE CAPTURE TEST
//
/////////////////////////////////////////////////////////////////////////////////
TEST(NEGATIVE_TEST)
{
    std::cout << std::endl << "NEGATIVE_CAPTURE_TEST" << std::endl;

    size_t num_sites = ActiveSites.GetNumSites();
    CHECK(num_sites != 0);

    if (num_sites == 0)
        return;

    PinML execPins("PG_D1_SE");

    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    //    const char* patternSetup = "PatternSetup_D1_SE";
    const char* patternSetup = "PatternSetup_A_SE";
    StringS patternBurst("PatBurst_D1_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   
    ///////////////////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);

    DIGITAL.ClearAllCaptures();
    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    DIGITAL.Connect(execPins, DIGITAL_DCL_TO_DUT);

    StringS captureName("cname0_patD1_se");
    DigitalCaptureInfoStruct captureInfo = DIGITAL.GetCaptureInfo(captureName);  // Passed non-existent waveform

    PinML nullCapturePins("PG_PortNull");  // PinML with Null Pins
    StringS captureRef("cref0_patD1_se");
    UnsignedS maxWords(16);
    DIGITAL.DefineParallelCapture(nullCapturePins, captureName, maxWords);                      // Pass a PinML with Null pins.
    DIGITAL.DefineParallelCapture(nullCapturePins, captureName, captureRef, maxWords); // Pass a PinML with Null pins
    StringS overflowCapturePins("AllPins");
    DIGITAL.DefineParallelCapture(overflowCapturePins, captureName, maxWords);                      // Pass a PinML with more than 128 pins.
    DIGITAL.DefineParallelCapture(overflowCapturePins, captureName, captureRef, maxWords); // Pass a PinML with more than 128 pins.

    PinML capturePins("cpins0_patD1_se");
    StringS nonExistentCaptureRef("cref0_PatA_se");
    DIGITAL.DefineParallelCapture(capturePins, captureName, nonExistentCaptureRef, maxWords); // Pass a non-existent captureRef.

    StringS1D emptyCaptureNames;
    DIGITAL.StartCapture(emptyCaptureNames); // Pass an empty waveform name list.

    StringS1D nonExistentCaptureNames(1, "cref0_patD1_se");
    DIGITAL.StartCapture(nonExistentCaptureNames); // Pass a non-existent waveform name in the waveform name list.

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}


const size_t parallel_single_capture_expect_data_num_words = 24;

const uint32_t parallel_single_capture_expect_data[] =
{
                            //  PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PP
                            //  0000 0000 0011 1111 1111 2222 2222 2233, 3333 3333 4444 4466 6666 4444 5555 56
                            //  DDDD DDDD DCDD DDDD DDDC DDDD DDDD DCDD, DDDD DDDC DDDD DDDD DDDD DDDC DDDD CC
                            //  0123 4567 8P01 2345 678P 0123 4567 8P01, 2345 678P 0123 4501 2345 678P 4520 PP
                            //
    0x00000802, 0x00000000, // *0100 0000 00LH LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x20080601, 0x38800080, // *1000 0000 01HL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x00000000, 0x00000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x20080200, 0x38800080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x00000000, 0x00000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x30080200, 0x388000c0, // *0000 0000 01LL LLLL LLLH LLLL LLLL HH00, 0000 0011 0000 00LL LLLL 0001 LLLH 1H*
    0x08000000, 0x00000020, // *0000 0000 00LL LLLL LLLL LLLL LLLH LL00, 0000 0100 0000 00LL LLLL 0000 LLLL 0L*
    0x24080200, 0x38800090, // *0000 0000 01LL LLLL LLLH LLLL LLHL LH00, 0000 1001 0000 00LL LLLL 0001 LLLH 1H*
    0x02000000, 0x00000004, // *0000 0000 00LL LLLL LLLL LLLL LHLL LL00, 0001 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x21080200, 0x38800084, // *0000 0000 01LL LLLL LLLH LLLL HLLL LH00, 0010 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x00800000, 0x00000002, // *0000 0000 00LL LLLL LLLL LLLH LLLL LL00, 0100 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x20480200, 0x38800081, // *0000 0000 01LL LLLL LLLH LLHL LLLL LH00, 1000 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x80200000, 0x00000000, // *0000 0000 00LL LLLL LLLL LHLL LLLL LL01, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x60180200, 0x38800080, // *0000 0000 01LL LLLL LLLH HLLL LLLL LH10, 0000 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x00000000, 0x00000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x20080200, 0x38800080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H*
    0x00000000, 0x00000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L*
    0x20080200, 0x38882080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 01LL LLLH 0001 LLLH 1H*
    0x00000000, 0x00041000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 10LL LLHL 0000 LLLL 0L*
    0x20080200, 0x38820880, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00. 0000 0001 0001 00LL LHLL 0001 LLLH 1H*
    0x00000000, 0x00010400, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0010 00LL HLLL 0000 LLLL 0L*
    0x20080200, 0x38808280, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0100 00LH LLLL 0001 LLLH 1H*
    0x00000000, 0x00004100, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 1000 00HL LLLL 0000 LLLL 0L*
    0x20080200, 0x38800080  // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H*
};

const uint32_t parallel_single_capture_loadcapture_data[] =
{
    0x00000000, 0x10000000, 0x00000002,  //    0
    0x00400047, 0x00004401, 0x00000084,  //    1
    0x00000000, 0x00000000, 0x00000000,  //    2
    0x00400047, 0x00004401, 0x00000000,  //    3
    0x00000000, 0x00000000, 0x00000000,  //    4
    0x00c00047, 0x00004403, 0x00000000,  //    5
    0x01000000, 0x00000004, 0x00000000,  //    6
    0x02400047, 0x00004409, 0x00000000,  //    7
    0x08000000, 0x00000010, 0x00000000,  //    8
    0x08400047, 0x00004421, 0x00000000,  //    9
    0x10000000, 0x00000040, 0x00000000,  //   10
    0x20400047, 0x00004481, 0x00000000,  //   11
    0x40000000, 0x00000100, 0x00000000,  //   12
    0x80400047, 0x00004601, 0x00000000,  //   13
    0x00000000, 0x00000000, 0x00000000,  //   14
    0x00400047, 0x00004401, 0x00000000,  //   15
    0x00000000, 0x00000000, 0x00000000,  //   16
    0x00410447, 0x00004401, 0x00000000,  //   17
    0x00020800, 0x00000000, 0x00000000,  //   18
    0x00441047, 0x00004401, 0x00000000,  //   19
    0x00082000, 0x00000000, 0x00000000,  //   20
    0x00504047, 0x00004401, 0x00000000,  //   21
    0x00208000, 0x00000000, 0x00000000,  //   22
    0x00400047, 0x00004401, 0x00000000   //   23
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
    DIGITAL.Connect(execPins, DIGITAL_DCL_TO_DUT);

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

    TMResultM result = TestPattern(patternBurst);

    loadSimData(execPins, parallel_single_capture_expect_data, parallel_single_capture_expect_data_num_words);

    BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);

    CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

    UnsignedM   wordCount;
    DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, maxWords);
    CHECK_EQUAL(maxWords, wordCount);

    UTL::UnsignedM1D resultData;
    DIGITAL.ReadCapture(captureNames[0], resultData, UTL_VOID);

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
                std::cout << "    WordCount " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
        }
    }

    BREAKPOINT("POST_DSP_CAPTURE");

    DIGITAL.ClearCapture(captureNames[0]);
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}


const size_t parallel_multi_capture_load_data_num_words = 16;

const uint32_t parallel_multi_capture_load_data[] =
{
                          //  PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PP
                          //  0000 0000 0011 1111 1111 2222 2222 2233, 3333 3333 4444 5555 5556 66
                          //  DDDD DDDD DCDD DDDD DDDC DDDD DDDD DCDD, DDDD DDDC DDDC DDDD DDCD DC
                          //  0123 4567 8P01 2345 678P 0123 4567 8P01, 2345 678P 678P 4520 67P6 7P
                          //
    0x00000802, 0x000000, // *LHLL LLLL LL01 0000 0000 0000 0000 00LL, LLLL LLLL LLLL 0000 000L LL*
    0x20080601, 0x24c880, // *HLLL LLLL LH10 0000 0001 0000 0000 01LL, LLLL LLLH LLLH 0011 001L LH*
    0x00000000, 0x002000, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LLLL 0100 000L LL*
    0x20080200, 0x369880, // *LLLL LLLL LH00 0000 0001 0000 0000 01LL, LLLL LLLH LLLH 1001 011L HH*
    0x00000000, 0x092000, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LLLL 0100 100H LL*
    0x30080200, 0x36c8c0, // *LLLL LLLL LH00 0000 0001 0000 0000 11LL, LLLL LLHH LLLH 0011 011L HH*;
    0x08000000, 0x002020, // *LLLL LLLL LL00 0000 0000 0000 0001 00LL, LLLL LHLL LLLL 0100 000L LL*
    0x24080200, 0x249890, // *LLLL LLLL LH00 0000 0001 0000 0010 01LL, LLLL HLLH LLLH 1001 001L LH*
    0x02000000, 0x001008, // *LLLL LLLL LL00 0000 0000 0000 0100 00LL, LLLH LLLL LLLL 1000 000L LL*
    0x21080200, 0x36a884, // *LLLL LLLL LH00 0000 0001 0000 1000 01LL, LLHL LLLH LLLH 0101 011L HH*
    0x00800000, 0x094002, // *LLLL LLLL LL00 0000 0000 0001 0000 00LL, LHLL LLLL LLLL 0010 100H LL*
    0x20480200, 0x36a881, // *LLLL LLLL LH00 0000 0001 0010 0000 01LL, HLLL LLLH LLLH 0101 011L HH*
    0x80200000, 0x001000, // *LLLL LLLL LL00 0000 0000 0100 0000 00LH, LLLL LLLL LLLL 1000 000L LL*
    0x60180200, 0x24a880, // *LLLL LLLL LH00 0000 0001 1000 0000 01HL, LLLL LLLH LLLH 0101 001L LH*
    0x00000000, 0x004000, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LLLL 0010 000L LL*
    0x20080200, 0x36a880, // *LLLL LLLL LH00 0000 0001 0000 0000 01LL, LLLL LLLH LLLH 0101 011L HH*
};

const size_t num_captures = 3;

const uint32_t parallel_multi_capture_expect_data[num_captures][parallel_multi_capture_load_data_num_words] =
{
   // Capture cname0_patB_se
   {
        0x00000090,  //    0
        0x24C0804C,  //    1
        0x00200000,  //    2
        0x36908004,  //    3
        0x09200000,  //    4
        0x36C08004,  //    5
        0x00200000,  //    6
        0x24908004,  //    7
        0x00100000,  //    8
        0x36A08004,  //    9
        0x09480000,  //   10
        0x36A48004,  //   11
        0x00120000,  //   12
        0x24A18004,  //   13
        0x00400000,  //   14
        0x36A08004   //   15
   },
   // Capture cname1_patB_se
   {
        0x00000000,  //    0
        0x00440100,  //    1
        0x00000000,  //    2
        0x00440100,  //    3
        0x00000000,  //    4
        0x00460180,  //    5
        0x00010040,  //    6
        0x00448120,  //    7
        0x00004010,  //    8
        0x00442108,  //    9
        0x00001000,  //   10
        0x00440900,  //   11
        0x00000400,  //   12
        0x00440300,  //   13
        0x00000000,  //   14
        0x00440100   //   15
   },
   // Capture cname2_patB_se
   {
        0x00000000,  //    0
        0x00000000,  //    1
        0x00000000,  //    2
        0x00000000,  //    3
        0x00000000,  //    4
        0x00000000,  //    5
        0x00000000,  //    6
        0x00000000,  //    7
        0x00000000,  //    8
        0x00000000,  //    9
        0x00000000,  //   10
        0x00000000,  //   11
        0x00000000,  //   12
        0x00000000,  //   13
        0x00000000,  //   14
        0x00000000   //   15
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
    DIGITAL.Connect(execPins, DIGITAL_DCL_TO_DUT);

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

    loadSimData(execPins, parallel_multi_capture_load_data, parallel_multi_capture_load_data_num_words);

    TMResultM result = TestPattern(patternBurst);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[capture_idx]);

        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM wordCount;
        DIGITAL.ReadCaptureWordCount(captureNames[capture_idx], wordCount, UTL_VOID);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        DIGITAL.ReadCapture(captureNames[capture_idx], resultData, UTL_VOID);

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
                    std::cout << "    WordCount " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << parallel_multi_capture_expect_data[capture_idx][result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (parallel_multi_capture_expect_data[capture_idx][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }
    }

    BREAKPOINT("POST_DSP_CAPTURE");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}


const size_t large_parallel_single_capture_expect_data_num_words = 24;

const uint32_t large_parallel_single_capture_expect_data[] =
{
                                                    //  PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP
                                                    //  0000 0000 0011 1111 1111 2222 2222 2233, 3333 3333 4444 4466 6666 4444 5555 5667, 7777 7777 7788 8888 8888 9999 9999 9911, 1111 1111 1111 1111 1111 1111 1111 1111
                                                    //  DDDD DDDD DCDD DDDD DDDC DDDD DDDD DCDD, DDDD DDDC DDDD DDDD DDDD DDDC DDDD CCDD, DDDD DDDD DCDD DDDD DDDC DDDD DDDD DC00, 0000 0000 1111 1133 3333 1111 2222 2333
                                                    //  0123 4567 8P01 2345 678P 0123 4567 8P01, 2345 678P 0123 4501 2345 678P 4520 PP66, 0123 4567 8P01 2345 678P 0123 4567 8PDD, DDDD DDDC DDDD DDDD DDDD DDDC DDDD CCDD
                                                    //                                                                                                                         01, 2345 678P 0123 4501 2345 678P 4520 PP67
                                                    //
    0x00000802, 0xc0000000, 0x00000802, 0xc0000000, // *0100 0000 00LH LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0100 0000 00LH LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x20080601, 0x38800080, 0x20080601, 0x38800080, // *1000 0000 01HL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00, 1000 0000 01HL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x00000000, 0xc0000000, 0x00000000, 0xc0000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x20080200, 0x38800080, 0x20080200, 0x38800080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x00000000, 0xc0000000, 0x00000000, 0xc0000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x30080200, 0x388000c0, 0x30080200, 0x388000c0, // *0000 0000 01LL LLLL LLLH LLLL LLLL HH00, 0000 0011 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL HH00, 0000 0011 0000 00LL LLLL 0001 LLLH 1H00*
    0x08000000, 0xc0000020, 0x08000000, 0xc0000020, // *0000 0000 00LL LLLL LLLL LLLL LLLH LL00, 0000 0100 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLH LL00, 0000 0100 0000 00LL LLLL 0000 LLLL 0L11*
    0x24080200, 0x38800090, 0x24080200, 0x38800090, // *0000 0000 01LL LLLL LLLH LLLL LLHL LH00, 0000 1001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLHL LH00, 0000 1001 0000 00LL LLLL 0001 LLLH 1H00*
    0x02000000, 0xc0000004, 0x02000000, 0xc0000004, // *0000 0000 00LL LLLL LLLL LLLL LHLL LL00, 0001 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LHLL LL00, 0001 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x21080200, 0x38800084, 0x21080200, 0x38800084, // *0000 0000 01LL LLLL LLLH LLLL HLLL LH00, 0010 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL HLLL LH00, 0010 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x00800000, 0xc0000002, 0x00800000, 0xc0000002, // *0000 0000 00LL LLLL LLLL LLLH LLLL LL00, 0100 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLH LLLL LL00, 0100 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x20480200, 0x38800081, 0x20480200, 0x38800081, // *0000 0000 01LL LLLL LLLH LLHL LLLL LH00, 1000 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLHL LLLL LH00, 1000 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x80200000, 0xc0000000, 0x80200000, 0xc0000000, // *0000 0000 00LL LLLL LLLL LHLL LLLL LL01, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LHLL LLLL LL01, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x60180200, 0x38800080, 0x60180200, 0x38800080, // *0000 0000 01LL LLLL LLLH HLLL LLLL LH10, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH HLLL LLLL LH10, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x00000000, 0xc0000000, 0x00000000, 0xc0000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x20080200, 0x38800080, 0x20080200, 0x38800080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00*
    0x00000000, 0xc0000000, 0x00000000, 0xc0000000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 00LL LLLL 0000 LLLL 0L11*
    0x20080200, 0x38882080, 0x20080200, 0x38882080, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 01LL LLLH 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 01LL LLLH 0001 LLLH 1H00*
    0x00000000, 0xc0041000, 0x00000000, 0xc0041000, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 10LL LLHL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0000 10LL LLHL 0000 LLLL 0L11*
    0x20080200, 0x38820880, 0x20080200, 0x38820880, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0001 00LL LHLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0001 00LL LHLL 0001 LLLH 1H00*
    0x00000000, 0xc0010400, 0x00000000, 0xc0010400, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0010 00LL HLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 0010 00LL HLLL 0000 LLLL 0L11*
    0x20080200, 0x38808280, 0x20080200, 0x38808280, // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0100 00LH LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0100 00LH LLLL 0001 LLLH 1H00*
    0x00000000, 0xc0004100, 0x00000000, 0xc0004100, // *0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 1000 00HL LLLL 0000 LLLL 0L11, 0000 0000 00LL LLLL LLLL LLLL LLLL LL00, 0000 0000 1000 00HL LLLL 0000 LLLL 0L11*
    0x20080200, 0x38800080, 0x20080200, 0x38800080  // *0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00, 0000 0000 01LL LLLL LLLH LLLL LLLL LH00, 0000 0001 0000 00LL LLLL 0001 LLLH 1H00*
};



#ifdef BADTESTS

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

    if (num_sites == 0)
        return;

    UnsignedS maxWords(large_parallel_single_capture_expect_data_num_words);
    PinML execPins("PG_C1_SE");


    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_C1_SE";
    StringS patternBurst("PatBurst_C1_SE_All");

    ///////////////////////////////////////////////////////////////////////////////////
    UnitTestSetupObjects setupObjects(maskTiming, maskLevels, levels, patternSetup);
    CHECK (setupObjects.Valid());
    if (!setupObjects.Valid())
       return;   
    ///////////////////////////////////////////////////////////////////////////////////

    DIGITAL.SetTimeout(2);
    DIGITAL.ClearAllCaptures();
    DIGITAL.Connect(execPins, DIGITAL_DCL_TO_DUT);

    ///////////////////////////////////////////////////////////////////////////////////


    PinML capturePins("cpins0_patC1_se");
    StringS captureRef("cref0_patC1_se");
    StringS1D captureNames(1, "cname0_patC1_se");

    DIGITAL.DefineParallelCapture(capturePins, captureNames[0], captureRef, maxWords);

    StringS1D rtnCaptureNames = DIGITAL.GetCaptureNames();
    unsigned int num_captures = rtnCaptureNames.GetSize();

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        CHECK(rtnCaptureNames.AnyEqual(captureNames[capture_idx]));
    }

    DIGITAL.StartCapture(captureNames);

    TMResultM result = TestPattern(patternBurst);

    loadSimData(execPins, large_parallel_single_capture_expect_data, large_parallel_single_capture_expect_data_num_words);

    BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[0]);

    CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

    UnsignedM   wordCount;
    DIGITAL.ReadCaptureWordCount(captureNames[0], wordCount, maxWords);
    CHECK_EQUAL(maxWords, wordCount);

    UTL::UnsignedM1D resultData;
    DIGITAL.ReadCapture(captureNames[0], resultData, UTL_VOID);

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
                std::cout << "    WordCount " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << large_parallel_single_capture_expect_data[result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (large_parallel_single_capture_expect_data[result_idx] ^ resultData[site_no][result_idx]) << std::endl;
        }
    }

    BREAKPOINT("POST_DSP_CAPTURE");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}


#endif

const size_t large_parallel_multi_capture_load_data_num_words = 16;

const uint32_t large_parallel_multi_capture_load_data[] =
{
                                                  //  PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP PPPP PPPP, PPPP PPPP PPPP PPPP PPPP PPPP
                                                  //  0000 0000 0011 1111 1111 2222 2222 2233, 3333 3333 4444 5555 5555 5666 6666 7777, 7777 7788 8888 8888 9999 9999 9911 1111, 1111 1111 1111 1111 1111 1111
                                                  //  DDDD DDDD DCDD DDDD DDDC DDDD DDDD DCDD, DDDD DDDC DDDC DDDD DDDD CDDD DCDD DDDD, DDDD DCDD DDDD DDDC DDDD DDDD DC00 0000, 0000 1111 2222 2222 2333 3333
                                                  //  0123 4567 8P01 2345 678P 0123 4567 8P01, 2345 678P 678P 4520 6789 P678 9P01 0123, 4567 8P01 2345 678P 0123 4567 8PDD DDDD, DDDC DDDC DDDD DDDD CDDD DCDD
                                                  //                                                                                                                    01 2345, 678P 678P 4520 6789 P678 9P01
                                                  //
    0x00000802, 0x2c000000, 0x00000080, 0xc00000, // *LHLL LLLL LL01 0000 0000 0000 0000 00LL, LLLL LLLL LLLL 0000 0000 0LLL LL11 LHLL, LLLL LL01 0000 0000 0000 0000 00LL LLLL, LLLL LLLL 0000 0000 0LLL LL11*
    0x20080601, 0x1210cc80, 0x02008060, 0x210cc8, // *HLLL LLLL LH10 0000 0001 0000 0000 01LL, LLLL LLLH LLHH 0011 0000 1LLL LH00 HLLL, LLLL LH10 0000 0001 0000 0000 01LL LLLL, LLLH LLHH 0011 0000 1LLL LH00*
    0x00000000, 0x0c002200, 0x00000000, 0xc00220, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LHLL 0100 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0000 0000 00LL LLLL, LLLL LHLL 0100 0000 0LLL LL11*
    0x20080200, 0x02109980, 0x02008020, 0x210998, // *LLLL LLLL LH00 0000 0001 0000 0000 01LL, LLLL LLLH HLLH 1001 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0000 0000 01LL LLLL, LLLH HLLH 1001 0000 1LLL LH00*
    0x00000000, 0x0c002200, 0x00000000, 0xc00220, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LHLL 0100 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0000 0000 00LL LLLL, LLLL LHLL 0100 0000 0LLL LL11*
    0x30080200, 0x0210ccc0, 0x03008020, 0x210ccc, // *LLLL LLLL LH00 0000 0001 0000 0000 11LL, LLLL LLHH LLHH 0011 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0000 0000 11LL LLLL, LLHH LLHH 0011 0000 1LLL LH00*
    0x08000000, 0x0c002220, 0x00800000, 0xc00222, // *LLLL LLLL LL00 0000 0000 0000 0001 00LL, LLLL LHLL LHLL 0100 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0000 0001 00LL LLLL, LHLL LHLL 0100 0000 0LLL LL11*
    0x24080200, 0x02109990, 0x02408020, 0x210999, // *LLLL LLLL LH00 0000 0001 0000 0010 01LL, LLLL HLLH HLLH 1001 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0000 0010 01LL LLLL, HLLH HLLH 1001 0000 1LLL LH00*
    0x02000000, 0x0c001108, 0x80200000, 0xc00110, // *LLLL LLLL LL00 0000 0000 0000 0100 00LL, LLLH LLLL HLLL 1000 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0000 0100 00LL LLLH, LLLL HLLL 1000 0000 0LLL LL11*
    0x21080200, 0x0210aa84, 0x42108020, 0x210aa8, // *LLLL LLLL LH00 0000 0001 0000 1000 01LL, LLHL LLLH LHLH 0101 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0000 1000 01LL LLHL, LLLH LHLH 0101 0000 1LLL LH00*
    0x00800000, 0x0c004402, 0x20080000, 0xc00440, // *LLLL LLLL LL00 0000 0000 0001 0000 00LL, LHLL LLLL LLHL 0010 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0001 0000 00LL LHLL, LLLL LLHL 0010 0000 0LLL LL11*
    0x20480200, 0x0210aa81, 0x12048020, 0x210aa8, // *LLLL LLLL LH00 0000 0001 0010 0000 01LL, HLLL LLLH LHLH 0101 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0010 0000 01LL HLLL, LLLH LHLH 0101 0000 1LLL LH00*
    0x80200000, 0x0c001100, 0x08020000, 0xc00110, // *LLLL LLLL LL00 0000 0000 0100 0000 00LH, LLLL LLLL HLLL 1000 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0100 0000 00LH LLLL, LLLL HLLL 1000 0000 0LLL LL11*
    0x60180200, 0x0210aa80, 0x06018020, 0x210aa8, // *LLLL LLLL LH00 0000 0001 1000 0000 01HL, LLLL LLLH LHLH 0101 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 1000 0000 01HL LLLL, LLLH LHLH 0101 0000 1LLL LH00*
    0x00000000, 0x0c004400, 0x00000000, 0xc00440, // *LLLL LLLL LL00 0000 0000 0000 0000 00LL, LLLL LLLL LLHL 0010 0000 0LLL LL11 LLLL, LLLL LL00 0000 0000 0000 0000 00LL LLLL, LLLL LLHL 0010 0000 0LLL LL11*
    0x20080200, 0x0210aa80, 0x02008020, 0x210aa8, // *LLLL LLLL LH00 0000 0001 0000 0000 01LL, LLLL LLLH LHLH 0101 0000 1LLL LH00 LLLL, LLLL LH00 0000 0001 0000 0000 01LL LLLL, LLLH LHLH 0101 0000 1LLL LH00*
};




const uint32_t large_parallel_multi_capture_expect_data[num_captures][large_parallel_multi_capture_load_data_num_words * 2] =
{
   // Capture cname0_patD1_se
   {
        0xc0000002, 0xc0000002,  //    0
        0x21200801, 0x21200801,  //    1
        0xc0000000, 0xc0000000,  //    2
        0x21200800, 0x21200800,  //    3
        0xc0000000, 0xc0000000,  //    4
        0x21300800, 0x21300800,  //    5
        0xc0080000, 0xc0080000,  //    6
        0x21240800, 0x21240800,  //    7
        0xc0020000, 0xc0020000,  //    8
        0x21210800, 0x21210800,  //    9
        0xc0008000, 0xc0008000,  //   10
        0x21204800, 0x21204800,  //   11
        0xc0002000, 0xc0002000,  //   12
        0x21201800, 0x21201800,  //   13
        0xc0000000, 0xc0000000,  //   14
        0x21200800, 0x21200800   //   15
   },

   // Capture cname1_patD1_se
   {
        0x40000008, 0x00000000,  //    0
        0x31990006, 0x00199000,  //    1
        0x00440000, 0x00044000,  //    2
        0x11330002, 0x00133000,  //    3
        0x00440000, 0x00044000,  //    4
        0x11998002, 0x00199800,  //    5
        0x00444000, 0x00044400,  //    6
        0x11332002, 0x00133200,  //    7
        0x00221000, 0x00022100,  //    8
        0x11550802, 0x00155080,  //    9
        0x00880400, 0x00088040,  //   10
        0x11550202, 0x00155020,  //   11
        0x00220100, 0x00022010,  //   12
        0x11550082, 0x00155008,  //   13
        0x00880000, 0x00088000,  //   14
        0x11550002, 0x00155000   //   15
   },
   // Capture cname2_patD1_se
   {
        0x00000000,  //    0
        0x00000000,  //    1
        0x00000000,  //    2
        0x00000000,  //    3
        0x00000000,  //    4
        0x00000000,  //    5
        0x00000000,  //    6
        0x00000000,  //    7
        0x00000000,  //    8
        0x00000000,  //    9
        0x00000000,  //   10
        0x00000000,  //   11
        0x00000000,  //   12
        0x00000000,  //   13
        0x00000000,  //   14
        0x00000000   //   15
   }
};


#ifdef BADTESTS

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

    if (num_sites == 0)
        return;

    UnsignedS maxWords(large_parallel_multi_capture_load_data_num_words);

    PinML execPins("PG_D1_SE");
    const char* maskTiming = "MaskTiming";
    const char* maskLevels = "MaskLevels";
    const char* levels = "Levels0";
    const char* patternSetup = "PatternSetup_D1_SE";
    StringS patternBurst("PatBurst_D1_SE_All");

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
    DIGITAL.Connect(execPins, DIGITAL_DCL_TO_DUT);

    ///////////////////////////////////////////////////////////////////////////////////


    const char* capture_pins[num_captures]  = { "cpins0_patD1_se", "cpins1_patD1_se", "cpins2_patD1_se" };
    const char* capture_names[num_captures] = { "cname0_patD1_se", "cname1_patD1_se", "cname2_patD1_se" };
    const char* capture_refs[num_captures] =  { "cref0_patD1_se",  "cref1_patD1_se",  "cref2_patD1_se"  };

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

    loadSimData(execPins, large_parallel_multi_capture_load_data, large_parallel_multi_capture_load_data_num_words);

    TMResultM result = TestPattern(patternBurst);

    for (size_t capture_idx = 0; capture_idx < num_captures; capture_idx++)
    {
        std::cout << "Capture" << captureNames[capture_idx] << " with capture pins " << capture_pins[capture_idx]  << " and capture ref " <<  capture_refs[capture_idx] << std::endl;

        BoolM isTimeOut = DIGITAL.WaitForCapture(captureNames[capture_idx]);

        CHECK_EQUAL(false, isTimeOut.AnyEqual(true));

        UnsignedM wordCount;
        DIGITAL.ReadCaptureWordCount(captureNames[capture_idx], wordCount, UTL_VOID);
        CHECK_EQUAL(maxWords, wordCount);

        UTL::UnsignedM1D resultData;
        DIGITAL.ReadCapture(captureNames[capture_idx], resultData, UTL_VOID);

        size_t num_capture_pins = capturePins[capture_idx].GetNumPins();
        size_t size_per_vector = (num_capture_pins + bits_per_int - 1) / bits_per_int;
        MP_DSPCAPT::Dump(resultData, size_per_vector);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            UTL::SITE site_no = *siteItr;

            for (size_t result_idx = 0; result_idx < resultData.GetSize(); result_idx++)
            {
                CHECK_EQUAL(large_parallel_multi_capture_expect_data[capture_idx][result_idx], resultData[site_no][result_idx]);

                if (large_parallel_multi_capture_expect_data[capture_idx][result_idx] != resultData[site_no][result_idx])
                    std::cout << "    WordCount " << std::dec << result_idx / size_per_vector << " ==> ResultData[SITE_" << std::dec << site_no << "][" << std::dec << result_idx << "]:  Expected " << std::hex << large_parallel_multi_capture_expect_data[capture_idx][result_idx] << " but was " << std::hex << resultData[site_no][result_idx] << " with diff " << std::hex << (large_parallel_multi_capture_expect_data[capture_idx][result_idx] ^ resultData[site_no][result_idx]) << std::endl;
            }
        }
    }

    BREAKPOINT("POST_DSP_CAPTURE");

    DIGITAL.ClearAllCaptures();
    rtnCaptureNames = DIGITAL.GetCaptureNames();
    CHECK(rtnCaptureNames.Valid());
    CHECK_EQUAL(0, rtnCaptureNames.GetSize());            // No captures should remain.

    SegmentAccessMgr* segmentAccessMgr = SegmentAccessMgr::GetInstance(SIMULATOR);
    CHECK(segmentAccessMgr != NULL);
    segmentAccessMgr->Clear();
    CHECK_EQUAL(0, segmentAccessMgr->size());
}

#endif

//////////////////////////////////////////////////////// Done /////////////////////////////////////////////////

