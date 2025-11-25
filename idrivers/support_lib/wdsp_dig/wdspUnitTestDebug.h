#pragma once
/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// UT helpers for WDSP/WDSP_DIG
// inspired from /vobs/idrivers/support_lib/prism/prismUnitTestDebug.h@@/main/U1909_MBird_integration/17
//   - not including CHECK_SEGMENT1_REGISTER nor CHECK_ALT_REGISTER
// add CHECK_CLOSE_GUARDBAND support inspired from /vobs/sys/include/dev/unit_test_plus_plus/Checks.h@@/main/UTL_integration/U1909_integration/1
// inspired from awgksTest.h from 5G ? (from Anatoly)
//   - enhance guardband
//   - cleanup

#include "RunTimeData.hxx"
#include "UnisonDriver.h"
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/resource/Resource.h"
#include "cosmlib/autolog/AutoLog.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "unit_test/LtxUtso.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

namespace
{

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
#define VERBOSE_TEXT(text) \
    do \
    {\
        if (verboseLevel() >=4) \
            text;               \
    } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE(text) \
    do \
    {\
        if (verboseLevel() >=4) \
            dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
        text;\
    } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK(text) \
    do \
        {\
            if (verboseLevel() >=4) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(result);\
            BREAKPOINT("OnFail", result); \
        } while (0)

#define VERBOSE_CHECK_TRUE(text) \
    do \
        {\
            if (verboseLevel() >=4) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(result);\
            BREAKPOINT("OnFail", result); \
        } while (0)

#define VERBOSE_CHECK_FALSE(text) \
    do \
        {\
            if (verboseLevel() >=4) \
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
            double const guardBand(getGuardBand()); \
            TMResultM result = utLog((pins), (actual), (expected)-((error) * guardBand), (expected) + ((error) * guardBand), UTL_VOID, text); \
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
            double const guardBand(getGuardBand()); \
            TMResultM result = utLog((pins), (actual), (expected)-((error) * guardBand), (expected) + ((error) * guardBand), UTL_VOID, text); \
            CHECK_EQUAL(TM_PASS,result); \
        } \
        else \
        {\
            if (verboseLevel() >= 5) dprintf("%s\n", comment); \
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
            double const guardBand(getGuardBand()); \
            TMResultM result = utLog((pins), (actual), (expected)-((error) * guardBand), (expected) + ((error) * guardBand), units ,text); \
            CHECK_EQUAL(TM_PASS,result); \
        } \
        else \
        {\
            if (verboseLevel() >= 5) dprintf("%s\n", comment); \
            VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
        }\
    }   while(0)

#define VERBOSE_CHECK_CLOSE_(_1, _2, _3, _4, _5, _6,  NARG, ...) NARG
#define VERBOSE_CHECK_CLOSE(...) VERBOSE_CHECK_CLOSE_(__VA_ARGS__, VERBOSE_CHECK_CLOSE_6, VERBOSE_CHECK_CLOSE_5, VERBOSE_CHECK_CLOSE_4)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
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
inline bool isValgrind()
{
    static const char *do_valgrind = getenv("DO_VALGRIND");
    return do_valgrind != 0;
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
inline void setExtendedValidation(bool value) 
{
    static UTL_DRIVER_MANAGER *dvrMgr(UTL_DRIVER_MANAGER::GetDriverManager());
    dvrMgr->SetExtendedValidation(value);
    EV_CURTP->SetExtendedValidationMode(value);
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
inline std::string className(const std::string& prettyFunction)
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
inline string stringVar(const char* name, string result = "")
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
inline int32_t intVar(const char* name, int result = 0)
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
inline double floatVar(const char* name, double result = 0)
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
inline int32_t verboseLevel()
{
    static char *tmp = getenv("VERBOSE");
    int32_t verboseLevel = intVar("Verbose");

    if (tmp)
        verboseLevel = max(verboseLevel, (int32_t) strtol(tmp, 0, 10));
    return verboseLevel;
}


////////////////////////////////////////////////////////////////////////////////
//
inline int32_t verboseCount()
{
    static char *tmp = getenv("VERBOSE_COUNT");
    int32_t verboseCount = intVar("VerboseCount");

    if (tmp)
        verboseCount = max(verboseCount, (int32_t) strtol(tmp, 0, 10));

    return ((verboseCount == 0) ? 5 : verboseCount);
}

////////////////////////////////////////////////////////////////////////////////
//
// This is used to guardband the limits in checkClose(). By default the GuardBand is 1 (100%)
// To tighten the limits set guardband to 0.9, 0.8,... (90 or 80 percent)
inline double getGuardBand()
{
    static double gBand(1.0); // default to no Guardband
    double value = floatVar("CHECK_CLOSE_GUARDBAND", 1.0);
    static char *tmp = getenv("CHECK_CLOSE_GUARDBAND");
    if (tmp)
        value = (double) atof(tmp);

    if (gBand != value) {
        gBand = value;
        std::cout << " CHECK_CLOSE_GUARDBAND changed to " << gBand << std::endl;
    }
    return value;
}

////////////////////////////////////////////////////////////////////////////////
//
inline void dprintf(const char* format, ...)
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
// Common label usage: AfterTest, AfterSetup, AfterStart, AfterNext, OnFail
//
// BREAKPOINT("AfterTest", "User defined context message", passFlag)
////////////////////////////////////////////////////////////////////////////////
inline void Breakpoint(const char* file, int line, const char* func, const char* label, const char* msg_in, bool passFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s) : %i", msg_in, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any))
    {
    }

    snprintf(byLabel, 512, "%s", label);
    if (RunTime.BreakpointActive(byLabel))
    {
    }

    snprintf(byFunc, 512, "TEST(%s)", func);
    if (RunTime.BreakpointActive(byFunc))
    {
    }

    if (RunTime.BreakpointActive("OnFail") && !passFlag)
    {
        cout << msg << endl;
        RunTime.Breakpoint("OnFail", msg);
    }
    else if (boolVar("CompoundBreakpoints", true))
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
        bool bp_executed = false;
        if (RunTime.BreakpointActive(byFunc))
        {
            bp_executed = true;
            cout << msg << endl;
            RunTime.Breakpoint(byFunc, msg);
        }
        if (RunTime.BreakpointActive(byLabel))
        {
            bp_executed = true;
            cout << msg << endl;
            RunTime.Breakpoint(byLabel, msg);
        }
        if (!bp_executed && RunTime.BreakpointActive(any))
        {
            cout << msg << endl;
            RunTime.Breakpoint(any, msg);
        }
    }
}

