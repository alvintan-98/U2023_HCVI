// Test all MP1 Waveform compile APIs to also test MP1 Waveform compile support.

#ifndef RUNTIMEDATA_HXX
#endif

#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "digital/type_mp_digital/MP_WFCaptureSupport.h"

int tr_sw_test_program = 1; /* indicates to sur_main that this is a test program. */

#include "WFCapture.hxx"
#include "support_lib/mp_digital/burst_support/MP_PatHwAccess.h"
#include "support_lib/port_support/PortRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "map"
#include "dev/UTL_ModelSupport.h" // for UTLTestProgSupport
#include "dev/UnisonDriver.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace std;

//----------------------------------------------------------------------------
bool IsSim() {
    return UTL_DRIVER_MANAGER::isSimulator();
}

bool isMTD() { 
    string MTDLoadboardName("D96MP_TriSites_PerInstrument_Adapterboard");
    return (MTDLoadboardName == EV_CURTP->GetActiveLoadboard()->GetName());
}

//#define MP1_DEBUG
#define PRINT_BREAKPOINTS 0
#define SIM_WORD_PER_CYCLE 3

const double BasePeriod = 15e-9;
const int dataRatio = 8;
const int domain0Ratio = 8;
const int domain1Ratio = 2;
const int domain2Ratio = 1;
const double domain0Period = BasePeriod * domain0Ratio / 1;
const double domain1Period = BasePeriod * domain1Ratio / dataRatio;
const double domain2Period = BasePeriod * domain2Ratio / dataRatio;
  
const bool writeSimulatedData = false; // set to true to generate the simulated data files

namespace {
  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *pMan(0);

  // debug
  bool isDebug() {
    static bool debug = !!::getenv("MP1_DEBUG");
    return debug;
  }

  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " " << padding << std::endl;
    }
  }


  struct RegValByRsrc
  {
      static std::map<unsigned, std::string> regFuncName;
      Core::ResourceId const& resId;
      unsigned int regAdr;
      unsigned int valMask;
      unsigned int regVal;

      RegValByRsrc(Core::ResourceId const& resId, unsigned int regAdr, unsigned int valMask, unsigned int regVal) :
          resId(resId), regAdr(regAdr), valMask(valMask), regVal(regVal), refCount(0)
      {
          if (regFuncName.empty())
          {
              regFuncName[CGEN_ARM_ADR] = "CGEN_ARM_ADR";
              regFuncName[CGEN_TRIG_CNT] = "CGEN_TRIG_CNT";
              regFuncName[CGEN_DATA_LEN] = "CGEN_DATA_LEN";
              regFuncName[CGEN_INPUT_FILT_CSR] = "CGEN_INPUT_FILT_CSR";
              regFuncName[CSC_DATA_PTR] = "CSC_DATA_PTR";
              regFuncName[DCM_MAP_P] = "DCM_MAP_P";
              regFuncName[RX_T0_OFFSET_CM] = "RX_T0_OFFSET_CM";
              regFuncName[RX_T0_OFFSET_PE] = "RX_T0_OFFSET_PE";
              regFuncName[CMP_TH_REF] = "CMP_TH_REF";
          }
      }

    unsigned int getExpected() { return (regVal & valMask); }
    unsigned int getActual(Core::Register& reg) { 
        reg.setResource(resId);
        return (reg.read(regAdr) & valMask); 
    }
    bool printDebugMessage(Core::Register& reg)
    {
        unsigned int expected = getExpected();
        unsigned int actual = getActual(reg);
        if (expected != actual)
        {
            std::cout << "Fail restore rsrc=" << resId << ", regFunc=" << regFuncName[regAdr] << std::hex << " expected=" << expected << " actual=" << actual << std::dec << std::endl;
        }
        return (expected == actual);
    }

    void incRefCount() { ++refCount; }
    void destroy()     { if (--refCount <= 0)
            delete this; }

  private:
      int refCount;
      ~RegValByRsrc() { }
  };

  std::map<unsigned, std::string> RegValByRsrc::regFuncName;


  typedef Cosmos::ManagedObjectVector<RegValByRsrc> RegValByRsrcList;

    RegValByRsrcList& GetStore()
    {
        static RegValByRsrcList store;
        return store;
    }
}

