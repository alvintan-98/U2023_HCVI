//#include "Unison.h"
// Test all GX1 Waveform compile APIs to also test GX1 Waveform compile support.

#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTL_ModelSupport.h"
#include "digital/type_gx_digital/GX_WFCaptureSupport.h"

int tr_sw_test_program = 1; /* indicates to sur_main that this is a test program. */

#include "WFCapture.hxx"
#include "support_lib/gx_digital/burst_support/GX_PatHwAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_GX1.h"
#include "map"
#include "dev/UnisonDriver.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1::STG;

//using namespace LTXC::PHX_GX1::SEG1::PAT;
using namespace std;

//----------------------------------------------------------------------------
bool IsSim() {
    return UTL_DRIVER_MANAGER::isSimulator();
}

bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}


bool isMixedDigital() { 
    string MTDLoadboardName("D96GX_QuadSites_PerInstrument_Adapterboard");
    return (MTDLoadboardName == EV_CURTP->GetActiveLoadboard()->GetName());
}

#define PRINT_BREAKPOINTS 0

const double GXSamplerResolution = 10e-9;
const double BasePeriod = 125e-9;
const int periodRatio = 5;
const int domain0Ratio = 8;
const int domain1Ratio = 5;
const int domain2Ratio = 4;
const double domain0Period = BasePeriod / periodRatio * domain0Ratio;
const double domain1Period = BasePeriod / periodRatio * domain1Ratio;
const double domain2Period = BasePeriod / periodRatio * domain2Ratio;
  
const bool writeSimulatedData = false; // set to true to generate the simulated data files

namespace {
  UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
  UTL_PROPERTY_MANAGER *pMan(0);