inline void Breakpoint(const char* file, int line, const char* func, string label, string msg)
{
  Breakpoint(file, line, func, label.c_str(), msg.c_str());
}

#define BREAKPOINT_2(label, passFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(), (label), (label), passFlag)

#define BREAKPOINT_3(label, msg, passFlag)  Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(), (label), (msg), passFlag)
#define BREAKPOINT_(_1, _2, _3,  N, ...) N
#define BREAKPOINT(...) BREAKPOINT_(__VA_ARGS__, BREAKPOINT_3, BREAKPOINT_2)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
inline string resourceName(PinM pin, SITE siteNo)
{
    return (const char*) pin.GetChannelName(siteNo);
}
////////////////////////////////////////////////////////////////////////////////
//
inline std::string pinName(PinM pin)
{
    return (const char*) pin.GetName();
}

////////////////////////////////////////////////////////////////////////////////
//
inline size_t pinColumnWidthMax(PinML pins)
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
inline size_t resourceColumnWidthMax(PinML pins, Sites sites = LoadedSites)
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
inline size_t enumColumnWidthMax(EnumM1D<T> var)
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
inline uint32_t enumColumnWidthMax(EnumS1D<T> var)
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
        if ((isEUT() || isHUT()) && boolVar("BusTracer", false))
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
        if ((isEUT() || isHUT()) && mIsOwner)
        {
            Core::TesterBus::TesterItf::disableLog();
            sleep(1); // give time for logger to flush output
        }
    }

    void tracerMark(std::string const &name) {
        if (Core::TesterBus::TesterItf::isLoggingOn()) {
            Cosmos::AutoLog log; // AutoLog must be temp object.
            log << "#<traceMark:" << name << "/> ********" << std::endl;
        }
    }
};

BusTracer busTracer;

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
        std::cout << "================================================================" << std::endl;

        if (boolVar(mTestName.c_str(), true) && doNotSkipFlag)
        {
            mEnabled = true;
            std::ostringstream stm;
            stm << "TEST(" << mTestName << "):" << mLineNo << " begin";
            std::cout << stm.str() << std::endl;
            busTracer.on();
            busTracer.tracerMark(stm.str());
        }
        else
        {
            mEnabled = false;
            if (!boolVar(mTestName.c_str(), true))
                std::cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... The test is disabled." << std::endl;
            else
                std::cout << "TEST(" << mTestName << "):" << mLineNo << " skipping... Test is skipped due to negative results of previous tests." << std::endl;
        }
    }

    ~PrologueEpilogue()
    {
        if (mEnabled)
        {
            std::ostringstream stm;
            stm << "TEST(" << mTestName << "):" << mLineNo << " end" << " elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime);
            std::cout << stm.str() << std::endl << std::endl;
            busTracer.tracerMark(stm.str());
            busTracer.off();
        }
    }

public:
    bool mEnabled;
    std::string mFileName;
    uint32_t mLineNo;
    std::string mTestName;
    LTXC::Cosmos::CpuTickTime StartTime;
};

#define PrintTestName(); \
    PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, true); \
    if (!prologueEpilogue.mEnabled) return;

////////////////////////////////////////////////////////////////////////////////
//
inline void subTestHeader(std::string const &str, int level = 2) {
  if (verboseLevel() >= level) {
    static char const padding[] = "----";
    std::string pad(padding);
    for (int idx(2); idx < level; ++idx)
      pad += padding;
    std::ostringstream stm;
    stm << "  " << pad << " " << str << " " << pad;
    std::cout << stm.str() << std::endl;
    busTracer.tracerMark(stm.str());
  }
}

