#pragma once
#include <Unison.h> 

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <vector>
#include <string>
#include <map>
#include <algorithm>

#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "core/testerbus/manager/TesterItf.h"
#include "testerbus/hwaccess/HWContext.h"
#include "PinSupport.h"
#include "evc_RunTime.hxx"
#include "UTLDriver.h"

////////////////////////////////////////////////////////////////////////////////
using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;
////////////////////////////////////////////////////////////////////////////////
#define LOCAL static
#define CHECK_FALSE(x) CHECK(x == false)
////////////////////////////////////////////////////////////////////////////////
#define cinfo  cout<<__FILE__ << ":" << __LINE__ << ": info: "
#define cerror cout<<__FILE__ << ":" << __LINE__ << ": error: "
////////////////////////////////////////////////////////////////////////////////
#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)
////////////////////////////////////////////////////////////////////////////////
#define PrintEntryExitMessage() EntryExitMessage entryExitMessage(__FILE__, __LINE__, __CLASS_NAME__)
////////////////////////////////////////////////////////////////////////////////
LOCAL void print(PinML pinML, Sites sites = LoadedSites);

////////////////////////////////////////////////////////////////////////////////
LOCAL bool isOnTester();
LOCAL bool isSim();
LOCAL bool isEUT();
LOCAL bool isHUT();

////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool passFlag);
LOCAL void Breakpoint(const char* file, int line, const char* func, string label);

#define BREAKPOINT(name, passFlag)  Breakpoint(__FILE__,__LINE__,__FUNCTION__,(name), passFlag)

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////

LOCAL bool isGcov()
{
    static const char *do_gcov = getenv("DO_GCOV");
    return do_gcov != 0;
}

LOCAL uint32_t VerboseLevel()
{
    uint32_t verboseLevel = (uint32_t) IntS("Verbose");
    if (isGcov() && isSim()) verboseLevel = 99;
    return verboseLevel;
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool isOnTester()
{
    static bool onTester = evc_RunTime::ConnectedToTester();
    return onTester;
}

//------------------------------------------------------------------------------
LOCAL bool isSim()
{
    static bool val = LTXC::Core::TesterBusIf().isSimMode();
    return val;
}

//------------------------------------------------------------------------------
LOCAL bool isEUT()
{
    static bool val = UTL::SYS.GetProgramFileName().Length() == 0;
    return val;
}

//------------------------------------------------------------------------------
LOCAL bool isHUT()
{
    static bool val = UTL::SYS.GetProgramFileName().Length() != 0;
    return val;
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL void Breakpoint(const char* file, int line, const char* func, const char* label, bool passFlag)
{
    char msg[512];
    char any[512];
    char byFunc[512];
    char byLabel[512];

    snprintf(msg, 512, "Breakpoint \"%s\" at TEST(%s):%i", label, func, line);

    snprintf(any, 512, "%s", "Any");
    if (RunTime.BreakpointActive(any)) ;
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

    if (BoolS("VerboseOnFail") && !passFlag)
    {
        cout << endl;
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
LOCAL void Breakpoint(const char* file, int line, const char* func, string label)
{
    Breakpoint(file, line, func, label.c_str());
}

////////////////////////////////////////////////////////////////////////////////
LOCAL void print(PinML pinML, Sites sites)
{

    printf("%6s%6s", "No", "Name");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;
        printf("%16s_%-3d", "SITE", site);
    }

    printf("\n");
    printf("%6s%6s", "--", "----");
    for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
    {
        //SITE site = *siteItr;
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

            printf("%6d%6s", pinNo, s.str().c_str());

            for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE site = *siteItr;

                const utl_PinSRec& pinSrec = iPinM.GetPinRec(site, 0);
                printf("%10s (%3d,%3d)", UTL_DRIVER_MANAGER::GetDriverManager()->GetDriver("digital")->GetResourceManager()->GetHardwareTypeName(pinSrec.GetHardwareType()), pinSrec.GetBoardSlot(), pinSrec.GetBoardChannel());
            }
            printf("\n");
        }
    }
}
#if COMPILE_DEBUG_CODE
////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkEqual(BoolM& expected, BoolM& actual)
{
    return expected == actual;
}

//------------------------------------------------------------------------------
LOCAL void print(BoolM& expected, BoolM& actual)
{
    printf("%12s%16s%16s%12s\n", "SITE", "expected", "actual", "pass");
    printf("%12s%16s%16s%12s\n", "----", "--------", "------", "----");

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;

        bool e = expected[site];
        bool a = actual[site];

        printf("%12d%16s%16s%12s\n", site, (const char*[] )
                {   "False", "True"}[e], (const char*[] )
                {   "False", "True"}[a], (const char*[] )
                {   "-", "Y"}[e == a]);
    }
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkEqual(UnsignedM& expected, UnsignedM& actual)
{
    return expected == actual;
}

//------------------------------------------------------------------------------
LOCAL void print(UnsignedM& expected, UnsignedM& actual, uint32_t radix)
{
    printf("%12s%16s%16s%12s\n", "SITE", "expected", "actual", "pass");
    printf("%12s%16s%16s%12s\n", "----", "--------", "------", "----");

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;

        uint32_t e = expected[site];
        uint32_t a = actual[site];

        if (radix == 10) printf("%12d%16d%16d%12s\n", site, e, a, ((const char*[] )
                        {   "-", "Y"})[e == a]);
        if (radix == 16) printf("%12d%16X%16X%12s\n", site, e, a, ((const char*[] )
                        {   "-", "Y"})[e == a]);
    }
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkEqual(TMResultM& expected, TMResultM& actual)
{
    return expected == actual;
}

//------------------------------------------------------------------------------
LOCAL void print(TMResultM& expected, TMResultM& actual)
{
    map<TM_RESULT, const char*> name;

    name[TM_PASS] = "TM_PASS";                   ///< Test passed.
    name[TM_FAIL] = "TM_FAIL";///< Test failed.
    name[TM_NOTEST] = "TM_NOTEST";///< Test was not executed.
    name[TM_PARAM_FAIL] = "TM_PARAM_FAIL";///< Parameter check failed.
    name[TM_REPAIRABLE] = "TM_REPAIRABLE";///< Repairable memory result
    name[TM_TIMEOUT] = "TM_TIMEOUT";///< Timeout occurred during execution.

    printf("%12s%16s%16s%12s\n", "SITE", "expected", "actual", "pass");
    printf("%12s%16s%16s%12s\n", "----", "--------", "------", "----");

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;

        TM_RESULT e = expected[site];
        TM_RESULT a = actual[site];

        printf("%12d%16s%16s%12s\n", site, name[e], name[a], ((const char*[] )
                        {   "-", "Y"})[e == a]);
    }
}

