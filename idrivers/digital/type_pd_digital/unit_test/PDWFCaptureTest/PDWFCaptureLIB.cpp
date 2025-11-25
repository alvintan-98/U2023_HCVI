//#include "Unison.h"
// Test all PD Waveform compile APIs to also test PD1 Waveform compile support.

#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "dev/UTL_ModelSupport.h"
#include "digital/type_pd_digital/PD_WFCaptureSupport.h"

int tr_sw_test_program = 1; /* indicates to sur_main that this is a test program. */

#include "WFCapture.hxx"
#include "support_lib/pd_digital/burst/PD_PatHwAccess.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_PD3x.h"
#include "map"
#include "dev/UnisonDriver.h"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_PD3x::SEG1::PD3;

//using namespace LTXC::PHX_PD1::SEG1::PAT;
using namespace std;

//----------------------------------------------------------------------------
bool IsSim() {
    return UTL_DRIVER_MANAGER::isSimulator();
}

bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}



utl_HWAttr &GetPDDigitalFilter();

#define PRINT_BREAKPOINTS 0

static bool DBDone(false);
const double PDSamplerResolution = 10e-9;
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

  // setenv PD3x_HUT_MULTI_SLOT_TEST 1
  bool isMultiSlotTest() {
    static bool multiSlotTest = !!::getenv("PD3x_HUT_MULTI_SLOT_TEST");
    return multiSlotTest;
  }

  // debug
  bool isDebug() {
      return false;

    static bool debug = !!::getenv("PD1_DEBUG");
    return debug;
  }
  // void DumpDebug0(std::string const &str) {
  //   if (isDebug()) {
  //     static char const padding[] = "********************";
  //     std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
  //   }
  // }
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
              //              regFuncName[CMPH_TH_REF] = "CMPH_TH_REF";
              //              regFuncName[CMPL_TH_REF] = "CMPL_TH_REF";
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
        //        GetStore().push_back(new RegValByRsrc(resId, CMPH_TH_REF, 0xffff, reg.read(CMPH_TH_REF)));
        //        GetStore().push_back(new RegValByRsrc(resId, CMPL_TH_REF, 0xffff, reg.read(CMPL_TH_REF)));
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
    int expectedIndex = 0;
    for (; expectedIndex < numExpectedEvents; expectedIndex++)
        if (expectedEvents[expectedIndex].GetTime() > 1e-9) 
            break;

    // Find the expected event that matches this time, it should be at index 1 or 2.
    int eventIndex = 0;
    for (;  (eventIndex < numEvents) && (eventIndex < numEvents); eventIndex++)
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

void EnableLookbackFails()
{
    LTXC::Core::Register &reg = LTXC::Core::HWContext::getCurrentThreadHWContext().getRegister();
    PinML AllPins("AllPins");                               
    
    utl_IPinML iPins = UTL_GetInternalPinML(AllPins);
    // Disable NULL_PINS and pins not of this hwType
    iPins.SetFilter(GetPDDigitalFilter());
    const LTXC::Core::Resource &patRsrcs(iPins.GetFilteredTesterBusResource());
    
    int numPins = iPins.GetNumPins();
    for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	for (int pindex = 0; pindex < numPins; pindex++) {
	    const utl_PinSRec pinRec = iPins.GetFilteredPinRec(*si, pindex);
            int tchannel = pinRec.GetBoardChannel();
            const LTXC::Core::ResourceItem &rsrc(pinRec.GetTesterBusResourceItem());
            reg.setResource(rsrc);
            
            reg.write(LTXC::PHX_PD3x::SEG1::PD3::PSR_MODE_STB, 0x2);  // normal mode
            
            if ((tchannel % 2) == 0) {
                // make even channels drive - disable the loopback mode, mask stobe
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB, 0x47);  // even channel drive - disable lookback mode, mask strobe
            }
            else {
                // odd channels compare - enable loopback
                reg.write(LTXC::PHX_PD3x::SEG1::PD3::TG_MODE_STB,0x64);  // odd channel compare - enable lookback mode
            }
        }
    }
}

