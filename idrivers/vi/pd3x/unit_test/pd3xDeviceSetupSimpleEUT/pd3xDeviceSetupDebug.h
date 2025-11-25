#pragma once

#include <RunTimeData.hxx>
#include <UnisonDriver.h>
#include <dev/unit_test/UTL_UnitTestUtilities.h>
#include <testerbus/hwaccess/HWContext.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/resource/Resource.h>
#include <testerbus/manager/ThreadInfo.h>
#include <unit_test/LtxUtso.h>
#include <tuple>
#include <vector>
#include <map>
#include <ostream>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

namespace
{

enum
{
    DISPLAY_FORMAT_DEFAULT,
    DISPLAY_FORMAT_COMMA_SEPARATED
};

////////////////////////////////////////////////////////////////////////////////
//  The NEGATIVE macro is useful for qualifying error messages.
//  When environment variable LTX_UT_ERROR_HANDLER is set to Learn the macro prints
//  out its argument before it's execution.
//  for example: the file xxLIB.cpp line
//      NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING));
// produces output:
//
//  xxLIB.cpp:1124: error: VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING) following by
//
//  Warning: Property not found
//  Property: Guard Disconnect Mode
//  Driver:  xx

#define NEGATIVE(text) \
    do \
    {\
        if (isLearnMode()) \
            dprintf("\n%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel() >=3) \
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(result);\
            BREAKPOINT("OnFail", result); \
        } while (0)

#define VERBOSE_CHECK_TRUE(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(result);\
            BREAKPOINT("OnFail", result); \
        } while (0)

#define VERBOSE_CHECK_FALSE(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(!result);\
            BREAKPOINT("OnFail", !result); \
        } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define DUMP_1(var) \
    do \
    { \
        dprintf("%s:%d: info: DUMP(%s)\n", __FILE__, __LINE__, #var); \
        dump(var); \
    } while (0)

#define DUMP_2(pins,var) \
    do \
    { \
        dprintf("%s:%d: info: DUMP(%s, %s)\n", __FILE__, __LINE__, #pins, #var); \
        dump(pins, var); \
    } while (0)

#define DUMP_(_1, _2,  N, ...) N
#define DUMP(...) DUMP_(__VA_ARGS__, DUMP_2, DUMP_1)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////
//
#define dout  if (verboseLevel()>= 1) cout
#define derr  if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "


#define DOUT_1(v1) \
            do \
            { \
                dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1 <<" = " << (v1) << endl; \
            } while (0)

#define DOUT_2(v1,v2) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) << endl; \
            } while (0)

#define DOUT_3(v1,v2,v3) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) << endl; \
            } while (0)

#define DOUT_4(v1,v2,v3,v4) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) << endl; \
            } while (0)

#define DOUT_5(v1,v2,v3,v4,v5) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) << endl; \
            } while (0)

#define DOUT_6(v1,v2,v3,v4,v5,v6) \
            do \
            { \
               dout<< __FILE__<<":"<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) <<", "<< #v6 <<" = "<< (v6) << endl; \
            } while (0)

#define DOUT_7(v1,v2,v3,v4,v5,v6,v7) \
            do \
            { \
               dout<< __FILE__<<" "<<__LINE__<<": " <<"info: "<< #v1<<" = "<< (v1) <<", "<< #v2<<" = "<< (v2) <<", "<< #v3<<" = "<< (v3) <<", "<< #v4 <<" = "<< (v4) <<", "<< #v5 <<" = "<< (v5) <<", "<< #v6 <<" = "<< (v6) <<", "<< #v7 <<" = "<< (v7) << endl; \
            } while (0)

#define DOUT_(_1, _2, _3, _4, _5, _6, _7,  N, ...) N

#define DOUT(...) DOUT_(__VA_ARGS__,DOUT_7,DOUT_6,DOUT_5,DOUT_4,DOUT_3,DOUT_2,DOUT_1)(__VA_ARGS__)

#define DTRACE() if (1) cout<< __FILE__<<":"<<__LINE__<<": "<<"info: "<<__FUNCTION__<<endl

#define SOUT(os,v1) \
        return os<< #v1 <<" = " << (v1) << endl




////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK_EQUAL_3(pins, expected, actual) \
    do \
    { \
        VERBOSE_CHECK_TRUE(checkEqual(pins, expected, actual));\
    }   while(0)

#define VERBOSE_CHECK_EQUAL_2(expected, actual) \
    do \
    { \
        VERBOSE_CHECK_TRUE(checkEqual(expected, actual));\
    }   while(0)

#define VERBOSE_CHECK_EQUAL_(_1, _2, _3, N, ...) N
#define VERBOSE_CHECK_EQUAL(...) VERBOSE_CHECK_EQUAL_(__VA_ARGS__, VERBOSE_CHECK_EQUAL_3, VERBOSE_CHECK_EQUAL_2)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK_CLOSE(pins,expected,actual,error) \
    do \
    { \
        VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
    }   while(0)

////////////////////////////////////////////////////////////////////////////////
//
bool isSim()
{
    return LTXC::Core::TesterBusIf().isSimMode();
}

////////////////////////////////////////////////////////////////////////////////
//
bool isTester()
{
    return !(isSim());
}

////////////////////////////////////////////////////////////////////////////////
//
bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}

////////////////////////////////////////////////////////////////////////////////
//
bool isHUT()
{
    return UTL::SYS.GetProgramFileName().Length() != 0;
}

////////////////////////////////////////////////////////////////////////////////
//
bool isGcov()
{
    static const char *do_gcov = getenv("DO_GCOV");
    return do_gcov != 0;
}

