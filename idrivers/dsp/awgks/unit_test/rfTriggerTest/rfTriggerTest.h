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
        dprintf("%s:%d: info:  DUMP(%s)\n", __FILE__, __LINE__, #var); \
        dump(var); \
    } while (0)

#define DUMP_2(pins,var) \
    do \
    { \
        dprintf("%s:%d: info:  DUMP(%s, %s)\n", __FILE__, __LINE__, #pins, #var); \
        dump(pins, var); \
    } while (0)

#define DUMP_(_1, _2,  N, ...) N
#define DUMP(...) DUMP_(__VA_ARGS__, DUMP_2, DUMP_1)(__VA_ARGS__)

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
#define VERBOSE_CHECK_CLOSE_4(pins,expected,actual,error) \
    do \
    { \
        if (TestProg.GetDatalogFilter() != DATALOG_FILTER_OFF)  \
        { \
            char text[128]; \
            sprintf(text, "%s:%d", __CLASS_NAME__.c_str(), __LINE__); \
            TMResultM result = utLog((pins), (actual), (expected)-(error), (expected) + (error), UTL_VOID, text); \
            CHECK_EQUAL(TM_PASS,result); \
        } \
        else \
        {\
            VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
        }\
    }   while(0)

#define VERBOSE_CHECK_CLOSE_5(pins,expected,actual,error,comment) \
    do \
    { \
        if (TestProg.GetDatalogFilter() != DATALOG_FILTER_OFF)  \
        { \
            char text[128]; \
            sprintf(text, "%s:%d - %s", __CLASS_NAME__.c_str(), __LINE__, (comment)); \
            TMResultM result = utLog((pins), (actual), (expected)-(error), (expected) + (error), UTL_VOID, text); \
            CHECK_EQUAL(TM_PASS,result); \
        } \
        else \
        {\
            if (verboseLevel() >=4) dprintf("%s\n", comment); \
            VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
        }\
    }   while(0)

#define VERBOSE_CHECK_CLOSE_6(pins,expected,actual,error,units, comment) \
    do \
    { \
        if (TestProg.GetDatalogFilter() != DATALOG_FILTER_OFF)  \
        { \
            char text[128]; \
            sprintf(text, "%s:%d - %s", __CLASS_NAME__.c_str(), __LINE__, (comment)); \
            TMResultM result = utLog((pins), (actual), (expected)-(error), (expected) + (error), units ,text); \
            CHECK_EQUAL(TM_PASS,result); \
        } \
        else \
        {\
            if (verboseLevel() >=4) dprintf("%s\n", comment); \
            VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
        }\
    }   while(0)

#define VERBOSE_CHECK_CLOSE_(_1, _2, _3, _4, _5, _6,  NARG, ...) NARG
#define VERBOSE_CHECK_CLOSE(...) VERBOSE_CHECK_CLOSE_(__VA_ARGS__, VERBOSE_CHECK_CLOSE_6, VERBOSE_CHECK_CLOSE_5, VERBOSE_CHECK_CLOSE_4)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
inline bool isSim()
{
    return LTXC::Core::TesterBusIf().isSimMode();
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool isTester()
{
    return !(isSim());
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool isEUT()
{
    return UTL::SYS.GetProgramFileName().Length() == 0;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool isHUT()
{
    return UTL::SYS.GetProgramFileName().Length() != 0;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool isGcov()
{
    static const char *do_gcov = getenv("DO_GCOV");
    return do_gcov != 0;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool isLearnMode()
{
    static char *tmp = getenv("LTX_UT_ERROR_HANDLER");
    if (tmp)
        return true;
    return false;
}

////////////////////////////////////////////////////////////////////////////////
//
const char* passFail[] = { "*F*", " P " };

////////////////////////////////////////////////////////////////////////////////
// NAN has odd behavior - NAN is not equal to anything, including itself
inline bool isNan(double x)
{
    return x != x;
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

#define dout  if (verboseLevel()>=1) cout
#define derr  if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": error: "
#define dinfo if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ <<": info: "
#define dwarn if (verboseLevel()>=1) cout<<__FILE__ << ":" << __LINE__ << ": warning: "

////////////////////////////////////////////////////////////////////////////////
//
string stringVar(const char* name, string result = "")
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
inline bool boolVar(const char* name, bool result = true)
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
int32_t intVar(const char* name, int result = 0)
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
double floatVar(const char* name, double result = 0)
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
inline void dprintf(const char* format, ...)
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
        cout<<s;
        va_end(arglist);
    }

#endif
}

////////////////////////////////////////////////////////////////////////////////
//
inline void Breakpoint(const char* file, int line, const char* func, const char* label, bool passFlag)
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

inline void Breakpoint(const char* file, int line, const char* func, string label)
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
inline void displayPins(PinML pins, Sites sites = LoadedSites, char separator = ' ', bool displayNullPins = false)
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

////////////////////////////////////////////////////////////////////////////////
//
UnsignedM1D regRead(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset)
{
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

#ifdef UNUSED_CODE
////////////////////////////////////////////////////////////////////////////////
// FloatM1D
inline void regWrite(PinML pinML, uint32_t regNo, uint32_t we, uint32_t mask, uint32_t offset, FloatM1D value)
{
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
                reg.write(regNo, we | ((((uint32_t) round(value[siteNo][pinNo])) << offset) & mask));
            }

        }
    }
}
#endif //UNUSED_CODE
////////////////////////////////////////////////////////////////////////////////
// UnsignedM1D
inline void regWrite(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D value)
{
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
// UnsignedM1D
inline void regWrite(PinML pinML, uint32_t regNo, uint32_t we, uint32_t mask, uint32_t offset, UnsignedM1D value)
{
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
                reg.write(regNo, we | ((value[siteNo][pinNo] << offset) & mask));
            }

        }
    }
}
////////////////////////////////////////////////////////////////////////////////
//  uint32_t
inline void regWrite(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t value)
{
    regWrite(pinML, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), value));
}

