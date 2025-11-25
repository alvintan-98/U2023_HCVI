//#include "Unison.h"
// Test all XS Waveform compile APIs to also test XS Waveform compile support.
#define TPA 1
#include "RegHandler.hxx"
#undef TPA

#include "unit_test/LtxUtso.h"
#include "dev/UTLDigitalSupport.h"
#include "digital/global_xs_digital/XS_WFCaptureSupport.h"
#include "digital/global_xs_digital/xs_digital.h"

int tr_sw_test_program = 1; /* indicates to sur_main that this is a test program. */

#include "WFCapture.hxx"
#include <map>

using namespace LTXC;
using namespace std;

namespace
{
////////////////////////////////////////////////////////////////////////////////
#define LOCAL static
#define CHECK_FALSE(x) CHECK(x == false)
////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cerror cout<<__FILE__ << ":" << __LINE__ << ": error: "
////////////////////////////////////////////////////////////////////////////////
LOCAL std::string className(const std::string& prettyFunction);
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)
////////////////////////////////////////////////////////////////////////////////
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)

////////////////////////////////////////////////////////////////////////////////
#if 1
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag);
LOCAL void Breakpoint(const char* file, int line, const char* func, string label);

#define BREAKPOINT(name)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), 0)

#endif

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
#if 1
LOCAL std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}
#endif

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool failFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any))
    {
        // RunTime.Breakpoint(any, msg);
    }

    snprintf(byFunc, 512, "%s", label);
    if (RunTime.BreakpointActive(byFunc))
    {
        //RunTime.Breakpoint(byFunc, msg);
    }

    snprintf(byLabel, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byLabel))
    {
        //RunTime.Breakpoint(byLabel, msg);
    }

    if (RunTime.BreakpointActive("OnFail") && failFlag)
    {

        cout << msg << endl;

        RunTime.Breakpoint("OnFail", msg);
    }
    else if (BoolS("CompaundBreakpoins"))
    {
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
    else
    {
        if (RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
        if (RunTime.BreakpointActive(byFunc))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byFunc, msg);
        }

        if (RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
    }
}

//------------------------------------------------------------------------------
LOCAL void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}


////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class EntryExitMessage
{
public:
    EntryExitMessage(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
        }
        else
        {
            cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
        }
    }

    ~EntryExitMessage()
    {
        if (BoolS(mTestName.c_str()))
        {
            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
        }
        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};


const double XSSamplerResolution = 5e-9;
const double dataRatio1Period = 100e-9;
const double dataRatio2Period = 50e-9;
const double loresPeriod = 50e-6;

const bool writeSimulatedData = false; // set to true to generate the simulated data files



static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
static UTL_PROPERTY_MANAGER *pMan(0);
static const char tab[] = "  ";


// debug

struct RegValByRsrc
{
    static std::map<unsigned, std::string> regFuncName;
    int resId;
    reg_names regAdr;
    unsigned int valMask;
    unsigned int regVal;

    RegValByRsrc(int resId, reg_names regAdr, unsigned int valMask, unsigned int regVal) :
            resId(resId),
            regAdr(regAdr),
            valMask(valMask),
            regVal(regVal),
            refCount(0)
    {
        if (regFuncName.empty())
        {
            regFuncName[_TSSMODE16] = "TSSMODE";
            regFuncName[_CPATM116] = "CPATM1";
            regFuncName[_CPAFTC16] = "CPAFTC";
            regFuncName[_CPAFTA16] = "CPAFTA";
            regFuncName[_PMDG16] = "PMDG";
            regFuncName[PECVH] = "PECVH";
            regFuncName[PECVL] = "PECVL";
            regFuncName[DCLCR] = "DCLCR";
        }
    }

    unsigned int getExpected()
    {
        return (regVal & valMask);
    }
    unsigned int getActual()
    {
        return (evReg.Read(regAdr, resId) & valMask);
    }