////////////////////////////////////////////////////////////////////////////////
//
bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
//
const char *passFail[] = { "*F*", " P " };

////////////////////////////////////////////////////////////////////////////////
// NAN has odd behavior - NAN is not equal to anything, including itself
bool isNan(double x)
{
    return x != x;
}

////////////////////////////////////////////////////////////////////////////////
//
std::string className(const std::string &prettyFunction)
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
string stringVar(const char *name, string result = "")
{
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
//
bool boolVar(const char *name, bool result = true)
{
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
//
int32_t intVar(const char *name, int result = 0)
{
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
double floatVar(const char *name, double result = 0)
{
    OpVar OpVar = OpVar::Find(name);
    if (OpVar.Valid())
    {
        const Expression expr = OpVar.GetContent();
        if (expr.GetType() == SV_FLOAT)
        {
            result = double(expr.GetFloatValue()[*ActiveSites.Begin()]);
        }
    }

    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
int32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    int32_t verboseLevel = intVar("Verbose", 1);

    if (tmp)
        verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));

    return verboseLevel;
}

////////////////////////////////////////////////////////////////////////////////
//
double guardBand()
{
    double value = floatVar("CHECK_CLOSE_GUARDBAND", 1.0);
    static char *tmp = getenv("CHECK_CLOSE_GUARDBAND");

    if (tmp)
        value = (double) atof(tmp);

    return value;
}

////////////////////////////////////////////////////////////////////////////////
//
void dprintf(const char *format, ...)
{
#if 0
    if (verboseLevel() >= 1)
    {
        va_list arglist;
        va_start(arglist, format);
        vprintf(format, arglist);
        va_end(arglist);
    }
#else
    if (verboseLevel() >= 1)
    {
        char s[1024];
        va_list arglist;
        va_start(arglist, format);
        int size = vsnprintf(s, 1024, format, arglist);
        cout << s;
        va_end(arglist);
    }

#endif
}

////////////////////////////////////////////////////////////////////////////////
//
void Breakpoint(const char *file, int line, const char *func, const char *label, bool passFlag)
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
    else if (boolVar("CompoundBreakpoins", true))
    {
        if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
        {
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
        else if (RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
    }
    else
    {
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

void Breakpoint(const char *file, int line, const char *func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

#define BREAKPOINT(name, passFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(),(name), passFlag)

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
string resourceName(PinM pin, SITE siteNo)
{
    return (const char*) pin.GetChannelName(siteNo);
}
////////////////////////////////////////////////////////////////////////////////
//
string pinName(PinM pin)
{
    return (const char*) (const char*) pin.GetName();
}

////////////////////////////////////////////////////////////////////////////////
//
size_t pinColumnWidthMax(PinML pins)
{
    size_t szMax = 4;

    for (uint32_t pinNo = 0; pinNo < pins.GetNumPins(); pinNo++)
    {
        szMax = max(szMax, pinName(pins[pinNo]).size());
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
size_t resourceColumnWidthMax(PinML pins, Sites sites = LoadedSites)
{
    size_t szMax = 9;
    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < pins.GetNumPins(); pinNo++)
        {
            szMax = max(szMax, resourceName(pins[pinNo], siteNo).size());
        }
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
size_t enumColumnWidthMax(EnumM1D<T> var)
{
    size_t szMax = 9;

    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t i = 0; i < var.GetSize(); i++)
        {
            szMax = max(szMax, strlen(strstr(var[i][siteNo].GetText(), "::") + 2));
        }
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
uint32_t enumColumnWidthMax(EnumS1D<T> var)
{
    uint32_t szMax = 9;

    for (uint32_t i = 0; i < var.GetSize(); i++)
    {
        szMax = max(szMax, strlen(strstr(var[i].GetText(), "::") + 2));
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
void displayPins(PinML pins, Sites sites = LoadedSites, char separator = ' ', bool displayNullPins = false)
{
    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins, sites);
    char format[64];
    snprintf(format, 64, "   %%-*s%c", separator);

    dprintf(format, pinColumnWidth, "Pin");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        stringstream s;
        s << "SITE_" << siteNo;
        dprintf(format, resourceColumnWidth, s.str().c_str());
    }

    dprintf("\n");
    dprintf(format, pinColumnWidth, "---");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        dprintf(format, resourceColumnWidth, "-------");
    }
    dprintf("\n");

    uint32_t numPins = pins.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        PinM pin = pins[pinNo];
        string pinName = (const char*) pin.GetName();
        if (displayNullPins or resourceName(pin, sites.Begin().GetValue()).size())
        {
            dprintf(format, pinColumnWidth, pinName.c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();
                dprintf(format, resourceColumnWidth, resourceName(pin, siteNo).c_str());
            }
            dprintf("\n");
        }
    }
    dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
class PrologueEpilogue
{
public:
    ////////////////////////////////////////////////////////////////////////////
    PrologueEpilogue(string fileName, uint32_t lineNo, string testName, int doNotSkipFlag)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (boolVar(mTestName.c_str(), true) && doNotSkipFlag)
        {
            mEnabled = true;
            cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << std::endl;
        }
        else
        {
            mEnabled = false;
            if (!boolVar(mTestName.c_str(), true))
            cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... The test is disabled." << std::endl;
            else
            cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... Test is skipped due to negative results of previous tests." << std::endl;
        }
    }

    ~PrologueEpilogue()
    {
        if (mEnabled)
        {
            cout << "TEST(" << mTestName << "):" << mLineNo << " end" << std::endl;
            cout << endl;
        }
    }

public:
    bool mEnabled;
    std::string mFileName;
    uint32_t mLineNo;
    std::string mTestName;
};

#define PrintTestName(); \
    PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, true); \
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
        if (isHUT() && boolVar("BusTracer", false))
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

BusTracer busTracer;

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                           BOOL                                              //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
void dump(ArrayOfBoolS values)
{
    const char *trueFalse[] = { "FASLE", "TRUE" };
    dprintf("   %4s%14s\n", "no", "   value");
    dprintf("   %4s%14s\n", "--", "--------");

    for (uint32_t sampleNo = 0; sampleNo < values.GetSize(); sampleNo++)
    {
        dprintf("   %7d%14s\n", sampleNo, trueFalse[(bool) values[sampleNo] != 0]);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, BoolM1D value)
{
    static const char *enumNames[] = { "FALSE", "TRUE" };

    uint32_t numPins = pins.GetNumPins();

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

    dprintf("   %-*s%5s %-*s %7s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "value");
    dprintf("   %-*s%5s %-*s %7s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("   %-*s%5d %-*s %7s\n",
                    pinColumnWidth,
                    (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    enumNames[value[siteNo][pinNo] != 0]);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinM pin, BoolM value)
{
    dump(pin, BoolM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
// BoolM1D
bool checkEqual(PinML pins, BoolM1D expected, BoolM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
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
        static const char *enumNames[] = { "FALSE", "TRUE" };

        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

        dprintf("   %-*s%5s %-*s%9s%9s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%9s%9s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];

                    dprintf("   %-*s%5d %-*s%9s%9s%5s\n",
                            pinColumnWidth,
                            (const char*) pins[pinNo].GetName(),
                            siteNo,
                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                            enumNames[actual[siteNo][pinNo]],
                            enumNames[expected[siteNo][pinNo]], passFail[result]);
                }
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1) dprintf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, bool expected, BoolM1D actual)
{
    return checkEqual(pins, BoolM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinM pin, bool expected, BoolM actual)
{
    return checkEqual(pin, expected, BoolM1D(1, actual));
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                                Int                                          //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, IntM1D value)
{
    uint32_t numPins = pins.GetNumPins();

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

    dprintf("   %-*s%5s %-*s%27s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "value");
    dprintf("   %-*s%5s %-*s%27s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "---------- --------------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            int val = value[siteNo][pinNo];

            dprintf("   %-*s%5d %-*s  %10d ( 0x%08x ) \n",
                    pinColumnWidth,
                    (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    val,
                    val);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinM pin, IntM value)
{
    dump((PinML) pin, IntM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, IntM1D expected, IntM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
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
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];
                    dprintf("   %-*s%5d %-*s%14d%14d%5s\n",
                            pinColumnWidth,
                            (const char*) pins[pinNo].GetName(),
                            siteNo,
                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                            actual[siteNo][pinNo],
                            expected[siteNo][pinNo], passFail[result]);
                }
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1) dprintf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, int32_t expected, IntM1D actual)
{
    return checkEqual(pins, IntM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, int32_t expected, IntM actual)
{
    return checkEqual(pins, expected, IntM1D(pins.GetNumPins(), actual));
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                                Unsigned                                     //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
void dump(ArrayOfUnsignedS values)
{
    dprintf("   %4s%14s\n", "no", "   value");
    dprintf("   %4s%14s\n", "--", "--------");

    for (uint32_t sampleNo = 0; sampleNo < values.GetSize(); sampleNo++)
    {
        dprintf("   %7d%14d\n", sampleNo, (int) values[sampleNo]);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, UnsignedM1D value)
{
    uint32_t numPins = pins.GetNumPins();

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

    dprintf("   %-*s%5s %-*s%27s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "value");
    dprintf("   %-*s%5s %-*s%27s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "---------- --------------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            int val = value[siteNo][pinNo];

            dprintf("   %-*s%5d %-*s  %10u ( 0x%08x ) \n",
                    pinColumnWidth,
                    (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    val,
                    val);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, UnsignedM2D samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.GetSize(1);
    if (numSamples > 100) numSamples = 100;

    if (numPins)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

        dprintf("   %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "value");
        dprintf("   %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        dprintf("   %-*s%5d %-*s%6d%14d\n",
                                pinColumnWidth,
                                (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                sampleNo,
                                samples[siteNo][pinNo][sampleNo]);
                    }
                    if (numSamples > 1) dprintf("\n");
                }
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinM pin, UnsignedM value)
{
    dump((PinML) pin, UnsignedM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = pass && (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
            }
        }
    }

    if (!pass || verboseLevel() >= 4)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];
                    dprintf("   %-*s%5d %-*s%14d%14d%5s\n",
                            pinColumnWidth,
                            (const char*) pins[pinNo].GetName(),
                            siteNo,
                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                            actual[siteNo][pinNo],
                            expected[siteNo][pinNo], passFail[result]);
                }
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1) dprintf("\n");
    }

    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, UnsignedM2D expected, UnsignedM2D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = expected.GetSize(1);

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        pass = pass && (actual[siteNo][pinNo][sampleNo] == expected[siteNo][pinNo][sampleNo]);
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

            dprintf("    %-*s%5s %-*s%7s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "P/F");
            dprintf("    %-*s%5s %-*s%7s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "----", "--------", "--------", "----");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            bool result = (actual[siteNo][pinNo][sampleNo] == expected[siteNo][pinNo][sampleNo]);
                            if (!result)
                                dprintf("    %-*s%5d %-*s%7d    0x%08X    0x%08X%5s\n",
                                        pinColumnWidth,
                                        (const char*) pins[pinNo].GetName(),
                                        siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo,
                                        actual[siteNo][pinNo][sampleNo],
                                        expected[siteNo][pinNo][sampleNo],
                                        passFail[result]
                                        );
                        }
                        if (numSamples > 1) dprintf("\n");
                    }
                }
                if (numPins > 1) dprintf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(UnsignedM expected, UnsignedM actual)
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
        dprintf("   %6s%14s%14s%6s\n", "site", "actual", "expected", "P/F");
        dprintf("   %6s%14s%14s%6s\n", "----", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            bool result = actual[siteNo] == expected[siteNo];

            dprintf("   %6d%14d%14d%6s\n", siteNo, (int) actual[siteNo], (int) expected[siteNo], passFail[result]);
        }
    }
    dprintf("\n");
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(int expected, UnsignedM actual)
{
    return checkEqual(UnsignedM(expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, int32_t expected, UnsignedM1D actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinML pins, int32_t expected, UnsignedM actual)
{
    return checkEqual(pins, expected, UnsignedM1D(pins.GetNumPins(), actual));
}


/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                                Float                                        //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
void dump(ArrayOfFloatS values)
{
    dprintf("   %4s%14s\n", "no", "   value");
    dprintf("   %4s%14s\n", "--", "--------");

    for (uint32_t sampleNo = 0; sampleNo < values.GetSize(); sampleNo++)
    {
        dprintf("   %4d%14g\n", sampleNo, (double) values[sampleNo]);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, FloatM2D samples)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = samples.GetSize(1);

    if (numPins)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

        dprintf("   %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "value");
        dprintf("   %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-----");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        dprintf("   %-*s%5d %-*s%6d%14.6g\n",
                                pinColumnWidth,
                                (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                sampleNo,
                                samples[siteNo][pinNo][sampleNo]);
                    }
                    if (numSamples > 1) dprintf("\n");
                }
            }
            if (numPins > 1) dprintf("\n");
        }
        if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinM pin, FloatM1D samples)
{
    uint32_t numPins = 1;
    uint32_t numSamples = samples.GetSize(1);

    uint32_t pinColumnWidth = pinColumnWidthMax(pin);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pin);

    dprintf("    %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "value");
    dprintf("    %-*s%5s %-*s%6s%14s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                dprintf("    %-*s%5d %-*s%6d%14.6g\n",
                        pinColumnWidth,
                        (const char*) pin.GetName(),
                        siteNo,
                        resourceColumnWidth, resourceName(pin, siteNo).c_str(),
                        sampleNo,
                        samples[siteNo][sampleNo]);
            }
            if (numSamples > 1) dprintf("\n");
        }
    }

    if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinM pin, FloatM value)
{
    dump(pin, FloatM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(PinML pins, FloatM1D value)
{
    uint32_t numPins = pins.GetNumPins();

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

    dprintf("   %-*s%5s %-*s%14s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "value");
    dprintf("   %-*s%5s %-*s%14s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("   %-*s%5d %-*s%14.6g\n",
                    pinColumnWidth,
                    (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    value[siteNo][pinNo]);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
void dump(FloatM1D value)
{
    uint32_t numSamples = value.GetSize();

    dprintf("   %5s %5s %14s\n", "site", "sample", "value");
    dprintf("   %5s %5s %14s\n", "----", "------", "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
        {
            dprintf("   %5d %4d %14.6g\n",

            siteNo,
                    sampleNo,
                    value[siteNo][sampleNo]);
        }
        dprintf("\n");
    }
    dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
// FloatM no pins
bool checkClose(FloatM expected, FloatM actual, FloatM tolerance)
{
    tolerance = tolerance * guardBand();
    bool pass = true;
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        double val = actual[siteNo];
        double lo = expected[siteNo] - tolerance[siteNo];
        double hi = expected[siteNo] + tolerance[siteNo];
        pass = pass && (lo <= val) && (val <= hi);
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        dprintf("   %5s%14s%14s%10s%5s\n", "site", "actual", "expected", "+/-", "P/F");
        dprintf("   %5s%14s%14s%10s%5s\n", "----", "------", "--------", "---", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            double val = actual[siteNo];
            double lo = expected[siteNo] - tolerance[siteNo];
            double hi = expected[siteNo] + tolerance[siteNo];

            bool result = (lo <= val) && (val <= hi);

            dprintf("   %5d%14.6g%14.6g%10.3e%5s\n", siteNo, (double) val, (double) expected[siteNo], (double) tolerance[siteNo], passFail[result]);
        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// FloatM1D
bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
{
    tolerance = tolerance * guardBand();
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    double val = actual[siteNo][pinNo];
                    double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                    double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                    //make sure we will not compare nan values
                    if (((lo == lo) || (val == val))) pass = pass && (lo <= val) && (val <= hi);
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 4)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

            dprintf("    %-*s%5s %-*s%14s%14s%10s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "+/-", "diff", "diff (%)", "P/F");
            dprintf("    %-*s%5s %-*s%14s%14s%10s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---", "----", "--------", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        double val = actual[siteNo][pinNo];
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                        //make sure we will not compare nan values
                        bool result = true;
                        if (((lo == lo) || (val == val))) result = (lo <= val) && (val <= hi);

                        dprintf("    %-*s%5d %-*s%14.6g%14.6g%10.2e%10.2e%10.2f%5s\n",
                                pinColumnWidth,
                                (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                val,
                                expected[siteNo][pinNo], tolerance[siteNo][pinNo], expected[siteNo][pinNo] - val,
                                (val / expected[siteNo][pinNo] - 1) * 100,
                                passFail[result]);
                    }

                }
                if (numPins > 1) dprintf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// FloatM2D
bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
{
    tolerance = tolerance * guardBand();

    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = expected.GetSize(1);

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        double val = actual[siteNo][pinNo][sampleNo];
                        double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                        double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                        if (!isNan(lo) || !isNan(val)) pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

            dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "diff", "P/F");
            dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------", "-------", "---", "-----", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            double val = actual[siteNo][pinNo][sampleNo];
                            double lo = expected[siteNo][pinNo][sampleNo] - fabs(tolerance[siteNo][pinNo][sampleNo]);
                            double hi = expected[siteNo][pinNo][sampleNo] + fabs(tolerance[siteNo][pinNo][sampleNo]);

                            int result = true;
                            if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);

                            dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                    pinColumnWidth,
                                    (const char*) pins[pinNo].GetName(),
                                    siteNo,
                                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                    sampleNo,
                                    val, expected[siteNo][pinNo][sampleNo], tolerance[siteNo][pinNo][sampleNo], expected[siteNo][pinNo][sampleNo] - val, passFail[result]);
                        }
                        if (numSamples > 1) dprintf("\n");
                    }
                }
                if (numPins > 1) dprintf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// FloatM2D
bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
{
    tolerance = tolerance * guardBand();

    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = actual.GetSize(1);

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                    {
                        double val = actual[siteNo][pinNo][sampleNo];
                        double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                        double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                        int pass = true;
                        if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && (lo <= val) && (val <= hi);
                    }
                }
            }
        }

        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 4)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

            dprintf("    %-*s%5s %-*s%7s%14s%14s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "P/F");
            dprintf("    %-*s%5s %-*s%7s%14s%14s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "------", "--------", "---", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                        {
                            double val = actual[siteNo][pinNo][sampleNo];
                            double lo = expected[siteNo][pinNo] - fabs(tolerance[siteNo][pinNo]);
                            double hi = expected[siteNo][pinNo] + fabs(tolerance[siteNo][pinNo]);

                            int pass = true;
                            if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && (lo <= val) && (val <= hi);

                            dprintf("    %-*s%5d %-*s%7d%14.6g%14.6g%10.2e%5s\n",
                                    pinColumnWidth,
                                    (const char*) pins[pinNo].GetName(),
                                    siteNo,
                                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                    sampleNo,
                                    val, expected[siteNo][pinNo], tolerance[siteNo][pinNo], passFail[pass]);
                        }
                        if (numSamples > 1) dprintf("\n");
                    }
                }
                if (numPins > 1) dprintf("\n");
            }
            if (numPins == 1 && ActiveSites.GetNumSites() > 1) dprintf("\n");
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(double expected, FloatM measure, double tolerance)
{
    return checkClose(FloatM(expected), measure, FloatM(tolerance));
}

//////////////////////////////////////////////////////////////////////////////
//
bool checkClose(double expected, FloatS measure, double tolerance)
{
    return checkClose(expected, FloatM(measure), tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
}

bool checkClose(PinML pins, FloatM1D expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinM pin, FloatM expected, FloatM measure, double tolerance)
{
    return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
}

bool checkClose(PinM pin, FloatM expected, FloatM (*fn)(const PinM&), double t)
{
    return checkClose(pin, expected, fn(pin), t);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
}

bool checkClose(PinML pins, double expected, FloatM1D (*fn)(const PinML&), double t)
{
    return checkClose(pins, expected, fn(pins), t);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), FloatM1D(pins.GetNumPins(), measure), FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatS measure, double tolerance)
{
    return checkClose(pins, expected, FloatM(measure), tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinM pin, double expected, FloatM measure, double tolerance)
{
    return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
}

bool checkClose(PinM pin, double expected, FloatM (*fn)(const PinM&), double t)
{
    return checkClose(pin, expected, fn(pin), t);
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, double tolerance)
{
    return checkClose(pins, expected, actual, FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
{
    uint32_t numSamples = expected.GetSize(1);
    return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkClose(PinML pins, double expected, FloatM2D actual, double tolerance)
{
    uint32_t numSamples = actual.GetSize(1);
    return checkClose(pins, FloatM2D(pins.GetNumPins(), numSamples, expected), actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                           ENUMS                                             //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
void dump(ArrayOfBasicEnumM values)
{
    dprintf("   %5s%4s%14s\n", "site", "no", "   value");
    dprintf("   %5s%4s%14s\n", "----", "--", "--------");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();
        for (uint32_t sampleNo = 0; sampleNo < values.GetSize(); sampleNo++)
        {
            dprintf("   %5d%7d%14s\n", siteNo, sampleNo, strstr(values[sampleNo][siteNo].GetText(), "::") + 2);
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(EnumM1D<T> value)
{
    uint32_t size = value.GetSize(1);
    uint32_t enumColumnWidth = enumColumnWidthMax(value);
    dprintf("   %4s%5s %-*s\n", "No", "site", enumColumnWidth, "value");
    dprintf("   %4s%5s %-*s\n", "--", "----", enumColumnWidth, "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t no = 0; no < size; no++)
        {
            dprintf("   %4d%5d %-*s\n", no, siteNo,
                    enumColumnWidth,
                    strstr(value[no][siteNo].GetText(), "::") + 2);
        }
        if (size > 1) dprintf("\n");
    }
    if (size == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(EnumM<T> value)
{
    dump(EnumM1D<T>(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(EnumS1D<T> value)
{
    uint32_t size = value.GetSize(1);
    uint32_t enumColumnWidth = enumColumnWidthMax(value);
    dprintf("   %4s %-*s\n", "No", enumColumnWidth, "value");
    dprintf("   %4s %-*s\n", "--", enumColumnWidth, "-----");

    for (uint32_t no = 0; no < size; no++)
    {
        dprintf("   %4d %-*s\n", no,
                enumColumnWidth,
                strstr(value[no].GetText(), "::") + 2);
    }
    if (size > 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(PinML pins, EnumM1D<T> value)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
    uint32_t enumColumnWidth = enumColumnWidthMax(value);

    dprintf("   %-*s%5s %-*s%-*s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", enumColumnWidth, "value");
    dprintf("   %-*s%5s %-*s%-*s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", enumColumnWidth, "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            dprintf("   %-*s%5d %-*s%-*s\n",
                    pinColumnWidth,
                    (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    enumColumnWidth,
                    strstr(value[pinNo][siteNo].GetText(), "::") + 2);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}
////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(PinM pin, EnumM<T> value)
{
    dump(pin, EnumM1D<T>(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(EnumM1D<T> expected, EnumM1D<T> actual)
{
    bool pass = expected == actual;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        uint32_t enumColumnWidth1 = enumColumnWidthMax(actual);
        uint32_t enumColumnWidth2 = enumColumnWidthMax(expected);
        uint32_t size = expected.GetSize();

        dprintf("    %4s%5s%-*s%-*s%5s\n", "no  ", "site", enumColumnWidth1, "actual", enumColumnWidth2, "expected", "P/F");
        dprintf("    %4s%5s%-*s%-*s%5s\n", "----", "----", enumColumnWidth1, "------", enumColumnWidth2, "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t no = 0; no < size; no++)
            {
                const char *result = passFail[expected[siteNo][no] == actual[siteNo][no]];
                dprintf("    %4d%5d%-*s%-*s%5s\n",
                        no,
                        siteNo,
                        enumColumnWidth1,
                        strstr(actual[no][siteNo].GetText(), "::") + 2,
                        enumColumnWidth2,
                        strstr(expected[no][siteNo].GetText(), "::") + 2,
                        result);
            }
            if (size > 1) dprintf("\n");
        }
        if (size == 1) dprintf("\n");
    }
    return pass;
}

/////////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinML pins, EnumM1D<T> expected, EnumM1D<T> actual)
{
    bool pass = expected == actual;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        uint32_t enumColumnWidth1 = enumColumnWidthMax(actual);
        uint32_t enumColumnWidth2 = enumColumnWidthMax(expected);
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t size = expected.GetSize();

        dprintf("    %-*s%5s %-*s %-*s %-*s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", enumColumnWidth1, "actual", enumColumnWidth2, "expected", "P/F");
        dprintf("    %-*s%5s %-*s %-*s %-*s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", enumColumnWidth1, "------", enumColumnWidth2, "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t no = 0; no < size; no++)
            {
                const char *result = passFail[expected[siteNo][no] == actual[siteNo][no]];
                dprintf("    %-*s%5d %-*s %-*s %-*s %5s\n",
                        pinColumnWidth,
                        (const char*) pins[no].GetName(),
                        siteNo,
                        resourceColumnWidth, resourceName(pins[no], siteNo).c_str(),
                        enumColumnWidth1,
                        strstr(actual[no][siteNo].GetText(), "::") + 2,
                        enumColumnWidth2,
                        strstr(expected[no][siteNo].GetText(), "::") + 2,
                        result);
            }
            if (size > 1) dprintf("\n");
        }
        if (size == 1) dprintf("\n");
    }
    return pass;
}
/////////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinML pins, int expected, EnumM1D<T> actual)
{
    return checkEqual(pins, EnumM1D<T>(pins.GetNumPins(), (T) expected), actual);
}
/////////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(PinM pin, int expected, EnumM<T> actual)
{
    return checkEqual(pin, expected, EnumM1D<T>(1, actual));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
bool checkEqual(EnumS<T> expected, EnumS<T> actual)
{
    bool pass = expected == actual;
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        dprintf("   %18s%18s%6s\n", "actual", "expected", "P/F");
        dprintf("   %18s%18s%6s\n", "-------", "---------", "----");
        dprintf("   %18s%18s%6s\n\n", strstr(actual.GetText(), "::") + 2, strstr(expected.GetText(), "::") + 2, passFail[pass]);
    }
    return pass;
}

template<class T>
bool checkEqual(int expected, EnumS<T> actual)
{
    return checkEqual((EnumS<T> ) expected, actual);
}


template<class T>
bool checkEqual(PinML pins, T expected, EnumM1D<T> (*fn)(const PinML&))
{
    return checkEqual(pins, expected, fn(pins));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class TypeM1D, typename Type>
class makeM1D: public TypeM1D
{
public:
    makeM1D(int numPins, vector<Type> values) :
            TypeM1D(numPins, values[0])
    {
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();
                (*this)[siteNo][pinNo] = values[((siteNo + pinNo - 1) % values.size())];
            }
        }
    }
};

template<class M2D, typename T>
class makeM2D: public M2D
{
public:
    makeM2D(int numPins, vector<T> samples) :
            M2D(numPins, samples.size(), 0)
    {
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();

                for (uint32_t sampleNo = 0; sampleNo < samples.size(); sampleNo++)
                {
                    (*this)[siteNo][pinNo][sampleNo] = samples[sampleNo];
                }
            }
        }
    }
};

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
void dump(vector<T> samples)
{
    dprintf("   %7s%14s\n", "sample", "   value");
    dprintf("   %7s%14s\n", "------", "--------");

    for (uint32_t sampleNo = 0; sampleNo < samples.size(); sampleNo++)
    {
        cout << "    " << setw(7) << sampleNo << setw(14) << samples[sampleNo] << endl;
    }
    cout << endl;
}

////////////////////////////////////////////////////////////////////////////////
//
template<typename T>
std::ostream& operator<<(std::ostream &out, const vector<T> &value)
{
    out << "vec [";
    for (const auto &item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}
//////////////////////////////////////////////////////////////////////////////
template<typename T>
std::ostream& operator<<(std::ostream &out, const set<T> &value)
{
    out << "set [";
    for (const auto &item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}

//////////////////////////////////////////////////////////////////////////////
template<typename TypeA, typename TypeB>
std::ostream& operator<<(std::ostream &out, map<TypeA, TypeB> data)
{
    out << "map {\n";
    for (const auto &item : data)
    {
        out << item.first << " : " << item.second << "\n";
    }
    out << "}\n";
    return out;
}

///////////////////////////////////////////////////////////////////////////////
//
template<typename Type, unsigned N, unsigned Last>
struct tuple_printer
{

    static void print(std::ostream &out, const Type &value)
    {
        out << std::get<N>(value) << ", ";
        tuple_printer<Type, N + 1, Last>::print(out, value);
    }
};

template<typename Type, unsigned N>
struct tuple_printer<Type, N, N>
{

    static void print(std::ostream &out, const Type &value)
    {
        out << std::get<N>(value);
    }

};

template<typename ... Types>
std::ostream& operator<<(std::ostream &out, const std::tuple<Types...> &value)
{
    out << "tup (";
    tuple_printer<std::tuple<Types...>, 0, sizeof...(Types) - 1>::print(out, value);
    out << ")";
    return out;
}

///////////////////////////////////////////////////////////////////////////////
//
size_t pinColumnWidthMax(const utl_IPinML &pins)
{
    size_t szMax = 4;

    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        szMax = std::max(szMax, strlen((const char*) it->GetPinName()));
    }
    return szMax + 1;
}

////////////////////////////////////////////////////////////////////////////////
//
size_t resourceColumnWidthMax(const utl_IPinML &pins)
{
    size_t szMax = 9;
    for (utl_IPinMLIter it = pins.Begin(); !it.End(); ++it)
    {
        szMax = std::max(szMax, strlen((const char*) it->GetResourceName()));
    }
    return szMax + 1;
}

void dump(const utl_IPinML &pins, const FloatM1D &value)
{
    uint32_t numPins = pins.GetNumPins();

    utl_IPinMLIter it;
    utl_IRFloatM1DIter valueItr(value, it);

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);

    printf("   %-*s%5s %-*s%14s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "value");
    printf("   %-*s%5s %-*s%14s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "-----");

    for (it = pins.Begin(); !it.End(); ++it)
    {
        printf("   %-*s%5d %-*s%14.6g\n",
                pinColumnWidth,
                (const char*) it->GetPinName(),
                it->GetSite(),
                resourceColumnWidth, (const char*) it->GetResourceName(),
                (double) *valueItr);
    }
    printf("\n");
}

template<class T>
void dump(const utl_IPinML &pins, EnumM1D<T> value)
{
    uint32_t numPins = pins.GetNumPins();

    utl_IPinMLIter it;
    utl_IREnumM1DIter valueItr(value, it);

    uint32_t pinColumnWidth = pinColumnWidthMax(pins);
    uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
    uint32_t enumColumnWidth = enumColumnWidthMax(value);

    printf("   %-*s%5s %-*s%-*s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", enumColumnWidth, "value");
    printf("   %-*s%5s %-*s%-*s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", enumColumnWidth, "-----");

    for (it = pins.Begin(); !it.End(); ++it)
    {
        printf("   %-*s%5d %-*s%-*s\n",
                pinColumnWidth,
                (const char*) (const char*) it->GetPinName(),
                it->GetSite(),
                resourceColumnWidth, (const char*) it->GetResourceName(),
                enumColumnWidth,
                strstr(((EnumS<T> ) *valueItr).GetText(), "::") + 2);
    }
    printf("\n");
}

ostream& operator<<(ostream &os, const UTL_DeviceSetupTaskAction &action)
{
//@formatter:off
    static map<UTL_DeviceSetupTaskAction, const char*> text =
    {
        { UTL_DeviceSetupTaskAction::PREP, "PREP" },
        { UTL_DeviceSetupTaskAction::EXECUTE, "EXECUTE" },
        { UTL_DeviceSetupTaskAction::CLEAR, "CLEAR" },
        { UTL_DeviceSetupTaskAction::DUMP, "DUMP" },
    };
//@formatter:on
    os << text[action];
    return os;
}

ostream& operator<<(ostream &os, const UTL_DeviceSetupTaskEnum &task)
{
//@formatter:off
    static map<UTL_DeviceSetupTaskEnum, const char*> text =
    {
        { UTL_DeviceSetupTaskEnum::Vil, "Vil" },
        { UTL_DeviceSetupTaskEnum::Vih, "Vih" },
        { UTL_DeviceSetupTaskEnum::Vol, "Vol" },
        { UTL_DeviceSetupTaskEnum::Voh, "Voh" },
        { UTL_DeviceSetupTaskEnum::Rlv, "Rlv" },
        { UTL_DeviceSetupTaskEnum::Vref, "Vref" },
        { UTL_DeviceSetupTaskEnum::DriveMode, "DriveMode" },
        { UTL_DeviceSetupTaskEnum::CompareMode, "CompareMode" },
        { UTL_DeviceSetupTaskEnum::LoadMode, "LoadMod" },
        { UTL_DeviceSetupTaskEnum::DriveState, "DriveState" },
        { UTL_DeviceSetupTaskEnum::KeepAlivePattern, "KeepAlivePattern" },
        { UTL_DeviceSetupTaskEnum::ExecutePattern, "ExecutePattern" },
        { UTL_DeviceSetupTaskEnum::SetVoltage, "SetVoltage" },
        { UTL_DeviceSetupTaskEnum::MaxExpectedVoltage, "MaxExpectedVoltage" },
        { UTL_DeviceSetupTaskEnum::MaxAllowedCurrent, "MaxAllowedCurrent" },
        { UTL_DeviceSetupTaskEnum::MinAllowedCurrent, "MinAllowedCurrent" },
        { UTL_DeviceSetupTaskEnum::SetCurrent, "SetCurrent" },
        { UTL_DeviceSetupTaskEnum::MaxExpectedCurrent, "MaxExpectedCurrent" },
        { UTL_DeviceSetupTaskEnum::MaxAllowedVoltage, "MaxAllowedVoltage" },
        { UTL_DeviceSetupTaskEnum::MinAllowedVoltage, "MinAllowedVoltage" },
        { UTL_DeviceSetupTaskEnum::SupplyConnectMode, "SupplyConnectMode" },
        { UTL_DeviceSetupTaskEnum::RemoveSupply, "RemoveSupply" },
        { UTL_DeviceSetupTaskEnum::CBit, "CBit" },
        { UTL_DeviceSetupTaskEnum::Delay, "Delay" },
    };
//@formatter:on
    os << text[task];
    return os;
}

#if 0
struct UTL_DeviceSetupTask
{
    UTL_DeviceSetupTaskEnum TaskEnum;  // Task enumeration value
    UTL::PinML Pins;            // pins parameter for this task
    UTL::BasicVar Value;        // value parameter for this task
    bool RtvFlag;               // this task is runtime variant if true
    uint64_t TransactionCount;  // increments when the task changes, exclusive of RTV changes
    std::string CxtInfo;        // context information detail to use for error reporting
};

struct UTL_DeviceSetupStruct : public UTL_GENERIC_STRUCT {
    UTL_DeviceSetupStruct()
        : UniqueID(0)
        , Action(UTL_DeviceSetupTaskAction::DUMP)
        , GlobalTransactionCount(0)
    { /* Intentionally left blank */ }
    virtual ~UTL_DeviceSetupStruct() { /* Intentionally left blank */ }

    uint64_t UniqueID;                   // a unique identifier for this call
    UTL_DeviceSetupTaskAction Action;       // action to be performed
    std::vector<UTL_DeviceSetupTask> Tasks; // list of tasks to be executed
    uint64_t GlobalTransactionCount;     // increments when any of the tasks changes, exclusive of RTV changes
};
#endif

#if 0
void dump(const UTL_DeviceSetupStruct &deviceSetup)
{
    ostringstream s;
    std::vector<int> tabs = { 18, 36, 32, 4, 32, 32 };


    s << std::left << deviceSetup.Action << ", ID = " << deviceSetup.UniqueID << ", Transaction = " << deviceSetup.GlobalTransactionCount << endl;
    s << std::left << s.fill(' ');
    s << setw(tabs[0]) << "Task";
    s << setw(tabs[1]) << "Pins";
    s << setw(tabs[2]) << "Value";
    s << setw(tabs[3]) << "RTV";
    s << setw(tabs[4]) << "Transaction";
    s << setw(tabs[5]) << "Info" << endl;

    s << std::left << s.fill('-');
    for (auto tab : tabs)
        s << setw(tab - 1) << "" << setw(1) << " ";
    s << s.fill(' ') << endl;

    s << std::left;
    for (auto const& task :deviceSetup.Tasks)
    {
        int numPins = task.Pins.GetNumPins();
        s << setw(tabs[0]) << task.TaskEnum;
        std::string str = (const char* )task.Pins.GetText();
        str = str.substr(str.rfind("=") + 1);
        while (str.size() > tabs[1])
        {
            str = str.erase(str.rfind(","), std::string::npos) + " ...";
        }
        s << setw(tabs[1]) << str;

        if (task.Value.GetType() == SV_FLOAT)
        {
            str.clear();
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                str = str + (const char*) static_cast<const FloatM&>(task.Value)[*it].GetText();
                if (it != ActiveSites.RBegin())
                {
                    str = str + ',';
                }
                if (task.Value.GetDataConfig() == SV_SCALAR_S)
                {
                    break;
                }
            }
            while (str.size() > tabs[2])
            {
                str = str.erase(str.rfind(","), std::string::npos) + " ...";
            }
        }
        else if (task.Value.GetType() == SV_ENUM)
        {
            str = strstr((const char*) static_cast<const BasicEnumM>(task.Value)[*ActiveSites.Begin()].GetText(), "::") + 2;
        }
        s << setw(tabs[2]) << str;

        s<<endl;


    }

    dout<< s.str() <<endl;
}
#endif
}

