#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

#include <dev/UTLDigitalSupport.h>
#include "support_lib/include/system/CbitCtrl.h"
#include <unit_test/LtxUtso.h>

#include "UnisonDriver.h"

using namespace std;

#if 0
#undef __LINE__
int __LINE__ = 0;
#endif
////////////////////////////////////////////////////////////////////////////////
//
double patClk = 1.0e-7;

////////////////////////////////////////////////////////////////////////////////
//
static bool onTester()
{
    static bool val = !UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
    return val;
}

////////////////////////////////////////////////////////////////////////////////
static bool isEUT()
{
    static bool val = UTL::SYS.GetProgramFileName().Length() == 0;
    return val;
}

////////////////////////////////////////////////////////////////////////////////
static bool isSim()
{
    static bool val = UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator();
    return val;
}

////////////////////////////////////////////////////////////////////////////////
static bool isGcov()
{
    static const char *do_gcov = getenv("DO_GCOV");
    return do_gcov != 0;
}

////////////////////////////////////////////////////////////////////////////////
//
static uint32_t VerboseLevel()
{
    uint32_t verboseLevel = (uint32_t) IntS("Verbose");
    if (isGcov() && isSim())
        verboseLevel = 99;
//    if (IntS("TestSetId") != 0)
//        verboseLevel = max((uint32_t) 5, (uint32_t) IntS("Verbose"));
    return verboseLevel;
}

////////////////////////////////////////////////////////////////////////////////
//

#if 1
#define dout if (VerboseLevel() >= 2) cout
#define derr if (VerboseLevel() >= 4) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (VerboseLevel() >= 4) cout<<__FILE__ << ":" << __LINE__ << ": info: "
#else
#define dout  cout
#define derr  cout
#define dinfo cout
#endif
////////////////////////////////////////////////////////////////////////////////
static void verbose(const char* file, int line, const char* func, const char* msg)
{
    if (VerboseLevel() >= 5)
    {
        printf("%8d:%s;\n", line, msg);
    }
}

////////////////////////////////////////////////////////////////////////////////
#if 1
#define VERBOSE(text) \
    do \
    {\
        verbose(__FILE__,__LINE__,__FUNCTION__, #text);\
        text;\
    } while (0)

#else
#define VERBOSE
#undef CHECK
#define CHECK
#endif


////////////////////////////////////////////////////////////////////////////////
//
static void Breakpoint(const char* file, int line, const char* func, const char* label, bool passFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "\nBreakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    snprintf(byFunc, 512, "%s", label);
    snprintf(byLabel, 512, "TEST(%s)", func);

    RunTime.BreakpointActive(any);
    RunTime.BreakpointActive(byFunc);
    RunTime.BreakpointActive(byLabel);

    if (BoolS("BreakOnFail") && (!passFlag || BoolS("ForceFail")))
    {
        cout << msg << endl;
        EV_BreakPoint(msg);
    }
    else
    if (RunTime.BreakpointActive("OnFail") && !passFlag)
    {
        cout << msg << endl;
        RunTime.Breakpoint("OnFail", msg);
    }
    else
    if (BoolS("CompaundBreakpoins"))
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

static void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

#define BREAKPOINT(name, failFlag)  Breakpoint(__FILE__,__LINE__,__FUNCTION__,(name), failFlag)

////////////////////////////////////////////////////////////////////////////////
bool TestEnabled(uint32_t lineNo, const char* testName)
{
    bool enabled = BoolS(testName);
    if (VerboseLevel() >= 1)
    {
        printf("\n================================================================\n");

        if (enabled)
            printf("Line: %-4d - Running  %s\n", lineNo, testName);
        else
            printf("Line: %-4d - Skipping %s\n", lineNo, testName);

    }
    return enabled;
}

#define TEST_ENABLED() TestEnabled(__LINE__, __FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
static void print(PinML pinML, Sites sites = LoadedSites)
{

    printf("%6s%10s", "No", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s_%-3d", "SITE", siteNo);
    }

    printf("\n");
    printf("%6s%10s", "--", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s-%-3s", "------", "---");
    }
    printf("\n");

    uint32_t numPins = pinML.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        stringstream s;
        PinM pinM = pinML[pinNo];
        utl_IPinML iPinM = UTL_GetInternalPinML(pinM);

        if (pinM.GetPinType() != "NoPin")
        {
            s << pinM.GetName();

            printf("%6d%10s", pinNo, s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(siteNo, 0);

                printf("%10s (%3d,%3d)", UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("digital")->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()), pinSrec.GetBoardSlot(), pinSrec.GetBoardChannel());
            }
            printf("\n");
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
string resourceName(PinM pin, SITE siteNo)
{
    return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkTimeout(PinML pins, BoolM1D results, BoolM1D expect)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;

    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {

            bool e = expect[siteNo][pinNo];
            bool r = results[siteNo][pinNo];
            pass = pass && (e == r);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("ForceFail")) pass= false;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || VerboseLevel() >= 3)
    {

        const char* trueFalse[] =
        {   "false", "true"};

        const char* passFail[] =
        {   "F", "P"};

        printf("%14s%6s%15s%6s%14s%14s%10s\n", "timeout:", "pin", "", "site", "result", "expect", "pass");
        printf("%14s%6s%15s%6s%14s%14s%10s\n","", "---", "--------------", "----", "-------", "------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                bool e = expect[siteNo][pinNo];
                bool r = results[siteNo][pinNo];
                printf("%14s%6s%15s%6d%14s%14s%10s\n","",(const char*) pins[pinNo].GetName(), resourceName(pins[pinNo],siteNo).c_str() , siteNo,trueFalse[r],trueFalse[e],passFail[e==r]);
            }
        }
        printf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkAverage(PinML pins, FloatM1D measure, FloatM1D min, FloatM1D max, FloatM1D period)
{
    IMPORT_UT_CONTEXT();

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double val = measure[siteNo][pinNo];
            double lo = min[siteNo][pinNo];
            double hi = max[siteNo][pinNo];

            if (val<0 && lo > 0)
            {
                lo = lo - period[siteNo][pinNo];
                hi = hi - period[siteNo][pinNo];
            }

            pass = pass && (lo <= val) && (val <= hi);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("ForceFail")) pass= false;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || VerboseLevel() >= 3)
    {
        printf("%14s%6s%15s%6s%14s%14s%14s%10s\n","average:", "pin", "", "site", "measure", "min", "max", "pass");
        printf("%14s%6s%15s%6s%14s%14s%14s%10s\n","", "---", "--------------", "----", "-------", "---", "---", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                double val = measure[siteNo][pinNo];
                double lo = min[siteNo][pinNo];
                double hi = max[siteNo][pinNo];

                if (val<0 && lo > 0)
                {
                    lo = lo - period[siteNo][pinNo];
                    hi = hi - period[siteNo][pinNo];
                }

                const char* passFail[] =
                {   "F", "P"};

                const char* result = passFail[(lo <= val) && (val <= hi) ];

                printf("%14s%6s%15s%6d%14.6g%14.6g%14.6g%10s\n", "", (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str() , siteNo, val, lo, hi, result);

            }
        }
        printf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkSamples(PinML pins, uint32_t numSamples, FloatM2D measure, FloatM2D min, FloatM2D max, FloatM1D period)
{
    IMPORT_UT_CONTEXT();

    uint32_t numErrors = 0;
    uint32_t maxErrors = 24;

    const char* passFail[] =
    {   "F", "P"};

    ////////////////////////////////////////////////////////////////////////////
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    if (numSamples == 0) numSamples = measure.GetSize(1);

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double val = measure[siteNo][pinNo][sampleNo];
                double lo = min[siteNo][pinNo][sampleNo];
                double hi = max[siteNo][pinNo][sampleNo];

                if (val<0 && lo > 0)
                {
                    lo = lo - period[siteNo][pinNo];
                    hi = hi - period[siteNo][pinNo];
                }
                pass = pass && (lo <= val) && (val <= hi);

                if (!pass) break;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (BoolS("ForceFail")) pass= false;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || VerboseLevel() >= 3)
    {
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","samples:", "pin", "","site","sample", "measure", "min", "max", "pass");
        printf("%14s%6s%15s%6s%8s%14s%14s%14s%10s\n","", "---", "--------------", "----","------", "-------", "---", "---", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                {
                    double val = measure[siteNo][pinNo][sampleNo];
                    double lo = min[siteNo][pinNo][sampleNo];
                    double hi = max[siteNo][pinNo][sampleNo];

                    if (val<0 && lo > 0)
                    {
                        lo = lo - period[siteNo][pinNo];
                        hi = hi - period[siteNo][pinNo];
                    }

                    bool result = (lo <= val) && (val <= hi);

                    if ( (sampleNo < 32 || !result) && numErrors < maxErrors)
                    {
                        printf("%14s%6s%15s%6d%8d%14.6g%14.6g%14.6g%10s\n","", (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo],siteNo).c_str(), siteNo,sampleNo+1, val, lo, hi, passFail[result]);
                        if (!result) numErrors +=1;
                    }
                    else break;
                }
                if (numPins>1) printf("\n");
            }
            if (ActiveSites.GetNumSites()>1 && numPins>1) printf("\n");
        }
        printf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
static void dumpTmuDirectSetup(PinML pins, Sites sites = LoadedSites)
{

    if (VerboseLevel() >= 4)
    {
        uint32_t numPins = pins.GetNumPins();
        vector<pair<const char*, FloatM1D> > params;

        const char* tab = "        ";

        if (numPins)
        {
            params.push_back(make_pair("TMU.RangeMax", TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE)));
            params.push_back(make_pair("TMU.RangeMin", TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE)));
            params.push_back(make_pair("TMU.Voh", TMU.GetVoh(pins)));
            params.push_back(make_pair("TMU.VohHysteresis", TMU.GetVohHysteresis(pins)));
            params.push_back(make_pair("TMU.Vol", TMU.GetVol(pins)));
            params.push_back(make_pair("TMU.VolHysteresis", TMU.GetVolHysteresis(pins)));
            params.push_back(make_pair("TMU.Vtrig", TMU.GetVtrig(pins)));
            params.push_back(make_pair("TMU.VtrigHysteresis", TMU.GetVtrigHysteresis(pins)));
            params.push_back(make_pair("TMU.FilterFrequency", TMU.GetFilterFrequency(pins)));

            ////////////////////////////////////////////////////////////////////////
            // Row title, Pin, Site
            {
                printf("\n%s%-22s", tab, "Parameter");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%11s,SITE_%-3d", (const char*) pin.GetName(), siteNo);
                    }
                }
                printf("\n");
            }

#if 1
            ////////////////////////////////////////////////////////////////////////
            // Resource name
            {
                printf("%s%20s", tab, "");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%20s", (const char*) iPin.GetPinRec(siteNo, 0).GetResourceName());
                    }
                }
                printf("\n");
            }
