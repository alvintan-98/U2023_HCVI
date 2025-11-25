/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/
#pragma once
#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif
#include <EVO_SyncReference.hxx>

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "utl_PinML.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

namespace
{
//nans have odd behavior - nans is not equal to anything, including themselfs
double isNan(double x)
{
    return x!=x;
}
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
static string stringVar(const char* name)
{
    string result("");
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_STRING)
        {
            result = string(expr.GetStringValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
static bool boolVar(const char* name)
{
    bool result = true;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_BOOL)
        {
            result = bool(expr.GetBoolValue()[*ActiveSites.Begin()]);
        }
    }
    return result;
}

////////////////////////////////////////////////////////////////////////////////
static int32_t intVar(const char* name)
{
    int result = 0;
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_INT)
        {
            result = int32_t(expr.GetIntValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
int32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    int32_t verboseLevel = intVar("Verbose");

    if (tmp)
        verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));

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

//------------------------------------------------------------------------------
bool isHUT()
{
    return UTL::SYS.GetProgramFileName().Length() != 0;
}

////////////////////////////////////////////////////////////////////////////////

static bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
#if 0
#define VERBOSE
#define NEGATIVE
#define VERBOSE_CHECK
#undef  CHECK
#define CHECK

#else
#if 0
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)
#endif
#define VERBOSE(text) \
        if (verboseLevel() >=3) \
            printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;

#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                printf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            CHECK(text);\
        } while (0)

////////////////////////////////////////////////////////////////////////////////
//  The NEGATIVE macro is useful for qualifying error messages.
//  When environment variable LTX_UT_ERROR_HANDLER is set to Learn the macro prints
//  out its argument before it's execution.
//  for example: the line
//      NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING));
// produces output:
//
//  xxLIB.cpp:1124: error: VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING)
//
//  Warning: Property not found
//  Property: Guard Disconnect Mode
//  Driver:  xxx

#define NEGATIVE(text) \
    do \
    {\
        if (isLearnMode()) \
            printf("\n%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

#endif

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
    else if (boolVar("CompaundBreakpoins"))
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
//
class PrologueEpilogue
{
public:
    ////////////////////////////////////////////////////////////////////////////////
    PrologueEpilogue(bool isMultiThread, string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
//        cout << "================================================================" << std::endl;

        if (1 || boolVar(mTestName.c_str()))
        {
            mEnabled = true;
            if (isMultiThread)
                cout << "VI." << mTestName << " Multi-threaded" << std::endl;
            else
                cout << "VI." << mTestName << " Single-threaded" << std::endl;
        }
        else
        {
//            mEnabled = false;
//            cout << "TEST(" << mTestName << "):" << mLineNo << " skipping" << std::endl;
        }
    }

    ~PrologueEpilogue()
    {
        if (mEnabled)
        {
//            cout << "TEST(" << mTestName << "):" << mLineNo << " end" << std::endl;
//            cout << endl;
        }
    }

public:
    bool mEnabled;
    std::string mFileName;
    uint32_t mLineNo;
    std::string mTestName;
};

//------------------------------------------------------------------------------
#define PrintTestName(isMultiThread); \
    PrologueEpilogue prologueEpilogue(isMultiThread, __FILE__, __LINE__, __CLASS_NAME__); \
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
        if (isHUT() && boolVar("BusTracer"))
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
        if (isHUT() && mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
        }
    }
};

static BusTracer busTracer;

////////////////////////////////////////////////////////////////////////////////
//
static string getResourceName(PinM pin, SITE siteNo)
{
    return (const char*) UTL_GetInternalPinML(PinML(pin)).GetPinRec(siteNo, 0).GetResourceName();
}


////////////////////////////////////////////////////////////////////////////////
//
#if 0
void displayPins(PinML pinML, Sites sites = LoadedSites)
{

    printf("%14s,", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s_%-3d,", "SITE", siteNo);
    }

    printf("\n");
    printf("%14s,", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%14s-%-3s,", "------,", "---,");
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

            printf("%14s,", s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(siteNo, 0);

                printf("%16s, (%3d,%3d),", UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("digital")->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()), pinSrec.GetBoardSlot(), pinSrec.GetBoardChannel());

//                printf("Slot%d_%d", UTL_GetInternalPinML(PinML(pinM)).GetPinRec(siteNo, 0).GetBoardSlot() ,UTL_GetInternalPinML(PinML(pinM)).GetPinRec(siteNo, 0).GetBoardChannel());
            }
            printf("\n");
        }
    }
    printf("\n");
}
#else