////////////////////////////////////////////////////////////////////////////////
// uint32_t
inline void regWrite(PinML pinML, uint32_t regNo, uint32_t we, uint32_t mask, uint32_t offset, uint32_t value)
{
    regWrite(pinML, regNo, we, mask, offset, UnsignedM1D(pinML.GetNumPins(), value));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
{
    bool result = true;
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
                bool pass;
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t value = (reg.read(regNo) & mask) >> offset;
                uint32_t expectedValue = expectedValues[siteNo][pinSrec.GetPinIndex()];

                pass = (value == expectedValue);
                result &= pass;

                if (!pass || verboseLevel() >= 4)
                {
                    uint32_t pinColumnWidth = pinColumnWidthMax(pinML);
                    uint32_t resourceColumnWidth = resourceColumnWidthMax(pinML);
                    uint32_t registerColumnWidth = max((uint32_t) 10, (uint32_t) strlen(regName));

                    if (printHeader)
                    {
                        dprintf("Check register:\n");
                        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", registerColumnWidth, "register", "mask", "shift", "actual", "expected", "P/F");
                        dprintf("    %-*s%5s %-*s %-*s  %10s %6s %10s %10s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", registerColumnWidth, "--------", "----", "-----", "------", "--------", "---");

                        printHeader = false;
                    }
                    dprintf("    %-*s%5d %-*s %-*s  0x%08x %6d 0x%08x 0x%08x %5s\n",
                            pinColumnWidth,
                            (const char*) pinSrec.GetPinName(),
                            siteNo,
                            resourceColumnWidth, (const char*) pinSrec.GetResourceName(),
                            registerColumnWidth,
                            regName,
                            mask,
                            offset, value, expectedValue, passFail[pass]);
                }
            }

        }
    }
    if (!printHeader)
        dprintf("\n");
    return result;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
{
    return checkRegister(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
}

////////////////////////////////////////////////////////////////////////////////
//
#define  CHECK_REGISTER(pins,reg,mask,offset,expected) VERBOSE_CHECK_TRUE(checkRegister(pins, #reg,reg, mask, offset, expected))

////////////////////////////////////////////////////////////////////////////////
//
inline TMResultM utLog(PinML Pins, FloatM1D TestValue, FloatM1D LowLimit, FloatM1D HighLimit, StringS Units, const char* text)
{
    int numPins = Pins.GetNumPins();
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            double a = LowLimit[siteNo][pinNo];
            double b = HighLimit[siteNo][pinNo];
            LowLimit[siteNo][pinNo] = min(a, b);
            HighLimit[siteNo][pinNo] = max(a, b);
        }
    }
    return UTL_DLOG::Value(Pins, TestValue, LowLimit, HighLimit, Units, text, UTL_VOID);
}
////////////////////////////////////////////////////////////////////////////////
//
inline TMResultM utLog(PinML Pins, FloatM1D TestValue, double LowLimit, double HighLimit, StringS Units, const char* text)
{
    return utLog(Pins, TestValue, FloatM1D(Pins.GetNumPins(), LowLimit), FloatM1D(Pins.GetNumPins(), HighLimit), Units, text);
}