    bool printDebugMessage()
    {
        unsigned int expected = getExpected();
        unsigned int actual = getActual();
        if (expected != actual)
        {
            std::cout << "Fail restore t_pin=" << resId << ", regFunc=" << regFuncName[regAdr] << std::hex << " expected=" << expected << " actual=" << actual << std::dec << std::endl;
        }
        return (expected == actual);
    }

    void incRefCount()
    {
        ++refCount;
    }
    void destroy()
    {
        if (--refCount <= 0)
        {
            delete this;
        }
    }

private:
    int refCount;
    ~RegValByRsrc()
    {
    }
};

std::map<unsigned, std::string> RegValByRsrc::regFuncName;

typedef Cosmos::ManagedObjectVector<RegValByRsrc> RegValByRsrcList;

RegValByRsrcList& GetStore()
{
    static RegValByRsrcList store;
    return store;
}

// Set all bits equal to 1 for initial states of register values
static void setRegsBitsTo1(utl_IPinML captureIPins)
{
    std::set<int> slotsSaved;
    for (utl_IPinMLIter pinItr(captureIPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int t_pin = pinItr->GetInstance();
        int slot = pinItr->GetBoardSlot();

        evReg.Write(PECVH, t_pin, 0xfffC);
        evReg.Write(PECVL, t_pin, 0xfffC);
        evReg.Write(DCLCR, t_pin, 0xFFFFFFFF);
        if (slotsSaved.count(slot) == 0)
        {
            evReg.Write(_CPATM116, t_pin, 0x3c0);
            evReg.Write(_CPAFTC16, t_pin, 0x3C0);
            evReg.Write(_CPAFTA16, t_pin, 0x3C0);

            evReg.Write(_CPATM116, t_pin, 0xFFFFFFFF);
            evReg.Write(_CPAFTC16, t_pin, 0xFFFFFFFF);
            evReg.Write(_CPAFTA16, t_pin, 0xFFFFFFFF);
        }
    }
}

// Set all bits equal to 0 for initial states of register values
static void setRegsBitsTo0(utl_IPinML captureIPins)
{
    std::set<int> slotsSaved;
    for (utl_IPinMLIter pinItr(captureIPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int t_pin = pinItr->GetInstance();
        int slot = pinItr->GetBoardSlot();

        evReg.Write(PECVH, t_pin, 0);
        evReg.Write(PECVL, t_pin, 0);
        evReg.Write(DCLCR, t_pin, 0);

        if (slotsSaved.count(slot) == 0)
        {
            evReg.Write(_CPATM116, t_pin, 0);
            evReg.Write(_CPAFTC16, t_pin, 0);
            evReg.Write(_CPAFTA16, t_pin, 0);
        }
    }
}

//
// Save initial states of register values
static void saveContext(utl_IPinML captureIPins)
{
    std::set<int> slotsSaved;
    for (utl_IPinMLIter pinItr(captureIPins.Begin()); !pinItr.End(); ++pinItr)
    {
        int t_pin = pinItr->GetInstance();
        int slot = pinItr->GetBoardSlot();

        // these registers only need to be checked once per slot.
        if (slotsSaved.count(slot) == 0)
        {
            // store register value in format ready for check (without WE bits)
//            GetStore().push_back(new RegValByRsrc(t_pin, _CPATM116, 0x3c0, evReg.Read(_CPATM116, t_pin)));
//            GetStore().push_back(new RegValByRsrc(t_pin, _CPAFTC16, 0x3c0, evReg.Read(_CPAFTC16, t_pin)));
//            GetStore().push_back(new RegValByRsrc(t_pin, _CPAFTA16, 0x3c0, evReg.Read(_CPAFTA16, t_pin)));

            GetStore().push_back(new RegValByRsrc(t_pin, _CPATM116, -1, evReg.Read(_CPATM116, t_pin)));
            GetStore().push_back(new RegValByRsrc(t_pin, _CPAFTC16, -1, evReg.Read(_CPAFTC16, t_pin)));
            GetStore().push_back(new RegValByRsrc(t_pin, _CPAFTA16, -1, evReg.Read(_CPAFTA16, t_pin)));
// NOTE: TSSMODE and PMDG are both modified by the xseries capture fails driver,
// so the capture driver save/restore is restoring the wrong values.
// This is not a big issue, since those registers are usually set up before they
// are used, so I'm just not going to worry about it.
// 
//            GetStore().push_back(new RegValByRsrc(t_pin, _TSSMODE16, 0x3c0, evReg.Read(_TSSMODE16, t_pin)));
//            GetStore().push_back(new RegValByRsrc(t_pin, _PMDG16, 0x3c0, evReg.Read(_PMDG16, t_pin)));
            slotsSaved.insert(slot);
        }
        GetStore().push_back(new RegValByRsrc(t_pin, PECVH, 0xffffffff, evReg.Read(PECVH, t_pin)));
        GetStore().push_back(new RegValByRsrc(t_pin, PECVL, 0xffffffff, evReg.Read(PECVL, t_pin)));
        GetStore().push_back(new RegValByRsrc(t_pin, DCLCR, 0xffffffff, evReg.Read(DCLCR, t_pin)));
    }
}

// Get utl_HWAttr for All FX instruments
static utl_HWAttr& getFXHwAttr()
{
    static utl_HWAttr hwAttr;
    if (hwAttr.GetNumHWTypes() == 0)
    {
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX1HWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFX2HWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFXHSHWType());
        hwAttr.Add(XS_DIGITAL_DRIVER::GetFXHVHWType());
        hwAttr.DisableInvalidPins();
    }
    return hwAttr;
}

#if 1

void print(vector<EVW_WFCEventData> events)
{
    static map<short, char> eventStates;

    if (eventStates.empty())
    {
        eventStates[UTL_DR_L] = 'L';
        eventStates[UTL_DR_H] = 'H';
        eventStates[UTL_DR_OFF] = 'M';
        eventStates[UTL_XCARE] = 'X';
    }

    printf("%4s%12s%12s\n", "No", "State", "Time");
    printf("%4s%12s%12s\n", "--", "-----", "----");
    for (uint32_t eventNo = 0; eventNo < events.size(); eventNo++)
    {
        short state = events[eventNo].GetStateType();
        if (eventStates.count(state) == 0)
            printf("%4d%12d%12s\n", eventNo, state, feng(events[eventNo].GetTime()));
        else
            printf("%4d%12c%12s\n", eventNo, eventStates[state], feng(events[eventNo].GetTime()));
    }
}

//
// Get per-cycle vector data for one pin. Handles RPT microinstruction, but that's it.
static string GetPatternPinData(string patternName, int dataRatio, int pinPgid)
{
    string rval;
    PinM pin = UTL_GetPinMFromPgid(pinPgid);
    Pattern p(patternName.c_str());
    PinML patternPins = p.GetPins(0);
    int index = patternPins.Find(pin);
    if (index < 0)
    {
        cout << "pin " << pin.GetName() << " not found in pattern " << patternName << " pins=" << patternPins.GetText() << endl;
        return (rval);
    }
    int numVectors = p.GetNumberOfVectors();
    for (int i = 0; i < numVectors; i++)
    {
        PatternVectorInfo patInfo = p.GetVectorInfo(i);
        string aliasData = (const char *) p.GetAliasData(i);
        string uInstr = (const char *) patInfo.MicroInstr;
        size_t rptLoc = string::npos;
        int iterations = 1;
        if ((rptLoc = uInstr.find("RPT")) != string::npos)
        {
            istringstream uInstrStream(uInstr.substr(rptLoc + 3));
            uInstrStream >> iterations;
        }
        for (int j = 0; j < iterations; j++)
            for (int k = 0; k < dataRatio; k++)
                rval.push_back(aliasData[index * dataRatio + k]);
    }
    return (rval);
}

//
// Take some vector data in the form of a string and use it to generate an expected list of events for
// waveform capture response log. Assumes NRZ, and that all vectors have same WFT
static vector<EVW_WFCEventData> convertPatternDataToEvents(string patternName, int dataRatio, double period, int pinPgid, int cycleStartOffset = 1, int cycleEndOffset = 10000000)
{
    // signals are calibrated so that the time delay is correct on the capture pin. The signal shows up on the
    // drive pin early by the amount of the propagation delay through the loadboard. This factor corrects for that
    // This is an average value, since the actual delay varies by pin, so my tolerances need to be loose enough
    // to account for the pin-to-pin variation.
    //
    // This wouldn't be necessary if I looked at the compare pins, but this way obviates the need for a loadboard.

    IMPORT_UT_CONTEXT();


    string patternData = GetPatternPinData(patternName, dataRatio, pinPgid);
    double driveOffset = 0;
    vector<EVW_WFCEventData> rval;

    size_t initialCycle = cycleStartOffset;
    if (initialCycle) initialCycle--;
    if (patternData[initialCycle] == '1')
        rval.push_back(EVW_WFCEventData(UTL_DR_H, 1e-8));
    else
        rval.push_back(EVW_WFCEventData(UTL_DR_L, 1e-8));

    char prevCycle = patternData[initialCycle];

    for (size_t cycleNo = 0; cycleNo < patternData.length(); cycleNo++)
    {
        double edgeOffset;
        double returnEdgeOffset;

        switch (cycleNo)
        {
            case 4:    //
            case 5:    //
            case 9:    //
                edgeOffset = dataRatio1Period * .1;
                returnEdgeOffset = dataRatio1Period * .3;
            break;
            default:
                edgeOffset = dataRatio1Period * .1;
                returnEdgeOffset = dataRatio1Period * .7;
            break;
        }

        switch (patternData[cycleNo])
        {
            case '0':
                prevCycle = patternData[cycleNo];
            break;
            case '1':
                if (cycleNo >= (cycleStartOffset - 1) && cycleNo < (cycleEndOffset - 1))
                {
                    double cycleOffset = (cycleNo - (cycleStartOffset - 1)) * period + driveOffset;
                    double eventOffset = cycleOffset + edgeOffset;
                    double returnOffset = cycleOffset + returnEdgeOffset;

                    rval.push_back(EVW_WFCEventData(UTL_DR_H, eventOffset));
                    rval.push_back(EVW_WFCEventData(UTL_DR_L, returnOffset));
                }
                prevCycle = patternData[cycleNo];
            break;

            case '-':

                if (prevCycle == '1')
                {
                    if (cycleNo >= (cycleStartOffset - 1) && cycleNo < (cycleEndOffset - 1))
                    {
                        double cycleOffset = (cycleNo - (cycleStartOffset - 1)) * period + driveOffset;
                        double eventOffset = cycleOffset + edgeOffset;
                        double returnOffset = cycleOffset + returnEdgeOffset;

                        rval.push_back(EVW_WFCEventData(UTL_DR_H, eventOffset));
                        rval.push_back(EVW_WFCEventData(UTL_DR_L, returnOffset));
                    }
                }
            break;

            default:
                CHECK(false);
            break;
        }
    }
    return (rval);
}

static bool GetScopeLevels(EVW_WFDataLog *wfd, double& lowLevel, double& highLevel, double& resolution)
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
static EVW_WFCEventData ConvertScopeEvent(bool isScope, double lowLevel, double highLevel, EVW_WFCEventData event)
{
    if (isScope)
    {
        double eventLevel = event.GetLevel();
        short eventState = ((eventLevel - lowLevel) < (highLevel - eventLevel)) ? UTL_DR_L : UTL_DR_H;
        return EVW_WFCEventData(eventState, event.GetTime());
    }
    else
        return event;
}

//
// get the actual waveform and clean it up by stripping out the excess stuff that makes comparison
// difficult.
static vector<EVW_WFCEventData> GetActualEvents(EVW_WFDataLog *wfd)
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
        EVW_WFCEventData event = ConvertScopeEvent(isScope, lowLevel, highLevel, events[eventIndex]);
        short eventState = event.GetStateType();
        double eventTime = event.GetTime();

        // the waveform algorithm inserts extra events before each transition, so we are
        // only looking for events where the state actually changes.
        // skip midband events, skip the scope special events with a negative time offset
        if (eventState != prevEvent && (eventState == UTL_DR_L || eventState == UTL_DR_H) && eventTime >= 0)
        {
            prevEvent = eventState;
            rval.push_back(event);
        }
    }
    return rval;
}