// This must be the first test
TEST(AdapterBoardSetup)
{
    cout << endl << endl << "Start of TEST(AdapterBoardSetup)" << endl;

    StringS AdapterObjectName = "";
    int numOfPd3xBoards(0);
    BoardInfoStruct slotInfo;
    BoolS isSoltValid(false);
    IntS imaMod(SYS.GetIMAModuleNumber());
    int slot((imaMod == 0) ? 1 : 33);
    int numOfBoards(20 + slot);
    for ( ; slot < numOfBoards; ++slot){
        slotInfo = SYS.TesterBoardInfo(TESTHEAD_CRATE, slot, isSoltValid);
        if ((isSoltValid) && ((strcmp(slotInfo.PartName, "PHX_PD3x") == 0)))
            ++numOfPd3xBoards;
    }
    if (numOfPd3xBoards == 0) {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "No PD3x board in the tester" << endl;
        DBDone = false;
        CHECK(DBDone == true);
        cout << "End of TEST(AdapterBoardSetup)" << endl;
        return;
    }

    if (!isMultiSlotTest()) { // single PD3x slot used for the SQA testing
        AdapterObjectName = "PD_4Sites_Adapterboard";
    } else { // multiple PD3x slots used for integration testing
        switch (numOfPd3xBoards) {
        case 1:
            AdapterObjectName = "PD_4Sites_Adapterboard";
            break;
        case 2:
            AdapterObjectName = "PD_8Sites_Adapterboard";
            break;
        case 3:
            AdapterObjectName = "PD_12Sites_Adapterboard";
            break;
        case 4:
        default:
            AdapterObjectName = "PD_16Sites_Adapterboard";
            break;
        }
    }

    Adapterboard AdapterObject = Adapterboard::Find(AdapterObjectName);
    if (AdapterObject.Valid()) {
       BaseSymbol *symb = TR_FindSymbol((const char *)AdapterObjectName);
       if (symb != NULL) {
           EV_CURTP -> SetActiveLoadboard(symb);
           std::cout << "Setting Adapterboard to " << AdapterObjectName << std::endl;
           DBDone = true;
       }
    }
    else {
        cout << endl << "!!! WARNING !!!" << endl;
        cout << "The Adapter Board Object name \"" << AdapterObjectName << "\" is not valid or does not exist!!!" << endl;
        DBDone = false;
    }

    CHECK(DBDone == true);
    cout << "End of TEST(AdapterBoardSetup)" << endl;    
}

// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate TestEut.err gold file
//   cp unison_config.phx unison_config
//   setenv LTX_UT_ERROR_HANDLER Learn
//   PDWFCapTestEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
//   rm unison_config
TEST(PD1WFCaptureNegativeTest)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);


    // run on simulator EUT only
    if (!IsSim() || SYS.GetProgramFileName().Length() != 0)
        return;

    EVW_WFCapture *wfc(0);
    EVW_WFDataLog *wfd(0);

    // execute pattern with more cycle than max capture cycle
    DIGITAL.ExecutePattern("MTD_PD_API");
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
TEST(SaveRestorePD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    // Run Pattern
    DIGITAL.SetTimeout(2.0);
    DIGITAL.ExecutePattern("MTD_PD_API");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("PDWFCapture", EV_WFCAPTURE)));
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
// Check the progress calc property.
// If the pattern is short enough, the number of iterations is the resolution of PD sampler (10nS) divided by
// the resolution.
// If the pattern is longer, the number of iterations gets multiplied by the length of the pattern divided by the
// total capacity of the capture memory.
TEST(ProgressCalcPD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);
    //
    //// Run Pattern
    DIGITAL.ExecutePattern("MTD_PD_API");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("PDWFProgressCalcCapture", EV_WFCAPTURE)));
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
    double res = wfc->GetCacheGlobal().GetResolution();
    if (res < 1.25e-9)
        res = 1.25e-9;
    iterations = ceil(PDSamplerResolution /  res);
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("1nS");
    wfc->Execute(); // execute the capture
    iterations = ceil(PDSamplerResolution / res);
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResolution("100pS");
    wfc->Execute(); // execute the capture
    iterations = ceil(PDSamplerResolution / res);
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
        PD_WFCManager::getInstance()->setSimDataCallbackFunction(WaveformCaptureSimulatedData::StaticCallback);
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
                    
                    std::map<int, std::map<int, std::vector<std::vector<unsigned int> > > >::iterator it1 = simData.find(segmentId);
                    if (it1 != simData.end()) {
                        int seg = it1->first;
                        std::map<int, std::vector<std::vector<unsigned int> > >  vdata = it1->second;
                        temp[cnt] = vdata;
                    }
                    cnt++;
                }
                simDataFile << hex << temp;
            }
        }
        PD_PatCaptHwAccess().setSimCaptData(NULL);          // clear simulated capture data
        PD_WFCManager::getInstance()->setSimDataCallbackFunction(NULL);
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
                PD_PatCaptHwAccess patWFCapHWA;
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
            PD_PatCaptHwAccess patWFCapHWA;
            Core::HWContext& hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
            Core::Register& reg(hwc.getRegister());

            vector<unsigned int> raw_data;
            unsigned int startAddr = 0;
            unsigned int numSampies = patWFCapHWA.getCaptureDataPtr(hwc)-1;
            unsigned int dataSize = numSampies * 5;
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
    double driveOffset = 5e-9;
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
// Trilevel Exec with two PD segments enabled
TEST(TrilevelExecPD_PD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());

    EnableLookbackFails();
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_PD_API");
    //    {
    //        WaveformCaptureSimulatedData simData("TrilevelExecPD_PDSimDataFile.txt", IsSim(), writeSimulatedData);
    //        BREAKPOINT(testName.c_str());
    //    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecPD_PDCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two PD domains enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecPD_PDSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE);
        wfc->SetResponseEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GB00"));
    EV_Pgid D1DrivePinPgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));

    int captureStartCycle = 8; // start on count in the capture definition is 6, converted to 0 reference and domain 1 is 8
    // get the expect waveform from the drive pin data
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_PD_API", "D_8M", D1DrivePinPgid, domain1Period, (domain1Period * .2), captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GB00"));
    EV_Pgid D2DrivePinPgid =UTL_GetPgidFromPinM(PinM("D2_GA00"));
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCResponse);
    captureStartCycle = 10; // start on count in the capture definition is 6, converted to 0 reference and domain 2 is 10
    // get the expect waveform from the drive pin data
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_PD_API", "D_10M", D2DrivePinPgid, domain2Period, (domain2Period * .2), captureStartCycle);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}