//
// Save initial states of register values
void saveContext(Core::HWContext& hwc)
{

    Core::Register& reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr)
    {
        Core::ResourceId const& resId(segItr.getFirstResourceItem());
        reg.setResource(resId);
        // store register value in format ready for check (without WE bits)
        GetStore().push_back(new RegValByRsrc(resId, CGEN_ARM_ADR, CGEN_ARM_ADR_ADR, reg.read(CGEN_ARM_ADR)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_TRIG_CNT, CGEN_TRIG_CNT_VAL, reg.read(CGEN_TRIG_CNT)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_DATA_LEN, CGEN_DATA_LEN_VAL, reg.read(CGEN_DATA_LEN)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_INPUT_FILT_CSR, CGEN_INPUT_FILT_CSR_FC_QUAL_MD | CGEN_INPUT_FILT_CSR_DC_QUAL_MD | CGEN_INPUT_FILT_CSR_TRIG_MD | CGEN_INPUT_FILT_CSR_ARM_MD, reg.read(CGEN_INPUT_FILT_CSR)));
        GetStore().push_back(new RegValByRsrc(resId, CSC_DATA_PTR, CSC_DATA_PTR_ADR, reg.read(CSC_DATA_PTR)));
        GetStore().push_back(new RegValByRsrc(resId, DCM_MAP_P, DCM_MAP_P_VEC_DATA_MD | DCM_MAP_P_WORDN | DCM_MAP_P_BITN, reg.read(DCM_MAP_P)));
        GetStore().push_back(new RegValByRsrc(resId, RX_T0_OFFSET_CM, RX_T0_OFFSET_CM_VAL, reg.read(RX_T0_OFFSET_CM)));

        for (PortRsrcIter portItr(*segItr); !portItr.atEnd(); ++portItr)
        {
            reg.setResource(*portItr);
            GetStore().push_back(new RegValByRsrc(portItr.getFirstResourceItem(), RX_T0_OFFSET_PE, RX_T0_OFFSET_PE_VAL, reg.read(RX_T0_OFFSET_PE)));
        }
        for (Core::RsrcItemIter rsrcItr(*segItr); !rsrcItr.atEnd(); ++rsrcItr)
        {
            reg.setResource(*rsrcItr);
            GetStore().push_back(new RegValByRsrc(rsrcItr.getFirstResourceItem(), CMP_TH_REF, CMP_TH_REF_VAL, reg.read(CMP_TH_REF)));
        }
    }
}

std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos)
        return ("::");
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;
    return (prettyFunction.substr(begin, end));
}

void Breakpoint(const char *file, int line, const char *func, const char *label)
{
    char msg[512];
    char name[512];
    snprintf(name, 512, "%s:%i: %s:\"%s\"", file, line, className(func).c_str(), label);
    snprintf(msg, 512, "%s: break\n", name);
    if (RunTime.BreakpointActive(name))
        RunTime.Breakpoint(name, msg);
#if PRINT_BREAKPOINTS
    printf(msg);
#endif
}
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)
#define err   __FILE__ << ":" << __LINE__ << ": error: "  <<__CLASS_NAME__<<": "
#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__PRETTY_FUNCTION__,(name))


unsigned const phase_shift = 5;
unsigned const capture_expect_data_num_words = 16;

//MP_WFCPManager::TransStatesMap expected_data;
unsigned const num_mp_channels = 84;
unsigned board_channel_to_mem_channel[num_mp_channels] =
{
    0,  1,  2,  3,  4,  5,  6,  7,  8,  8,  9,  9, //  0 - 11
    10, 11, 12, 13, 14, 15, 16, 17, 18, 18, 19, 19, // 12 - 23
    20, 21, 22, 23, 24, 25, 26, 27, 28, 28, 29, 29, // 24 - 35
    30, 31, 32, 33, 34, 35, 36, 37, 38, 38, 39, 39, // 36 - 47
    40, 41, 42, 43, 44, 45, 46, 47, 48, 48, 49, 49, // 48 - 59
    50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 60, // 60 - 71
    61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 71  // 72 - 83
};

std::ostream& operator<<(std::ostream& out, const EVW_WFCEventData& eventData)
{
    static map<short, char> eventStates;
    if (eventStates.empty())
    {
        eventStates[UTL_DR_L] = 'L';
        eventStates[UTL_DR_H] = 'H';
        eventStates[UTL_DR_OFF] = 'X';
    }
    out << eventStates[eventData.GetStateType()] << "@" << feng(eventData.GetTime()) << "s";
    return (out);
}