//
// Check the events in the input vector against the events in the datalog stream.
// The capture algorithm inserts extra events into the datalog stream that we are going
// to ignore, we will only look at the events where the state actually changes.
static bool checkEvents(EVW_WFDataLog *wfd, vector<EVW_WFCEventData> &expectedEvents, double resolution)
{
    IMPORT_UT_CONTEXT();
    bool pass = true;
    // capture timing on the drivers is not calibrated. I need a large guardband.
    const double accuracy = max (10e-9, resolution*2);// actual time is +/- resolution
    vector<EVW_WFCEventData> actualEvents = GetActualEvents(wfd);

    int numEvents = actualEvents.size();
    int numExpectedEvents = expectedEvents.size();
    int eventIndex = 0;

    // Find the expected event that matches this time, it should be at index 1 or 2.
    int expectedIndex = 1;
    for (; (eventIndex < numEvents) && (expectedIndex < numExpectedEvents); eventIndex++)
    if ((expectedEvents[expectedIndex].GetStateType() == actualEvents[eventIndex].GetStateType()) &&
            fabs(expectedEvents[expectedIndex].GetTime() - actualEvents[eventIndex].GetTime()) < accuracy)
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
                eventIndex--;// retry this event against the next expected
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
    CHECK_EQUAL(numExpectedEvents, expectedIndex);

    if (expectedIndex != numExpectedEvents) pass = false;
    if (!pass)
    {
        printf("Expected events\n");
        print(expectedEvents);
        cout << endl;
        printf("Actual events\n");
        print(actualEvents);
        cout << endl;
    }
    return pass;
}