//
// Trilevel Exec with one PD segment enabled and start on count
TEST(TrilevelExecPDMTD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    EnableLookbackFails();
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_PD_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecPDSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecPD_PDCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with one PD domain enabled
    {
        WaveformCaptureSimulatedData simData("TrilevelExecPDSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetResponseEnable(0, TRUE);
        wfc->SetResponseEnable(1, FALSE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GB00"));
    EV_Pgid D1DrivePinPgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));


    int captureStartCycle = 8; // start on count in the capture definition is 6, converted to 0 reference and domain 1 is 8
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_PD_API", "D_8M", D1DrivePinPgid, domain1Period, domain1Period * .2, captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// This is a capture that's long enough to overrun the capture memory on the PD.
TEST(TrilevelExecPD_PD_Long)
{
    string testName = className(__PRETTY_FUNCTION__);

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    if (isSim())
        return;

    cout << endl << testName << "... this takes several minutes ..." << endl;

    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming_Long", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    EnableLookbackFails();
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_PD_API_Long");
    {
        // Don't simulate, that's way too much data.
        //        WaveformCaptureSimulatedData simData("TrilevelExecPD_PDLongSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecPD_PD_LongCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two PD domains enabled
    {
        // Don't simulate, that's way too much data.
        //        WaveformCaptureSimulatedData simData("TrilevelExecPD_PDSimDataFile.txt", IsSim(), writeSimulatedData);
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
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GB00"));
    EV_Pgid D1DrivePinPgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_PD_API_Long", "D_8M", D1DrivePinPgid, domain1PeriodLong, domain1PeriodLong * .2);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));
    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCResponse);
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_PD_API_Long", "D_10M", Domain2Pgid, domain2PeriodLong, domain2PeriodLong * .2);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}

//
//
// Trilevel Exec with two PD board enabled and start on Label
TEST(TrilevelExecPD_LabelStart)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    cout << endl << testName << endl;
    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    EnableLookbackFails();
    DIGITAL.Connect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_PD_API");
    {
        WaveformCaptureSimulatedData simData("TrilevelExecPDLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecPD_LabelStartCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with start on label
    {
        WaveformCaptureSimulatedData simData("TrilevelExecPDLabelStartSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain0PDPgid = UTL_GetPgidFromPinM(PinM("D0_GB00"));
    EV_Pgid D0DrivePinPgid = UTL_GetPgidFromPinM(PinM("D0_GA00"));

    int captureStartCycle = 5;
    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_PD_API", "D_5M", D0DrivePinPgid, domain0Period, (((domain0Period * .2)*8)/5), captureStartCycle);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain0PDPgid, EVW_WFCResponse); 
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents (wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

//    wfd->DebugDump_dbg();
    // clean up the allocated datalog object
    wfc->SetResultDatalog(NULL);
    delete wfd;
}


//
// Scope Exec with two PD segments enabled
TEST(ScopeExecPD_PD)
{
    string testName = className(__PRETTY_FUNCTION__);

    cout << endl << testName << endl;

    if (!BoolS(testName.c_str()) || !DBDone)
        return;

    cout << endl << testName << endl;
    UnitTestSetupObjects setupObjects("PD_API_PatSetup", "MaskTiming", "MaskLevels", "BasicLevels");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    EnableLookbackFails();
    DIGITAL.Connect (PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    DIGITAL.ExecutePattern("MTD_PD_API");
    {
        WaveformCaptureSimulatedData simData("ScopeExecPD_PDSimDataFile.txt", IsSim(), writeSimulatedData);
        BREAKPOINT(testName.c_str());
    }

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("ScopeExecPD_PDCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);

    // result datalog is normally created by the tool
    EVW_WFDataLog *wfd = new(BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd);

    //
    // Capture with two PD domains enabled
    {
        WaveformCaptureSimulatedData simData("ScopeExecPD_PDSimDataFile.txt", IsSim(), writeSimulatedData);
        wfc->SetScopeEnable(0, TRUE);
        wfc->SetScopeEnable(1, TRUE);
        wfc->Execute(); // execute the capture
    }

    // NOW CHECK THE RESULTS

    //
    // Check the events on the domain 1 stream
    EV_Pgid Domain1Pgid = UTL_GetPgidFromPinM(PinM("D1_GB00"));
    EV_Pgid D1DrivePinPgid = UTL_GetPgidFromPinM(PinM("D1_GA00"));

    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("MTD_PD_API", "D_8M", D1DrivePinPgid, domain1Period, domain1Period*.2);
    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(Domain1Pgid, EVW_WFCAnalogWaveform);
    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle1);
    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());

    //
    // Check the events on the domain 2 stream
    EV_Pgid Domain2Pgid = UTL_GetPgidFromPinM(PinM("D2_GB00"));
    EV_Pgid D2DrivePinPgid = UTL_GetPgidFromPinM(PinM("D2_GA00"));

    EVW_WFStreamHdl responseHandle2 = wfd->GetStream(Domain2Pgid, EVW_WFCAnalogWaveform);
    vector<EVW_WFCEventData> expectedD2Events = convertPatternDataToEvents("MTD_PD_API", "D_10M", D2DrivePinPgid, domain2Period, domain2Period * .2);
    CHECK_ABORT_FAIL(responseHandle2 != WF_NULL_STREAM_HDL);
    wfd->ProcessStream(responseHandle2);
    checkEvents(wfd, expectedD2Events, wfc->GetCacheGlobal().GetResolution());

    // clean up the allocated datalog object
     wfc->SetResultDatalog(NULL);
    delete wfd;
}