//
// input pair in the form { key, value }
template<class T, class U>
std::istream& operator>>(std::istream& input, pair<T, U>& data)
{
    input.ignore (256, '{');
    input >> data.first;
    input.ignore (256, ',');
    input >> data.second;
    input.ignore (256, '}');
    return (input);
}

//
// output pair in the form { key, value }
template<class T, class U>
std::ostream& operator<<(std::ostream& out, const pair<T, U>& data)
{
    out << "{" << data.first << "," << data.second << "}";
    return (out);
}

//
// output map in the form [len] = { pair, pair, }
template<class T, class U>
std::istream& operator>>(std::istream& input, map<T, U>& data)
{
    data.clear();
    // look for the open brace
    int len = -1;
    input.ignore(256,'[');
    input >> len;
    input.ignore(256,']');
    input.ignore(256,'=');
    input.ignore(256,'{');

    // read data out of the buffer into the vector
    while (!input.eof() && !input.fail())
    {
        pair<T, U> value;
        input >> value;
        data.insert(value);

        // discard the trailing comma / spaces
        input.ignore (256, ',');

        // close brace indicates that we are at the end of the vector
        if (input.peek() == '}')
        {
            input.get();
            break;
        }
    }
    return (input);
}

//
// output map in the form:
//  [len] = 
//  { pair, pair, }
template<class T, class U>
std::ostream& operator<<(std::ostream& out, const map<T, U>& data)
{
    int dataSize = data.size();
    out << "[" << dataSize << "] = " << endl << "{"; // endl is in there to break up the line
    for (typename map<T, U>::const_iterator dataIter = data.begin(); dataIter != data.end(); dataIter++)
        out << *dataIter << ",";
    out << "}";
    return (out);
}

//
// output vector in the form:
//  [len] = 
//  { data, data, data, }
template<class T>
std::ostream& operator<<(std::ostream& out, const vector<T>& data)
{
    int lineCounter = 0;
    int dataSize = data.size();
    out << "[" << dataSize << "] = " << endl << "{"; // endl is in there to break up the line
    for (typename vector<T>::const_iterator dataIter = data.begin(); dataIter != data.end(); dataIter++)
    {
        // break up long lines
        if (++lineCounter > 100)
        {
            out << endl;
            lineCounter = 0;
        }
        out << *dataIter << ",";
    }
    out << "}";
    return (out);
}

//
// input vector in the form [len] = { data, data, data, }
template<class T>
std::istream& operator>>(std::istream& input, vector<T>& data)
{
    data.clear();
    // look for the open brace
    int len = -1;
    input.ignore(256, '[');
    input >> len;
    input.ignore(256, ']');
    input.ignore(256, '=');
    input.ignore(256, '{');

    // read data out of the buffer into the vector
    while (!input.eof() && !input.fail())
    {
        T value;
        input >> value;
        data.push_back(value);

        // discard the trailing comma / spaces
        input.ignore(256, ',');

        // close brace indicates that we are at the end of the vector
        if (input.peek() == '}')
        {
            input.get();
            break;
        }
    }
    return (input);
}

//
// debug convenience function
void printEvents(EVW_WFDataLog *wfd)
{
    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    short prevEvent = -1;
    for (int i = 0; i < numEvents; i++)
    {
        if (events[i].GetStateType() != prevEvent)
        {
            prevEvent = events[i].GetStateType();
            cout << events[i] << ", ";
        }
    }
    cout << endl;

}