  // debug
  bool isDebug() {
      return false;

    static bool debug = !!::getenv("GX1_DEBUG");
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
              regFuncName[TG_WFCAP] = "TG_WFCAP";
              regFuncName[TG_MODE_STB] = "TG_MODE_STB";
              regFuncName[PSR_MODE_STB] = "PSR_MODE_STB";
              regFuncName[CMPH_TH_REF] = "CMPH_TH_REF";
              regFuncName[CMPL_TH_REF] = "CMPL_TH_REF";
              regFuncName[CGEN_ARM_ADR] = "CGEN_ARM_ADR";
              regFuncName[CGEN_INPUT_FILT_CSR] = "CGEN_INPUT_FILT_CSR";
              regFuncName[CGEN_CSR] = "CGEN_CSR";
              regFuncName[CGEN_TRIG_CNT] = "CGEN_TRIG_CNT";
              regFuncName[CGEN_LEN] = "CGEN_LEN";
              regFuncName[CSC_CSR] = "CSC_CSR";
              regFuncName[CLC_CSR] = "CLC_CSR";
              regFuncName[CLC_DAT_P] = "CLC_DAT_P";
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
        GetStore().push_back(new RegValByRsrc(resId, TG_WFCAP, 0xffff, reg.read(TG_WFCAP)));
        GetStore().push_back(new RegValByRsrc(resId, TG_MODE_STB, 0xffff, reg.read(TG_MODE_STB)));
        GetStore().push_back(new RegValByRsrc(resId, PSR_MODE_STB, 0xffff, reg.read(PSR_MODE_STB)));
        GetStore().push_back(new RegValByRsrc(resId, CMPH_TH_REF, 0xffff, reg.read(CMPH_TH_REF)));
        GetStore().push_back(new RegValByRsrc(resId, CMPL_TH_REF, 0xffff, reg.read(CMPL_TH_REF)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_ARM_ADR, 0xffff, reg.read(CGEN_ARM_ADR)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_INPUT_FILT_CSR, 0xffff, reg.read(CGEN_INPUT_FILT_CSR)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_CSR, 0xffff, reg.read(CGEN_CSR)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_TRIG_CNT, 0xffff, reg.read(CGEN_TRIG_CNT)));
        GetStore().push_back(new RegValByRsrc(resId, CGEN_LEN, 0xffff, reg.read(CGEN_LEN)));
        GetStore().push_back(new RegValByRsrc(resId, CSC_CSR, 0xffff, reg.read(CSC_CSR)));
        GetStore().push_back(new RegValByRsrc(resId, CLC_CSR, 0xffff, reg.read(CLC_CSR)));
        GetStore().push_back(new RegValByRsrc(resId, CLC_DAT_P, 0xffff, reg.read(CLC_DAT_P)));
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
#define BREAKPOINT(name)  RunTime.Breakpoint(name, "");

std::ostream& operator<<(std::ostream& out, const EVW_WFCEventData& eventData)
{
    static map<short, char> eventStates;
    if (eventStates.empty())
    {
        eventStates[UTL_DR_L] = 'L';
        eventStates[UTL_DR_H] = 'H';
        eventStates[UTL_DR_OFF] = 'M';
        eventStates[UTL_XCARE] = 'X';
    }
    short state = eventData.GetStateType();
    if (eventStates.count(state) == 0)
        out << state;
    else
        out << eventStates[state];
    out << "@" << feng(eventData.GetTime()) << "s";
    return (out);
}



//
// input pair in the form { key, value }
template<class T, class U>
std::istream& operator>>(std::istream& input, pair<T, U>& data)
{
    input.ignore(256, '{');
    input >> data.first;
    input.ignore(256, ',');
    input >> data.second;
    input.ignore(256, '}');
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
    input.ignore(256, '[');
    input >> len;
    input.ignore(256, ']');
    input.ignore(256, '=');
    input.ignore(256, '{');

    // read data out of the buffer into the vector
    while (!input.eof() && !input.fail())
    {
        pair<T, U> value;
        input >> value;
        data.insert(value);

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

bool GetScopeLevels(EVW_WFDataLog *wfd, double& lowLevel, double& highLevel, double& resolution)
{
    lowLevel = 0;
    highLevel = 0;
    resolution = 0;
    bool isScope = false;

    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    for (int i = 0; i < min(numEvents, 3); i++)
    {
        // the scope wavefrom begins with 3 events at -3, -2, -1.
        if (events[i].GetTime() == -3.0)
        {
            resolution = events[i].GetLevel();
            isScope = true;
        }
        else if (events[i].GetTime() == -2.0)
            lowLevel = events[i].GetLevel();
        else if (events[i].GetTime() == -1.0)
            highLevel = events[i].GetLevel();
    }
    return (isScope);
}

// Scope events have voltage levels instead of event states. Make life easier by converting the voltage to
// a state.
EVW_WFCEventData ConvertScopeEvent (bool isScope, double lowLevel, double highLevel, EVW_WFCEventData event)
{
    if (isScope)
    {
        double eventLevel = event.GetLevel();
        short eventState =  ((eventLevel - lowLevel) < (highLevel - eventLevel)) ? UTL_DR_L : UTL_DR_H;
        return EVW_WFCEventData (eventState, event.GetTime());
    }
    else 
        return event;
}

//
// get the actual waveform and clean it up by stripping out the excess stuff that makes comparison 
// difficult.
vector<EVW_WFCEventData> GetActualEvents (EVW_WFDataLog *wfd)
{
    vector<EVW_WFCEventData> rval;
    int numEvents = 0;
    EVW_WFCEventData *events = wfd->GetEvents(numEvents);
    short prevEvent = -1;
    double lowLevel = 0;
    double highLevel = 0;
    double levelResolution = 0;
    bool isScope = GetScopeLevels(wfd, lowLevel, highLevel, levelResolution);
    for (int eventIndex = 0; eventIndex < numEvents; eventIndex++)
    {
        EVW_WFCEventData event = ConvertScopeEvent (isScope, lowLevel, highLevel, events[eventIndex]);
        short eventState = event.GetStateType();
        double eventTime = event.GetTime();

        // the waveform algorithm inserts extra events before each transition, so we are
        // only looking for events where the state actually changes.
        // skip midband events, skip the scope special events with a negative time offset
        if (((eventState != prevEvent && (eventState == UTL_DR_L || eventState == UTL_DR_H))
             || eventState == UTL_CP_H || eventState == UTL_CP_L) && eventTime >= 0) 
        {
            prevEvent = eventState;
            rval.push_back (event);
        }
    }
    return rval;
}
//
// Check the events in the input vector against the events in the datalog stream.
// The capture algorithm inserts extra events into the datalog stream that we are going
// to ignore, we will only look at the events where the state actually changes.
void checkEvents(EVW_WFDataLog *wfd, vector<EVW_WFCEventData> &expectedEvents, double resolution)
{
    IMPORT_UT_CONTEXT();
    bool pass = true;
    // capture timing on the drivers is not calibrated. I need a large guardband.
    const double accuracy = 20e-9; //resolution * 5; // actual time is +/- resolution
    vector<EVW_WFCEventData> actualEvents = GetActualEvents(wfd);

    int numEvents = actualEvents.size();
    int numExpectedEvents = expectedEvents.size();

    // Because we don't know the initial state of the actual waveform, I'm going to skip the edge at time 0.
    int eventIndex = 0;
    for (; eventIndex < numEvents; eventIndex++)
        if (actualEvents[eventIndex].GetTime() > 1e-9) 
            break;

    // Find the expected event that matches this time, it should be at index 1 or 2.
    int expectedIndex = 1;
    for (;  (eventIndex < numEvents) && (expectedIndex < numExpectedEvents); expectedIndex++)
        if (fabs(expectedEvents[expectedIndex].GetTime() - actualEvents[eventIndex].GetTime()) < accuracy)
            break;
    
    // make sure we found it
    CHECK (expectedIndex < numExpectedEvents);
    if (expectedIndex == numExpectedEvents)
        pass = false;

    for (; (eventIndex < numEvents) && (expectedIndex < numExpectedEvents); eventIndex++, expectedIndex++)
    {
        EVW_WFCEventData event = actualEvents[eventIndex];
        short eventState = event.GetStateType();
        short expectedState = expectedEvents[expectedIndex].GetStateType();

        double eventTime = actualEvents[eventIndex].GetTime();
        double expectedTime = expectedEvents[expectedIndex].GetTime();

        CHECK_CLOSE(expectedTime, eventTime, accuracy);
        CHECK_EQUAL(expectedState, eventState);
        if (expectedState != eventState)
            pass = false;

        //
        // if our times did not match up, lets see if the next event matches this expected event
        // or this event matches the next expected event. If we can realign the streams we can get
        // just one error instead of every event for the rest of the stream failing.
        if (fabs(expectedTime - eventTime) > accuracy)
        {
            pass = false;
            
            // if the actual stream was missing an event, then the next expected event should match
            // this one.
            if (expectedIndex+1 < expectedEvents.size())
            {   // we match the next expected event, so the actual stream has an extra event
                double nextExpectedTime = expectedEvents[expectedIndex+1].GetTime();
                if (fabs(nextExpectedTime - eventTime) < accuracy)
                    eventIndex--; // retry this event against the next expected
            }
            // if the actual stream had an extra event, then the next actual event should match
            // this expected event
            if (eventIndex+1 < numEvents)
            {
                double nextEventTime = actualEvents[eventIndex+1].GetTime();
                if (fabs(expectedTime - nextEventTime) < accuracy)
                    expectedIndex--; // retry this expected event against the next actual
            }
        }    
    }

    // make sure that we got enough events to exhaust our expected data.
    CHECK_EQUAL(expectedIndex, numExpectedEvents);
    if (expectedIndex != numExpectedEvents)
        pass = false;
    if (!pass)
    {
        cout << "expected=" << expectedEvents << endl;
        cout << "actual=" << actualEvents << endl;
    }
}

// This must be the first test
TEST (LoadBoardCheck)
{
    UT_LoadBoardInfo(); // print installed load board
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   cp unison_config.phx unison_config
//   setenv LTX_UT_ERROR_HANDLER Learn
//   GXWFCapTestEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
//   rm unison_config
TEST(GX1WFCaptureNegativeTest)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    if (!isMixedDigital())
        return;

    // run on simulator EUT only
    if (!IsSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    EVW_WFCapture *wfc(0);
    EVW_WFDataLog *wfd(0);

    // execute pattern with more cycle than max capture cycle
    DIGITAL.ExecutePattern("MTD_GX_API");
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
TEST(SaveRestoreGX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    // Run Pattern
    DIGITAL.SetTimeout(2.0);
    DIGITAL.ExecutePattern("MTD_GX_API");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("GXWFCapture", EV_WFCAPTURE)));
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
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D0_GA00"));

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
TEST(SaveRestoreD96GX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    // don't run in simulation mode because the D96 capture drivers fail at valgrind.
    // don't run in the HUT because it requires 2 hardware types
    if (IsSim() || !isMixedDigital())
        return;
    UnitTestSetupObjects setupObjects("D96GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    // Run Pattern
    DumpDebug1ML("Execute Pattern");
    DIGITAL.ExecutePattern("MTD_D96GX_API");

    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("D96GXWFCapture", EV_WFCAPTURE)));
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
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D0_DA00"));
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
// Same thing again, but now there are no GX pins, should be a no-op
TEST(SaveRestoreNoGX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    // don't run in simulation mode because the D96 capture drivers fail at valgrind.
    // don't run in the HUT because it requires 2 hardware types
    if (isSim() || !isMixedDigital())
        return;
    UnitTestSetupObjects setupObjects("D96GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    // Run Pattern
    DumpDebug1ML("Execute Pattern");
    DIGITAL.ExecutePattern("MTD_D96GX_API");

    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("D96WFCapture", EV_WFCAPTURE)));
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
    EV_Pgid Domain0Pgid = UTL_GetPgidFromPinM(PinM("D0_DA00"));
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    //EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));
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
// Check the progress calc property.
// If the pattern is short enough, the number of iterations is the resolution of GX sampler (10nS) divided by
// the resolution.
// If the pattern is longer, the number of iterations gets multiplied by the length of the pattern divided by the
// total capacity of the capture memory.
TEST(ProgressCalcGX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);
    //
    //// Run Pattern
    DIGITAL.ExecutePattern("MTD_GX_API");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("GXWFProgressCalcCapture", EV_WFCAPTURE)));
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

    //// Check the total iterations reported by the tool
    iterations = ceil(GXSamplerResolution / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("1nS");
    wfc->Execute(); // execute the capture
    iterations = ceil(GXSamplerResolution / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("100pS");
    wfc->Execute(); // execute the capture
    iterations = ceil(GXSamplerResolution / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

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
    std::map<int, std::map<int, std::vector<std::vector<unsigned int> > > > simData;

public:
    WaveformCaptureSimulatedData(string simFileName_arg, bool simulationMode_arg, bool writeResults_arg) :
       simDataFileName(simFileName_arg), simulationMode(simulationMode_arg), writeResults(writeResults_arg)
    {
        current = this;
        ifstream simDataFile(simDataFileName);
        simData.clear();
        if (simulationMode)
        {
            if (!simDataFile.fail())
            {
                UTLDigitalSetupSupport dsetup(UTLTestProgSupport::GetActiveDigitalID());
                std::map<int, std::map<int, std::vector<std::vector<unsigned int> > > > temp;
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
                for (dsIter.Begin(); !dsIter.End(); ++dsIter)
                {
                    int segmentId = (int)(*dsIter);
                    auto it1 = temp.find(cnt);
                    if (it1 != temp.end())
                        simData[segmentId] = it1->second;
                    cnt++;
                }
            }
        }
        GX_WFCManager::getInstance()->setSimDataCallbackFunction(WaveformCaptureSimulatedData::StaticCallback);
    }

    ~WaveformCaptureSimulatedData()
    {
        if (!simulationMode && writeResults)
        {
            ofstream simDataFile(simDataFileName);
            if (!simDataFile.fail())
            {
                UTLDigitalSetupSupport dsetup(UTLTestProgSupport::GetActiveDigitalID());
                UTLDigitalSliceIter dsIter = dsetup.GetDigitalSliceIter();
                int cnt = 0;
                std::map<int, std::map<int, std::vector<std::vector<unsigned int> > > > temp;
                for (dsIter.Begin(); !dsIter.End(); ++dsIter)
                {
                    int segmentId = (int)(*dsIter);
                    auto it1 = simData.find(cnt);
                    if (it1 != temp.end())
                        temp[cnt] = it1->second;
                    cnt++;
                }
                simDataFile << hex << temp;
            }
        }
        GX_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data
        GX_WFCManager::getInstance()->setSimDataCallbackFunction(NULL);
        current = NULL;
    }
    // our callback function that we pass to the driver needs to be static.
    static void StaticCallback(int segmentId, int iteration, int level)
    {
        if (current)
            current->Callback(segmentId, iteration, level);
    }
    private:
    void Callback(int segmentId, int iteration, int level)
    {
        if (level < 0)
            level = 0;
        // Stuff the capture log with simulated data and set the register for the number of cycles captured
        if (simulationMode)
        {
            if (iteration < simData[segmentId][level].size())
            {
                // set the simulated data
                GX_PatCaptHwAccess patWFCapHWA;
                patWFCapHWA.setSimCaptData(&(simData[segmentId][level][iteration]));

                Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
                Core::Register& reg(hwc.getRegister());
                reg.write(TG_STROBE_T0, 5);
            }
            else
                cout << __PRETTY_FUNCTION__ << " error: Sim data not found for slice:" << hex << segmentId << dec << " iteration:" << iteration << " level:" << level << endl;
        }
        // Read the capture log per iteration and stuff the raw data into an array
        else if (writeResults)
        {
            unsigned int const CAPTURE_START_ADDR(0); // no need to vary this since capture data are stored per iteration
            GX_PatCaptHwAccess patWFCapHWA;
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register& reg(hwc.getRegister());

            vector<unsigned int> raw_data;
            unsigned int startAddr = 0;
            unsigned int dataSize = patWFCapHWA.getCaptureDataPtr(hwc);
            patWFCapHWA.getCaptureData(hwc, startAddr, dataSize, raw_data, true);
            simData[segmentId][level].push_back(raw_data);
        }
    }
};

WaveformCaptureSimulatedData *WaveformCaptureSimulatedData::current = NULL;

//
// Get per-cycle vector data for one pin. Handles RPT microinstruction, but that's it.
string GetPatternPinData(string patternName, string domainName, int pinPgid)
{
    string rval;
    PinM pin = UTL_GetPinMFromPgid(pinPgid);
    Pattern p(patternName.c_str());
    PinML patternPins = p.GetPinsForDomain(0, domainName.c_str());
    int index = patternPins.Find(pin);
    if (index < 0)
    {
        cout << "pin " << pin.GetName() << " not found in pattern " << patternName << " pins=" << patternPins.GetText() << endl;
        return (rval);
    }
    int numVectors = p.GetNumberOfVectorsForDomain(domainName.c_str());
    for (int i = 0; i < numVectors; i++)
    {
        PatternVectorInfo patInfo = p.GetVectorInfoForDomain(i, domainName.c_str());
        string aliasData = (const char *)patInfo.AliasData;
        string uInstr = (const char *)patInfo.MicroInstr;
        size_t rptLoc = string::npos;
        int iterations = 1;
        if ((rptLoc = uInstr.find("RPT")) != string::npos)
        {
            istringstream uInstrStream(uInstr.substr(rptLoc + 3));
            uInstrStream >> iterations;
        }
        for (int j = 0; j < iterations; j++)
            rval.push_back(aliasData[index]);
    }
    return (rval);
}
//
// Take some vector data in the form of a string and use it to generate an expected list of events for
// waveform capture response log. Assumes NRZ, and that all vectors have same WFT
vector<EVW_WFCEventData> convertPatternDataToEvents(string patternName, string domainName, int pinPgid, double period, double edgeOffset, int cycleStartOffset = 0)
{
    std::map<char, short> aliasToDriveStateMap = { {'0', UTL_DR_L}, {'1', UTL_DR_H}, {'L', UTL_DR_OFF}, {'H', UTL_DR_OFF}, {'X', UTL_DR_OFF} }; 
    // signals are calibrated so that the time delay is correct on the capture pin. The signal shows up on the
    // drive pin early by the amount of the propagation delay through the loadboard. This factor corrects for that
    // This is an average value, since the actual delay varies by pin, so my tolerances need to be loose enough
    // to account for the pin-to-pin variation.
    //
    // This wouldn't be necessary if I looked at the compare pins, but this way obviates the need for a loadboard.
    string patternData = GetPatternPinData(patternName, domainName, pinPgid);
    double driveOffset = -5e-9;
    vector<EVW_WFCEventData> rval;
    vector<int> transitions;
    short prevData = -1;
    int cycleCount = 0;

    short zeroState = UTL_DR_L;
    char zeroAlias = (cycleStartOffset == 0) ? patternData[0] : patternData[cycleStartOffset - 1];
    zeroState = aliasToDriveStateMap[zeroAlias];
    rval.push_back(EVW_WFCEventData(zeroState, 0));
    prevData = zeroState;
    // the capture may not start at cycle 0. cycleStartOffset is the start cycle of the
    // capture (referenced to 0).
    for (size_t pos = patternData.find_first_of("01LH", cycleStartOffset); pos != string::npos; pos = patternData.find_first_of("01LH", pos + 1))
    {
        short state = aliasToDriveStateMap[patternData[pos]];
        if (state != prevData)
        {
            double eventOffset = (pos == 0) ? 0 : cycleCount * period + edgeOffset + driveOffset;
            rval.push_back(EVW_WFCEventData(state, eventOffset));
        }
        cycleCount++;
        prevData = state;
    }
    return (rval);
}
//
// Take some vector data in the form of a string and use it to generate an expected list of events for
// waveform capture response log. Assumes NRZ, and that all vectors have same WFT
vector<EVW_WFCEventData> convertPatternDataToCompareEvents(string patternName, string domainName, int pinPgid, double period, double edgeOffset, int cycleStartOffset = 0)
{
    std::map<char, short> aliasToCompareStateMap = { {'L', UTL_CP_L}, {'H', UTL_CP_H} }; 

    // signals are calibrated so that the time delay is correct on the capture pin. The signal shows up on the
    // drive pin early by the amount of the propagation delay through the loadboard. This factor corrects for that
    // This is an average value, since the actual delay varies by pin, so my tolerances need to be loose enough
    // to account for the pin-to-pin variation.
    //
    // This wouldn't be necessary if I looked at the compare pins, but this way obviates the need for a loadboard.
    string patternData = GetPatternPinData(patternName, domainName, pinPgid);
    vector<EVW_WFCEventData> rval;
    vector<int> transitions;
    //short prevData = -1;
    int cycleCount = 0;

    short zeroState = UTL_DR_OFF;
    rval.push_back(EVW_WFCEventData(zeroState, 0));
    //prevData = zeroState;
    // the capture may not start at cycle 0. cycleStartOffset is the start cycle of the
    // capture (referenced to 0).
    for (size_t pos = patternData.find_first_of("LH", cycleStartOffset); pos != string::npos; pos = patternData.find_first_of("LH", pos + 1))
    {
        short state = aliasToCompareStateMap[patternData[pos]];
        double eventOffset = (pos == 0) ? 0 : cycleCount * period + edgeOffset;
        rval.push_back(EVW_WFCEventData(state, eventOffset));
        cycleCount++;
    }
    return (rval);
}
//
// Trilevel Exec with GX and D96
TEST(TrilevelExecGX_D96)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    // don't run in simulation mode because the D96 capture drivers fail at valgrind.
    // don't run in the HUT because it requires 2 hardware types
    if (IsSim() || !isMixedDigital())
        return;
    UnitTestSetupObjects setupObjects("D96GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_D96GX_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGX_D96SimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_D96Capture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Capture with only one GX domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGX_D96SimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, FALSE); // Disable Domain 0 capture row - D96
        wfc->SetResponseEnable(1, TRUE);  // Enable Domain 0 capture row - GX
        wfc->Execute(); // execute the capture
    }

    ///////////////////////////////////////////////////////////////////////////////////////////////
    //// NOW CHECK THE RESULTS
    EV_Pgid Domain0D96Pgid = UTL_GetPgidFromPinM(PinM("D0_DA00")); // Domain 0 pin - D96
    EV_Pgid Domain0GXPgid = UTL_GetPgidFromPinM(PinM("D0_GA00")); // Domain 1 pin - GX
                                                                  //
                                                                  // Domain 0 was disabled, stream should be empty
    CHECK_EQUAL(WF_NULL_STREAM_HDL, wfd->GetStream(Domain0D96Pgid, EVW_WFCResponse));

    //
    // vector data from the pattern MTD_D96MP for one domain 1 pin.
    // this is a drive pin, but the response log is performed on the corresponding compare pin because there
    // is less time skew between expected and actual waveforms
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_D96GX_API", "D_5M", Domain0GXPgid, domain0Period, domain0Period * .2);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain0GXPgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    /////////////////////////////////////////////////////////////////////////////////////////////
    // Capture with a GX domain and a D96 domain enabled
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
    EVW_WFStreamHdl responseHandle0 = wfd->GetStream(Domain0D96Pgid, EVW_WFCResponse);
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
    responseHandle1 = wfd->GetStream(Domain0GXPgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Trilevel Exec with two GX segments enabled
TEST(TrilevelExecGX_GX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGX_GXSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_GXCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two GX domains enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGX_GXSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE);
        wfc->SetResponseEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    int captureStartCycle = 8; // start on count in the capture definition is 6, converted to 0 reference and domain 1 is 8
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_GX_API", "D_8M", Domain1Pgid, domain1Period, domain1Period * .2, captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCResponse);
    captureStartCycle = 10; // start on count in the capture definition is 6, converted to 0 reference and domain 2 is 10
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_GX_API", "D_10M", Domain2Pgid, domain2Period, domain2Period * .2, captureStartCycle);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// Trilevel Exec check compare stream events.
// You might think this would a generic test, since it's checking the compare mode
// expect data. However, we have had issues with the pin mode drivers reporting compare
// mode mask incorrectly, so this test is checking for that.
TEST(TrilevelExecGX_Compare)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API");

    RunTime.Breakpoint("AfterBurst", "TrilevelExecGX_Compare after execute pattern");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_GXCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two GX domains enabled
    wfc->SetResponseEnable(0, FALSE);
    wfc->SetResponseEnable(1, FALSE);
    EV_CURTP->SetDisplayableSite(2);
    
    wfc->Execute(); // execute the capture against site 2

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GB00"));
    int captureStartCycle = 8; // start on count in the capture definition is 6, converted to 0 reference and domain 1 is 8
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToCompareEvents("MTD_GX_API", "D_8M", Domain1Pgid, domain1Period, domain1Period * .5, captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCCompare);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    EV_CURTP->SetDisplayableSite(1);
    wfc->Execute();              // execute the capture against site 1
    //
    // Check the events on the domain 1 stream
    responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCCompare);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
// Trilevel Exec with one GX segment enabled and start on count
TEST(TrilevelExecGXMTD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGXSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_GXCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with one GX domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGXSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE);
        wfc->SetResponseEnable(1, FALSE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    int captureStartCycle = 8; // start on count in the capture definition is 6, converted to 0 reference and domain 1 is 8
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_GX_API", "D_8M", Domain1Pgid, domain1Period, domain1Period * .2, captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// This is a capture that's long enough to overrun the capture memory on the GX.
TEST(TrilevelExecGX_GX_Long)
{
    string testName = className(__PRETTY_FUNCTION__);

    if (!BoolS(testName.c_str()))
        return;

    if (isSim())
        return;

    cout << endl << testName << "... this takes several minutes ..." << endl;

    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming_Long", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API_Long");
    {
        // Don't simulate, that's way too much data.
        //        WaveformCaptureSimulatedData simData("TrilevelExecGX_GXLongSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_GX_LongCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two GX domains enabled
    {
        // Don't simulate, that's way too much data.
        //        WaveformCaptureSimulatedData simData("TrilevelExecGX_GXSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(1, TRUE);
        wfc->SetResponseEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS
    const double BasePeriodLong = 50e-6;
    const double domain0PeriodLong = BasePeriodLong / periodRatio * domain0Ratio;
    const double domain1PeriodLong = BasePeriodLong / periodRatio * domain1Ratio;
    const double domain2PeriodLong = BasePeriodLong / periodRatio * domain2Ratio;
    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_GX_API_Long", "D_8M", Domain1Pgid, domain1PeriodLong, domain1PeriodLong * .2);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCResponse);
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_GX_API_Long", "D_10M", Domain2Pgid, domain2PeriodLong, domain2PeriodLong * .2);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
//
// Trilevel Exec with two GX board enabled and start on Label
TEST(TrilevelExecGX_LabelStart)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    cout << endl << testName << endl;
    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGXLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecGX_LabelStartCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with start on label
    {
        WaveformCaptureSimulatedData simData("TrilevelExecGXLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain0GXPgid = UTL_GetPgidFromPinM(PinM("D0_GA00"));
    int captureStartCycle = 5;
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_GX_API", "D_5M", Domain0GXPgid, domain0Period, domain0Period * .2, captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain0GXPgid, EVW_WFCResponse); 
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents (wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

//    wfd->DebugDump_dbg();
    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// Scope Exec with two GX segments enabled
TEST(ScopeExecGX_GX)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()))
        return;

    cout << endl << testName << endl;
    UnitTestSetupObjects setupObjects("GX_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect (PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_GX_API");
    {
        WaveformCaptureSimulatedData simData("ScopeExecGX_GXSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("ScopeExecGX_GXCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two GX domains enabled
    {
        WaveformCaptureSimulatedData simData("ScopeExecGX_GXSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetScopeEnable(0, TRUE);
        wfc->SetScopeEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_GX_API", "D_8M", Domain1Pgid, domain1Period, domain1Period*.2);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCAnalogWaveform);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCAnalogWaveform);
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_GX_API", "D_10M", Domain2Pgid, domain2Period, domain2Period * .2);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


TEST(SPR161364)
{
    if (isEUT())
        return;
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;
    BoolS verbose = false;

    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("PatternSetupFor161364", "MaskTiming", "MaskLevels", "BasicLevels");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Connect(PinML("D0_GXPinsA"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatternFor161364");
        RunTime.Breakpoint("AfterBurst", "SPR161364 after execute pattern");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("CaptureFor161364", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);

        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        //
        {
            wfc->SetResponseEnable(0, true);
            wfc->Execute();    // execute the capture

            // NOW CHECK THE RESULTS

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {
                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    if (verbose)
                    {
                        cout << "  Validating capture on " << pinSrec.GetPinName() << " ( "
                             << "SITE_" << pinSrec.GetSite() << ", "
                             << pinSrec.GetResourceName() << " ) ..."
                             << endl;
                    }

                    if (!isSim())
                    {
                        const double accuracy = max(2e-9, wfc->GetCacheGlobal().GetResolution() * 2);
                        EVW_WFStreamHdl actualHandle = wfd->GetStream(pgid, EVW_WFCResponse);
                        EVW_WFStreamHdl expectHandle = wfd->GetStream(pgid, EVW_WFCDrive);
                        CHECK_ABORT_FAIL(actualHandle != WF_NULL_STREAM_HDL);
                        CHECK_ABORT_FAIL(expectHandle != WF_NULL_STREAM_HDL);
                        CHECK(wfd->CompareStreams (expectHandle, actualHandle, 0, accuracy));
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////
        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}