////////////////////////////////////////////////////////////////////////////////
//
inline UnsignedM1D regRead(PinML pinML, uint32_t regNo, uint32_t mask, uint32_t offset)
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
    uint32_t displayRecords = 0;
    uint32_t maxRecords = verboseCount();
    uint32_t verboseLvl = verboseLevel();

    utl_IPinML pins = UTL_GetInternalPinML(pinML);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    uint32_t numPins = pinML.GetNumPins();

    for (SiteIter siteIter = ActiveSites.Begin(); !siteIter.End(); ++siteIter)
    {
        SITE siteNo = siteIter.GetValue();
        displayRecords = 0;
        result = true;

        for (uint32_t pinNo = 0; (pinNo < numPins) && (displayRecords < maxRecords); pinNo++)
        {
            const utl_PinSRec& pinSrec = pins.GetFilteredPinRec(siteNo, pinNo);

            if (pinSrec.Valid())
            {
                reg.setResource(pinSrec.GetTesterBusResourceItem());
                uint32_t value = (reg.read(regNo) & mask) >> offset;
                uint32_t expectedValue = expectedValues[siteNo][pinSrec.GetPinIndex()];

                bool pass = (value == expectedValue);
                result &= pass;
                if ((!result && verboseLvl < 5) || (verboseLvl >= 5))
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
                        pinColumnWidth, (const char*) pinSrec.GetPinName(),
                        siteNo,
                        resourceColumnWidth, (const char*) pinSrec.GetResourceName(),
                        registerColumnWidth,
                        regName,
                        mask,
                        offset, value, expectedValue, passFail[pass]);
                    ++displayRecords;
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
                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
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
    uint32_t firstRecord = 0;
    uint32_t count = 0;
    
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
                if (!pass && verboseLevel() < 5)
                    firstRecord = count;
                ++count;
            }
        }
    }
        
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        static const char* enumNames[] = { "FALSE", "TRUE" };

        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count

        dprintf("   %-*s%5s %-*s%9s%9s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%9s%9s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");
        
        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount ; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                   // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) 
                    {
                        bool result = (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
                        dprintf("   %-*s%5d %-*s%9s%9s%5s\n",
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                enumNames[actual[siteNo][pinNo]],
                                enumNames[expected[siteNo][pinNo]], passFail[result]);
                    }
                    ++count;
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
                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    val, val);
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
    uint32_t firstRecord = 0;
    uint32_t count = 0;
    
    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
                if (!pass && verboseLevel() < 5)
                    firstRecord = count;
                ++count;                
            }
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count

        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) 
                    {
                        bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];
                        dprintf("   %-*s%5d %-*s%14d%14d%5s\n",
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                actual[siteNo][pinNo], expected[siteNo][pinNo], passFail[result]);
                    }
                    ++count;                            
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
                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    val, val);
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
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                sampleNo, samples[siteNo][pinNo][sampleNo]);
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
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
                if (!pass && verboseLevel() < 5)
                    firstRecord = count;
                ++count;
            }
        }
    }
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0;  // reset count

        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) 
                    {
                        bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];
                        dprintf("   %-*s%5d %-*s%14d%14d%5s\n",
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                actual[siteNo][pinNo], expected[siteNo][pinNo], passFail[result]);
                    }
                    ++count;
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
template<typename TM2D>
inline bool checkEqual(PinML const &pins, TM2D const &expected, TM2D const &actual)
{
    uint32_t numPins = pins.GetNumPins();
    bool pass(expected.GetSize(1) == actual.GetSize(1));

    if (numPins) {
        uint32_t numSamples(std::min(expected.GetSize(1), actual.GetSize(1)));
        uint32_t firstRecord = 0;
        uint32_t count = 0;

        ////////////////////////////////////////////////////////////////////////////
       for (SiteIter str = ActiveSites.Begin(); !str.End() && pass; ++str) {
            SITE siteNo = str.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && pass; ++pinNo) {
                if (pins[pinNo].GetChannelName(siteNo) != "") {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples; ++sampleNo) {
                        pass = (actual[siteNo][pinNo][sampleNo] == expected[siteNo][pinNo][sampleNo]);
                        if (!pass && verboseLevel() < 5)
                            firstRecord = count;                        
                        ++count;
                    }
                }
            }
        }
        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5) {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
            uint32_t maxCount = verboseCount() + firstRecord;
            count = 0; // reset count

            dprintf("    %-*s%5s %-*s%6s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "P/F");
            dprintf("    %-*s%5s %-*s%6s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------------", "-------------", "----");

            for (SiteIter str = ActiveSites.Begin(); !str.End() && count < maxCount; ++str) {
                SITE siteNo = str.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; ++pinNo) {
                    if (pins[pinNo].GetChannelName(siteNo) != "") {
                        uint32_t sampleNo = 0;
                        for (; sampleNo < numSamples && count < maxCount; ++sampleNo) {
                            // start to print from first fail if there is fail, or first pass if all pass
                            if (count >= firstRecord) {
                                bool result = (actual[siteNo][pinNo][sampleNo] == expected[siteNo][pinNo][sampleNo]);
                                if ((!result && verboseLevel() < 5) || verboseLevel() >= 5)
                                  dprintf("    %-*s%5d %-*s%6d    0x%08X    0x%08X%5s\n",
                                        pinColumnWidth, (const char*) pins[pinNo].GetName(), siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo, actual[siteNo][pinNo][sampleNo], expected[siteNo][pinNo][sampleNo], passFail[result]);
                            }
                            ++count;
                        }

                        for (uint32_t sampleMax(actual.GetSize(1)); sampleNo < sampleMax && count < maxCount; ++sampleNo) {
                            if (count >= firstRecord)
                                dprintf("    %-*s%5d %-*s%6d    0x%08X    0x%08X%5s\n",
                                        pinColumnWidth, (const char*) pins[pinNo].GetName(), siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo, actual[siteNo][pinNo][sampleNo], "-------------", passFail[0]);
                            ++count;
                        }
                        for (uint32_t sampleMax(expected.GetSize(1)); sampleNo < sampleMax && count < maxCount; ++sampleNo) {
                            if (count >= firstRecord)
                                dprintf("    %-*s%5d %-*s%6d    0x%08X    0x%08X%5s\n",
                                        pinColumnWidth, (const char*) pins[pinNo].GetName(), siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo, "-------------", expected[siteNo][pinNo][sampleNo], passFail[0]);
                            ++count;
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
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();
        pass = (actual[siteNo] == expected[siteNo]);
        if (!pass && verboseLevel() < 5)
            firstRecord = count;
        ++count;        
    }
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count
        
        dprintf("   %6s%14s%14s%6s\n", "site", "actual", "expected", "P/F");
        dprintf("   %6s%14s%14s%6s\n", "----", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            // start to print from first fail if there is fail, or first pass if all pass
            if (count >= firstRecord) 
            {        
                SITE siteNo = it.GetValue();
                bool result = actual[siteNo] == expected[siteNo];
    
                dprintf("   %6d%14d%14d%6s\n", siteNo, (int) actual[siteNo], (int) expected[siteNo], passFail[result]);
            }
            ++count;
        }
        dprintf("\n");
    }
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

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, UnsignedM expected, UnsignedM1D actual)
{
    return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, UnsignedM expected, UnsignedM actual)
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
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                sampleNo, samples[siteNo][pinNo][sampleNo]);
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
                        pinColumnWidth, (const char*) pin.GetName(),
                        siteNo,
                        resourceColumnWidth, resourceName(pin, siteNo).c_str(),
                        sampleNo, samples[siteNo][sampleNo]);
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
                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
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

    dprintf("   %5s %4d %14s\n", "site", "sample", "value");
    dprintf("   %5s %4d %14s\n", "----", "------", "-----");

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
        {
            dprintf("   %5s %4d %14.6g\n",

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
    bool pass = true;
    double const guardBand(getGuardBand());
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();

        double val = actual[siteNo];
        double tol(fabs(tolerance[siteNo]) * guardBand);
        double lo = expected[siteNo] - tol;
        double hi = expected[siteNo] + tol;
        //make sure we will not compare nan values
        if (!isNan(lo) || !isNan(val)) pass = (lo <= val) && (val <= hi);
        if (!pass && verboseLevel() < 5)
            firstRecord = count;
        ++count;            
    }
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count
        
        dprintf("   %5s%14s%14s%10s%5s\n", "site", "actual", "expected", "+/-", "P/F");
        dprintf("   %5s%14s%14s%10s%5s\n", "----", "------", "--------", "---", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            // start to print from first fail if there is fail, or first pass if all pass
            if (count >= firstRecord) 
            {
      
                SITE siteNo = it.GetValue();
    
                double val = actual[siteNo];
                double tol(fabs(tolerance[siteNo]) * guardBand);
                double lo = expected[siteNo] - tol;
                double hi = expected[siteNo] + tol;
    
                int result = true;
                if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);
                dprintf("   %5d%14.6g%14.6g%10.3e%5s\n", siteNo, (double) val, (double) expected[siteNo], tol, passFail[result]);
            }
            ++count;
        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// FloatM1D
inline bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
{
    bool pass = true;
    double const guardBand(getGuardBand());
    uint32_t numPins = pins.GetNumPins();
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    double val = actual[siteNo][pinNo];
                    double tol(fabs(tolerance[siteNo][pinNo]) * guardBand);
                    double lo = expected[siteNo][pinNo] - tol;
                    double hi = expected[siteNo][pinNo] + tol;

                    //make sure we will not compare nan values
                    if (!isNan(lo) || !isNan(val)) pass = (lo <= val) && (val <= hi);
                    if (!pass && verboseLevel() < 5)
                        firstRecord = count;
                    ++count;
                    
                }
            }
        }
        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
            uint32_t maxCount = verboseCount() + firstRecord;
            count = 0; // reset count

            dprintf("    %-*s%5s %-*s%14s%14s%10s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "+/-", "diff", "diff (%)", "P/F");
            dprintf("    %-*s%5s %-*s%14s%14s%10s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---", "----", "--------", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        // start to print from first fail if there is fail, or first pass if all pass
                        if (count >= firstRecord) 
                        {                        
                            double val = actual[siteNo][pinNo];
                            double tol(fabs(tolerance[siteNo][pinNo]) * guardBand);
                            double lo = expected[siteNo][pinNo] - tol;
                            double hi = expected[siteNo][pinNo] + tol;
    
                            //make sure we will not compare nan values
                            int result = true;
                            if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);
    
                            dprintf("    %-*s%5d %-*s%14.6g%14.6g%10.2e%10.2e%10.2f%5s\n",
                                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                    siteNo,
                                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                    val, expected[siteNo][pinNo], tol, expected[siteNo][pinNo] - val,
                                    (val / expected[siteNo][pinNo] - 1) * 100,
                                    passFail[result]);
                        }
                        ++count;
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
// FloatM1D PinM
inline bool checkClosePinM(PinM pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
{
    bool pass = true;
    double const guardBand(getGuardBand());
    uint32_t numSamples = expected.GetSize();
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();
        if (pins.GetChannelName(siteNo) != "")
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; sampleNo++)
            {
                double val = actual[siteNo][sampleNo];
                double tol(fabs(tolerance[siteNo][sampleNo]) * guardBand);
                double lo = expected[siteNo][sampleNo] - tol;
                double hi = expected[siteNo][sampleNo] + tol;

                if (!isNan(lo) || !isNan(val)) pass = (lo <= val) && (val <= hi);
                if (!pass && verboseLevel() < 5)
                    firstRecord = count;
                ++count;
                
            }
        }
    }
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count

        dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "diff", "P/F");
        dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------", "-------", "---", "-----", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();
            if (pins.GetChannelName(siteNo) != "")
            {
                for (uint32_t sampleNo = 0; sampleNo < numSamples && count < maxCount; sampleNo++)
                {
                    // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) 
                    {                
                        double val = actual[siteNo][sampleNo];
                        double tol(fabs(tolerance[siteNo][sampleNo]) * guardBand);
                        double lo = expected[siteNo][sampleNo] - tol;
                        double hi = expected[siteNo][sampleNo] + tol;
    
                        int result = true;
                        if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);
    
                        dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                pinColumnWidth, (const char*) pins.GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins, siteNo).c_str(),
                                sampleNo, val, expected[siteNo][sampleNo], tol, expected[siteNo][sampleNo] - val, passFail[result]);
                    }
                    ++count;
                }
                if (numSamples > 1) dprintf("\n");
            }
        }
        if (ActiveSites.GetNumSites() > 1) dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// FloatM2D