#endif
            ////////////////////////////////////////////////////////////////////////
            // Lines
            {
                printf("%s%-20s", tab, "------------------");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        printf("%20s", "------------------");
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////////
            // Filter type
            {
                printf("%s%-20s", tab, "TMU.FilterType");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20s", TMU.GetFilterType(pins)[siteNo][pinNo] ? "LOWPASS" : "BYPASS");
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////////
            // Tmu other parameters
            for (vector<pair<const char*, FloatM1D> >::iterator it = params.begin(); it != params.end(); ++it)
            {
                const char* name = it->first;
                const FloatM1D& value = it->second;

                printf("%s%-20s", tab, name);
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20g", value[siteNo][pinNo]);
                    }
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
static void dumpDigitalSetup(PinML pins, Sites sites = LoadedSites)
{
    if (VerboseLevel() >= 4)
    {
        const char* tab = "        ";

        uint32_t numPins = pins.GetNumPins();
        vector<pair<const char*, FloatM1D> > params;

        if (numPins)
        {
            params.push_back(make_pair("DIGITAL.Vih", DIGITAL.GetVih(pins)));
            params.push_back(make_pair("DIGITAL.Vil", DIGITAL.GetVil(pins)));
            params.push_back(make_pair("DIGITAL.Voh", DIGITAL.GetVoh(pins)));
            params.push_back(make_pair("DIGITAL.Vol", DIGITAL.GetVol(pins)));

            ////////////////////////////////////////////////////////////////////
            // Row title, Pin, Site
            {
                printf("\n%s%-22s", tab, "Parameter");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%11s,SITE_%-3d", (const char*) pin.GetName(), siteNo);
                    }
                }
                printf("\n");
            }

#if 1
            ////////////////////////////////////////////////////////////////////
            // Resource name
            {
                printf("%s%20s", tab, "");

                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%20s", (const char*) iPin.GetPinRec(siteNo, 0).GetResourceName());
                    }
                }
                printf("\n");
            }
#endif
            ////////////////////////////////////////////////////////////////////
            // Lines
            {
                printf("%s%-20s", tab, "------------------");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        printf("%20s", "------------------");
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////
            // Digital parameters
            for (vector<pair<const char*, FloatM1D> >::iterator it = params.begin(); it != params.end(); ++it)
            {
                const char* name = it->first;
                const FloatM1D& value = it->second;

                printf("%s%-20s", tab, name);
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20g", value[siteNo][pinNo]);
                    }
                }
                printf("\n");
            }
            printf("\n");
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
//
static void dumpSetup(PinML tmuPins, PinML digPins = PinML(), Sites sites = LoadedSites)
{
    dumpDigitalSetup(digPins, sites);
    dumpTmuDirectSetup(tmuPins, sites);
}

////////////////////////////////////////////////////////////////////////////////
//
string tmuTriggerTypeToString(TMU_TRIGGER_TYPE tmuTriggerType)
{
    switch (tmuTriggerType)
    {
        case TMU_TRIGGER_IMMEDIATE:
            return "IMMEDIATE";
        case TMU_TRIGGER_ON_PIN:
            return "ON_PIN";
        case TMU_TRIGGER_ON_SYNCREF:
            return "ON_SYNCREF";
        default:
            return "";
    }
}

////////////////////////////////////////////////////////////////////////////////
//
string tmuTriggerTypeToString(TMU_EDGE_TYPE tmuEdgeType)
{
    switch (tmuEdgeType)
    {
        case TMU_RISING_EDGE:
            return "RISING";
        case TMU_FALLING_EDGE:
            return "FALLING";
        default:
            return "";
    }
}