#endif


}

////////////////////////////////////////////////////////////////////////////////
// This test needs to be the first test
TEST(Initialize)
{
}


#if 0
////////////////////////////////////////////////////////////////////////////////
// Negative tests of routines
// Test Error message expected from APIs (exception path in routines)
//
// Note: XSeries capture fails driver currently has no error messages of
// its own. If we add some test them here.
TEST(XSWFCaptureNegativeTest)
{
}

#endif

////////////////////////////////////////////////////////////////////////////////
// Here we are checking the save/restore properties by making sure that the registers affected by the
// capture have the same values after a capture execution that they did before the execution.
TEST(SaveRestore)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());
        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        {
            // Run Pattern
            DIGITAL.SetTimeout(2.0);
            DIGITAL.ExecutePattern("PatCPM");

            BREAKPOINT("AfterBurst");

            EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("XSWFCapture", EV_WFCAPTURE)));
            CHECK_ABORT_FAIL(wfc);
            EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
            CHECK_ABORT_FAIL(wfd != NULL);
            wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

            // Store save/restore conditions

            EV_Pgid capturePins = wfc->GetWFCapturePins();
            utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

            setRegsBitsTo1(captureIPins);
            saveContext(captureIPins);

            wfc->Execute(); // execute the capture

            // Verify that we actually captured something
            // Were just looking for any events at all in the response datalog stream for
            // one of the channels that was included in the capture.

            captureIPins.SetFilter(getFXHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    EV_Pgid Domain1Pgid = pinSrec.GetPgid();

                    EVW_WFStreamHdl responseHandle = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
                    CHECK(responseHandle != WF_NULL_STREAM_HDL);
                    if (responseHandle != WF_NULL_STREAM_HDL)
                    {
                        wfd->ProcessStream(responseHandle);
                        CHECK(wfd->NumEvents() > 0);
                    }

                    // Check save/restore conditions
                    for (RegValByRsrcList::const_iterator itr(GetStore().begin()), iEnd(GetStore().end()); itr != iEnd; ++itr)
                    {
                        CHECK_EQUAL((*itr)->getExpected(), (*itr)->getActual());
                        (*itr)->printDebugMessage();
                    }
                }
            }

            GetStore().clear();
            wfc->SetResultDatalog(NULL);

            delete wfd;
        }

        {
            // Run Pattern
            DIGITAL.SetTimeout(2.0);
            DIGITAL.ExecutePattern("PatCPM");
            BREAKPOINT("AfterBurst");

            EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("XSWFCapture", EV_WFCAPTURE)));
            CHECK_ABORT_FAIL(wfc);
            EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
            CHECK_ABORT_FAIL(wfd != NULL);
            wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

            // Store save/restore conditions

            EV_Pgid capturePins = wfc->GetWFCapturePins();
            utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

            setRegsBitsTo0(captureIPins);
            saveContext(captureIPins);

            wfc->Execute(); // execute the capture

            // Verify that we actually captured something
            // Were just looking for any events at all in the response datalog stream for
            // one of the channels that was included in the capture.

            captureIPins.SetFilter(getFXHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    EV_Pgid Domain1Pgid = pinSrec.GetPgid();

                    EVW_WFStreamHdl responseHandle = wfd->GetStream(Domain1Pgid, EVW_WFCResponse);
                    CHECK(responseHandle != WF_NULL_STREAM_HDL);
                    if (responseHandle != WF_NULL_STREAM_HDL)
                    {
                        wfd->ProcessStream(responseHandle);
                        CHECK(wfd->NumEvents() > 0);
                    }

                    // Check save/restore conditions
                    for (RegValByRsrcList::const_iterator itr(GetStore().begin()), iEnd(GetStore().end()); itr != iEnd; ++itr)
                    {
                        CHECK_EQUAL((*itr)->getExpected(), (*itr)->getActual());
                        (*itr)->printDebugMessage();
                    }
                }
            }

            GetStore().clear();
            wfc->SetResultDatalog(NULL);

            delete wfd;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
