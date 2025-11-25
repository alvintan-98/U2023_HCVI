/*************************************************************************\
* (c) Copyright 2016-2018, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif

#include "Chicklet.h"
#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Xseries/derived/registers/PADPS1.h"
#include "utl_PinML.h"

#include "testerbus/manager/ThreadInfo.h"

#include <set>
#include <map>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;
using namespace XSeries_PADPS1;
using namespace BIG;
using namespace PADPS1;

#if 0
#include "debug.cpp"
#else
////////////////////////////////////////////////////////////////////////////////
//
std::string className(const std::string& prettyFunction)
{
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
//
uint32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    uint32_t verboseLevel = (uint32_t) IntS("Verbose");
    if (tmp)
        verboseLevel = max(verboseLevel, (uint32_t) strtol(tmp, 0, 10));
    return verboseLevel;
}

////////////////////////////////////////////////////////////////////////////////
//
void dprintf(const char* format, ...)
{
    if (verboseLevel() >= 1)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
#define dout if (verboseLevel()>=1) cout
#define derr if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
//
bool isSim()
{
    return LTXC::Core::TesterBusIf().isSimMode();
}

//------------------------------------------------------------------------------
bool isTester()
{
    return !(isSim());
}

//------------------------------------------------------------------------------
bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}

////////////////////////////////////////////////////////////////////////////////
//
void Breakpoint(const char* file, int line, const char* func, const char* label, bool passFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any))
    {
    }

    snprintf(byFunc, 512, "%s", label);
    if (RunTime.BreakpointActive(byFunc))
    {
    }

    snprintf(byLabel, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byLabel))
    {
    }
    if (RunTime.BreakpointActive("OnFail") && !passFlag)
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
void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}
//------------------------------------------------------------------------------
#define BREAKPOINT(name, passFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), passFlag)

////////////////////////////////////////////////////////////////////////////////
#if 1
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel()>=10) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel()>=10) \
                printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)

#else
#define VERBOSE
#define VERBOSE_CHECK
#undef CHECK
#define CHECK
#endif

////////////////////////////////////////////////////////////////////////////////
//
class PrologueEpilogue
{
    public:
        ////////////////////////////////////////////////////////////////////////////////
        PrologueEpilogue(string fileName, uint32_t lineNo, string testName)
        {
            mFileName = fileName;
            mLineNo = lineNo;
            mTestName = testName;
            cout << "================================================================" << std::endl;

            if (BoolS(mTestName.c_str()))
            {
                mEnabled = true;
                cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << std::endl;
                // cout << mFileName << ":" << mLineNo << " begin   " << mTestName << std::endl;
            }
            else
            {
                mEnabled = false;
                cout << "TEST(" << mTestName << "):" << mLineNo << " skipping" << std::endl;
                //cout << mFileName << ":" << mLineNo << " skipping " << mTestName << std::endl;
            }
        }

        ~PrologueEpilogue()
        {
            if (mEnabled)
            {
                cout << "TEST(" << mTestName << "):" << mLineNo << " end" << std::endl;
                //cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
                cout << endl;
            }
        }

    public:
        bool mEnabled;
        std::string mFileName;
        uint32_t mLineNo;
        std::string mTestName;
};

//------------------------------------------------------------------------------
#define PrintTestName() \
        PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__); \
        if (!prologueEpilogue.mEnabled) return;

////////////////////////////////////////////////////////////////////////////////
//
struct BusTracer
{
        bool mIsOwner;
        ////////////////////////////////////////////////////////////////////////////

        BusTracer()
        {
            mIsOwner = 0;
        }

        ~BusTracer()
        {
            if (mIsOwner)
            {
                Core::TesterBus::TesterItf::disableLog();
            }

        }

        void on()
        {
            if (BoolS("BusTracer"))
            {
                if (!Core::TesterBus::TesterItf::isLoggingOn())
                {
                    Core::TesterBus::TesterItf::enableLog();
                    mIsOwner = true;
                }
            }
        }

        void off()
        {
            if (mIsOwner)
            {
                Core::TesterBus::TesterItf::disableLog();
            }
        }
};

static BusTracer busTracer;

////////////////////////////////////////////////////////////////////////////////
//
void displayPins(PinML pinML, Sites sites = LoadedSites)
{

    printf("%14s", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s_%-3d", "SITE", siteNo);
    }

    printf("\n");
    printf("%14s", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%14s-%-3s", "------", "---");
    }
    printf("\n");

    uint32_t numPins = pinML.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        stringstream s;
        PinM pinM = pinML[pinNo];
        utl_IPinML iPinM = UTL_GetInternalPinML(pinM);

        if (iPinM.GetPinRec(SITE_1, 0).Valid())
        {
            s << pinM.GetName();

            printf("%14s", s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(siteNo, 0);

                printf("%16s (%3d,%3d)", UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("digital")->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()), pinSrec.GetBoardSlot(), pinSrec.GetBoardChannel());

//                printf("Slot%d_%d", UTL_GetInternalPinML(PinML(pinM)).GetPinRec(siteNo, 0).GetBoardSlot() ,UTL_GetInternalPinML(PinML(pinM)).GetPinRec(siteNo, 0).GetBoardChannel());
            }
            printf("\n");
        }
    }
    printf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
static string resourceName(PinM pin, SITE siteNo)
{
#if 0
    return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
#else
    char text[1024];
    const utl_PinSRec srec = UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0);
    if (srec.Valid())
    sprintf(text, "Slot%d_%d", srec.GetBoardSlot(), srec.GetBoardChannel());
    else
    sprintf(text, "Null");
    return text;
#endif
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, BoolM1D expected, BoolM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = pass && (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "----", "----------", "--------------", "----", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    const char* passFail[] = { "*F*", " P " };

                    const char* result = passFail[actual[siteNo][pinNo] == expected[siteNo][pinNo]];

                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
                }
            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }

    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, int expected, BoolM1D actual)
{
    return checkEqual(pins, BoolM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = pass && (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "----", "----------", "--------------", "----", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    const char* passFail[] = { "*F*", " P " };

                    const char* result = passFail[actual[siteNo][pinNo] == expected[siteNo][pinNo]];

                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
                }

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }

    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, int expected, UnsignedM1D actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, IntM1D expected, IntM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = pass && (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "----", "----------", "--------------", "----", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    const char* passFail[] = { "*F*", " P " };
                    const char* result = passFail[actual[siteNo][pinNo] == expected[siteNo][pinNo]];
                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
                }
            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }

    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, int expected, IntM1D actual)
{
    return checkEqual(pins, IntM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    double val = actual[siteNo][pinNo];
                    double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                    double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                    pass = pass && (lo <= val) && (val <= hi);
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 4)
        {
            printf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "actual", "expected", "+/-", "P/F");
            printf("    %-12s%-15s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "--------", "--------", "--------", "----");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        double val = actual[siteNo][pinNo];
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                        const char* passFail[] = { "*F*", " P " };

                        const char* result = passFail[(lo <= val) && (val <= hi)];

                        printf("    %-12s%-15s%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], result);
                    }

                }
                if (numPins > 1) printf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
        }
    }
    return pass;
}


////////////////////////////////////////////////////////////////////////////////
//
static bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    int numSamples = actual.GetSize(1);

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        double val = actual[siteNo][pinNo][sampleNo];
                        double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                        double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                        pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 4)
        {
            printf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "pin", "resource", "site", "sample", "actual", "expected", "+/-", "P/F");
            printf("    %-12s%-15s%6s%6s%14s%14s%10s%6s\n", "----------", "--------------", "----", "----", "--------", "--------", "--------", "----");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (int pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            double val = actual[siteNo][pinNo][sampleNo];
                            double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                            double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                            const char* passFail[] = { "*F*", " P " };

                            const char* result = passFail[(lo <= val) && (val <= hi)];

                            printf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), resourceName(pins[pinNo], siteNo).c_str(), siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
                                   tolerance[siteNo][pinNo][sampleNo],
                                   result);
                        }
                        if (numSamples > 1) printf("\n");
                    }
                }
                if (numPins > 1) printf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
        }
    }
    return pass;
}


////////////////////////////////////////////////////////////////////////////////
static bool checkRegisterValue(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expected)
{
    bool pass = true;
    bool printHeader = true;
    set<int> slots;

    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                int slotNo = pinSrec.GetBoardSlot();
                if (slots.find(slotNo) == slots.end())
                {
                    slots.insert(slotNo);
                    reg.setResource(pinSrec.GetTesterBusResourceItem());
                    uint32_t value = (reg.read(regNo) & mask) >> offset;
                    uint32_t expectedValue = expected[siteNo][pinSrec.GetPinIndex()];

                    if (!isSim()) pass = (value == expectedValue);

                    const char* passFail[] = { "*F*", " P " };

                    if (!pass || verboseLevel() >= 4)
                    {
                        if (printHeader)
                        {
                            printf("%4s %-20s %6s %8s %6s\n", "slot", "register", "actual", "expected", "P/F");
                            printf("%4s %-20s %6s %8s %6s\n", "----", "--------", "------", "--------", "----");
                            printHeader = false;
                        }
                        printf("%4d %-20s 0x%04x   0x%04x %6s\n", slotNo, regName, value, expectedValue, passFail[pass]);
                    }
                }
            }
        }
    }
    if (!printHeader)
        printf("\n");
    return pass;
}

//------------------------------------------------------------------------------
static bool checkRegisterValue(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
{
    return checkRegisterValue(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
}

//------------------------------------------------------------------------------
#define  CHECK_REGISTER_VALUE(pins,reg,mask,offset,expected) CHECK(checkRegisterValue(pins, #reg,reg, mask, offset, expected))
#endif



////////////////////////////////////////////////////////////////////////////////
//
double const PADPS1_DOUBLE_LSB(1e-12);  // tolerance for double value (16 digits)
double const PADPS1_CLAMPI_SINK_MAX(0.0);
double const PADPS1_CLAMPI_SINK_MIN(-2.04);  // user channel min
double const PADPS1_CLAMPI_SINK_DEF(PADPS1_CLAMPI_SINK_MIN);
double const PADPS1_CLAMPI_SRC_MAX(2.04);  // user channel max
double const PADPS1_CLAMPI_SRC_MIN(0.0);  // sw min
double const PADPS1_CLAMPI_SRC_DEF(PADPS1_CLAMPI_SRC_MAX);
double const PADPS1_CLAMPV_MIN_MIN(-16.32);
double const PADPS1_CLAMPV_MIN_MAX(0.0);
double const PADPS1_CLAMPV_MAX_MIN(0.0);
double const PADPS1_CLAMPV_MAX_MAX(16.32);

double const PADPS1_MAX_VOLTAGE_HI(16.0);  // 16V range or > 0.5 amps
double const PADPS1_MIN_VOLTAGE_HI(-2.0);
double const PADPS1_MAX_VOLTAGE_LO(8.0);  // 8V and 4V range
double const PADPS1_MIN_VOLTAGE_LO(-2.0);
double const PADPS1_MAX_CURRENT_LO(2.0);  // user channel max, 8V and 4V range
double const PADPS1_CONFIGI_MAX(PADPS1_MAX_CURRENT_LO * 4.0);
double const PADPS1_CONFIGI_MIN(-PADPS1_CONFIGI_MAX);

double const PADPS1_FORCEV_DEF(0.0);
double const PADPS1_FORCEI_DEF(0.0);
double const PADPS1_MAX_IRANGE(2.0);
double const PADPS1_MIN_IRANGE(10e-6);
double const PADPS1_MAX_VRANGE(16.0);

unsigned const PADPS1_MEASURE_AVGCOUNT_DEF(1);
unsigned const PADPS1_MEASURE_SAMPLES_MIN(1);
unsigned const PADPS1_MEASURE_SAMPLES_MAX(4096);
double const PADPS1_MEASURE_SAMPLE_PERIOD_MIN(4.0e-6);  // OK hardcode because it's multiple of LSB
double const PADPS1_MEASURE_SAMPLE_PERIOD_MAX(4.0e-6 * 65536);  // OK hardcode because it's multiple of LSB
double const PADPS1_MEASURE_SAMPLE_PERIOD_DEF(PADPS1_MEASURE_SAMPLE_PERIOD_MIN);
double const PADPS1_MEASURE_FILTER_FREQ_DEF(0.0);  //TODO BYpass with 0.0 or 100e6?

double const PADPS1_COMP_MIN(0.0);
double const PADPS1_COMP_MAX(DBL_MAX);
double const PADPS1_COMP_DEF(PADPS1_COMP_MIN);

double const PADPS1_RAILV_MAX_HI(20.0);  // 16V range
double const PADPS1_RAILV_MAX_LO(12.0);  // 8V and 4V range
double const PADPS1_RAILV_MIN_LO(-5.0);
const double rload(288.0);

////////////////////////////////////////////////////////////////////////////////
//
bool SetupEntryObject(const char *Name)
{
    BaseSymbol *symb = TR_FindSymbol(Name);
    bool ret = false;
    if (symb != NULL)
    {
        switch (symb->GetType())
        {
            case EV_SYNC_REFERENCE:
                ret = ((EVO_SyncReference *) symb)->Execute();
                break;
        }
    }
    return ret;
}

////////////////////////////////////////////////////////////////////////////////
//
void ChickletOn(PinML pins)
{
    // Initialize chicklets
    //
    Chicklet* pchick;
    for (int crate = 0; crate < 4; crate++)
    {
        for (int crate_slot = 1; crate_slot <= 21; crate_slot++)
        {
            pchick = new Chicklet(crate * 32 + crate_slot);
            pchick->WritePort(0xFF);
            delete pchick;
        }
    }

    // Set up test chicklet
    //
    utl_IPinMLIter piter = UTL_GetInternalPinML(pins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort(IO_BIT_0, OFF);  //This should turn on LED...
    delete pchick;
}

////////////////////////////////////////////////////////////////////////////////
//
void ChickletOff(PinML pins)
{
    Chicklet* pchick;
    utl_IPinMLIter piter = UTL_GetInternalPinML(pins).Begin();
    pchick = new Chicklet((*piter).GetBoardSlot());
    pchick->WritePort(IO_BIT_0, ON);  //This should turn off LED...
    delete pchick;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 1, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Init)
{
    ////////////////////////////////////////////////////////////////////////////
    //
    bool isLoadBoardMounted = true;
    static int loopNo = 1;

    BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

    printf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");
        //dumpRegisters(adapterBoardPins);
    }

    if (isTester())
    {
        if (boardInfoStruct.Prefix != 974 ||
            (boardInfoStruct.PartNumber != 296 && boardInfoStruct.PartNumber != 1164))
        {
            isLoadBoardMounted = false;
            printf("Required load board 974-296 is not mounted\n");
            CHECK(isLoadBoardMounted);
            cout << flush;
//            exit(1);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (isLoadBoardMounted)
    {
    }
    loopNo++;
    printf("\n================================================================\n");
}



struct Params
{
        Params(int lineNo,
               PinML pins,
               UTL::VI_FORCE_TYPE forceType,
               double forceValue,
               double forceRange,
               double highClamp,
               double lowClamp,
               UTL::VI_MEASURE_TYPE measureType,
               UTL::VI_MEASURE_MODE measureMode,
               bool trigger,
               int numSamples,
               double measureRange,
               double accuracy,
               UTL::VICompensationTypeS comp = VI_COMP_MIN_OVERSHOOT
               ) :
                lineNo(lineNo),
                pins(pins),
                forceType(forceType),
                forceValue(forceValue),
                forceRange(forceRange),
                highClamp(highClamp),
                lowClamp(lowClamp),
                measureType(measureType),
                measureMode(measureMode),
                trigger(trigger),
                numSamples(numSamples),
                measureRange(measureRange),
                accuracy(accuracy),
                comp(comp)
        {
            int numPins = pins.GetNumPins();
            this->expectM1D.Resize(numPins);
            this->expectM2D.Resize(numPins, numSamples);

            FloatM1D configI = VI.GetConfigI(pins);
            int gangMultiplier = 1;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                SITE siteNo = SITE_1;
                if (pins[pinNo].GetChannelName(siteNo) != "")  // not a null pin
                {
                    if (configI[siteNo][pinNo] > 6.0) gangMultiplier = 4;
                    else if (configI[siteNo][pinNo] > 4.0) gangMultiplier = 3;
                    else if (configI[siteNo][pinNo] > 2.0) gangMultiplier = 2;
                    else gangMultiplier = 1;
                }

                if (forceType == VI_FORCE_V)
                {
                    if (measureType == VI_MEASURE_I)
                    {
                        this->expectM1D[siteNo][pinNo] = forceValue / 280 * gangMultiplier;
                        this->expectM1D[siteNo][pinNo] = min((double) highClamp * gangMultiplier, this->expectM1D[siteNo][pinNo]);
                        this->expectM1D[siteNo][pinNo] = max((double) lowClamp * gangMultiplier, this->expectM1D[siteNo][pinNo]);

                        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            this->expectM2D[siteNo][pinNo][sampleNo] = forceValue / 280 * gangMultiplier;
                            this->expectM2D[siteNo][pinNo][sampleNo] = min((double) highClamp * gangMultiplier, this->expectM2D[siteNo][pinNo][sampleNo]);
                            this->expectM2D[siteNo][pinNo][sampleNo] = max((double) lowClamp * gangMultiplier, this->expectM2D[siteNo][pinNo][sampleNo]);
                        }
                    }
                    if (measureType == VI_MEASURE_V)
                    {
                        this->expectM1D[siteNo][pinNo] = forceValue;
                        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            this->expectM2D[siteNo][pinNo][sampleNo] = forceValue;
                        }
                    }
                }

                else if (forceType == VI_FORCE_I)
                {
                    if (measureType == VI_MEASURE_I)
                    {
                        this->expectM1D[siteNo][pinNo] = forceValue;
                        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            this->expectM2D[siteNo][pinNo][sampleNo] = forceValue;
                        }
                    }
                    if (measureType == VI_MEASURE_V)
                    {
                        this->expectM1D[siteNo][pinNo] = forceValue * 280 / gangMultiplier;
                        this->expectM1D[siteNo][pinNo] = min((double) highClamp , this->expectM1D[siteNo][pinNo]);
                        this->expectM1D[siteNo][pinNo] = max((double) lowClamp , this->expectM1D[siteNo][pinNo]);

                        for (int sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            this->expectM2D[siteNo][pinNo][sampleNo] = forceValue * 280 / gangMultiplier;
                            this->expectM2D[siteNo][pinNo][sampleNo] = min((double) highClamp , this->expectM2D[siteNo][pinNo][sampleNo]);
                            this->expectM2D[siteNo][pinNo][sampleNo] = max((double) lowClamp , this->expectM2D[siteNo][pinNo][sampleNo]);
                        }
                    }
                }
            }
        }
        int lineNo;
        PinML pins;
        UTL::VI_FORCE_TYPE forceType;
        double forceValue;
        double forceRange;
        double highClamp;
        double lowClamp;
        UTL::VI_MEASURE_TYPE measureType;
        UTL::VI_MEASURE_MODE measureMode;
        bool trigger;
        int numSamples;
        double measureRange;
        FloatM1D expectM1D;
        FloatM2D expectM2D;
        double accuracy;
        UTL::VICompensationTypeS comp;
};

////////////////////////////////////////////////////////////////////////////////
//
TEST (ForceAndMeasure)
{

    PrintTestName()
    ;

    map<int, int> gangMultiplier;

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(pin3.Valid());
    CHECK(pin4.Valid());

    PinML pins("allPins");
    CHECK(pins.Valid());

    ChickletOn(pins);


    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();

    VERBOSE(VI.Initialize(pins));

    if (ActiveAdapterName == "AdapterBoard1")
    {
        VI.SetConfigIndependent(pin1);
        switch (IntS("DynamicGangMultiplier"))
        {
            case 1:
                VI.SetConfig(pin1, 8.0, 2.0);
                pins = pin1 + pin2 + pin3 + pin4;
                break;
            case 2:
                VI.SetConfig(pin1, 8.0, 4.0);
                pins = pin1 + pin3 + pin4;
                break;
            case 3:
                VI.SetConfig(pin1, 8.0, 6.0);
                pins = pin1 + pin4;
                break;
            case 4:
                VI.SetConfig(pin1, 8.0, 8.0);
                pins = pin1;
                break;
        }
    }

    int numPins = pins.GetNumPins();

    FloatM1D configI = VI.GetConfigI(pins);

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        SITE siteNo = SITE_1;
        if (pins[pinNo].GetChannelName(siteNo) != "")  // not a null pin
        {
            if (configI[siteNo][pinNo] > 6.0) gangMultiplier[pinNo] = 4;
            else if (configI[siteNo][pinNo] > 4.0) gangMultiplier[pinNo] = 3;
            else if (configI[siteNo][pinNo] > 2.0) gangMultiplier[pinNo] = 2;
            else gangMultiplier[pinNo] = 1;
        }
    }

    vector<Params> params;
    params.push_back(Params(__LINE__, pins, VI_FORCE_V,-1.000,  4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 0.500,  4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 1.000,  4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 2.000,  4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 3.000,  4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 4.000,  4.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    params.push_back(Params(__LINE__, pins, VI_FORCE_V,-1.000,  8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 0.500,  8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 2.000,  8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 4.000,  8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 6.000,  8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 8.000,  8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    params.push_back(Params(__LINE__, pins, VI_FORCE_V,-1.000, 16.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 0.500, 16.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    if (0) params.push_back(Params(__LINE__, pins, VI_FORCE_V, 1.000, 16.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 2.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 3.000, 16.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 5.000, 16.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 8.000, 16.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.005, 0.10, 8.00,  -2.00, VI_MEASURE_V, VI_MEASURE_SAMPLES, false, 4, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.010, 0.10, 8.00,  -2.00, VI_MEASURE_V, VI_MEASURE_SAMPLES, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.015, 0.10, 8.00,  -2.00, VI_MEASURE_V, VI_MEASURE_SAMPLES, false, 3, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.020, 0.10, 8.00,  -2.00, VI_MEASURE_V, VI_MEASURE_SAMPLES, false, 3, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.005, 0.10,  8.00, -2.00, VI_MEASURE_I, VI_MEASURE_SAMPLES, false, 4, 0.50, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.010, 0.10,  8.00, -2.00, VI_MEASURE_I, VI_MEASURE_SAMPLES, false, 8, 0.50, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.015, 0.10,  8.00, -2.00, VI_MEASURE_I, VI_MEASURE_SAMPLES, false, 8, 0.50, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_I, 0.020, 0.10,  8.00, -2.00, VI_MEASURE_I, VI_MEASURE_SAMPLES, false, 3, 0.50, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    // ForceV(), ForceI()
    for (vector<Params>::iterator it = params.begin(); it != params.end(); ++it)
    {
        Params& params = *it;
        PinML pins = params.pins;
        int numPins = pins.GetNumPins();
        int numSamples = params.numSamples;
        int pass = false;

        VERBOSE(VI.SetInvalidMeasureValue(pins, -NAN));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));

        VI.ReadAlarms(pins);
        CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));


        const char* forceTypeName[] = { "force V", "force I", "" };
        const char* measureTypeName[] = { "", "measure I", "measure V", "", "", "", "", "", "", "", "", "", "" };
        const char* measureModeName[] = { "average", "samples" };

        printf("%6d. %8s = %6.3f, range = %6.3f;  clamps: max = %6.3f, min = %6.3f;  %9s, %7s, samples = %3d, range = %6.3f\n",
               params.lineNo,
               params.forceType[forceTypeName],
               params.forceValue,
               params.forceRange,
               params.highClamp,
               params.lowClamp,
               params.measureType[measureTypeName],
               params.measureMode[measureModeName],
               params.numSamples,
               params.measureRange);

        if (params.forceType == VI_FORCE_V)
        {
            VERBOSE(VI.SetClampsV(pins, 16.0, -2.0));
            VERBOSE(VI.SetClampsI(pins, params.highClamp, params.lowClamp));
            VERBOSE(VI.ForceV(pins, params.forceValue, params.forceRange));
        }
        else if (params.forceType == VI_FORCE_I)
        {
            VERBOSE(VI.SetClampsV(pins, params.highClamp, params.lowClamp));
            VERBOSE(VI.SetClampsI(pins, 1.9, -1.9));
            VERBOSE(VI.ForceI(pins, params.forceValue, params.forceRange));
        }

        VERBOSE(TIME.Wait(0.01));

        {
            UnsignedM1D alarms;
            VI.ReadAlarms(pins);
            VERBOSE(alarms = VI.ReadAlarms(pins));
        }

        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.SetMeasureSamples(pins, params.numSamples));

        if (params.measureType == VI_MEASURE_V)
        {
            VERBOSE(VI.SetMeasureVRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                FloatM1D measure;
                VERBOSE(VI.MeasureVAverage(pins, measure, params.expectM1D));
                VERBOSE(pass = checkClose(pins, params.expectM1D, measure, params.expectM1D * params.accuracy));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                FloatM2D measure;
                VERBOSE(VI.MeasureVSamples(pins, measure, params.expectM2D));
                VERBOSE(pass = checkClose(pins, params.expectM2D, measure, params.expectM2D * params.accuracy));
            }
        }
        else if (params.measureType == VI_MEASURE_I)
        {
            VERBOSE(VI.SetMeasureIRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                FloatM1D measure;
                VERBOSE(VI.MeasureIAverage(pins, measure, params.expectM1D));
                VERBOSE(pass = checkClose(pins, params.expectM1D, measure, params.expectM1D * params.accuracy));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                FloatM2D measure;
                VERBOSE(VI.MeasureISamples(pins, measure, params.expectM2D));
                VERBOSE(pass = checkClose(pins, params.expectM2D, measure, params.expectM2D * params.accuracy));
            }
        }
        CHECK(true == pass);
        BREAKPOINT("AfterTest", pass);
    }

    // Force()
    for (vector<Params>::iterator it = params.begin(); it != params.end(); ++it) {
        Params& params = *it;
        PinML pins = params.pins;
        int numPins = pins.GetNumPins();
        int numSamples = params.numSamples;
        int pass = false;

        VERBOSE(VI.SetInvalidMeasureValue(pins, -NAN));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));

        VI.ReadAlarms(pins);
        CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));


        const char* forceTypeName[] = { "force V", "force I", "" };
        const char* measureTypeName[] = { "", "measure I", "measure V", "", "", "", "", "", "", "", "", "", "" };
        const char* measureModeName[] = { "average", "samples" };

        printf("%6d. %8s = %6.3f, range = %6.3f;  clamps: max = %6.3f, min = %6.3f;  %9s, %7s, samples = %3d, range = %6.3f\n",
               params.lineNo,
               params.forceType[forceTypeName],
               params.forceValue,
               params.forceRange,
               params.highClamp,
               params.lowClamp,
               params.measureType[measureTypeName],
               params.measureMode[measureModeName],
               params.numSamples,
               params.measureRange);

        if (params.forceType == VI_FORCE_V)
        {
            VERBOSE(VI.SetClampsV(pins, 16.0, -2.0));
        }
        else if (params.forceType == VI_FORCE_I)
        {
            VERBOSE(VI.SetClampsI(pins, 1.9, -1.9));
        }
        VERBOSE(VI.Force(pins, params.forceType, params.forceValue, params.forceRange, params.highClamp, params.lowClamp));

        VERBOSE(TIME.Wait(0.01));

        {
            UnsignedM1D alarms;
            VI.ReadAlarms(pins);
            VERBOSE(alarms = VI.ReadAlarms(pins));
        }

        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.SetMeasureSamples(pins, params.numSamples));

        if (params.measureType == VI_MEASURE_V)
        {
            VERBOSE(VI.SetMeasureVRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                FloatM1D measure;
                VERBOSE(VI.MeasureVAverage(pins, measure, params.expectM1D));
                VERBOSE(pass = checkClose(pins, params.expectM1D, measure, params.expectM1D * params.accuracy));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                FloatM2D measure;
                VERBOSE(VI.MeasureVSamples(pins, measure, params.expectM2D));
                VERBOSE(pass = checkClose(pins, params.expectM2D, measure, params.expectM2D * params.accuracy));
            }
        }
        else if (params.measureType == VI_MEASURE_I)
        {
            VERBOSE(VI.SetMeasureIRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                FloatM1D measure;
                VERBOSE(VI.MeasureIAverage(pins, measure, params.expectM1D));
                VERBOSE(pass = checkClose(pins, params.expectM1D, measure, params.expectM1D * params.accuracy));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                FloatM2D measure;
                VERBOSE(VI.MeasureISamples(pins, measure, params.expectM2D));
                VERBOSE(pass = checkClose(pins, params.expectM2D, measure, params.expectM2D * params.accuracy));
            }
        }
        CHECK(true == pass);
        BREAKPOINT("AfterTest", pass);
    }

    ChickletOff(pins);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST (Triggers)
{

    PrintTestName()
    ;

    map<int, int> gangMultiplier;

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");
    PinML trigOut("trigOut");

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(pin3.Valid());
    CHECK(pin4.Valid());
    CHECK(trigOut.Valid());

    PinML pins("allPins");
    CHECK(pins.Valid());

    ChickletOn(pins);

    VERBOSE(VI.Initialize(pins));

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    if (ActiveAdapterName == "AdapterBoard1")
    {
        VI.SetConfigIndependent(pin1);
        switch (IntS("DynamicGangMultiplier"))
        {
            case 1:
                VI.SetConfig(pin1, 8.0, 2.0);
                pins = pin1 + pin2 + pin3 + pin4;
                break;
            case 2:
                VI.SetConfig(pin1, 8.0, 4.0);
                pins = pin1 +  pin3 + pin4;
                break;
            case 3:
                VI.SetConfig(pin1, 8.0, 6.0);
                pins = pin1 +  pin4;
                break;
            case 4:
                VI.SetConfig(pin1, 8.0, 8.0);
                pins = pin1;
                break;
        }
    }

    int numPins = pins.GetNumPins();

    FloatM1D configI = VI.GetConfigI(pins);

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        SITE siteNo = SITE_1;
        if (pins[pinNo].GetChannelName(siteNo) != "")  // not a null pin
        {
            if (configI[siteNo][pinNo] > 6.0) gangMultiplier[pinNo] = 4;
            else if (configI[siteNo][pinNo] > 4.0) gangMultiplier[pinNo] = 3;
            else if (configI[siteNo][pinNo] > 2.0) gangMultiplier[pinNo] = 2;
            else gangMultiplier[pinNo] = 1;
        }
    }

    SetupEntryObject("SyncTable");
    SYS.ConnectSyncRef(trigOut, "SyncRef");
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef");

    vector<Params> params;
    params.push_back(Params(__LINE__, pins, VI_FORCE_V,-1.000, 4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, true, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 0.500, 4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 1.000, 4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, true, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 2.000, 4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 3.000, 4.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, true, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 4.000, 4.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));

    params.push_back(Params(__LINE__, pins, VI_FORCE_V, -1.000, 8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 0.500, 8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, false, 8, 4.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 2.000, 8.00, 1.00, -1.00, VI_MEASURE_V, VI_MEASURE_AVERAGE, true, 8, 8.00, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 4.000, 8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, false, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 6.000, 8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, true, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));
    params.push_back(Params(__LINE__, pins, VI_FORCE_V, 8.000, 8.00, 1.00, -1.00, VI_MEASURE_I, VI_MEASURE_AVERAGE, true, 8, 0.10, 1.00e-1, VI_COMP_MIN_OVERSHOOT));


    for (vector<Params>::iterator it = params.begin(); it != params.end(); ++it)
    {
        Params& params = *it;
        PinML pins = params.pins;
        int numPins = pins.GetNumPins();
        int numSamples = params.numSamples;
        int pass = true;

        VERBOSE(VI.SetInvalidMeasureValue(pins, -NAN));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));
        VERBOSE(VI.SetTimeout(0.01));
        VERBOSE(VI.ClearMeasurements(pins));
        VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
        VERBOSE(VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef")); //qqq

        VI.ReadAlarms(pins);
        CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        const char* forceTypeName[] = { "force V", "force I", "" };
        const char* measureTypeName[] = { "", "measure I", "measure V", "", "", "", "", "", "", "", "", "", "" };
        const char* measureModeName[] = { "average", "samples" };
        const char* trueFalse[] = { "false", "true" };

        printf("%6d. %8s = %6.3f, range = %6.3f;  clamps: max = %6.3f, min = %6.3f;  %9s, %7s, trigger = %5s, samples = %3d, range = %6.3f\n",
               params.lineNo,
               params.forceType[forceTypeName],
               params.forceValue,
               params.forceRange,
               params.highClamp,
               params.lowClamp,
               params.measureType[measureTypeName],
               params.measureMode[measureModeName],
               params.trigger[trueFalse],
               params.numSamples,
               params.measureRange);

        if (params.forceType == VI_FORCE_V)
        {
            VERBOSE(VI.SetClampsV(pins, 16.0, -2.0));
            VERBOSE(VI.SetClampsI(pins, params.highClamp, params.lowClamp));
            VERBOSE(VI.ForceV(pins, params.forceValue, params.forceRange));
        }
        else if (params.forceType == VI_FORCE_I)
        {
            VERBOSE(VI.SetClampsV(pins, params.highClamp, params.lowClamp));
            VERBOSE(VI.SetClampsI(pins, 1.9, -1.9));
            VERBOSE(VI.ForceI(pins, params.forceValue, params.forceRange));
        }

        VERBOSE(TIME.Wait(0.01));

        {
            UnsignedM1D alarms;
            VI.ReadAlarms(pins);
            VERBOSE(alarms = VI.ReadAlarms(pins));
        }

        VERBOSE(VI.SetMeasureSamples(pins, params.numSamples));

        if (params.measureType == VI_MEASURE_V)
        {
            VERBOSE(VI.SetMeasureVRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE));

            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_SAMPLES));
            }
        }
        else if (params.measureType == VI_MEASURE_I)
        {
            VERBOSE(VI.SetMeasureIRange(pins, params.measureRange));
            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES));
            }
        }

        if (params.trigger)
        {
            UnsignedM1D measureCount;
            BoolM1D timeout;

            VERBOSE(SYS.GenerateTrigger(trigOut));
            VERBOSE(timeout = VI.Wait(pins));
            VERBOSE(pass = checkEqual(pins, false, timeout));

            VERBOSE(VI.ReadMeasureCount(pins, measureCount, params.numSamples));
            VERBOSE(pass &= checkEqual(pins, params.numSamples, measureCount));

            if (params.measureMode == VI_MEASURE_AVERAGE)
            {
                FloatM1D measure;
                VERBOSE(VI.ReadMeasureAverage(pins, measure, params.expectM1D));
                VERBOSE(pass &= checkClose(pins, params.expectM1D, measure, params.expectM1D * params.accuracy));
            }
            else if (params.measureMode == VI_MEASURE_SAMPLES)
            {
                FloatM2D measure;
                VERBOSE(VI.ReadMeasureSamples(pins, measure, params.expectM2D));
                VERBOSE(pass &= checkClose(pins, params.expectM2D, measure, params.expectM2D * params.accuracy));
            }
        }
        else
        {
            UnsignedM1D measureCount;
            BoolM1D timeout;

            VERBOSE(timeout = VI.Wait(pins));
            if (isSim())
            VERBOSE(pass &= checkEqual(pins, false, timeout));
            else
            VERBOSE(pass &= checkEqual(pins, true, timeout));

            VERBOSE(VI.ReadMeasureCount(pins, measureCount, 0));
            VERBOSE(pass &= checkEqual(pins, 0, measureCount));
        }

        CHECK(true == pass);
        BREAKPOINT("AfterTest", pass);
    }
    VI.Disconnect(pins);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_STEP);
    VI.Initialize(pins);
    SYS.DisconnectSyncRef(trigOut);

    ChickletOff(pins);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST (RegisterCheck)
{
    PrintTestName()
    ;

    int gangMultiplier;

    PinML pin1("pin1");
    PinML trigOut("trigOut");

    CHECK(pin1.Valid());
    CHECK(trigOut.Valid());

    PinML pins("pin1");
    CHECK(pins.Valid());

    PinML allPins("allPins");
    CHECK(allPins.Valid());

    VERBOSE(VI.Initialize(allPins));

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    if (ActiveAdapterName == "AdapterBoard1")
    {
        VI.SetConfigIndependent(pin1);
        VI.SetConfig(pin1, 8.0, 2.0 * IntS("DynamicGangMultiplier"));
    }

    int numPins = pins.GetNumPins();

    FloatM1D configI = VI.GetConfigI(pins);

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        SITE siteNo = SITE_1;
        if (pin1[pinNo].GetChannelName(siteNo) != "")  // not a null pin
        {
            if (configI[siteNo][pinNo] > 6.0) gangMultiplier = 4;
            else if (configI[siteNo][pinNo] > 4.0) gangMultiplier = 3;
            else if (configI[siteNo][pinNo] > 2.0) gangMultiplier = 2;
            else gangMultiplier = 1;
        }
    }

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0xa202);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0x820E);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0x803e);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, ISHARE_INTERNAL, 0xFFFF, 0, 0x00fe);
            break;
    }

    VERBOSE(VI.Connect(pin1, VI_TO_DUT, VI_MODE_LOCAL));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0003);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0000);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x000F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0000);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x003F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0000);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0000);
            break;
    }

    VERBOSE(VI.Connect(pin1, VI_TO_DUT, VI_MODE_REMOTE));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0003);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0003);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x000F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x000F);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x003F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x003F);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x00FF);
            break;
    }

    VERBOSE(VI.Connect(pin1, VI_TO_DUT, VI_MODE_VM));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FC);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0003);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00F0);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x000F);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00C0);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x003F);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x00FF);
            break;
    }

    VERBOSE(VI.Connect(pin1, VI_TO_DUT, VI_MODE_REMOTE_HIZ));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00FC);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x0003);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x0003);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00F0);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x000F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x000F);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x00C0);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x003F);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x003F);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, AB_RELAY, 0x000F, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, CA_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, DIFF_RELAY, 0x00FF, 0, 0x0000);
            CHECK_REGISTER_VALUE(pins, FO_RELAY, 0x00FF, 0, 0x00FF);
            CHECK_REGISTER_VALUE(pins, SE_RELAY, 0x00FF, 0, 0x00FF);
            break;
    }

    VERBOSE(VI.ConnectDZ(pins, VI_MODE_REMOTE));
    CHECK_REGISTER_VALUE(pins, SE_RELAY, SE_RELAY_GS_TO_GND, 0, 0);

    VERBOSE(VI.ConnectDZ(pin1, VI_MODE_LOCAL));
    CHECK_REGISTER_VALUE(pins, SE_RELAY, SE_RELAY_GS_TO_GND, 0, SE_RELAY_GS_TO_GND);


    VERBOSE(VI.Gate(pins, VI_GATE_ON));
    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x0003);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x000F);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x003F);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, GATEON, 0x00FF, 0, 0x00FF);
            break;
    }

    SetupEntryObject("SyncTable");
    SYS.ConnectSyncRef(trigOut, "SyncRef");
    VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef");

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, BOARD_CSR, 0x8002, 0, 0x8002);
            break;
    }

    VERBOSE(VI.SetMeasureIRange(pins, 1.00));
    VERBOSE(VI.ForceV(pins, 0, 4.00));
    VERBOSE(VI.SetMeasureVRange(pins, 1.99));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x000);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000E);
            break;
    }

    VERBOSE(VI.ForceV(pins, 0, 8.00));
    VERBOSE(VI.SetMeasureVRange(pins, 6.0));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000D);
            break;
    }

    VERBOSE(VI.ForceV(pins, 0, 16.00));
    VERBOSE(VI.SetMeasureVRange(pins, 12.00));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_FV_RANGE, CH1_CSR_FV_RANGE_OFFSET, 0x003);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x000C);
            break;
    }

    ////////////////////////////////////////////////////////////////////////////
    // CHECK IRANGES

    VERBOSE(VI.ForceI(pins, 0, 1.0));
    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
    }

    VERBOSE(VI.ForceI(pins, 0, 0.05));
    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x004);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0004);
            break;
    }

    VERBOSE(VI.ForceI(pins, 0, 0.005));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x003);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0003);
            break;
    }

    VERBOSE(VI.ForceI(pins, 0, 0.0005));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x002);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0002);
            break;
    }

    VERBOSE(VI.ForceI(pins, 0, 0.00005));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x005);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0005);
            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, CH1_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH2_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH3_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH4_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH5_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH6_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH7_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);
            CHECK_REGISTER_VALUE(pins, CH8_CSR, CH1_CSR_I_RANGE, CH1_CSR_I_RANGE_OFFSET, 0x001);

            CHECK_REGISTER_VALUE(pins, PAR_CSR_1, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_2, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_3, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_4, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_5, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_6, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_7, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            CHECK_REGISTER_VALUE(pins, PAR_CSR_8, PAR_CSR_1_MRANGE, PAR_CSR_1_MRANGE_OFFSET, 0x0001);
            break;
    }

    VERBOSE(VI.SetMeasureSamples(pins, 17));

    switch (gangMultiplier)
    {
        case 1:
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_5, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_6, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_7, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_8, 0xFFFF, 0, 1);

            break;
        case 2:
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_5, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_6, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_7, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_8, 0xFFFF, 0, 1);

            break;
        case 3:
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_5, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_6, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_7, 0xFFFF, 0, 1);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_8, 0xFFFF, 0, 1);

            break;
        case 4:
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_1, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_2, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_3, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_4, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_5, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_6, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_7, 0xFFFF, 0, 17);
            CHECK_REGISTER_VALUE(pins, PAR_NUM_SAMPLES_8, 0xFFFF, 0, 17);
            break;
    }

    BREAKPOINT("AfterTest", 0);

    VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_START);
    VI.DisconnectMeasureTrigger(pin1, VI_TRIGGER_STEP);
    VI.Initialize(pins);
}



////////////////////////////////////////////////////////////////////////////////
//
TEST (Composite)
{

    PrintTestName()
    ;

    int gangMultiplier = IntS("DynamicGangMultiplier");

    PinML pin1("pin1");
    PinML pin2("pin2");
    PinML pin3("pin3");
    PinML pin4("pin4");

    CHECK(pin1.Valid());
    CHECK(pin2.Valid());
    CHECK(pin3.Valid());
    CHECK(pin4.Valid());

    PinML pins("allPins");
    CHECK(pins.Valid());

    ChickletOn(pins);
    VERBOSE(VI.Initialize(pins));

    bool result = true;

    StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
    pins = pin1;
    int  numPins = pins.GetNumPins();


    if (ActiveAdapterName == "AdapterBoard1")
    {
        VI.SetConfigIndependent(pin1);
        VERBOSE(VI.SetConfig(pin1, 8.0, 2.0 * gangMultiplier));
    }
    else if (ActiveAdapterName == "AdapterBoard2")
    {
        gangMultiplier = 2;
    }
    else if (ActiveAdapterName == "AdapterBoard3")
    {
        gangMultiplier = 3;
    }
    else if (ActiveAdapterName == "AdapterBoard4")
    {
        gangMultiplier = 4;
    }

    // Test 1. Checks that ReadMeasure flushes FIFO in all slave pins.
    // In a case if readMeasure(MV2) does leave results on slave pins, readMeasure(MI2) will fail.
    // startMeasure(MI1)
    // startMeasure(MV1)
    // startMeasure(MI2)
    // readMeasure(MI1)
    // readMeasure(MV2)
    // readMeasure(MI2)
    {
        int numSamples = 8;
        double forceV =  4;
        FloatM1D expectV(numPins, forceV);
        FloatM1D expectI(numPins, forceV / 280 * gangMultiplier);
        FloatM1D measure;
        BoolM1D timeout;
        double accuracy = 0.1;
        bool pass;


        VERBOSE(VI.SetInvalidMeasureValue(pins, -NAN));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));


        VERBOSE(VI.SetClampsV(pins, 16.0, -2.0));
        VERBOSE(VI.SetClampsI(pins, 1.0, -1.0));
        VERBOSE(VI.ForceV(pins, 4.0, 8.0));
        VERBOSE(TIME.Wait(0.01));

        VI.ReadAlarms(pins);
        VERBOSE_CHECK(checkEqual(pins, 0, VI.ReadAlarms(pins)));

        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.SetMeasureSamples(pins, numSamples));
        VERBOSE(VI.SetMeasureVRange(pins, 8.0));

        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
        VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
        result &= pass;

        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE));
        VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
        result &= pass;

        VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
        VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
        result &= pass;

        VERBOSE(VI.ReadMeasureAverage(pins, measure, expectI));
        VERBOSE_CHECK(pass = checkClose(pins, expectI, measure, expectI * accuracy));
        result &= pass;

        VERBOSE(VI.ReadMeasureAverage(pins, measure, expectV));
        VERBOSE_CHECK(pass = checkClose(pins, expectV, measure, expectV * accuracy));
        result &= pass;

        VERBOSE(VI.ReadMeasureAverage(pins, measure, expectI));
        VERBOSE_CHECK(pass = checkClose(pins, expectI, measure, expectI * accuracy));
        result &= pass;
    }

    // Test 2 interleaved start/read
    {
        int numSamples = 8;
        FloatM1D measure;
        BoolM1D timeout;
        double accuracy = 0.1;
        bool pass;

        VERBOSE(VI.SetInvalidMeasureValue(pins, -NAN));
        VERBOSE(VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL));
        VERBOSE(VI.ConnectDZ(pins, VI_MODE_LOCAL));
        VERBOSE(VI.Gate(pins, VI_GATE_ON));

        VERBOSE(VI.SetClampsV(pins, 16.0, -2.0));
        VERBOSE(VI.SetClampsI(pins, 1.0, -1.0));

        VERBOSE(VI.ClearMeasurements(pins));
        VERBOSE(VI.SetMeasureSamples(pins, numSamples));
        VERBOSE(VI.SetMeasureVRange(pins, 8.0));

        // startMeasure(M1)
        // startMeasure(M2)
        // ReadMeasure(M1)
        {
            VERBOSE(VI.ForceV(pins, 4.0, 8.0));
            VERBOSE(TIME.Wait(0.01));

            FloatM1D expectV(numPins, 4.0);
            FloatM1D expectI(numPins, 4.0 / 280 * gangMultiplier);

            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
            VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
            result &= pass;

            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_V, VI_MEASURE_AVERAGE));
            VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
            result &= pass;

            VERBOSE(VI.ReadMeasureAverage(pins, measure, expectI));
            VERBOSE_CHECK(pass = checkClose(pins, expectI, measure, expectI * accuracy));
            result &= pass;
        }

        // startMeasure(M3)
        // ReadMeasure(M2)
        // ReadMeasure(M3)
        {
            VERBOSE(VI.ForceV(pins, 3.0, 8.0));
            VERBOSE(TIME.Wait(0.01));

            FloatM1D expectV(numPins, 4.0);
            FloatM1D expectI(numPins, 3.0 / 280 * gangMultiplier);

            VERBOSE(VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_AVERAGE));
            VERBOSE_CHECK(pass = checkEqual(pins, false, VI.Wait(pins)));
            result &= pass;

            VERBOSE(VI.ReadMeasureAverage(pins, measure, expectV));
            VERBOSE_CHECK(pass = checkClose(pins, expectV, measure, expectV * accuracy));
            result &= pass;

            VERBOSE(VI.ReadMeasureAverage(pins, measure, expectI));
            VERBOSE_CHECK(pass = checkClose(pins, expectI, measure, expectI * accuracy));
            result &= pass;
        }
    }


    BREAKPOINT("AfterTest", result);
    VERBOSE(VI.Initialize(pins));
    ChickletOff(pins);
}