////////////////////////////////////////////////////////////////////////////////
//
string tmuComparatorToString(TMU_COMPARATOR tmuComparator)
{
    switch (tmuComparator)
    {
        case TMU_CMP_HIGH:
            return "HIGH";
        case TMU_CMP_LOW:
            return "LOW";
        default:
            return "";
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dumpPinInfo(PinML pins)
{
    if (VerboseLevel() >= 9)
    {
        ////////////////////////////////////////////////////////////////////////
        printf("\n%-24s", "Pin Info");
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            int siteNo = *it;
            printf("%18d", (int) siteNo);
        }
        printf("\n");

        ////////////////////////////////////////////////////////////////////////
        printf("%-24s", "");
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            printf("%18s", "---------");
        }
        printf("\n");

        ////////////////////////////////////////////////////////////////////////
        for (PinMLIter it = pins.Begin(); !it.End(); ++it)
        {
            PinM pin = (*it);
            utl_IPinML iPin = UTL_GetInternalPinML(pin);

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetName()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18s", (const char *) pin.GetName());
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetResourceName()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18s", (const char *) iPin.GetPinRec(siteNo, 0).GetResourceName());
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetPgid()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18d", (int) iPin.Begin()->GetPgid());
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetInstance()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18d", (int) iPin.GetPinRec(siteNo, 0).GetInstance());
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetResource()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18u", (int) iPin.GetPinRec(siteNo, 0).GetResource());
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetSlotNumber()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18u", (int) pin.GetSlotNumber()[siteNo]);
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetSlotChannel()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18u", (int) pin.GetSlotChannel()[siteNo]);
            }
            printf("\n");

            ////////////////////////////////////////////////////////////////////
            printf("%-24s", "GetResourceInstance()");
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = *it;
                printf("%18u", (int) pin.GetResourceInstance()[siteNo]);
            }
            printf("\n\n");
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
struct TestParams
{
    TestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo, TMU_TRIGGER_TYPE triggerType, TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator, double expectResults, double period)
    {
        mTestId = testId;
        mPatternSetup = patternSetup;
        mBurst = burst;

        mSetupNo = setupNo;
        mTriggerType = triggerType;
        mBurst = burst;
        mStartEdge = startEdge;
        mStopEdge = stopEdge;
        mStartComparator = startComparator;
        mStopComparator = stopComparator;
        mExpectResults = expectResults;
        mPeriod = period;

        mSkip = true;
        testId = IntS("TestId");
        if (testId == 0 || testId == mTestId)
        {
            mSkip = false;
        }
    }

    uint32_t mTestId;
    bool mSkip;
    StringS mPatternSetup;
    StringS mBurst;

    uint32_t mSetupNo;

    TMU_TRIGGER_TYPE mTriggerType;
    TMU_EDGE_TYPE mStartEdge;
    TMU_EDGE_TYPE mStopEdge;
    TMU_COMPARATOR mStartComparator;
    TMU_COMPARATOR mStopComparator;
    double mExpectResults;
    double mPeriod;
};

////////////////////////////////////////////////////////////////////////////////
struct TestParamsSet: public vector<TestParams>
{
//    void push_back(ParamSet params)
//    {
//        vector<ParamSet>::push_back(params);
//    }
};

////////////////////////////////////////////////////////////////////////////////
TestParams MeasureDelayTestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo,
                                  TMU_TRIGGER_TYPE triggerType,
                                  TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_EDGE_TYPE stopEdge, TMU_COMPARATOR stopComparator,
                                  double expectResults,
                                  double period)
{
    return TestParams(testId, patternSetup, burst, setupNo, triggerType, startEdge, startComparator, stopEdge, stopComparator, expectResults, period);
}

////////////////////////////////////////////////////////////////////////////////
TestParams MeasurePulseWidthTestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo,
                                       TMU_TRIGGER_TYPE triggerType,
                                       TMU_EDGE_TYPE startEdge, TMU_COMPARATOR startComparator, TMU_COMPARATOR stopComparator,
                                       double expectResults,
                                       double period)
{
    return TestParams(testId, patternSetup, burst, setupNo, triggerType, startEdge, startComparator, TMU_RISING_EDGE, stopComparator, expectResults, period);
}

////////////////////////////////////////////////////////////////////////////////
//
TestParams MeasureFrequencyTestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo, TMU_TRIGGER_TYPE triggerType, TMU_EDGE_TYPE startEdge, double expectResults, double period)
{
    return TestParams(testId, patternSetup, burst, setupNo, triggerType, startEdge, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, expectResults, period);
}

////////////////////////////////////////////////////////////////////////////////
TestParams MeasureRiseTimeTestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo, TMU_TRIGGER_TYPE triggerType, double expectResults, double period)
{
    return TestParams(testId, patternSetup, burst, setupNo, triggerType, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, expectResults, period);
}

////////////////////////////////////////////////////////////////////////////////
TestParams MeasureFallTimeTestParams(uint32_t testId, StringS patternSetup, StringS burst, uint32_t setupNo, TMU_TRIGGER_TYPE triggerType, double expectResults, double period)
{
    return TestParams(testId, patternSetup, burst, setupNo, triggerType, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, expectResults, period);
}

////////////////////////////////////////////////////////////////////////////////
// DIRECT CONNECTION TESTS
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
#if 1

void FrequencyTest()  //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;

    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));
        params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 14, 14));
        params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 14, 14));
    }

    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            // QQQ mysterious
            //params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));

            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 14, 14));

            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 14, 14));
            //   params.push_back(MeasureFrequencyParamSet(__LINE__, "PatternSetup2", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 14, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 3, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 14, 14));

            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnPin", 3, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 14, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 3, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 14, 14));

            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 14, 14));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup2", "TrigOnSyncRef", 3, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 14, 14));
        }
    }

    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            // QQQ mysterious
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 12, 12));

            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, 12, 12));

            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 3, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, 12, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 3, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, 12, 12));

            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnPin", 3, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, 12, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 3, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, 12, 12));

            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 12, 12));
            params.push_back(MeasureFrequencyTestParams(__LINE__,"PatternSetup1", "TrigOnSyncRef", 3, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, 12, 12));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;