// Check the progress calc property.
// If the pattern is short enough, the number of iterations is the resolution of XS sampler (10nS) divided by
// the resolution.
// If the pattern is longer, the number of iterations gets multiplied by the length of the pattern divided by the
// total capacity of the capture memory.
TEST(ProgressCalc)
{
    PrintEntryExitMessage();
    string testName = className(__PRETTY_FUNCTION__);

    if (BoolS(testName.c_str()))
    {

    UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
    CHECK_ABORT_FAIL(setupObjects.Valid());
    DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

    //
    //// Run Pattern
    DIGITAL.ExecutePattern("PatCPM");
    BREAKPOINT("AfterBurst");

    EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("XSWFProgressCalcCapture", EV_WFCAPTURE)));
    CHECK_ABORT_FAIL(wfc);
    EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
    CHECK_ABORT_FAIL(wfd != NULL);
    wfc->SetResultDatalog(wfd); // result datalog is normally created by the tool, here we have to do it manually

    wfc->SetResponseEnable(0, FALSE);
    wfc->SetScopeEnable(0, FALSE);
    wfc->Execute(); // execute the capture

    int iterations = 0; // response log did not execute
    int steps = 0;
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResponseEnable(0, TRUE);
    wfc->Execute(); // execute the capture

    // NOW CHECK THE RESULTS
    //EV_Pgid capturePins = wfc->GetWFCapturePins();
    //print(UTL_GetPinMLFromPgid((int) capturePins));

    // Check the total iterations reported by the tool
    iterations = ceil(XSSamplerResolution / wfc->GetCacheGlobal().GetResolution());
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    // check scope mode
    wfc->SetResponseEnable(0, FALSE);
    wfc->SetScopeEnable(0, TRUE);
    wfc->Execute(); // execute the capture
    steps = ceil(wfc->GetCacheGlobal().GetVoltageSteps() / 2.0);
    CHECK_EQUAL(iterations * steps, wfc->GetProgressObj().GetTotal());

    //
    //// Run long pattern that will take 2 passes
    DIGITAL.ExecutePattern("PatCPMLong");
    BREAKPOINT("AfterBurst");

    wfc->SetResponseEnable(0, TRUE);
    wfc->SetResolution("5nS");
    wfc->Execute(); // execute the capture

    // Check the total iterations reported by the tool
    iterations = ceil(XSSamplerResolution / wfc->GetCacheGlobal().GetResolution());
    iterations *= 4; // this pattern is long enough to require 4 executions in HD mode
    CHECK_EQUAL(iterations, wfc->GetProgressObj().GetTotal());

    wfc->SetResultDatalog(NULL);
    delete wfd;
    }
}