////////////////////////////////////////////////////////////////////////////////
//
void displayPins(PinML pinML, Sites sites = LoadedSites, bool nullPins = false)
{

    printf("%14s,", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s_%-3d,", "SITE", siteNo);
    }

    printf("\n");
    printf("%14s,", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%16s-%-3s,", "------", "---");
    }
    printf("\n");

    uint32_t numPins = pinML.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        stringstream s;
        PinM pinM = pinML[pinNo];
        utl_IPinML iPinM = UTL_GetInternalPinML(pinM);

        if (!nullPins && iPinM.GetPinRec(SITE_1, 0).Valid())
        {
            s << pinM.GetName();

            printf("%14s,", s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(siteNo, 0);

                if (pinSrec.Valid())  printf("%20s,", (const char*) pinSrec.GetResourceName());
                else  printf("%20s,", "null");
            }
            printf("\n");
        }
    }
    printf("\n");
}

#endif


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

                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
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

//------------------------------------------------------------------------------
static bool checkEqual(PinM pin, int expected, BoolM actual)
{
    return checkEqual(PinML(pin), BoolM1D(1, expected), BoolM1D(1, actual));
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

                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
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

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, int expected, UnsignedM actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), UnsignedM1D(pins.GetNumPins(), actual));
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
                    printf("%4d %-12s%-15s%6d%14d%14d%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, actual[siteNo][pinNo], expected[siteNo][pinNo], result);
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

                    if (!isNan(lo) || !isNan(val))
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
                        bool result = true;

                        if (!isNan(lo) || !isNan(val))
                            result = (lo <= val) && (val <= hi);
                        const char* textResult = passFail[result];

                        printf("    %-12s%-15s%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], textResult);
                    }

                }
                if (numPins > 1) printf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
        }
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinM pin, FloatM expected, FloatM measure, double tolerance)
{
    return checkClose(PinML(pin), FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, double expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, double expected, FloatM measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), FloatM1D(pins.GetNumPins(), measure), FloatM1D(pins.GetNumPins(), tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinM pin, double expected, FloatM measure, double tolerance)
{
    return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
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

                        if (!isNan(lo) || !isNan(val))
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
                            int result = true;
                            if (!isNan(lo) || !isNan(val))
                                result = (lo <= val) && (val <= hi);

                            const char* textResult = passFail[result];

                            printf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, sampleNo, val, expected[siteNo][pinNo][sampleNo],
                                   tolerance[siteNo][pinNo][sampleNo],
                                   textResult);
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
//
static bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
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
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                        if (!isNan(lo) || !isNan(val))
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
                            double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                            double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                            const char* passFail[] = { "*F*", " P " };

                            bool result = true;
                            if (!isNan(lo) || !isNan(val))
                                result = (lo <= val) && (val <= hi);
                            const char* textResult = passFail[result];

                            printf("    %-12s%-15s%6d%6d%14.6g%14.6g%10.2e%6s\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, sampleNo, val, expected[siteNo][pinNo],
                                   tolerance[siteNo][pinNo],
                                   textResult);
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

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
{
    int numSamples = actual.GetSize(1);
    return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(PinML pins, double expected, FloatM2D actual, double tolerance)
{
    int numSamples = actual.GetSize(1);
    return checkClose(pins, FloatM2D(pins.GetNumPins(), numSamples, expected), actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
static bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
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
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t value = (reg.read(regNo) & mask) >> offset;
                uint32_t expectedValue = expectedValues[siteNo][pinSrec.GetPinIndex()];

                //if (!isSim())
                pass = (value == expectedValue);

                const char* passFail[] = { "*F*", " P " };

                if (!pass || verboseLevel() >= 4)
                {
                    if (printHeader)
                    {
                        printf("%8s %-14s %-16s %10s %6s %10s %10s %6s\n", "pin", "resource", "register", "mask", "shift", "actual", "expected", "P/F");
                        printf("%8s %-14s %-16s %10s %6s %10s %10s %6s\n", "---", "--------", "--------", "----", "-----", "------", "--------", "---");
                        printHeader = false;
                    }
                    printf("%8s %-14s %-16s 0x%08x %6d 0x%08x 0x%08x %6s\n", (const char*) pinSrec.GetPinName(), (const char*) pinSrec.GetResourceName(), regName, mask, offset, value, expectedValue, passFail[pass]);
                }
            }

        }
    }
    if (!printHeader)
        printf("\n");
    return pass;
}