#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif
    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPinsA("fxa");
    PinML fxPinsB("fxb");
    PinML fxTrigPins("fxt");
    PinML fxPins("fx_dir");

    PinML digPins("P00+P01+P02");
    PinML digTrigPins("P02");

    PinM hvRelay("HV_RELAY");
    PinML hvPinsA("HVVIA");
    PinML hvPinsB("HVVIB");
    PinML hvPins("HVVIA + HVVIB");

    dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D voh(fxPins.GetNumPins(), 2.0);
    FloatM1D vol(fxPins.GetNumPins(), 2.0);
    FloatM1D vhyst(fxPins.GetNumPins(), 0.1);

    FloatM vohm(2.0);
    FloatM volm(1.0);
    FloatM vhystm(0.1);

    FloatM hvohm(20.0);
    FloatM hvolm(0.0);
    FloatM hviclmp(0.02);

    ////////////////////////////////////////////////////////////////////////////
    //
    int HVPATCNT = 20;

    FloatS overhead;
    double clk_wait = 1.0e-3;

    int numPins = fxPinsA.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 8;

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(fxPins);
        TMU.SetInvalidMeasureValue(fxPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(fxPinsA, 30.0e-9);
        TMU.SetTriggerEventDelay(fxPinsA, 1);

        TMU.SetTriggerTimeDelay(fxPins, 0.0);
        TMU.SetTriggerEventDelay(fxPins, 0);

        ////////////////////////////////////////////////////////////////////////
        //
        bool hvvi = false;
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;

        double period = it->mExpectResults * patClk;
        double expResult = 1 / period;
        double tolerance = expResult * 0.1 + 1e-8;

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(12) << tmuTriggerTypeToString(triggerType);
        dout << "| Edge = " <<left << setw(6) << tmuTriggerTypeToString(startEdge);
        dout << endl;

        if (it->mSkip) continue;
        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(fxPinsA, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        switch (setupNo)
        {
            default:
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect
            case 0://
            {
                tolerance = expResult * 0.10;
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.SetVoh(digPins, 4.0);
                DIGITAL.SetVol(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_DIRECT_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.5, 0.02);
                TMU.SetVol(fxPins, 1.5, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 2V range
            case 1://
            {
                tolerance = expResult * 0.15;
                DIGITAL.SetVih(digPins, 2.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.5, 0.02);
                TMU.SetVol(fxPins, 1.5, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 25V range
            case 2://
            {
                tolerance = expResult * 0.15;
                DIGITAL.SetVih(digPins, 5.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 4.0, 0.02);
                TMU.SetVol(fxPins, 4.0, 0.02);
                TMU.SetVtrig(fxPins, 4.0, 0.02);

                hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect HVVI 10V
            case 3://
            {
                period = 1.0e-2;
                expResult = 1.0 / period;
                tolerance = expResult / 8;

                VI.Initialize(hvPins);
                VI.SetAccuracy(hvPins, VI_ACCURACY_LOW);

                DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT);

                DIGITAL.SetVih(digTrigPins, 5.0);
                DIGITAL.SetVil(digTrigPins, 0.0);
                DIGITAL.Connect(digTrigPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                VI.SetClampsI(hvPins, hviclmp);
                VI.Connect(hvPins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.ConnectDZ(hvPins, VI_MODE_REMOTE);

                double bw = 169300.0;
                VI.SetBandwidth(hvPins, bw);
                VI.Force(hvPins, VI_FORCE_V, hvohm, hvohm, hviclmp, 0.0);

                // Calibrate the set v and wait overhead before gating on
                TIME.StartTimer();
                for (int i = 0; i < 100; i++)
                {
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvohm);
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvolm);
                }
                overhead = TIME.StopTimer();

                overhead = overhead / 200.0;

                //dcout << "Loop overhead for delay is " << overhead << endl;

                clk_wait = (period / 2.0);

                VI.ForceV(hvPins, 0.0);
                CloseCbits(hvRelay, ECBIT);// Using the ECBIT module, this should connect HVVI to FXTMP1_A
                VI.Gate(hvPins, VI_GATE_ON);

                TMU.SetRange(fxPins, 100.0, 0.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, (hvohm * 0.8), 0.02);
                TMU.SetVol(fxPins, (hvolm + (hvohm * 0.2)), 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                hvvi = true;
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect HVVI  Higher voltage 20V
            case 4://
            {
                period = 1.0e-2;
                expResult = 1.0 / period;
                tolerance = expResult / 8;

                hvohm = FloatM(80.0);

                VI.Initialize(hvPins);
                VI.ForceV(hvPins, 0 V);
                VI.Disconnect(hvPins);
                VI.SetAccuracy(hvPins, VI_ACCURACY_LOW);

                DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT);

                DIGITAL.SetVih(digTrigPins, 5.0);
                DIGITAL.SetVil(digTrigPins, 0.0);
                DIGITAL.Connect(digTrigPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                VI.SetClampsI(hvPins, hviclmp, 0.0);
                VI.Connect(hvPins, VI_TO_DUT, VI_MODE_REMOTE);
                double bw = 169300.0;
                VI.SetBandwidth(hvPins, bw);
                VI.Force(hvPins, VI_FORCE_V, hvohm, hvohm, hviclmp, 0.0);

                CloseCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect HVVI to FXTMP1_A

                // Calibrate the set v and wait overhead before gating on
                TIME.StartTimer();
                for (int i = 0; i < 100; i++)
                {
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvohm);
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvolm);
                }

                overhead = TIME.StopTimer();
                overhead = overhead / 200.0;

                // dcout << "Loop overhead for delay is " << overhead << endl;

                clk_wait = (period / 2.0);

                VI.Gate(hvPins, VI_GATE_ON);

                TMU.SetRange(fxPins, 100.0, 0.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, (hvohm * 0.8), 0.02);
                TMU.SetVol(fxPins, (hvolm + (hvohm * 0.2)), 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                hvvi = true;
            }
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dumpSetup(fxPins, digPins);

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }

        samplesM1D = UnsignedM1D(numPins, numSamples);

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.StartPattern(burst);

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.SetFrequencyMeasure(fxPinsA, expResultsM1D, startEdge, samplesM1D));
            VERBOSE(TMU.Start(fxPinsA));

            ////////////////////////////////////////////////////////////////////
            //
            if (hvvi)
            {
                clk_wait = (period / 2.0) - overhead;

                if (clk_wait < 0.0)
                clk_wait = 0.0;

                for (int i = 0; i < HVPATCNT; i++)
                {
                    TIME.Wait(clk_wait);
                    VI.ForceV(hvPins, hvohm);
                    TIME.Wait(clk_wait);
                    VI.ForceV(hvPins, hvolm);
                }
            }

            ////////////////////////////////////////////////////////////////////
            //
            VERBOSE(timeout = TMU.Wait(fxPinsA));
            CHECK(pass = checkTimeout(fxPinsA, timeout, BoolM1D(numPins, false)));

            VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(fxPinsA, 1, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

            ////////////////////////////////////////////////////////////////////
            //
            if (!hvvi)
            {
                VERBOSE(TMU.MeasureFrequency(fxPinsA, expResultsM1D, startEdge, samplesM1D, resultsM1D, expResultsM1D));
                CHECK(pass = checkAverage(fxPinsA, resultsM1D, expResultsM1D - toleranceM1D, expResultsM1D + toleranceM1D, periodM1D));

                BREAKPOINT("AfterMeasure", pass);
            }
        }
        DIGITAL.AbortPattern();
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    CloseCbits(hvRelay, ECBIT);
    VI.Disconnect(hvPins);
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Connect(fxPins, TMU_DISCONNECTED);

    RunTime.SetActiveSites(savedSites);
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1

void DelayTest()  //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;

    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 1,15));
    }

    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 0,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 3,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 2, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 12, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 14));
        }
        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 0,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 3,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 2, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 12, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 14));
        }
        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 0,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 3,14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 4, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 2, 14));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 12, 14));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 14));
        }
    }

    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 1, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 2, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 1, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 2, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 1, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            ////////////////////////////////////////////////////////////////////
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 3, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));

            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_LOW, 10, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, 0, 12));
            params.push_back(MeasureDelayTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 2, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_LOW, 0, 12));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;

#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif

    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPinsA("fxa");
    PinML fxPinsB("fxb");
    PinML fxTrigPins("fxt");
    PinML fxPins("fx_dir");

    PinML digPins("P00+P01+P02");
    PinML digTrigPins("P02");

    PinM hvRelay("HV_RELAY");
    PinML hvPinsA("HVVIA");
    PinML hvPinsB("HVVIB");
    PinML hvPins("HVVIA + HVVIB");

    dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = fxPinsA.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 6;
        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(fxPins);
        TMU.SetInvalidMeasureValue(fxPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(fxPins, 0.0);
        TMU.SetTriggerEventDelay(fxPins, 0);

        TMU.SetTriggerTimeDelay(fxPinsA, 30.0e-9);
        TMU.SetTriggerEventDelay(fxPinsA, 1);

        ////////////////////////////////////////////////////////////////////////
        //
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;
        TMU_EDGE_TYPE stopEdge = it->mStopEdge;
        TMU_COMPARATOR startComparator = it->mStartComparator;
        TMU_COMPARATOR stopComparator = it->mStopComparator;
        TMU_DELAY_DIRECTION delayDirection = TMU_DELAY_INPUT_TO_INPUT;

        double period = it->mPeriod * patClk;
        double expResult = it->mExpectResults * patClk;
        double tolerance = expResult / 100 + patClk / 10;

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(12) << tmuTriggerTypeToString(triggerType);
        dout << "| Start Edge = " <<left << setw(8) << tmuTriggerTypeToString(startEdge);
        dout << "| Start Comparator = " <<left << setw(6) << tmuComparatorToString(startComparator);
        dout << "| Stop Edge = " <<left << setw(8) << tmuTriggerTypeToString(stopEdge);
        dout << "| Stop Comparator = " <<left << setw(6) << tmuComparatorToString(stopComparator);
        dout << endl;

        if (it->mSkip) continue;

        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(fxPinsA, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        switch (setupNo)
        {
            default:
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect
            case 0://
            {
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.SetVoh(digPins, 1.8);
                DIGITAL.SetVol(digPins, 1.2);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_DIRECT_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.6, 0.02);
                TMU.SetVol(fxPins, 0.5, 0.02);
                TMU.SetVtrig(fxPins, 1.6, 0.02);
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 2V range
            case 1://
            {
                DIGITAL.SetVih(digPins, 2.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.5, 0.02);
                TMU.SetVol(fxPins, 1.5, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 5V range
            case 2://
            {
                DIGITAL.SetVih(digPins, 5.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 4.0, 0.02);
                TMU.SetVol(fxPins, 4.0, 0.02);
                TMU.SetVtrig(fxPins, 4.0, 0.02);
            }
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dumpSetup(fxPins, digPins);

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;
        UnsignedM samplesM;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }
        samplesM1D = UnsignedM1D(numPins, numSamples);
        samplesM = numSamples;

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM expResultsM(expResult);

        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.StartPattern(burst);

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.SetDelayMeasure(fxPinsA, fxPinsB, startEdge, startComparator, stopEdge, stopComparator, delayDirection, samplesM1D));
            VERBOSE(TMU.Start(fxPinsA));

            ////////////////////////////////////////////////////////////////////
            //
            {
                VERBOSE(timeout = TMU.Wait(fxPinsA));
                CHECK(pass = checkTimeout(fxPinsA, timeout, BoolM1D(numPins, false)));

                VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, expResultsM2D));
                CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

                BREAKPOINT("AfterMeasure", pass);
            }
            ////////////////////////////////////////////////////////////////////
            //
            {
//                VERBOSE( TMU.MeasureDelay(fxPinsA, fxPinsB, startEdge, startComparator, stopEdge, stopComparator, delayDirection, samplesM, resultsM2D, (FloatM) UTL_VOID)); //QQQ A
                VERBOSE( TMU.MeasureDelay(fxPinsA, fxPinsB, startEdge, startComparator, stopEdge, stopComparator, delayDirection, samplesM1D, resultsM2D, expResultsM2D));
                CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

                BREAKPOINT("AfterMeasure", pass);
            }
        }
        DIGITAL.AbortPattern();
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    VI.Disconnect(hvPins);
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Connect(fxPins, TMU_DISCONNECTED);

    RunTime.SetActiveSites(savedSites);
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1