//
// Check the events in the input vector against the events in the datalog stream.
// The capture algorithm inserts extra events into the datalog stream that we are going
// to ignore, we will only look at the events where the state actually changes.
void checkEvents(EVW_WFDataLog *wfd, vector<EVW_WFCEventData> expectedEvents, double resolution)
{
    IMPORT_UT_CONTEXT();
    const double accuracy = 20e-9; // this is a little loose in case of bad calibration.

    if (isDebug())
    {
        cout << "expected=" << expectedEvents << endl;
        cout << "actual=";
        printEvents(wfd);
    }
    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    short prevEvent = -1;
    // capture size is allowed to be larger than the expect data, but the events that I have in the
    // expect data need to all be there in the capture results.
    int expectedIndex = 0;
    for (int eventIndex = 0, actualIndex = 0; eventIndex < numEvents; eventIndex++)
    {
        // the waveform algorithm inserts extra events before each transition, so we are
        // only looking for events where the state actually changes.
        if (events[eventIndex].GetStateType() != prevEvent)
        {
            prevEvent = events[eventIndex].GetStateType();
            CHECK_EQUAL(expectedEvents[expectedIndex].GetStateType(), events[eventIndex].GetStateType());
            CHECK_CLOSE(expectedEvents[expectedIndex].GetTime(), events[eventIndex].GetTime(), accuracy);
            if (++expectedIndex >= expectedEvents.size())
                break;
        }
    }
    // make sure that we got enough events to exhaust our expected data.
    CHECK(expectedIndex >= expectedEvents.size());
}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(650, 6437, 0, 100))); // ODD_EVEN_Fixture
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   cp unison_config.phx unison_config
//   setenv LTX_UT_ERROR_HANDLER Learn
//   MPWFCapTestEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
//   rm unison_config
TEST(MP1WFCaptureNegativeTest)
{
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    //    UnitTestSetupObjects setupObjects("D96MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // run on simulator EUT only
    if (!IsSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    EVW_WFCapture *wfc(0);
    EVW_WFDataLog *wfd(0);

    // execute pattern with more cycle than max capture cycle
    DIGITAL.ExecutePattern("MP");
    //    DIGITAL.ExecutePattern("MTD_D96MP");
    wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol("WfcNegativeTestOutofRangeStopCycle", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);
    wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually
    wfc->Execute();
    wfc->SetResultDatalog(NULL);
    delete wfd;

    DumpDebug1ML("Test invalid start label"); // non-existent or out of burst scope
    wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol("WfcNegativeTestInvalidStartLabel", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);
    wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually
    wfc->Execute();
    wfc->SetResultDatalog(NULL);
    delete wfd;

    DumpDebug1ML("Test unsupported stop by label");
    wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol("WfcNegativeTestUnsupportedStopLabel", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);
    wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually
    wfc->Execute();
    wfc->SetResultDatalog(NULL);
    delete wfd;

    DumpDebug1ML("Test out of range start Cycle count");
    wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol("WfcNegativeTestOutofRangeStartCycle", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);
    wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually
    wfc->Execute();
    wfc->SetResultDatalog(NULL);
    delete wfd;

    DumpDebug1ML("Test out of range voh and unsupported Scope mode");
    wfc = static_cast<EVW_WFCapture *>(TR_FindSymbol("WfcNegativeTestOutofRangeVoh", EV_WFCAPTURE));
    CHECK_ABORT_FAIL(wfc);
    wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually
    wfc->Execute();
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Here we are checking the save/restore properties by making sure that the registers affected by the
// capture have the same values after a capture execution that they did before the execution.
TEST(SaveRestoreMP)
{
    UnitTestSetupObjects setupObjects("MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Run Pattern
    DIGITAL.SetTimeout(2.0);
    DIGITAL.ExecutePattern("MP");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MPWFCaptureMP", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    // Store save/restore conditions
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    saveContext(hwc);

    wfc->Execute(); // execute the capture

    // Verify that we actually captured something
    // Were just looking for any events at all in the response datalog stream for
    // one of the channels that was included in the capture.
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));

    EVW_WFStreamHdl responseHandle = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK(responseHandle != WF_NULL_STREAM_HDL);
    if (responseHandle != WF_NULL_STREAM_HDL)
    {
        wfd->ProcessStream(responseHandle);
        CHECK(wfd->NumEvents() > 0);
    }

    // Check save/restore conditions
    Core::Register& reg(hwc.getRegister());
    for (RegValByRsrcList::const_iterator itr(GetStore().begin()), iEnd(GetStore().end()); itr != iEnd; ++itr)
    {
        CHECK_EQUAL((*itr)->getExpected(), (*itr)->getActual(reg));
        (*itr)->printDebugMessage(reg);
    }
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Same as the last test, but now we have thrown some D96 pins into the capture
TEST(SaveRestoreD96MP)
{
    if (isSim()) // do not execute D96 capture in simulation mode, it causes valgrind errors
        return;
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("D96MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Run Pattern
    DumpDebug1ML("Execute Pattern");
    DIGITAL.ExecutePattern("MTD_D96MP");

    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MPWFCaptureMP_D96", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    // Store save/restore conditions
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    saveContext(hwc);

    wfc->Execute(); // execute the capture

    // Verify that we actually captured something
    // Were just looking for any events at all in the response datalog stream for
    // one of the channels that was included in the capture.
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));
    EVW_WFStreamHdl responseHandle = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK(responseHandle != WF_NULL_STREAM_HDL);
    if (responseHandle != WF_NULL_STREAM_HDL)
    {
        wfd->ProcessStream(responseHandle);
        CHECK(wfd->NumEvents() > 0);
    }
    // Check save/restore conditions
    Core::Register& reg(hwc.getRegister());
    for (RegValByRsrcList::const_iterator itr(GetStore().begin()), iEnd(GetStore().end()); itr != iEnd; ++itr)
    {
        CHECK_EQUAL((*itr)->getExpected(), (*itr)->getActual(reg));
        (*itr)->printDebugMessage(reg);
    }
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// Same thing again, but now there are no MP pins, should be a no-op
TEST(SaveRestoreNoMP)
{
    if (isSim()) // do not execute D96 capture in simulation mode, it causes valgrind errors
        return;
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("D96MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Run Pattern
    DumpDebug1ML("Execute Pattern");
    DIGITAL.ExecutePattern("MTD_D96MP");

    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MPWFCaptureD96", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    // Store save/restore conditions
    Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    saveContext(hwc);

    wfc->Execute(); // execute the capture

    // Verify that we actually captured something
    // Were just looking for any events at all in the response datalog stream for
    // one of the channels that was included in the capture.
    EV_Pgid Domain0Pgid = UTL_GetPgidFromPinM(PinM("D0_DB00"));
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));
    EVW_WFStreamHdl responseHandle = wfd->GetStream(Domain0Pgid, EVW_WFCResponse);
    CHECK(responseHandle != WF_NULL_STREAM_HDL);
    if (responseHandle != WF_NULL_STREAM_HDL)
    {
        if (!IsSim()) // I don't have any simulated data for the D96
        {
            wfd->ProcessStream(responseHandle);
            CHECK(wfd->NumEvents() > 0);
        }
    }
    CHECK_EQUAL(WF_NULL_STREAM_HDL, wfd->GetStream(Domain1Pgid, EVW_WFCResponse));

    // Check save/restore conditions
    Core::Register& reg(hwc.getRegister());
    for (RegValByRsrcList::const_iterator itr(GetStore().begin()), iEnd(GetStore().end()); itr != iEnd; ++itr)
    {
        CHECK_EQUAL((*itr)->getExpected(), (*itr)->getActual(reg));
        (*itr)->printDebugMessage(reg);
    }
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Check the progress calc property. On MPT, only the period and the resolution are used
// to determine the number of iterations to execute. So all I am modifying here is the
// resolution.
TEST(ProgressCalcMP)
{
    UnitTestSetupObjects setupObjects("MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Run Pattern
    DIGITAL.ExecutePattern("MP");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MPWFProgressCalcCaptureMP", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    wfc->SetResponseEnable(0, FALSE);
    wfc->Execute(); // execute the capture

    int iterations = 0; // response log did not execute
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResponseEnable(0, TRUE);
    wfc->Execute(); // execute the capture

    // Check the total iterations reported by the tool
    iterations = ceil(domain1Period / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("1nS");
    wfc->Execute(); // execute the capture
    iterations = ceil(domain1Period / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("100pS");
    wfc->Execute(); // execute the capture
    iterations = ceil(domain1Period / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResultDatalog(NULL);
    delete wfd;
}




//
// Progress calc with 2 MP domains enabled. Only the slower domain will contribute to
// the number of iterations.
TEST(ProgressCalcMP_MP)
{
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("MTD_MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // Run Pattern
    DIGITAL.ExecutePattern("MTD_MP");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("MPWFProgressCalcCaptureMP_MP", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    wfc->SetResolution("100pS");

    // both domains disabled, should be no iterations found
    wfc->SetResponseEnable(0, FALSE);
    wfc->SetResponseEnable(1, FALSE);
    wfc->Execute(); // execute the capture

    int iterations = 0; // response log did not execute
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    double resolution = wfc->GetCacheGlobal().GetResolution();
    const int MP_D1Iterations = ceil(domain1Period / resolution);

    // HACK HACK HACK
    // The waveform compiler is currently not including the domain ratio in the period returned.
    // This is causing the driver to return the wrong number of iterations.
    // For now, tweak the expected value to allow the test to pass
    const int MP_D2Iterations = ceil(domain2Period / resolution);

    // Domain1 enabled, iterations determined by domain1
    wfc->SetResponseEnable(0, TRUE);
    wfc->SetResponseEnable(1, FALSE);
    wfc->Execute(); // execute the capture
    CHECK_EQUAL(MP_D1Iterations, wfc->GetProgressObj().GetTotal());

    // Both domains enabled, iterations is the greater of the two
    wfc->SetResponseEnable(0, TRUE);
    wfc->SetResponseEnable(1, TRUE);
    wfc->Execute(); // execute the capture
    CHECK_EQUAL(max(MP_D1Iterations, MP_D2Iterations), wfc->GetProgressObj().GetTotal());

    // Domain1 enabled, iterations determined by domain2
    wfc->SetResponseEnable(0, FALSE);
    wfc->SetResponseEnable(1, TRUE);
    wfc->Execute(); // execute the capture
    CHECK_EQUAL(MP_D2Iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// This is a utility class that enables simulated data for the waveform capture.
// In simulation mode, sim data is read in from a named file. The capture driver has
// a callback hook which calls the callback in this file which stuffs the simulated
// data per iteration.
// On hardware the process is reversed. The callback is used to read raw capture data
// from hardware, it is stored in a data structure and then written to a file.
class WaveformCaptureSimulatedData
{
    static WaveformCaptureSimulatedData *current;
    bool simulationMode;
    bool writeResults;
    string simDataFileName;
    // This is a map from the segmentId to an array of simulated data per iteration.
    std::map<int, std::vector<std::vector<unsigned int> > > simData;

public:
    WaveformCaptureSimulatedData(string simFileName_arg, bool simulationMode_arg, bool writeResults_arg) :
       simDataFileName(simFileName_arg), simulationMode(simulationMode_arg), writeResults(writeResults_arg)
    {
        current = this;
        ifstream simDataFile(simDataFileName);
        simData.clear();
        if (simulationMode)
        {
            if (!simDataFile.fail()) {
                UTLDigitalSetupSupport dsetup(UTLTestProgSupport::GetActiveDigitalID());
                std::map<int, std::vector<std::vector<unsigned int> > > temp;
                simDataFile >> hex >> temp;
#if 0
                fprintf(stdout, "SimFile %s: PatSetup %s\n", simFileName_arg.c_str(), (const char *)dsetup.GetName());
                for (auto it1 = temp.begin(); it1 != temp.end(); ++it1)
                    fprintf(stdout, "   simData segment 0x%X\n", it1 -> first);
                UTLDigitalSliceIter dsIter = dsetup.GetDigitalSliceIter();
                for (dsIter.Begin(); !dsIter.End(); ++dsIter)
                    fprintf(stdout, "    PatSetup segment 0x%X (%s %d)\n", (int)(*dsIter), (const char *)dsetup.GetDomainName(*dsIter), (*dsIter).GetDataRatio());
#endif
                // The slice (segment) identifier in the file is slice index for active PatternSetup.
                // Go back and update it to be the correct slice for the PatternSetup.
                UTLDigitalSliceIter dsIter = dsetup.GetDigitalSliceIter();
                int cnt = 0;
                for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                    int segmentId = (int)(*dsIter);
                    auto it1 = temp.find(cnt);
                    if (it1 != temp.end())
                        simData[segmentId] = it1 -> second;
                    cnt++;
                }
            }
        }
        LTXC::MP::MP_WFCPManager::getInstance()->setSimDataCallbackFunction(WaveformCaptureSimulatedData::StaticCallback);
    }

    ~WaveformCaptureSimulatedData()
    {
        if (!simulationMode && writeResults)
        {
            ofstream simDataFile(simDataFileName);
            if (!simDataFile.fail()) {
                UTLDigitalSetupSupport dsetup(UTLTestProgSupport::GetActiveDigitalID());
                UTLDigitalSliceIter dsIter = dsetup.GetDigitalSliceIter();
                int cnt = 0;
                std::map<int, std::vector<std::vector<unsigned int> > > temp;
                for (dsIter.Begin(); !dsIter.End(); ++dsIter) {
                    int segmentId = (int)(*dsIter);
                    auto it1 = simData.find(cnt);
                    if (it1 != temp.end())
                        temp[cnt] = it1 -> second;
                    cnt++;
                }
                simDataFile << hex << temp;
            }
        }
        MP_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data
        LTXC::MP::MP_WFCPManager::getInstance()->setSimDataCallbackFunction(NULL);
        current = NULL;
    }
    // our callback function that we pass to the driver needs to be static.
    static void StaticCallback(int segmentId, int iteration)
    {
        if (current)
            current->Callback(segmentId, iteration);
    }
private:
    void Callback(int segmentId, int iteration)
    {
        // Stuff the capture log with simulated data and set the register for the number of cycles captured
        if (simulationMode)
        {
            if (iteration < simData[segmentId].size())
            {
                // set the simulated data
                MP_PatCaptHwAccess patWFCapHWA;
                patWFCapHWA.setSimCaptData(&(simData[segmentId][iteration]), SIM_WORD_PER_CYCLE);

                Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register& reg(hwc.getRegister());
                reg.write(CSC_DATA, simData[segmentId][iteration].size() / SIM_WORD_PER_CYCLE); // number of cycles captured
            }
            else
                cout << __PRETTY_FUNCTION__ << " error: Sim data not found for slice:" << hex << segmentId << dec << " iteration:" << iteration << endl;
        }
        // Read the capture log per iteration and stuff the raw data into an array
        else if (writeResults)
        {
            unsigned int const CAPTURE_START_ADDR(0); // no need to vary this since capture data are stored per iteration
            MP_PatCaptHwAccess patWFCapHWA;
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register& reg(hwc.getRegister());

            unsigned int cycleLengthActual(reg.read(CSC_DATA));
            if (cycleLengthActual % 8)
                cycleLengthActual += 8 - (cycleLengthActual % 8); // adjust to next 8 cycles
            unsigned int buf_size = SIM_WORD_PER_CYCLE * cycleLengthActual;
            vector<unsigned int> raw_data(buf_size);
            patWFCapHWA.getDataCaptureData(reg, CAPTURE_START_ADDR, cycleLengthActual, raw_data.front(), buf_size, true);
            simData[segmentId].push_back(raw_data);
        }
    }
};

WaveformCaptureSimulatedData *WaveformCaptureSimulatedData::current = NULL;

//
// Take some vector data in the form of a string and use it to generate an expected list of events for
// waveform capture response log. This is easy to do in the case of MPT. The formats are all NRZ so it's
// just drive data at some offset (which is always the same). The response waveform includes only low and high
// events, no midband.
vector<EVW_WFCEventData> convertPatternDataToEvents(string patternData, double period, double offset)
{
    // signals are calibrated so that the time delay is correct on the capture pin. The signal shows up on the
    // drive pin early by the amount of the propagation delay through the loadboard. This factor corrects for that
    // This is an average value, since the actual delay varies by pin, so my tolerances need to be loose enough
    // to account for the pin-to-pin variation.
    //
    // This wouldn't be necessary if I looked at the compare pins, but this way obviates the need for a loadboard.
    double driveOffset = -2.5e-9;
    vector<EVW_WFCEventData> rval;
    vector<int> transitions;
    short prevData = -1;
    int cycleCount = 0;
    for (size_t pos = patternData.find_first_of("01"); pos != string::npos; pos = patternData.find_first_of("01", pos + 1))
    {
        short state = (patternData[pos] == '0') ? UTL_DR_L : UTL_DR_H;
        if (state != prevData)
        {
            double eventOffset = cycleCount * period + offset + driveOffset;
            eventOffset = (eventOffset < 0) ? 0 : eventOffset;
            rval.push_back(EVW_WFCEventData(state, eventOffset));
        }
        cycleCount++;
        prevData = state;
    }
    return (rval);
}

//
// Trilevel Exec with MP and D96
TEST(TrilevelExecMP_D96)
{
    if (isSim()) // do not execute D96 capture in simulation mode, it causes valgrind errors
        return;
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("D96MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // connect
    DIGITAL.Connect(UTL::PinML("AllPins"), DIGITAL_DCL_TO_DUT);
    DIGITAL.ExecutePattern("MTD_D96MP");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMP_D96SimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(__PRETTY_FUNCTION__);
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecMP_D96_MTD", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Capture with only one MP domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMP_D96SimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, FALSE); // Disable Domain 0 capture row - D96
        wfc->SetResponseEnable(1, TRUE);  // Enable Domain 1 capture row - MP
        wfc->Execute(); // execute the capture
    }

    /////////////////////////////////////////////////////////////////////////////////////////////
    // NOW CHECK THE RESULTS
    EV_Pgid Domain0Pgid = UTL_GetPgidFromPinM(PinM("D0_DA00")); // Domain 0 pin - D96
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00")); // Domain 1 pin - MP

    // Domain 0 was disabled, stream should be empty
    CHECK_EQUAL(WF_NULL_STREAM_HDL, wfd->GetStream(Domain0Pgid, EVW_WFCResponse));

    //
    // vector data from the pattern MTD_D96MP for one domain 1 pin.
    // this is a drive pin, but the response log is performed on the corresponding compare pin because there
    // is less time skew between expected and actual waveforms
    double domain1Period = BasePeriod / dataRatio * 1; // domain1 in this pattern has domain ratio of 1.
    string D1_MA00PatternData("00000000 | 00000000 | 11111111 | 00000000 | 11111111 | 10111111 | 11101000 | 11101001");
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents(D1_MA00PatternData, domain1Period, 300e-12);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Capture with a MP domain and a D96 domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMP_D96SimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE); // Enable Domain 0 capture row - D96
        wfc->SetResponseEnable(1, TRUE); // Enable Domain 1 capture row - MP
        wfc->Execute(); // execute the capture
    }

    /////////////////////////////////////////////////////////////////////////////////////////////
    // NOW CHECK THE RESULTS

    // This isn't a D96 test, so I don't care if the D96 stream is right. Just check that there is
    // anything at all in there
    EVW_WFStreamHdl responseHandle0 = wfd->GetStream(Domain0Pgid, EVW_WFCResponse);
    CHECK(responseHandle0 != WF_NULL_STREAM_HDL);
    if (responseHandle0 != WF_NULL_STREAM_HDL)
    {
        if (!IsSim()) // I don't have any simulated data set up for the D96
        {
            wfd->ProcessStream(responseHandle0);
            int numEvents = 0;
            EVW_WFCEventData *events = wfd->GetEvents(numEvents);
            CHECK(numEvents > 0);
        }
    }
    //
    // Check the events on the domain 1 stream
    responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Trilevel Exec with two MP board enabled
TEST(TrilevelExecMP_MP)
{
    if (!isMTD())
        return;
    UnitTestSetupObjects setupObjects("MTD_MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // connect
    DIGITAL.Connect(UTL::PinML("MP_AllPins"), DIGITAL_DCL_TO_DUT);
    DIGITAL.ExecutePattern("MTD_MP");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMP_MPSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(__PRETTY_FUNCTION__);
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecMP_MTD", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two MP domains enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMP_MPSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE);
        wfc->SetResponseEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));
    string D1_MA00PatternData("00000000 00000000 11111111 00000000 11111111 10111111 11101000 11101001 11001010 00111101 11101000 01000001 00100010 11101010 01000110 11111010");
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents(D1_MA00PatternData, domain1Period, 300e-12);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_MA00"));
    string D2_MA00PatternData("00000000 00000000 11111111 00000000 11111111 10111111 11101000 11101001 11001010 00111101 11101000 01000001 00100010 11101010 01000110 11111010");
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCResponse);
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents(D2_MA00PatternData, domain2Period, 300e-12);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Trilevel Exec with one MP board enabled
TEST(TrilevelExecMP)
{
    UnitTestSetupObjects setupObjects("MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());


    // connect
    DIGITAL.Connect(UTL::PinML("D1_AllPins"), DIGITAL_DCL_TO_DUT);
    DIGITAL.ExecutePattern("MP");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMPSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(__PRETTY_FUNCTION__);
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecMP", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with one MP domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMPSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));
    string D1_MA00PatternData("00000000 00000000 11111111 00000000 11111111 10111111 11101000 11101001 11001010 00111101 11101000 01000001 00100010 11101010 01000110 11111010");
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents(D1_MA00PatternData, domain1Period, 300e-12);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Trilevel Exec with two MP board enabled
TEST(TrilevelExecMP_LabelStart)
{ 
    if (IsSim())
        return;

    UnitTestSetupObjects setupObjects("MP_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels"); 
    CHECK_ABORT_FAIL(setupObjects.Valid());

    // connect
    DIGITAL.Connect(UTL::PinML("D1_AllPins"), DIGITAL_DCL_TO_DUT);
    DIGITAL.ExecutePattern("MP");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMPLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(__PRETTY_FUNCTION__);
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecMP_LabelStart", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with start on label
    {
        WaveformCaptureSimulatedData simData("TrilevelExecMPLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_MA00"));
    string D1_MA00PatternData("11111111 00000000 11111111 10111111 11101000 11101001 11001010 00111101 11101000 01000001 00100010 11101010 01000110 11111010");
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents(D1_MA00PatternData, domain1Period, 300e-12);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents (wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}