//------------------------------------------------------------------------------
static bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
{
    return checkRegister(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
}

//------------------------------------------------------------------------------
#define  CHECK_REGISTER(pins,reg,mask,offset,expected) CHECK(checkRegister(pins, #reg,reg, mask, offset, expected))

////////////////////////////////////////////////////////////////////////////////
static UnsignedM1D regRead(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset)
{
    bool pass = true;
    bool printHeader = true;

    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    UnsignedM1D value(pinML.GetNumPins(), -1);
    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                value[siteNo][pinNo] = (reg.read(regNo) & mask) >> offset;
            }

        }
    }
    return value;
}

////////////////////////////////////////////////////////////////////////////////
static void regWrite(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D value)
{
    bool pass = true;
    bool printHeader = true;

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
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                reg.write(regNo, (value[siteNo][pinNo] << offset) & mask);
            }

        }
    }
}

////////////////////////////////////////////////////////////////////////////////
static void regWrite(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t value)
{
    regWrite(pinML, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), value));
}

static bool checkEqual(PinML pins, TMResultM1D expectedM1D, TMResultM1D actualM1D)
{
    bool result = expectedM1D == actualM1D;

    if (!result || verboseLevel() >= 4)
    {
        uint32_t numPins = pins.GetNumPins();
        dprintf("%4s %-12s%-15s%6s %10s %10s\n", "No", "pin", "resource", "site", "expected", "actual");
        dprintf("%4s %-12s%-15s%6s %10s %10s\n", "----", "----------", "--------------", "----", "----------", "----------");

        const char* enumToText[] = { "TM_PASS", "TM_FAIL", "TM_NOTEST", "TM_PARAM_FAIL", "TM_REPAIRABLE", "TM_TIMEOUT" };

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                TM_RESULT expected = expectedM1D[siteNo][pinNo];
                TM_RESULT actual = actualM1D[siteNo][pinNo];
                const char* expectedText = "INVALID";
                const char* actualText = "INVALID";
                if (expected <= TM_TIMEOUT) expectedText = expected[enumToText];
                if (actual <= TM_TIMEOUT) actualText = actual[enumToText];

                dprintf("%4d %-12s%-15s%6d %10s %10s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, expectedText, actualText);
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1) dprintf("\n");
    }

    return result;
}