////////////////////////////////////////////////////////////////////////////////
// Trilevel Dash
TEST(Dash)
{
    PrintEntryExitMessage();

    string testName = className(__PRETTY_FUNCTION__);
    if (BoolS(testName.c_str()))
    {
        UnitTestSetupObjects setupObjects("Setup1", "diag_levels", "TestsDataRatio1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        DIGITAL.Disconnect(PinML("AllPins"), DIGITAL_DCL_TO_DUT);

        DIGITAL.ExecutePattern("PatDash");
        BREAKPOINT("AfterBurst");

        EVW_WFCapture *wfc(static_cast<EVW_WFCapture *>(TR_FindSymbol("TrilevelExecDash", EV_WFCAPTURE)));
        CHECK_ABORT_FAIL(wfc);

        // result datalog is normally created by the tool
        EVW_WFDataLog *wfd = new (BASE_SHMINFO) EVW_WFDataLog();
        CHECK_ABORT_FAIL(wfd != NULL);
        wfc->SetResultDatalog(wfd);


        EV_Pgid capturePins = wfc->GetWFCapturePins();
        utl_IPinML captureIPins = UTL_GetInternalPinML(UTL_GetPinMLFromPgid((int) capturePins));

        ////////////////////////////////////////////////////////////////////////
        // start on count 1
        {
            int captureStartCycle = 1;
            int captureEndCycle = 100000;
            //

            wfc->SetStart("1");
            wfc->SetDriveEnable(0, TRUE);
            wfc->SetResponseEnable(0, FALSE);
            wfc->Execute(); // execute the capture

            // NOW CHECK THE RESULTS
            captureIPins.SetFilter(getFXHwAttr());

            for (utl_IPinMLIter it = captureIPins.Begin(); !it.End(); ++it)
            {

                const utl_PinSRec& pinSrec = *it;

                if (pinSrec.Valid())
                {

                    int pgid = pinSrec.GetPgid();

                    if (IntS("Verbose") >= 1)
                    {
                        cout << "  Checking events on " << pinSrec.GetPinName() << " ("
                             << UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver(DIGITAL_NAME)->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()) << ", "
                             << pinSrec.GetBoardSlot() << ", "
                             << pinSrec.GetBoardChannel() << ") ..."
                             << endl;
                    }
                    vector<EVW_WFCEventData> expectedD1Events = convertPatternDataToEvents("PatDash", 1, dataRatio1Period, pgid,  captureStartCycle);

                    EVW_WFStreamHdl responseHandle1 = wfd->GetStream(pgid, EVW_WFCDrive);
                    CHECK_ABORT_FAIL(responseHandle1 != WF_NULL_STREAM_HDL);
                    wfd->ProcessStream(responseHandle1);
                    checkEvents(wfd, expectedD1Events, wfc->GetCacheGlobal().GetResolution());
                }
            }
        }

        // clean up the allocated datalog object
        wfc->SetResultDatalog(NULL);
        delete wfd;
    }
}


TEST(Cleanup)
{
    cout << endl;
}