void RiseTimeTest()            //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;

    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 0, 12));

//        params.push_back(MeasureRiseTimeParamSet(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 4, 14));
//        params.push_back(MeasureRiseTimeParamSet(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 4,14));
//        params.push_back(MeasureRiseTimeParamSet(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 4,14));
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 4, 14));
        }
        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 4,14));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 4,14));
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 0, 12));
        }
        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 0,12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureRiseTimeTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 0,12));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;
#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif

    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPinsA("fxa");
    PinML fxPinsB("fxb");
    PinML fxTrigPins("fxt");
    PinML fxPins("fx_dir");

    PinML digPins("P00+P01+P02");
    PinML digTrigPins("P02");

    PinM hvRelay("HV_RELAY");
    PinML hvPinsA("HVVIA");
    PinML hvPinsB("HVVIB");
    PinML hvPins("HVVIA + HVVIB");

    dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D voh(fxPins.GetNumPins(), 2.0);
    FloatM1D vol(fxPins.GetNumPins(), 2.0);
    FloatM1D vhyst(fxPins.GetNumPins(), 0.1);

    FloatM vohm(2.0);
    FloatM volm(1.0);
    FloatM vhystm(0.1);

    FloatM hvohm(20.0);
    FloatM hvolm(0.0);
    FloatM hviclmp(0.02);

    ////////////////////////////////////////////////////////////////////////////
    //
    int HVPATCNT = 20;

    FloatS overhead;
    double clk_wait = 1.0e-3;

    int numPins = fxPinsA.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 7;

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(fxPins);
        TMU.SetInvalidMeasureValue(fxPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(fxPinsA, 30.0e-9);
        TMU.SetTriggerEventDelay(fxPinsA, 1);

        TMU.SetTriggerTimeDelay(fxPinsA, patClk * 4 );
        TMU.SetTriggerEventDelay(fxPinsA, 1);

        ////////////////////////////////////////////////////////////////////////
        //
        bool hvvi = false;
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;

        double period = it->mPeriod * patClk;
        double expResult = it->mExpectResults * patClk;
        double tolerance = expResult / 100 + 5e-8;

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(18) << tmuTriggerTypeToString(triggerType);
        dout << endl;

        if (it->mSkip) continue;

        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        TMU.Initialize(fxPinsA + fxTrigPins);

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(fxPinsA, triggerType, "Trig1");
            //TMU.SetTrigger(digTrigPins, triggerType, "Trig1");
            //TMU.SetTrigger(fxTrigPins, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        switch (setupNo)
        {
            default:
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect
            case 0://
            {
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.SetVoh(digPins, 1.8);
                DIGITAL.SetVol(digPins, 1.2);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_DIRECT_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.8, 0.02);
                TMU.SetVol(fxPins, 0.5, 0.02);
                TMU.SetVtrig(fxPins, 1.8, 0.02);
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 2V range
            case 1://
            {
                DIGITAL.SetVih(digPins, 2.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.5, 0.02);
                TMU.SetVol(fxPins, 1.5, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 25V range
            case 2://
            {
                DIGITAL.SetVih(digPins, 5.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 4.0, 0.02);
                TMU.SetVol(fxPins, 4.0, 0.02);
                TMU.SetVtrig(fxPins, 4.0, 0.02);
            }
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dumpSetup(fxPins, digPins);

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;
        UnsignedM samplesM;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }
        dinfo << "numSamples = " << numSamples <<endl;

        samplesM1D = UnsignedM1D(numPins, numSamples);
        samplesM = numSamples;

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.SetTimeout(3);
        DIGITAL.StartPattern(burst);

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.SetRiseTimeMeasure(fxPinsA, samplesM));
            VERBOSE(TMU.Start(fxPinsA));

            ////////////////////////////////////////////////////////////////////
            //
            VERBOSE(timeout = TMU.Wait(fxPinsA));
            CHECK(pass = checkTimeout(fxPinsA, timeout, BoolM1D(numPins, false)));

//            VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, (FloatM2D) UTL_VOID)); //QQQ A
            VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.MeasureRiseTime(fxPinsA, resultsM1D, expResultsM1D));
            CHECK(pass = checkAverage(fxPinsA, resultsM1D, expResultsM1D - toleranceM1D, expResultsM1D + toleranceM1D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

        }
        DIGITAL.AbortPattern();
        DIGITAL.DisconnectSyncRefs();
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    VI.Disconnect(hvPins);
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Connect(fxPins, TMU_DISCONNECTED);

    RunTime.SetActiveSites(savedSites);
}

#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1

void FallTimeTest()            //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;
    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 0, 12));