static bool checkEqual(PinML pins, TM_RESULT expected, TMResultM1D actualM1D)
{
    return checkEqual(pins, TMResultM1D(pins.GetNumPins(), expected), actualM1D);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
// dumps IntM1D in more readable form than cout<< IntM1D
static void dump(PinML pins, TMResultM1D value)
{
    uint32_t numPins = pins.GetNumPins();
    dprintf("%4s %-12s%-15s%6s %10s\n", "No", "pin", "resource", "site", "value");
    dprintf("%4s %-12s%-15s%6s %10s\n", "----", "----------", "--------------", "----", "----------");

    const char* enumToText[] = { "TM_PASS", "TM_FAIL", "TM_NOTEST", "TM_PARAM_FAIL", "TM_REPAIRABLE", "TM_TIMEOUT" };

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            TM_RESULT val = value[siteNo][pinNo];
            const char* text = "INVALID";
            if (val <= TM_TIMEOUT) text = val[enumToText];

            dprintf("%4d %-12s%-15s%6d %10s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, text);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
static void dump(PinML pins, FloatM2D samples)
{

    uint32_t numPins = pins.GetNumPins();
    int numSamples = samples.GetSize(1);

    if (numPins)
    {
        printf("    %-12s%-15s%6s %6s%14s\n", "pin", "resource", "site", "sample", "value");
        printf("    %-12s%-15s%6s %6s%14s\n", "----------", "--------------", "----", "------", "--------");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        double val = samples[siteNo][pinNo][sampleNo];

                        printf("    %-12s%-15s%6d %6d%14.6g\n", (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, sampleNo, val);
                    }
                    if (numSamples > 1) printf("\n");
                }
            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1 && ActiveSites.GetNumSites() > 1) printf("\n");
    }
}

// dumps FloatM1D in more readable form than cout<< FloatM1D
static void dump(PinML pins, FloatM1D value)
{
    uint32_t numPins = pins.GetNumPins();
    dprintf("%4s %-12s%-15s%6s%14s\n", "No", "pin", "resource", "site", "value");
    dprintf("%4s %-12s%-15s%6s%14s\n", "----", "----------", "--------------", "----", "--------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double val = value[siteNo][pinNo];

            dprintf("%4d %-12s%-15s%6d%14.6g\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, val);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
// dumps IntM1D in more readable form than cout<< IntM1D
static void dump(PinML pins, IntM1D value)
{
    uint32_t numPins = pins.GetNumPins();
    dprintf("%4s %-12s%-15s%6s%27s\n", "No", "pin", "resource", "site", "value");
    dprintf("%4s %-12s%-15s%6s%27s\n", "----", "----------", "--------------", "----", "---------- --------------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int val = value[siteNo][pinNo];

            dprintf("%4d %-12s%-15s%6d  %10d ( 0x%08x ) \n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, val, val);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
// dumps IntM1D in more readable form than cout<< IntM1D
static void dump(PinML pins, UnsignedM1D value)
{
    uint32_t numPins = pins.GetNumPins();
    dprintf("%4s %-12s%-15s%6s%27s\n", "No", "pin", "resource", "site", "value");
    dprintf("%4s %-12s%-15s%6s%27s\n", "----", "----------", "--------------", "----", "---------- --------------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            int val = value[siteNo][pinNo];

            dprintf("%4d %-12s%-15s%6d  %10u ( 0x%08x ) \n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, val, val);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

//------------------------------------------------------------------------------
#define DUMP(pins,var) \
    do \
    { \
        if (verboseLevel() >=3) \
        {\
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #var); \
            dump(pins, var);\
        }\
    } while (0)

//------------------------------------------------------------------------------
#define DUMP1(pins,var) \
    do \
    { \
        if (verboseLevel() >=1) \
        {\
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #var); \
            dump(pins, var);\
        }\
    } while (0)

//------------------------------------------------------------------------------
#define DUMP2(pins,var) \
    do \
    { \
        if (verboseLevel() >=2) \
        {\
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #var); \
            dump(pins, var);\
        }\
    } while (0)


////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_CLOSE. Prints results in more readable form than CHECK_CLOSE. Returns true/false.
static bool checkClose(FloatM expected, FloatM actual, FloatM tolerance)
{
    bool pass = true;
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        double val = actual[siteNo];
        double lo = expected[siteNo] - tolerance[siteNo];
        double hi = expected[siteNo] + tolerance[siteNo];
        if (!isNan(lo) || !isNan(val))
            pass = pass && (lo <= val) && (val <= hi);
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%6s%14s%14s%10s%6s\n", "site", "actual", "expected", "+/-", "P/F");
        printf("%6s%14s%14s%10s%6s\n", "----", "--------", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            double val = actual[siteNo];
            double lo = expected[siteNo] - tolerance[siteNo];
            double hi = expected[siteNo] + tolerance[siteNo];

            const char* passFail[] = { "*F*", " P " };
            bool result = true;
            if (!isNan(lo) || !isNan(val))
                result = (lo <= val) && (val <= hi);

            const char* textResult = passFail[result];

            printf("%6d%14.6g%14.6g%10.3e%6s\n", siteNo, (double) val, (double) expected[siteNo], (double) tolerance[siteNo], textResult);
        }
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkClose(double expected, FloatM measure, double tolerance)
{
    return checkClose(FloatM(expected), measure, FloatM(tolerance));
}

//------------------------------------------------------------------------------
static bool checkClose(double expected, FloatS measure, double tolerance)
{
    return checkClose(FloatM(expected), FloatM(measure), FloatM(tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(UnsignedM expected, UnsignedM actual)
{
    bool pass = true;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();
        pass = pass && (actual[siteNo] == expected[siteNo]);
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%6s%14s%14s%6s\n", "site", "actual", "expected", "P/F");
        printf("%6s%14s%14s%6s\n", "----", "--------", "--------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            const char* passFail[] = { "*F*", " P " };

            const char* result = passFail[actual[siteNo] == expected[siteNo]];

            printf("%6d%14d%14d%6s\n", siteNo, (int) actual[siteNo], (int) expected[siteNo], result);
        }
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(int expected, UnsignedM actual)
{
    return checkEqual(UnsignedM(expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VIForceTypeM1D expected, VIForceTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%14s%14s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* forceType[] = { "VI_FORCE_V", "VI_FORCE_I", "VI_FORCE_R" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%14s%14s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, forceType[actual[siteNo][pinNo]], forceType[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_FORCE_TYPE expected, VIForceTypeM1D actual)
{
    return checkEqual(pins, VIForceTypeM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIConnectPathM1D expected, VIConnectPathM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viConnectPath[] = { "VI_TO_DUT", "VI_TO_ABUS", "VI_LOOPBACK", "VI_DISCONNECTED" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, viConnectPath[actual[siteNo][pinNo]], viConnectPath[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONNECT_PATH expected, VIConnectPathM1D actual)
{
    return checkEqual(pins, VIConnectPathM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONNECT_PATH expected, VIConnectPathM actual)
{
    return checkEqual(pins, VIConnectPathM1D(pins.GetNumPins(), expected), VIConnectPathM1D(pins.GetNumPins(), actual));
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VISwitchModeM1D expected, VISwitchModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viSwitchMode[] = { "VI_SWITCH_AUTO", "VI_SWITCH_HOT", };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, viSwitchMode[actual[siteNo][pinNo]], viSwitchMode[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, UTL::VI_SWITCH_MODE expected, VISwitchModeM1D actual)
{
    return checkEqual(pins, VISwitchModeM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinM pin, UTL::VI_SWITCH_MODE expected, VISwitchModeM actual)
{
    return checkEqual(PinML(pin), VISwitchModeM1D(1, expected), VISwitchModeM1D(1, actual));
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIGateStateM1D expected, VIGateStateM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%16s%16s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* viGateState[] = { "VI_GATE_ON", "VI_GATE_OFF_LOZ", "VI_GATE_OFF_HIZ", };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%16s%16s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, viGateState[actual[siteNo][pinNo]], viGateState[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_GATE_STATE expected, VIGateStateM1D actual)
{
    return checkEqual(pins, VIGateStateM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinM pin, VI_GATE_STATE expected, VIGateStateM actual)
{
    return checkEqual(PinML(pin), VIGateStateM1D(1, expected), VIGateStateM1D(1, actual));
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(PinML pins, VIConnectModeM1D expected, VIConnectModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_MODE_LOCAL", "VI_MODE_REMOTE", "VI_MODE_REMOTE_HIZ", "VI_MODE_VM", "VI_MODE_THROUGH" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONNECT_MODE expected, VIConnectModeM1D actual)
{
    return checkEqual(pins, VIConnectModeM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinM pin, VI_CONNECT_MODE expected, VIConnectModeM actual)
{
    return checkEqual(PinML(pin), VIConnectModeM1D(1, expected), VIConnectModeM1D(1, actual));
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIConfigModeM1D expected, VIConfigModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_CONFIG_PULSED", "VI_CONFIG_CONTINUOUS" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_CONFIG_MODE expected, VIConfigModeM1D actual)
{
    return checkEqual(pins, VIConfigModeM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIAccuracyM1D expected, VIAccuracyM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_ACCURACY_HIGH", "VI_ACCURACY_LOW" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_ACCURACY_MODE expected, VIAccuracyM1D actual)
{
    return checkEqual(pins, VIAccuracyM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinM pin, VI_ACCURACY_MODE expected, VIAccuracyM actual)
{
    return checkEqual(PinML(pin), VIAccuracyM1D(1, expected), VIAccuracyM1D(1, actual));
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIGateModeM1D expected, VIGateModeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%24s%24s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%24s%24s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_GATE_AUTO_OFF", "VI_GATE_NO_AUTO_OFF", "VI_GATE_TRIGGERED" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%24s%24s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_GATE_MODE expected, VIGateModeM1D actual)
{
    return checkEqual(pins, VIGateModeM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, ConnectStateM1D expected, ConnectStateM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "CONNECT_OFF", "CONNECT_ON" };

                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, CONNECT_STATE expected, ConnectStateM1D actual)
{
    return checkEqual(pins, ConnectStateM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VICompensationTypeM1D expected, VICompensationTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%24s%24s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%24s%24s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_COMP_MIN_RISE_TIME", "VI_COMP_MIN_SETTLING_TIME", "VI_COMP_MIN_OVERSHOOT", "VI_COMP_MIN_RESISTANCE" };
                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];

                printf("%4d %-12s%-15s%6d%24s%24s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_COMPENSATION_TYPE expected, VICompensationTypeM1D actual)
{
    return checkEqual(pins, VICompensationTypeM1D(pins.GetNumPins(), expected), actual);
}

//////////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(PinML pins, VIFilterTypeM1D expected, VIFilterTypeM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            pass = pass && (expected[siteNo][pinNo] == actual[siteNo][pinNo]);
        }
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {

        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "No", "pin", "resource", "site", "actual", "expected", "P/F");
        printf("%4s %-12s%-15s%6s%18s%18s%6s\n", "----", "----------", "--------------", "----", "-------", "---------", "----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                const char* passFail[] = { "*F*", " P " };
                const char* paramName[] = { "VI_FILTER_BYPASS", "VI_FILTER_LOW_PASS" };
                const char* result = passFail[expected[siteNo][pinNo] == actual[siteNo][pinNo]];
                printf("%4d %-12s%-15s%6d%18s%18s%6s\n", pinNo, (const char*) pins[pinNo].GetName(), getResourceName(pins[pinNo], siteNo).c_str(), siteNo, paramName[actual[siteNo][pinNo]], paramName[expected[siteNo][pinNo]], result);

            }
            if (numPins > 1) printf("\n");
        }
        if (numPins == 1) printf("\n");
    }
    return pass;
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_FILTER_TYPE expected, VIFilterTypeM1D actual)
{
    return checkEqual(pins, VIFilterTypeM1D(pins.GetNumPins(), expected), actual);
}

//------------------------------------------------------------------------------
static bool checkEqual(PinML pins, VI_FILTER_TYPE expected, VIFilterTypeM actual)
{
    return checkEqual(pins, VIFilterTypeM1D(pins.GetNumPins(), expected), VIFilterTypeM1D(pins.GetNumPins(), actual));
}

////////////////////////////////////////////////////////////////////////////////
// Analog of CHECK_EQUAL. Prints results in more readable form than CHECK_EQUAL. Returns true/false.
static bool checkEqual(MeasureMethodS expected, MeasureMethodS actual)
{
    bool pass = expected == actual;
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%18s%18s%6s\n", "actual", "expected", "P/F");
        printf("%18s%18s%6s\n", "-------", "---------", "----");

        const char* passFail[] = { "*F*", " P " };
        const char* name[] = { "MEASURE_PARALLEL", "MEASURE_SERIAL" };

        const char* result = passFail[pass];

        printf("%18s%18s%6s\n", name[actual], name[expected], result);
    }
    return pass;
}

static bool checkEqual(UTL::MEASURE_METHOD expected, MeasureMethodS actual)
{
    return checkEqual(MeasureMethodS(expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(set<string>& expectedSet, StringS1D actual)
{
    bool pass = true;
    set<string> actualSet;
    int size = 0;

    for (RStringS1DIter it = actual.Begin(); !it.End(); ++it)
    {
        actualSet.insert(string(*it));
    }

    size = max(expectedSet.size(), actualSet.size());

    pass = actualSet == expectedSet;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        printf("%18s%18s\n", "actual", "expected");
        printf("%18s%18s\n", "-------", "---------");

        set<string>::iterator actualIt = actualSet.begin();
        set<string>::iterator expectedIt = expectedSet.begin();
        for (; expectedIt != expectedSet.end() || actualIt != actualSet.end();)
        {
            string expected = "";
            string actual = "";

            if (expectedIt != expectedSet.end()) expected = *expectedIt++;
            if (actualIt != actualSet.end()) actual = *actualIt++;

            printf("%18s%18s\n", actual.c_str(), expected.c_str());

        }
    }
    return pass;
}

//static bool checkEqual(const char * expected[], StringS1D actual)
//{
//    set<string> expectedSet = expected;
//    return  checkEqual(expectedSet, actual);
//}

}