//------------------------------------------------------------------------------
LOCAL bool checkEqual(UnsignedM1D& array1, UnsignedM1D& array2, uint32_t mask)
{
    uint32_t numWords1 = array1.GetSize();
    uint32_t numWords2 = array2.GetSize();

    uint32_t isDifferent = numWords1 - numWords2;

    if (!isDifferent)
    {
        uint32_t numWords = min(numWords1, numWords2);

        for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
        {
            SITE site = *siteItr;

            for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
            {
                uint32_t expectWord = mask & array1[site][wordNo];
                uint32_t actualWord = mask & array2[site][wordNo];
                uint32_t diffWord = expectWord ^ actualWord;

                isDifferent = diffWord;

                if (isDifferent) break;
            }
            if (isDifferent) break;
        }
    }
    return !isDifferent;
}

//------------------------------------------------------------------------------
LOCAL void printNotEqual(UnsignedM1D& expectData, UnsignedM1D& actualData, uint32_t mask)
{
    uint32_t numWords1 = expectData.GetSize();
    uint32_t numWords2 = actualData.GetSize();

    uint32_t numWords = min(numWords1, numWords2);

    printf("Site WordNo   expect                            actual                            diff\n");
    printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        uint32_t printLimit = 64;

        SITE site = *siteItr;

        for (uint32_t wordNo = 0; wordNo < numWords; wordNo++)
        {
            uint32_t expectWord = mask & expectData[site][wordNo];
            uint32_t actualWord = mask & actualData[site][wordNo];
            uint32_t diffWord = expectWord ^ actualWord;

            if (!printLimit)
            {
                printf("more ...\n", site, wordNo);
                break;
            }
            else
            {
                if (expectWord != actualWord)
                {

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
                        printf("%d", bit);
                    }
                    printf("\n");

                    printLimit--;
                }
            }
        }
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
    }
}

//------------------------------------------------------------------------------
LOCAL void print(UnsignedM1D& expectData, UnsignedM1D& actualData, uint32_t mask)
{
    uint32_t numWords1 = expectData.GetSize();
    uint32_t numWords2 = actualData.GetSize();

    uint32_t numWords = min(numWords1, numWords2);

    printf("Site WordNo   expect                            actual                            diff\n");
    printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n");

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        uint32_t printLimit = 64;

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
                if (mask & (1 << (31 - bitNo)))
                printf("%d", bit);
                else
                printf(" ");
            }
            printf("  ");

            for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
            {
                uint32_t bit = (actualWord >> (31 - bitNo)) & 0x00000001;
                if (mask & (1 << (31 - bitNo)))
                printf("%d", bit);
                else
                printf(" ");
            }
            printf("  ");

            for (uint32_t bitNo = 0; bitNo < 32; bitNo++)
            {
                uint32_t bit = (diffWord >> (31 - bitNo)) & 0x00000001;
                if (mask & (1 << (31 - bitNo)))
                printf("%c", (const char[] )
                        {   '.', 'F'}[bit]);
                else
                printf(" ");
            }
            printf("\n");
        }
        printf("---- ------   --------------------------------  --------------------------------  --------------------------------\n\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkPatternStatus(TMResultM expectResult, TMResultM result)
{
    bool pass = true;

    if (BoolS("CheckPatternStatus"))
    {

        if (isSim()) result = expectResult;

        pass = checkEqual(expectResult, result);

        if ((!pass && BoolS("VerboseOnFail")) || (VerboseLevel() > 2))
        {
            printf("\nPattern Status\n");
            print(expectResult, result);
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkPatternResult(TMResultM expectResult)
{

    return checkPatternStatus(expectResult, DIGITAL.WaitForPatternResult(UTL_VOID));
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkCycleCounter(UnsignedM expectCounter)
{
    bool pass = true;

    if (BoolS("CheckCycleCounter"))
    {
        UnsignedM counter = 0;

        DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, counter, UTL_VOID);

        if (isSim()) counter = expectCounter;

        if (BoolS("ForceFail")) counter += 1;

        pass = checkEqual(expectCounter, counter);

        if ((!pass && BoolS("VerboseOnFail")) || (VerboseLevel() > 2))
        {
            printf("\nCycle Counter\n");
            print(expectCounter, counter, 10);
        }
    }
    return pass;
}
#endif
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

        if (1)
        //        if (BoolS(mTestName.c_str()))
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
//        if (BoolS(mTestName.c_str()))
//        {
//            cout << mFileName << ":" << mLineNo << " end     " << mTestName << std::endl;
//        }
//        cout << std::endl;
    }

private:
    string mFileName;
    uint32_t mLineNo;
    string mTestName;
};