//        params.push_back(MeasureFallTimeParamSet(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 2, 14));
//        params.push_back(MeasureFallTimeParamSet(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 2, 14));
//        params.push_back(MeasureFallTimeParamSet(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 2, 14));
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup2", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 2, 14));
        }
        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup2", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 2,14));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 2,14));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup1", "TrigImmediate", 0, TMU_TRIGGER_IMMEDIATE, 0, 12));
        }
        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup1", "TrigOnPin", 0, TMU_TRIGGER_ON_PIN, 0,12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasureFallTimeTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef", 0, TMU_TRIGGER_ON_SYNCREF, 0,12));
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;
#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif

    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPinsA("fxa");
    PinML fxPinsB("fxb");
    PinML fxTrigPins("fxt");
    PinML fxPins("fx_dir");

    PinML digPins("P00+P01+P02");
    PinML digTrigPins("P02");

    PinM hvRelay("HV_RELAY");
    PinML hvPinsA("HVVIA");
    PinML hvPinsB("HVVIB");
    PinML hvPins("HVVIA + HVVIB");

    dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D voh(fxPins.GetNumPins(), 2.0);
    FloatM1D vol(fxPins.GetNumPins(), 2.0);
    FloatM1D vhyst(fxPins.GetNumPins(), 0.1);

    FloatM vohm(2.0);
    FloatM volm(1.0);
    FloatM vhystm(0.1);

    FloatM hvohm(20.0);
    FloatM hvolm(0.0);
    FloatM hviclmp(0.02);

    ////////////////////////////////////////////////////////////////////////////
    //
    int HVPATCNT = 20;

    FloatS overhead;
    double clk_wait = 1.0e-3;

    int numPins = fxPinsA.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 10;

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(fxPins);
        TMU.SetInvalidMeasureValue(fxPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(fxPinsA, 30.0e-9);
        TMU.SetTriggerEventDelay(fxPinsA, 1);

//            TMU.SetTriggerTimeDelay(fxPins, 0.0);
//            TMU.SetTriggerEventDelay(fxPins, 0);

        ////////////////////////////////////////////////////////////////////////
        //
        bool hvvi = false;
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;

        double period = it->mPeriod * patClk;
        double expResult = it->mExpectResults * patClk;
        double tolerance = expResult / 100 + 5e-8;

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(18) << tmuTriggerTypeToString(triggerType);
        dout << endl;

        if (it->mSkip) continue;

        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        TMU.Initialize(fxPinsA + fxTrigPins);

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType); break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(fxPinsA, triggerType, "Trig1");
            //TMU.SetTrigger(digTrigPins, triggerType, "Trig1");
            //TMU.SetTrigger(fxTrigPins, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        switch (setupNo)
        {
            default:
            break;

            case 0:        //
            {
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.SetVoh(digPins, 1.8);
                DIGITAL.SetVol(digPins, 1.2);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_DIRECT_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.6, 0.02);
                TMU.SetVol(fxPins, 0.5, 0.02);
                TMU.SetVtrig(fxPins, 1.6, 0.02);
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 2V range
            case 1://
            {
                DIGITAL.SetVih(digPins, 2.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.5, 0.02);
                TMU.SetVol(fxPins, 1.5, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 25V range
            case 2://
            {
                DIGITAL.SetVih(digPins, 5.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 4.0, 0.02);
                TMU.SetVol(fxPins, 4.0, 0.02);
                TMU.SetVtrig(fxPins, 4.0, 0.02);
            }
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dumpSetup(fxPins, digPins);

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;
        UnsignedM samplesM;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }
        dinfo << "numSamples = " << numSamples <<endl;

        samplesM1D = UnsignedM1D(numPins, numSamples);
        samplesM = numSamples;

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.SetTimeout(3);
        DIGITAL.StartPattern(burst);

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.SetFallTimeMeasure(fxPinsA, samplesM1D));
            VERBOSE(TMU.Start(fxPinsA));

            ////////////////////////////////////////////////////////////////////
            //
            VERBOSE(timeout = TMU.Wait(fxPinsA));
            CHECK(pass = checkTimeout(fxPinsA, timeout, BoolM1D(numPins, false)));

            VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);
        }

        ////////////////////////////////////////////////////////////////////////
        //
        {
            VERBOSE(TMU.MeasureFallTime(fxPinsA, resultsM1D, expResultsM1D));
            CHECK(pass = checkAverage(fxPinsA, resultsM1D, expResultsM1D - toleranceM1D, expResultsM1D + toleranceM1D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

        }
        DIGITAL.AbortPattern();
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    VI.Disconnect(hvPins);
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Connect(fxPins, TMU_DISCONNECTED);

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1

void PulseWidthTest()            //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;
    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));
    }

    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11,14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }
    }

    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7,12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;