////////////////////////////////////////////////////////////////////////////////
//
inline TMResultM utLog(PinML Pins, FloatS TestValue, double LowLimit, double HighLimit, StringS Units, const char* text)
{
    return utLog(Pins, FloatM1D(Pins.GetNumPins(), (double) TestValue), LowLimit, HighLimit, Units, text);
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                           BOOL                                              //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
inline void dump(ArrayOfBoolS values)
{
    const char* trueFalse[] = { "FASLE", "TRUE" };
    dprintf("   %4s%14s\n", "no", "   value");
    dprintf("   %4s%14s\n", "--", "--------");

    for (uint32_t sampleNo = 0; sampleNo < values.GetSize(); sampleNo++)
    {
        dprintf("   %7d%14s\n", sampleNo, trueFalse[(bool) values[sampleNo] != 0]);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
inline void dump(PinML pins, BoolM1D value)
{
    static const char* enumNames[] = { "FALSE", "TRUE" };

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
inline void dump(PinM pin, BoolM value)
{
    dump(pin, BoolM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
// BoolM1D
inline bool checkEqual(PinML pins, BoolM1D expected, BoolM1D actual)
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
        static const char* enumNames[] = { "FALSE", "TRUE" };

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
inline bool checkEqual(PinML pins, bool expected, BoolM1D actual)
{
    return checkEqual(pins, BoolM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinM pin, bool expected, BoolM actual)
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
inline void dump(PinML pins, IntM1D value)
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
inline void dump(PinM pin, IntM value)
{
    dump((PinML) pin, IntM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, IntM1D expected, IntM1D actual)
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
inline bool checkEqual(PinML pins, int32_t expected, IntM1D actual)
{
    return checkEqual(pins, IntM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, int32_t expected, IntM actual)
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
inline void dump(ArrayOfUnsignedS values)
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
inline void dump(PinML pins, UnsignedM1D value)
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
inline void dump(PinML pins, UnsignedM2D samples)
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
inline void dump(PinM pin, UnsignedM value)
{
    dump((PinML) pin, UnsignedM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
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
inline bool checkEqual(PinML pins, UnsignedM2D expected, UnsignedM2D actual)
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
inline bool checkEqual(UnsignedM expected, UnsignedM actual)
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
inline bool checkEqual(int expected, UnsignedM actual)
{
    return checkEqual(UnsignedM(expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, int32_t expected, UnsignedM1D actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, int32_t expected, UnsignedM actual)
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
inline void dump(ArrayOfFloatS values)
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
inline void dump(PinML pins, FloatM2D samples)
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
inline void dump(PinM pin, FloatM1D samples)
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
inline void dump(PinM pin, FloatM value)
{
    dump(pin, FloatM1D(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
inline void dump(PinML pins, FloatM1D value)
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
inline void dump(FloatM1D value)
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
inline bool checkClose(FloatM expected, FloatM actual, FloatM tolerance)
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
inline bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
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
inline bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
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
inline bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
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
inline bool checkClose(double expected, FloatM measure, double tolerance)
{
    return checkClose(FloatM(expected), measure, FloatM(tolerance));
}

//////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(double expected, FloatS measure, double tolerance)
{
    return checkClose(expected, FloatM(measure), tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinM pin, FloatM expected, FloatM measure, double tolerance)
{
    return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, double expected, FloatM1D measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, double expected, FloatM measure, double tolerance)
{
    return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), FloatM1D(pins.GetNumPins(), measure), FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, double expected, FloatS measure, double tolerance)
{
    return checkClose(pins, expected, FloatM(measure), tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinM pin, double expected, FloatM measure, double tolerance)
{
    return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, FloatM1D expected, FloatM2D actual, double tolerance)
{
    return checkClose(pins, expected, actual, FloatM1D(pins.GetNumPins(), tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
{
    uint32_t numSamples = expected.GetSize(1);
    return checkClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(PinML pins, double expected, FloatM2D actual, double tolerance)
{
    uint32_t numSamples = actual.GetSize(1);
    return checkClose(pins, FloatM2D(pins.GetNumPins(), numSamples, expected), actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
// StringM1D
inline bool checkEqual(PinML pins,StringM1D expected, StringM1D actual)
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
        static const char* enumNames[] = { "FALSE", "TRUE" };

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

                    dprintf("   %-*s%5d %-*s%14s%14s%5s\n",
                            pinColumnWidth,
                            (const char*) pins[pinNo].GetName(),
                            siteNo,
                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                            (const char*) actual[siteNo][pinNo],
                            (const char*) expected[siteNo][pinNo], passFail[result]);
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
inline bool checkEqual(PinML pins, const char* expected, StringM1D actual)
{
    return checkEqual(pins, StringM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinM pin, const char* expected, StringM actual)
{
    return checkEqual(pin, expected, StringM1D(1, actual));
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                           ENUMS                                             //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
inline void dump(ArrayOfBasicEnumM values)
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
                const char* result = passFail[expected[siteNo][no] == actual[siteNo][no]];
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
                const char* result = passFail[expected[siteNo][no] == actual[siteNo][no]];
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
std::ostream& operator<<(std::ostream& out, const vector<T>& value)
{
    out << "vec [";
    for (const auto& item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}
//////////////////////////////////////////////////////////////////////////////
template<typename T>
std::ostream& operator<<(std::ostream& out, const set<T>& value)
{
    out << "set [";
    for (const auto& item : value)
    {
        out << item << ", ";
    }
    out << "]";
    return out;
}

//////////////////////////////////////////////////////////////////////////////
template<typename TypeA, typename TypeB>
std::ostream& operator<<(std::ostream& out, map<TypeA, TypeB> data)
{
    out << "map {\n";
    for (const auto& item : data)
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

    static void print(std::ostream& out, const Type& value)
    {
        out << std::get < N > (value) << ", ";
        tuple_printer<Type, N + 1, Last>::print(out, value);
    }
};

template<typename Type, unsigned N>
struct tuple_printer<Type, N, N>
{

    static void print(std::ostream& out, const Type& value)
    {
        out << std::get < N > (value);
    }

};

template<typename ... Types>
std::ostream& operator<<(std::ostream& out, const std::tuple<Types...>& value)
{
    out << "tup (";
    tuple_printer<std::tuple<Types...>, 0, sizeof...(Types) - 1>::print(out, value);
    out << ")";
    return out;
}

////////////////////////////////////////////////////////////////////////////////
//
inline void selfTest(PinM pin)
{
    if (isEUT() and (isGcov() or verboseLevel() >= 100))
    {
        VERBOSE(isEUT());
        VERBOSE(isHUT());
        VERBOSE(isGcov());
        VERBOSE(isSim());
        VERBOSE(isTester());
        VERBOSE(isLearnMode());

        VERBOSE(stringVar("Dummy"));
        VERBOSE(boolVar("Dummy"));
        VERBOSE(intVar("Dummy"));
        VERBOSE(floatVar("Dummy"));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(dump(vector<int> { 0, -1, 2 }));
        VERBOSE(dump(pin, BoolM(true)));
        VERBOSE(dump(pin, IntM(0)));
        VERBOSE(dump(pin, UnsignedM(0)));
        VERBOSE(dump(pin, FloatM(0)));
        VERBOSE(dump(pin, FloatM1D(1, 0)));
        VERBOSE(dump(PinML(pin), FloatM1D(1, 0)));
        VERBOSE(dump(pin, FloatM2D(1, 2, 0)));
        VERBOSE(dump(pin, TMResultM(TM_PASS)));
        VERBOSE(dump(pin, VIForceTypeM1D(5, VI_FORCE_I)));
        VERBOSE(dump(VIForceTypeM1D(12, VI_FORCE_V)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(checkEqual(pin, 0, UnsignedM(0)));
        VERBOSE(checkEqual(pin, 0, IntM(0)));
        VERBOSE(checkEqual(PinML(pin), 0, UnsignedM1D(1, 0)));
        VERBOSE(checkEqual(PinML(pin), 0, IntM1D(1, 0)));
        VERBOSE(checkEqual(PinML(pin), IntM1D(1, 0), IntM1D(1, 0)));

        VERBOSE(checkEqual(PinML(pin), UnsignedM2D(1, 1, 0), UnsignedM2D(1, 1, 0)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(checkEqual(1, UnsignedM(0)));
        VERBOSE(checkEqual(1, IntM(0)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(checkClose(pin, 0, FloatM1D(1, 1.2345), 0.001));
        VERBOSE(checkClose(pin, 0, FloatM2D(1, 2, 1.2345), 0.001));
        VERBOSE(checkClose(PinML(pin), FloatM2D(1, 2, 1.2345), FloatM2D(1, 2, 1.2345), 0.001));
        VERBOSE(checkClose(PinML(pin), FloatM1D(1, 1.2345), FloatM1D(1, 1.2345), double(0.001)));
        VERBOSE(checkClose(PinML(pin), FloatM1D(1, 1.2345), FloatM2D(1, 2, 1.2345), double(0.001)));
        VERBOSE(checkClose(pin, FloatM(0), FloatM(0), double(0.001)));
        VERBOSE(checkClose(pin, double(0), FloatM(0), double(0.001)));
        VERBOSE(checkClose(PinML(pin), double(0), FloatM(0), double(0.001)));
        VERBOSE(checkClose(double(0), FloatS(1.2345), double(0.001)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(checkEqual(pin, TM_FAIL, TMResultM(TM_PASS)));

        ////////////////////////////////////////////////////////////////////////////

        VERBOSE(checkEqual(pin, DIGITAL_DRV_MODE_LOW, DigitalDrvModeM(DIGITAL_DRV_MODE_PATTERN)));
        VERBOSE(checkEqual(pin, DIGITAL_LD_MODE_ACTIVE_LOAD, DigitalLoadModeM(DIGITAL_LD_MODE_OFF)));

        ////////////////////////////////////////////////////////////////////////////

        VERBOSE(checkEqual(pin, TMU_TRIGGER_ON_PIN, TMUTriggerTypeM(TMU_TRIGGER_IMMEDIATE)));
        VERBOSE(checkEqual(pin, TMU_MEASURE_FALL_TIME, TMUMeasureTypeM(TMU_MEASURE_RISE_TIME)));
        VERBOSE(checkEqual(pin, TMU_CMP_HIGH, TMUComparatorM(TMU_CMP_LOW)));
        VERBOSE(checkEqual(pin, TMU_FALLING_EDGE, TMUEdgeTypeM(TMU_RISING_EDGE)));
        VERBOSE(checkEqual(pin, TMU_DISCONNECTED, TMUConnectPathM(TMU_DIRECT_TO_DUT)));
        VERBOSE(checkEqual(pin, TMU_STATUS_BUSY, TMUStatusM(TMU_STATUS_IDLE)));

        ////////////////////////////////////////////////////////////////////////////

        VERBOSE(checkEqual(pin, VI_FORCE_I, VIForceTypeM(VI_FORCE_V)));
        VERBOSE(checkEqual(pin, VI_DISCONNECTED, VIConnectPathM(VI_TO_DUT)));
        VERBOSE(checkEqual(pin, VI_SWITCH_HOT, VISwitchModeM(VI_SWITCH_AUTO)));
        VERBOSE(checkEqual(pin, VI_GATE_OFF_HIZ, VIGateStateM(VI_GATE_ON)));
        VERBOSE(checkEqual(pin, VI_MODE_REMOTE, VIConnectModeM(VI_MODE_LOCAL)));
        VERBOSE(checkEqual(pin, VI_CONFIG_CONTINUOUS, VIConfigModeM(VI_CONFIG_PULSED)));
        VERBOSE(checkEqual(pin, VI_ACCURACY_LOW, VIAccuracyM(VI_ACCURACY_HIGH)));
        VERBOSE(checkEqual(pin, VI_GATE_NO_AUTO_OFF, VIGateModeM(VI_GATE_AUTO_OFF)));
        VERBOSE(checkEqual(pin, CONNECT_ON, ConnectStateM(CONNECT_OFF)));
        VERBOSE(checkEqual(pin, VI_COMP_MIN_OVERSHOOT, VICompensationTypeM(VI_COMP_MIN_RISE_TIME)));
        VERBOSE(checkEqual(pin, VI_FILTER_LOW_PASS, VIFilterTypeM(VI_FILTER_BYPASS)));
        VERBOSE(checkEqual(MEASURE_SERIAL, MeasureMethodS(MEASURE_PARALLEL)));

        ////////////////////////////////////////////////////////////////////////////
        VERBOSE(checkRegister(pin, "NULL", 0, 0, 0, -1));
        VERBOSE(regRead(pin, 0, 0, 0));
        VERBOSE(regWrite(pin, 0, 0, 0, 0));
        VERBOSE(regWrite(pin, 0, 0, 0, 0, 0));

        BREAKPOINT("AfterTest", 1);
    }
}

}