inline bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
{
    bool pass = true;
    double const guardBand(getGuardBand());
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = expected.GetSize(1);
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; sampleNo++)
                    {
                        double val = actual[siteNo][pinNo][sampleNo];
                        double tol(fabs(tolerance[siteNo][pinNo][sampleNo]) * guardBand);
                        double lo = expected[siteNo][pinNo][sampleNo] - tol;
                        double hi = expected[siteNo][pinNo][sampleNo] + tol;

                        if (!isNan(lo) || !isNan(val)) pass = (lo <= val) && (val <= hi);
                        if (!pass && verboseLevel() < 5)
                            firstRecord = count;
                        ++count;
                    }
                }
            }
        }
        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
            uint32_t maxCount = verboseCount() + firstRecord;
            count = 0; // reset count

            dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "diff", "P/F");
            dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------", "-------", "---", "-----", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        for (uint32_t sampleNo = 0; sampleNo < numSamples && count < maxCount; sampleNo++)
                        {
                            // start to print from first fail if there is fail, or first pass if all pass
                            if (count >= firstRecord) 
                            {
                                double val = actual[siteNo][pinNo][sampleNo];
                                double tol(fabs(tolerance[siteNo][pinNo][sampleNo]) * guardBand);
                                double lo = expected[siteNo][pinNo][sampleNo] - tol;
                                double hi = expected[siteNo][pinNo][sampleNo] + tol;
    
                                int result = true;
                                if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);

                                if ((!result && verboseLevel() < 5) || verboseLevel() >= 5)
                                  dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                        pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                        siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo, val, expected[siteNo][pinNo][sampleNo], tol, expected[siteNo][pinNo][sampleNo] - val, passFail[result]);
                            }
                            ++count;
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
    bool pass = true;
    double const guardBand(getGuardBand());
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = actual.GetSize(1);
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    if (numPins)
    {
        ////////////////////////////////////////////////////////////////////////////
        for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; sampleNo++)
                    {
                        double val = actual[siteNo][pinNo][sampleNo];
                        double tol(fabs(tolerance[siteNo][pinNo]) * guardBand);
                        double lo = expected[siteNo][pinNo] - tol;
                        double hi = expected[siteNo][pinNo] + tol;

                        if (!isNan(lo) || !isNan(val)) pass = (lo <= val) && (val <= hi);
                        if (!pass && verboseLevel() < 5)
                            firstRecord = count;
                        ++count;                        
                    }
                }
            }
        }
        ////////////////////////////////////////////////////////////////////////////
        if (!pass || verboseLevel() >= 5)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
            uint32_t maxCount = verboseCount() + firstRecord;
            count = 0; // reset count
            
            dprintf("    %-*s%5s %-*s%7s%14s%14s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "P/F");
            dprintf("    %-*s%5s %-*s%7s%14s%14s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "------", "--------", "---", "---");

            for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount ; ++it)
            {
                SITE siteNo = it.GetValue();

                for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        // start to print from first fail if there is fail, or first pass if all pass
                        if (count >= firstRecord) 
                        {                    
                            for (uint32_t sampleNo = 0; sampleNo < numSamples && count < maxCount; sampleNo++)
                            {
                                double val = actual[siteNo][pinNo][sampleNo];
                                double tol(fabs(tolerance[siteNo][pinNo]) * guardBand);
                                double lo = expected[siteNo][pinNo] - tol;
                                double hi = expected[siteNo][pinNo] + tol;
    
                                int result = true;
                                if (!isNan(lo) || !isNan(val) || !isNan(hi)) result = (lo <= val) && (val <= hi);
    
                                dprintf("    %-*s%5d %-*s%7d%14.6g%14.6g%10.2e%5s\n",
                                        pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                        siteNo,
                                        resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                        sampleNo, val, expected[siteNo][pinNo], tol, passFail[result]);
                            }
                            if (numSamples > 1) dprintf("\n");
                        }
                        ++count;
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
inline bool checkClose(PinM pin, FloatM expected, FloatM measure, FloatM tolerance)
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
//
inline bool checkClosePinM(PinM pins, FloatM1D expected, FloatM1D actual, double tolerance)
{
    uint32_t numSamples = actual.GetSize();
    return checkClosePinM(pins, expected, actual, FloatM1D(numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClosePinM(PinM pins, double expected, FloatM1D actual, FloatM1D tolerance)
{
    uint32_t numSamples = actual.GetSize();
    return checkClosePinM(pins, FloatM1D(numSamples, expected), actual, tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClosePinM(PinM pins, double expected, FloatM1D actual, double tolerance)
{
    uint32_t numSamples = actual.GetSize();
    return checkClosePinM(pins, FloatM1D(numSamples, expected), actual, FloatM1D(numSamples, tolerance));
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkGreater(FloatM actual, FloatM expectedMinimum)
{
    bool pass = (actual > expectedMinimum);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;
    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %6s%20s%14s%6s\n", "site", "expectedMinimum", "actual", "P/F");
        dprintf("   %6s%20s%14s%6s\n", "----", "---------------", "------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();
            bool result = actual[siteNo] > expectedMinimum[siteNo];
            if (!result && (count == -1))
                count = 0;
            if (count >= 0) {
                dprintf("   %6d%20g%14g%6s\n", siteNo, (double) expectedMinimum[siteNo], (double) actual[siteNo], passFail[result]);
                ++count;
            }
        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkLess(FloatM actual, FloatM expectedMaximum)
{
    bool pass = (actual < expectedMaximum);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %6s%20s%14s%6s\n", "site", "expectedMaximum", "actual", "P/F");
        dprintf("   %6s%20s%14s%6s\n", "----", "---------------", "------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();
            bool result = actual[siteNo] < expectedMaximum[siteNo];
            if (!result && (count == -1))
                count = 0;
            if (count >= 0) {
                dprintf("   %6d%20g%14g%6s\n", siteNo, (double) expectedMaximum[siteNo], (double) actual[siteNo], passFail[result]);
                ++count;
            }
        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkGreaterOrEqual(FloatM actual, FloatM expectedMinimum)
{
    bool pass = (actual >= expectedMinimum);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %6s%20s%14s%6s\n", "site", "expectedMinimum", "actual", "P/F");
        dprintf("   %6s%20s%14s%6s\n", "----", "---------------", "------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();
            bool result = actual[siteNo] >= expectedMinimum[siteNo];
            if (!result && (count == -1))
                count = 0;
            if (count >= 0) {
                dprintf("   %6d%20g%14g%6s\n", siteNo, (double) expectedMinimum[siteNo], (double) actual[siteNo], passFail[result]);
                ++count;
            }
        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkLessOrEqual(FloatM actual, FloatM expectedMaximum)
{
    bool pass = (actual <= expectedMaximum);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;

    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %6s%20s%14s%6s\n", "site", "expectedMaximum", "actual", "P/F");
        dprintf("   %6s%20s%14s%6s\n", "----", "---------------", "------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();
            bool result = actual[siteNo] <= expectedMaximum[siteNo];
            if (!result && (count == -1))
                count = 0;
            if (count >= 0) {
                dprintf("   %6d%20g%14g%6s\n", siteNo, (double) expectedMaximum[siteNo], (double) actual[siteNo], passFail[result]);
                ++count;
            }
        }
        dprintf("\n");
    }
    return pass;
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
inline void dump(EnumM1D<T> value)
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
                    enumColumnWidth, strstr(value[no][siteNo].GetText(), "::") + 2);
        }
        if (size > 1) dprintf("\n");
    }
    if (size == 1) dprintf("\n");
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline void dump(EnumM<T> value)
{
    dump(EnumM1D<T>(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline void dump(EnumS1D<T> value)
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
inline void dump(PinML pins, EnumM1D<T> value)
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
                    pinColumnWidth, (const char*) pins[pinNo].GetName(),
                    siteNo,
                    resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                    enumColumnWidth, strstr(value[pinNo][siteNo].GetText(), "::") + 2);
        }
        if (numPins > 1) dprintf("\n");
    }
    if (numPins == 1) dprintf("\n");
}
////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline void dump(PinM pin, EnumM<T> value)
{
    dump(pin, EnumM1D<T>(1, value));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline bool checkEqual(EnumM1D<T> expected, EnumM1D<T> actual)
{
    bool pass = (expected == actual);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t enumColumnWidth1 = enumColumnWidthMax(actual);
        uint32_t enumColumnWidth2 = enumColumnWidthMax(expected);
        uint32_t size = expected.GetSize();

        dprintf("    %4s%5s%-*s%-*s%5s\n", "no  ", "site", enumColumnWidth1, "actual", enumColumnWidth2, "expected", "P/F");
        dprintf("    %4s%5s%-*s%-*s%5s\n", "----", "----", enumColumnWidth1, "------", enumColumnWidth2, "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t no = 0; no < size && count < maxCount; no++)
            {
                bool result = expected[siteNo][no] == actual[siteNo][no];
                if (!result && (count == -1))
                    count = 0;
                if (count >= 0) {
                    dprintf("    %4d%5d%-*s%-*s%5s\n",
                            no,
                            siteNo,
                            enumColumnWidth1, strstr(actual[no][siteNo].GetText(), "::") + 2,
                            enumColumnWidth2, strstr(expected[no][siteNo].GetText(), "::") + 2,
                            passFail[result]);
                    ++count;
                }
            }
            if (size > 1) dprintf("\n");
        }
        if (size == 1) dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline bool checkEqual(PinML pins, EnumM1D<T> expected, EnumM1D<T> actual)
{
    bool pass = (expected == actual);
    uint32_t maxCount = verboseCount();
    int count = pass ? 0 : -1;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t enumColumnWidth1 = enumColumnWidthMax(actual);
        uint32_t enumColumnWidth2 = enumColumnWidthMax(expected);
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t size = expected.GetSize();

        dprintf("    %-*s%5s %-*s %-*s %-*s %5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", enumColumnWidth1, "actual", enumColumnWidth2, "expected", "P/F");
        dprintf("    %-*s%5s %-*s %-*s %-*s %5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", enumColumnWidth1, "------", enumColumnWidth2, "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t no = 0; no < size && count < maxCount; no++)
            {
                bool result = expected[siteNo][no] == actual[siteNo][no];
                if (!result && (count == -1))
                    count = 0;
                if (count >= 0) 
                {
                    dprintf("    %-*s%5d %-*s %-*s %-*s %5s\n",
                            pinColumnWidth, (const char*) pins[no].GetName(),
                            siteNo,
                            resourceColumnWidth, resourceName(pins[no], siteNo).c_str(),
                            enumColumnWidth1, strstr(actual[no][siteNo].GetText(), "::") + 2,
                            enumColumnWidth2, strstr(expected[no][siteNo].GetText(), "::") + 2,
                            passFail[result]);
                    ++count;
                }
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
inline bool checkEqual(PinML pins, int expected, EnumM1D<T> actual)
{
    return checkEqual(pins, EnumM1D<T>(pins.GetNumPins(), (T) expected), actual);
}
/////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline bool checkEqual(PinM pin, int expected, EnumM<T> actual)
{
    return checkEqual(pin, expected, EnumM1D<T>(1, actual));
}

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline bool checkEqual(EnumS<T> expected, EnumS<T> actual)
{
    bool pass = (expected == actual);
    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %18s%18s%6s\n", "actual", "expected", "P/F");
        dprintf("   %18s%18s%6s\n", "-------", "---------", "----");
        dprintf("   %18s%18s%6s\n\n", strstr(actual.GetText(), "::") + 2, strstr(expected.GetText(), "::") + 2, passFail[pass]);
    }
    return pass;
}

template<class T>
inline bool checkEqual(int expected, EnumS<T> actual)
{
    return checkEqual((EnumS<T> ) expected, actual);
}

/////////////////////////////////////////////////////////////////////////////////
//                                                                             //
//                                String                                       //
//                                                                             //
/////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, StringM1D expected, StringM1D actual)
{
    bool pass = true;
    uint32_t numPins = pins.GetNumPins();
    uint32_t firstRecord = 0;
    uint32_t count = 0;

    ////////////////////////////////////////////////////////////////////////////
    for (SiteIter it = ActiveSites.Begin(); !it.End() && pass; ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins && pass; pinNo++)
        {
            if (pins[pinNo].GetChannelName(siteNo) != "")
            {
                pass = (actual[siteNo][pinNo] == expected[siteNo][pinNo]);
                if (!pass && verboseLevel() < 5)
                    firstRecord = count;
                ++count;
            }
        }
    }
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t pinColumnWidth = pinColumnWidthMax(pins);
        uint32_t resourceColumnWidth = resourceColumnWidthMax(pins);
        uint32_t maxCount = verboseCount() + firstRecord;
        count = 0; // reset count

        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "actual", "expected", "P/F");
        dprintf("   %-*s%5s %-*s%14s%14s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "--------", "---");

        for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
        {
            SITE siteNo = it.GetValue();

            for (uint32_t pinNo = 0; pinNo < numPins && count < maxCount; pinNo++)
            {
                if (pins[pinNo].GetChannelName(siteNo) != "")
                {
                    // start to print from first fail if there is fail, or first pass if all pass
                    if (count >= firstRecord) 
                    {                                    
                        bool result = actual[siteNo][pinNo] == expected[siteNo][pinNo];
                        string actualStr(actual[siteNo][pinNo]);
                        string expectedStr(expected[siteNo][pinNo]);
                        dprintf("   %-*s%5d %-*s%14s%14s%5s\n",
                                pinColumnWidth, (const char*) pins[pinNo].GetName(),
                                siteNo,
                                resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                actualStr.c_str(), expectedStr.c_str(), passFail[result]);
                    }
                    ++count;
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
inline bool checkEqual(set<string> expectedSet, StringS1D actual)
{
    bool pass = true;
    set<string> actualSet;
    for (RStringS1DIter it = actual.Begin(); !it.End(); ++it)
    {
        actualSet.insert(string(*it));
    }

//    int size = max(expectedSet.size(), actualSet.size());

    pass = (actualSet == expectedSet);

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        uint32_t maxCount = verboseCount();
        int count = pass ? 0 : -1;
        
        dprintf("   %18s%18s\n", "actual", "expected");
        dprintf("   %18s%18s\n", "-------", "---------");

        set<string>::iterator actualIt = actualSet.begin();
        set<string>::iterator expectedIt = expectedSet.begin();
        for (; (expectedIt != expectedSet.end() || actualIt != actualSet.end()) && count < maxCount;)
        {
            string expected = "";
            string actual = "";

            if (expectedIt != expectedSet.end()) expected = *expectedIt++;
            if (actualIt != actualSet.end()) actual = *actualIt++;
            int result = expected.compare(actual);
            if (result && (count == -1))
                count = 0;
            if (count >= 0) {
                dprintf("   %18s%18s\n", actual.c_str(), expected.c_str());
                ++count;
            }

        }
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(string expectedStr, StringS actual)
{
    bool pass = true;
    string actualStr(actual);
    pass = (actualStr == expectedStr);

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 5)
    {
        dprintf("   %32s%32s\n", "actual", "expected");
        dprintf("   %32s%32s\n", "-------", "---------");
        dprintf("   %32s%32s\n", actualStr.c_str(), expectedStr.c_str());
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, StringM expected, StringM1D actualM1D)
{
    return checkEqual(pins, StringM1D(pins.GetNumPins(), expected), actualM1D);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinM pins, StringM expected, StringM actual)
{
    return checkEqual(pins, StringM1D(1, expected), StringM1D(1, actual));
}

#ifdef UNUSED_CODE
////////////////////////////////////////////////////////////////////////////////
//
inline void dump(PinM pin, TMResultM value)
{
    dump(pin, TMResultM1D(1, value));
}

inline bool checkEqual(PinML pins, TM_RESULT expected, TMResultM1D actualM1D)
{
    return checkEqual(pins, TMResultM1D(pins.GetNumPins(), expected), actualM1D);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkEqual(PinML pins, TM_RESULT expected, TMResultM actual)
{
    return checkEqual(pins, expected, TMResultM1D(1, actual));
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

////////////////////////////////////////////////////////////////////////////////
//
void selfTest(PinM pin)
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
    VERBOSE(checkEqual(pin, CONNECT_ON, ConnectStateM(CONNECT_OFF)));
    VERBOSE(checkEqual(set<string> { "elem2" }, StringS1D(1, "elem1")));
    VERBOSE(checkEqual(string("elem2"), StringS("elem1")));

    ////////////////////////////////////////////////////////////////////////////
    VERBOSE(checkRegister(pin, "NULL", 0, 0, 0, -1));
    VERBOSE(regRead(pin, 0, 0, 0));
    VERBOSE(regWrite(pin, 0, 0, 0, 0));
    VERBOSE(regWrite(pin, 0, 0, 0, 0, 0));

    BREAKPOINT("AfterTest", 1);
}
#endif // UNUSED_CODE

}