#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif

    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPinsA("fxa");
    PinML fxPinsB("fxb");
    PinML fxTrigPins("fxt");
    PinML fxPins("fx_dir");

    PinML digPins("P00+P01+P02");
    PinML digTrigPins("P02");

    PinM hvRelay("HV_RELAY");
    PinML hvPinsA("HVVIA");
    PinML hvPinsB("HVVIB");
    PinML hvPins("HVVIA + HVVIB");

    dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    FloatM1D voh(fxPins.GetNumPins(), 2.0);
    FloatM1D vol(fxPins.GetNumPins(), 2.0);
    FloatM1D vhyst(fxPins.GetNumPins(), 0.1);

    FloatM vohm(2.0);
    FloatM volm(1.0);
    FloatM vhystm(0.1);

    FloatM hvohm(20.0);
    FloatM hvolm(0.0);
    FloatM hviclmp(0.02);

    ////////////////////////////////////////////////////////////////////////////
    //
    int HVPATCNT = 20;

    FloatS overhead;
    //double clk_wait = 1.0e-3;

    int numPins = fxPinsA.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 12;

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(fxPins);
        TMU.SetInvalidMeasureValue(fxPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(fxPins, 0.0);
        TMU.SetTriggerEventDelay(fxPins, 0);

        TMU.SetTriggerTimeDelay(fxPinsA, 30.0e-9);
        TMU.SetTriggerEventDelay(fxPinsA, 1);

        ////////////////////////////////////////////////////////////////////////
        //
        //bool hvvi = false;
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;
        TMU_EDGE_TYPE stopEdge = it->mStopEdge;
        TMU_COMPARATOR startComparator = it->mStartComparator;
        TMU_COMPARATOR stopComparator = it->mStopComparator;
        TMU_DELAY_DIRECTION delayDirection = TMU_DELAY_INPUT_TO_INPUT;

        ////////////////////////////////////////////////////////////////////////
        //
        double period = it->mPeriod * patClk;
        double expResult = it->mExpectResults * patClk;
        double tolerance = expResult / 100 + patClk / 10;
        if (patternSetup == "PatternSetup1")//QQQ mystery
        {
            tolerance = expResult / 25 + patClk / 10;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(12) << tmuTriggerTypeToString(triggerType);
        dout << "| Start Edge = " <<left << setw(8) << tmuTriggerTypeToString(startEdge);
        dout << "| Start Comparator = " <<left << setw(6) << tmuComparatorToString(startComparator);
        dout << "| Stop Comparator = " <<left << setw(6) << tmuComparatorToString(stopComparator);
        dout << endl;

        if (it->mSkip) continue;

        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType, startEdge);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(fxPinsA, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(fxPinsA, fxTrigPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        switch (setupNo)
        {
            default:
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect
            case 0://
            {
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.SetVoh(digPins, 1.8);
                DIGITAL.SetVol(digPins, 1.2);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_DIRECT_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.6, 0.02);
                TMU.SetVol(fxPins, 0.5, 0.02);
                TMU.SetVtrig(fxPins, 1.6, 0.02);

                //hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 2V range
            case 1://
            {
                DIGITAL.SetVih(digPins, 4.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 1.6, 0.02);
                TMU.SetVol(fxPins, 1.3, 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                //hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Buffered connect 5V range
            case 2://
            {
                DIGITAL.SetVih(digPins, 5.0);
                DIGITAL.SetVil(digPins, 0.0);
                DIGITAL.Connect(digPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                OpenCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect P00 to FXTMP1_A

                TMU.SetRange(fxPins, 25.0, -5.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, 4.0, 0.02);
                TMU.SetVol(fxPins, 4.0, 0.02);
                TMU.SetVtrig(fxPins, 4.0, 0.02);

                //hvvi = false;

            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect HVVI 10V
            case 3://
            {
                VI.Initialize(hvPins);
                VI.SetAccuracy(hvPins, VI_ACCURACY_LOW);

                DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT);

                DIGITAL.SetVih(digTrigPins, 5.0);
                DIGITAL.SetVil(digTrigPins, 0.0);
                DIGITAL.Connect(digTrigPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                VI.SetClampsI(hvPins, hviclmp);
                VI.Connect(hvPins, VI_TO_DUT, VI_MODE_REMOTE);
                VI.ConnectDZ(hvPins, VI_MODE_REMOTE);

                double bw = 169300.0;
                VI.SetBandwidth(hvPins, bw);
                VI.Force(hvPins, VI_FORCE_V, hvohm, hvohm, hviclmp, 0.0);

                // Calibrate the set v and wait overhead before gating on
                TIME.StartTimer();
                for (int i = 0; i < 100; i++)
                {
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvohm);
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvolm);
                }
                overhead = TIME.StopTimer();

                overhead = overhead / 200.0;

                //dcout << "Loop overhead for delay is " << overhead << endl;

                //clk_wait = (period / 2.0);

                VI.ForceV(hvPins, 0.0);
                CloseCbits(hvRelay, ECBIT);// Using the ECBIT module, this should connect HVVI to FXTMP1_A
                VI.Gate(hvPins, VI_GATE_ON);

                TMU.SetRange(fxPins, 100.0, 0.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, (hvohm * 0.8), 0.02);
                TMU.SetVol(fxPins, (hvolm + (hvohm * 0.2)), 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                //hvvi = true;
            }
            break;

            ////////////////////////////////////////////////////////////////////
            // Direct connect HVVI  Higher voltage 20V
            case 4://
            {
                hvohm = FloatM(80.0);

                VI.Initialize(hvPins);
                VI.ForceV(hvPins, 0 V);
                VI.Disconnect(hvPins);
                VI.SetAccuracy(hvPins, VI_ACCURACY_LOW);

                DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT);

                DIGITAL.SetVih(digTrigPins, 5.0);
                DIGITAL.SetVil(digTrigPins, 0.0);
                DIGITAL.Connect(digTrigPins, DIGITAL_DCL_TO_DUT);

                TMU.Connect(fxPins, TMU_BUFFERED_TO_DUT);
                TMU.SetFilter(fxPins, TMU_FILTER_LOW_PASS, 10.0e6);

                VI.SetClampsI(hvPins, hviclmp, 0.0);
                VI.Connect(hvPins, VI_TO_DUT, VI_MODE_REMOTE);
                double bw = 169300.0;
                VI.SetBandwidth(hvPins, bw);
                VI.Force(hvPins, VI_FORCE_V, hvohm, hvohm, hviclmp, 0.0);

                CloseCbits(hvRelay, ECBIT);  // Using the ECBIT module, this should connect HVVI to FXTMP1_A

                // Calibrate the set v and wait overhead before gating on
                TIME.StartTimer();
                for (int i = 0; i < 100; i++)
                {
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvohm);
                    TIME.Wait(0.0);
                    VI.ForceV(hvPins, hvolm);
                }

                overhead = TIME.StopTimer();
                overhead = overhead / 200.0;

                // dcout << "Loop overhead for delay is " << overhead << endl;

                //clk_wait = (period / 2.0);

                VI.Gate(hvPins, VI_GATE_ON);

                TMU.SetRange(fxPins, 100.0, 0.0, TMU_MEASURE_VOLTAGE);
                TMU.SetVoh(fxPins, (hvohm * 0.8), 0.02);
                TMU.SetVol(fxPins, (hvolm + (hvohm * 0.2)), 0.02);
                TMU.SetVtrig(fxPins, 1.5, 0.02);

                //hvvi = true;
            }
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        dumpSetup(fxPins, digPins);

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;
        UnsignedM samplesM;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }

        samplesM1D = UnsignedM1D(numPins, numSamples);
        samplesM = numSamples;

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM expResultsM(expResult);

        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.StartPattern(burst);

            VERBOSE(TMU.SetPulseWidthMeasure(fxPinsA, startEdge, startComparator, stopComparator, samplesM1D));

            VERBOSE(TMU.Start(fxPinsA));

            ////////////////////////////////////////////////////////////////////
            //
            VERBOSE(timeout = TMU.Wait(fxPinsA));
            CHECK(pass = checkTimeout(fxPinsA, timeout, BoolM1D(numPins, false)));

            VERBOSE(TMU.ReadMeasureSamples(fxPinsA, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.StartPattern(burst);

            VERBOSE( TMU.MeasurePulseWidth(fxPinsA, startEdge, startComparator, stopComparator, samplesM1D, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(fxPinsA, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

            DIGITAL.AbortPattern();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    VI.Disconnect(hvPins);
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Connect(fxPins, TMU_DISCONNECTED);

    RunTime.SetActiveSites(savedSites);
}

#endif

#if 1
////////////////////////////////////////////////////////////////////////////////
//
void PulseWidthDigitalTest()            //QQQ
{
    IMPORT_UT_CONTEXT();

    if (!TEST_ENABLED()) return;

    TestParamsSet params;
    if (IntS("TestSetId") == 99)
    {
        params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
//        params.push_back(MeasurePulseWidthParamSet(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));
    }

    if (IntS("TestSetId") == 0)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11,14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 3, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 9, 14));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 11, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 9, 14));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup2", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 14));
        }
    }

    if (IntS("TestSetId") == 1)
    {
        if (BoolS("TMU_TRIGGER_IMMEDIATE"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigImmediate",0, TMU_TRIGGER_IMMEDIATE, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_PIN"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7,12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnPin",0, TMU_TRIGGER_ON_PIN, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }

        if (BoolS("TMU_TRIGGER_ON_SYNCREF"))
        {
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 5, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 5, 12));

            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, 7, 12));
            params.push_back(MeasurePulseWidthTestParams(__LINE__, "PatternSetup1", "TrigOnSyncRef",0, TMU_TRIGGER_ON_SYNCREF, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_LOW, 7, 12));
        }

    }

    ////////////////////////////////////////////////////////////////////////////
    //
    Sites savedSites = ActiveSites;
#if 1
    uint32_t numLoadedSites = LoadedSites.GetNumSites();
    Sites activeSites;

    if (BoolS("SITE_1") && numLoadedSites >=1) activeSites = activeSites + SITE_1;
    if (BoolS("SITE_2") && numLoadedSites >=2) activeSites = activeSites + SITE_2;
    if (BoolS("SITE_3") && numLoadedSites >=3) activeSites = activeSites + SITE_3;
    if (BoolS("SITE_4") && numLoadedSites >=4) activeSites = activeSites + SITE_4;

    RunTime.SetActiveSites(activeSites);
#endif

    ////////////////////////////////////////////////////////////////////////////
    //
    PinML fxPins("fx_dir");
    PinML digPins("P00");
    PinML digTrigPins("P02");

    dumpPinInfo(PinML("P00") + PinML("P02"));

    ////////////////////////////////////////////////////////////////////////////
    //
    int numPins = digPins.GetNumPins();

    for (TestParamsSet::iterator it = params.begin(); it != params.end(); it++)
    {
        unsigned int numSamples = 4;

        ////////////////////////////////////////////////////////////////////////
        //
        DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
        DIGITAL.Disconnect(digPins, DIGITAL_DCL_TO_DUT);

        TMU.Disconnect(fxPins, true);
        //TMU.Connect(pins, TMU_DIGITAL_TO_DUT);

        ////////////////////////////////////////////////////////////////////////
        //
        TMU.Initialize(digPins);
        TMU.SetInvalidMeasureValue(digPins, NAN);
        TMU.SetTimeout(2.5);

        TMU.SetTriggerTimeDelay(digPins, 0.0);
        TMU.SetTriggerEventDelay(digPins, 0);

        TMU.SetTriggerTimeDelay(digPins, 30.0e-9);
        TMU.SetTriggerEventDelay(digPins, 1);

        ////////////////////////////////////////////////////////////////////////
        //
        bool pass = true;
        BoolM1D timeout;

        ////////////////////////////////////////////////////////////////////////
        //
        uint32_t testId = it->mTestId;
        StringS patternSetup = it->mPatternSetup;
        StringS burst = it->mBurst;
        uint32_t setupNo = it->mSetupNo;

        TMU_TRIGGER_TYPE triggerType = it->mTriggerType;
        TMU_EDGE_TYPE startEdge = it->mStartEdge;
        TMU_EDGE_TYPE stopEdge = it->mStopEdge;
        TMU_COMPARATOR startComparator = it->mStartComparator;
        TMU_COMPARATOR stopComparator = it->mStopComparator;
        TMU_DELAY_DIRECTION delayDirection = TMU_DELAY_INPUT_TO_INPUT;

        ////////////////////////////////////////////////////////////////////////
        //
        double period = it->mPeriod * patClk;
        double expResult = it->mExpectResults * patClk;
        double tolerance = expResult / 100 + patClk / 10;

        ////////////////////////////////////////////////////////////////////////
        //
        if (VerboseLevel() >= 3 && !it->mSkip)
        dout << endl << "  ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~"<<endl;

        dout << " X"[it->mSkip];
        dout << " " <<right << setw(4) << testId <<".";
        dout << "  SetupNo = " << setw(3) <<setupNo;
        dout << "| Burst = " <<left << setw(16) << burst;
        dout << "| Trigger = " <<left << setw(12) << tmuTriggerTypeToString(triggerType);
        dout << "| Start Edge = " <<left << setw(8) << tmuTriggerTypeToString(startEdge);
        dout << "| Start Comparator = " <<left << setw(6) << tmuComparatorToString(startComparator);
        dout << "| Stop Comparator = " <<left << setw(6) << tmuComparatorToString(stopComparator);
        dout << endl;

        if (it->mSkip) continue;

        ////////////////////////////////////////////////////////////////////////
        //
        UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", patternSetup, "SyncTable1");
        CHECK_ABORT_FAIL(setupObjects.Valid());

        ////////////////////////////////////////////////////////////////////////
        //
        switch (triggerType)
        {
            case TMU_TRIGGER_IMMEDIATE:
            TMU.SetTrigger(digPins, digPins, triggerType, startEdge);
            break;

            case TMU_TRIGGER_ON_PIN:
            TMU.SetTrigger(digPins, digPins, triggerType);
            break;

            case TMU_TRIGGER_ON_SYNCREF:
            DIGITAL.ConnectSyncRefs(burst);
            TMU.SetTrigger(digPins, triggerType, "Trig1");
            break;

            default:
            TMU.SetTrigger(digPins, digPins, triggerType);
            break;
        }

        ////////////////////////////////////////////////////////////////////////
        //
        UnsignedM1D samplesM1D;
        UnsignedM samplesM;

        if (triggerType == TMU_TRIGGER_IMMEDIATE)
        {
            numSamples = 1;
        }
        dinfo << "numSamples = " << numSamples <<endl;
        samplesM1D = UnsignedM1D(numPins, numSamples);
        samplesM = numSamples;

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM expResultsM(expResult);

        FloatM1D expResultsM1D(numPins, expResult);
        FloatM1D toleranceM1D(numPins, tolerance);
        FloatM1D resultsM1D(numPins, 0.0);
        FloatM1D periodM1D(numPins, period);

        ////////////////////////////////////////////////////////////////////////
        //
        FloatM2D expResultsM2D(numPins, numSamples, expResult);
        FloatM2D toleranceM2D(numPins, numSamples, tolerance);
        FloatM2D resultsM2D(numPins, numSamples, 0.0);
        FloatM2D periodM2D(numPins, numSamples, period);

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.StartPattern(burst);

            VERBOSE(TMU.SetPulseWidthMeasure(digPins, startEdge, startComparator, stopComparator, samplesM1D));

            VERBOSE(TMU.Start(digPins));

            ////////////////////////////////////////////////////////////////////
            //
            VERBOSE(timeout = TMU.Wait(digPins));
            CHECK(pass = checkTimeout(digPins, timeout, BoolM1D(numPins, false)));

            VERBOSE(TMU.ReadMeasureSamples(digPins, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(digPins, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

            DIGITAL.AbortPattern();
        }

        ////////////////////////////////////////////////////////////////////////
        {
            DIGITAL.StartPattern(burst);

            VERBOSE( TMU.MeasurePulseWidth(digPins, startEdge, startComparator, stopComparator, samplesM1D, resultsM2D, expResultsM2D));
            CHECK(pass = checkSamples(digPins, numSamples, resultsM2D, expResultsM2D - toleranceM2D, expResultsM2D + toleranceM2D, periodM1D));

            BREAKPOINT("AfterMeasure", pass);

            DIGITAL.AbortPattern();
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    //
    DIGITAL.Disconnect(digPins, DIGITAL_ALL_PATHS);
    TMU.Disconnect(digPins, true);

    RunTime.SetActiveSites(savedSites);
}

#endif

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(TmuDirect)
{
    bool isLoadBoardMounted = true;
    static int loopNo = 1;

    BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

    printf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, (const char*) boardInfoStruct.PartName);

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = "AllPins + fxa + fxb + fxt + HV_RELAY + HVVIA + HVVIB";
        cout << endl;
        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        cout << "Num Sites     = " << LoadedSites.GetNumSites() << endl;
        cout << "Num Pins      = " << adapterBoardPins.GetNumPins() << endl;
        print(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] =
                { "false", "true" };

        printf("\n");
        printf("Verbose Level  = %d\n", (int) VerboseLevel());
        printf("EUT            = %s\n", falseTrue[isEUT()]);
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("Online         = %s\n", falseTrue[onTester()]);

//        ResetAllCbits(ECBIT); //QQQ
//        TIME.Wait(0.1);
#if 1
        ////////////////////////////////////////////////////////////////////////
        //
        {

            UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup1", "SyncTable1");
            CHECK_ABORT_FAIL(setupObjects.Valid());
            DIGITAL.StartPattern("TrigImmediate");
            DIGITAL.AbortPattern();
        }
        ////////////////////////////////////////////////////////////////////////
        //
        {

            UnitTestSetupObjects setupObjects("Test1", "Mask1", "Levels1", "PatternSetup2", "SyncTable1");
            CHECK_ABORT_FAIL(setupObjects.Valid());
            DIGITAL.StartPattern("TrigImmediate");
            DIGITAL.AbortPattern();
        }
#endif
    }

    if (onTester())
    {
        if (boardInfoStruct.Prefix != 974 || boardInfoStruct.PartNumber != 1555)
        {
            isLoadBoardMounted = false;
            printf("Required load board SQA_UT_LOADBOARD 974-1555 is not mounted\n");
            CHECK_ABORT_FAIL(isLoadBoardMounted);
        }
    }

    if (0)
    {
        ////////////////////////////////////////////////////////////////////////
        //
        PinML fxPinsA("fxa");
        PinML fxPinsB("fxb");
        PinML fxTrigPins("fxt");
        PinML fxPins("fx_dir");

        PinML digPins("P00+P01+P02");
        PinML digTrigPins("P02");

        PinM hvRelay("HV_RELAY");
        PinML hvPinsA("HVVIA");
        PinML hvPinsB("HVVIB");
        PinML hvPins("HVVIA + HVVIB");

        dumpPinInfo(fxPinsA + fxTrigPins + PinML("P00") + PinML("P02"));
    }

    ////////////////////////////////////////////////////////////////////////////
    if (isLoadBoardMounted)
    {
        FrequencyTest();
        RiseTimeTest();
        FallTimeTest();
        DelayTest();
        PulseWidthDigitalTest();
        PulseWidthTest();
    }

    loopNo++;
    printf("\n================================================================\n");
}

