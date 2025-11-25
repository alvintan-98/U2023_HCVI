/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include <UnisonDriver.h>
#include <utl_PinML.h>
#include "cosmos/cosmlib/bitmask/BitMask.h"
#include "cosmos/cosmlib/thread_support/AtomicCounter.h"
#include <dev/unit_test/UTL_UnitTestUtilities.h>

#include <testerbus/hwaccess/HWContext.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/resource/Resource.h>
#include <testerbus/manager/ThreadInfo.h>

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
    PrologueEpilogue(string fileName, uint32_t lineNo, string testName)
    {
        mFileName = fileName;
        mLineNo = lineNo;
        mTestName = testName;
        cout << "================================================================" << std::endl;

        if (boolVar(mTestName.c_str()))
        {
            mEnabled = true;
            cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << std::endl;
        }
        else
        {
            mEnabled = false;
            cout << "TEST(" << mTestName << "):" << mLineNo << " skipping" << std::endl;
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

//------------------------------------------------------------------------------
#define PrintTestName(); \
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


///////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(BoolM expected, BoolM actual)
{
    bool pass = (expected == actual);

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

            printf("%6d%14d%14d%6s\n", siteNo, (uint32_t) actual[siteNo], (uint32_t) expected[siteNo], result);
        }
    }
    return pass;
}

///////////////////////////////////////////////////////////////////////////////
//
static bool checkEqual(bool expected, BoolM actual)
{
    return checkEqual(BoolM(expected), actual);
}

////////////////////////////////////////////////////////////////////////////////
//
int32_t checkEqual(UnsignedM1D expectData, UnsignedM1D actualData, uint32_t mask)
{
    int32_t result = expectData.GetSize() > actualData.GetSize();
    uint32_t numWords = min(expectData.GetSize(), actualData.GetSize());

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()) && (result == 0); ++siteItr)
    {
        SITE site = *siteItr;

        for (uint32_t wordNo = 0; (wordNo < numWords) && (result == 0); wordNo++)
        {
            uint32_t expectWord = mask & expectData[site][wordNo];
            uint32_t actualWord = mask & actualData[site][wordNo];

            result = expectWord - actualWord;
        }
    }

    ////////////////////////////////////////////////////////////////////////////

    if (result || verboseLevel() >= 4)
    {

        printf("Site WordNo   array1                            array2                            diff\n");
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = *siteItr;

            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                uint32_t expectWord = mask & expectData[site][wordNo];
                uint32_t actualWord = mask & actualData[site][wordNo];
                uint32_t diffWord = expectWord ^ actualWord;

                printf("%4d%7d   ", site, wordNo);

                for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                {
                    uint32_t bit = (expectWord >> (31 - bitNo)) & 0x00000001;
                    printf("%d", bit);
                }
                printf("  ");

                for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                {
                    uint32_t bit = (actualWord >> (31 - bitNo)) & 0x00000001;
                    printf("%d", bit);
                }
                printf("  ");

                for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
                {
                    uint32_t bit = (diffWord >> (31 - bitNo)) & 0x00000001;
                    printf("%c", bit[".F"]);
                }
                printf("\n");
            }
            printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
        }
    }
    return !result;
}


//------------------------------------------------------------------------------

static bool checkEqual(TMResultM expectedM, TMResultM actualM)
{
    bool result = (expectedM == actualM);

    if (!result || verboseLevel() >= 4)
    {
        dprintf("%6s %10s %10s\n", "site", "expected", "actual");
        dprintf("%6s %10s %10s\n", "----", "----------", "----------");

        const char* enumToText[] = { "TM_PASS", "TM_FAIL", "TM_NOTEST", "TM_PARAM_FAIL", "TM_REPAIRABLE", "TM_TIMEOUT" };

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            SITE siteNo = it.GetValue();
            dprintf("%6d %10s %10s\n", siteNo, expectedM[siteNo][enumToText], actualM[siteNo][enumToText]);
        }
    }
    return result;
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

}
