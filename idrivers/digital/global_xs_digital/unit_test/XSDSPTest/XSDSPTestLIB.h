//#ifndef RUNTIMEDATA_HXX
//#include <RunTimeData.hxx>
//#endif
//
//#include "PWTResolver.h"
//
//#include <TestProg.hxx>
//#include <PatSetup.hxx>

#include <Unison.h> 
//#include <UnisonDriver.h>
//#include <unit_test/LtxUtso.h>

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
#include "UTLDriver.h"
#include "evc_RunTime.hxx"
//#include "testerbus/resource/ResourceManager.h"
//#include <testerbus/resource/ResourceItem.h>
//#include <testerbus/resource/SitelessHwResource.h>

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
LOCAL string toString(PinML pinML);
LOCAL void print(PinML pinML, Sites sites = LoadedSites);

//------------------------------------------------------------------------------
LOCAL bool checkEqual(BoolM& expected, BoolM& actual);
LOCAL void print(BoolM& expected, BoolM& actual);

//------------------------------------------------------------------------------
LOCAL bool checkEqual(UnsignedM& expected, UnsignedM& actual);
LOCAL void print(UnsignedM& expected, UnsignedM& actual, uint32_t radix = 10);
//------------------------------------------------------------------------------
LOCAL uint32_t calculateCompareMask(const PinML& pinML);
LOCAL bool checkEqual(UnsignedM1D& array1, UnsignedM1D& array2, uint32_t mask = 0xFFFFFFFF);
LOCAL void print(UnsignedM1D& array1, UnsignedM1D& array2, uint32_t mask = 0xFFFFFFFF);

//------------------------------------------------------------------------------
LOCAL bool checkEqual(TMResultM& expected, TMResultM& actual);
LOCAL void print(TMResultM& expected, TMResultM& actual);
//------------------------------------------------------------------------------

////////////////////////////////////////////////////////////////////////////////
LOCAL bool isOnTester();
LOCAL bool isSim();
LOCAL bool isEUT();
LOCAL bool isHUT();

LOCAL bool isGcov();
LOCAL uint32_t VerboseLevel();

////////////////////////////////////////////////////////////////////////////////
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
#if COMPILE_UNUSED_CODE
LOCAL uint32_t calcCrc(const uint8_t* ptr, uint32_t len)
{
    uint32_t crc = 0xFFFFFFFF;

    while (len--)
    {
        crc = crc ^ *ptr++;
        for (int i = 0; i < 8; i++)
            crc = (crc >> 1) ^ (0xEDB88320 & -(crc & 1));
    }

    return ~crc & 0xFF;
}

//------------------------------------------------------------------------------
LOCAL uint32_t calcCrc(string str)
{
    return calcCrc((uint8_t *) str.c_str(), str.length());
}
#endif
////////////////////////////////////////////////////////////////////////////////
LOCAL string toString(PinML pinML)
{
    stringstream s;
    uint32_t numPins = pinML.GetNumPins();

    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
    {
        PinM pinM = pinML[pinNo];
        utl_IPinML iPinM = UTL_GetInternalPinML(pinM);

        if (pinM.ValidPin())
        {
            s << pinM.GetName();
            if (pinNo < numPins - 1)
            {
                s << ",";
            }
        }
    }

    return s.str();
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

        if (pinM.ValidPin())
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

        printf("%12d%16s%16s%12s\n", site,
               e ? "True" : "False",
               a ? "True" : "False",
               e == a ? "Y" : "-");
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

        if (radix == 10) printf("%12d%16d%16d%12s\n", site, e, a, ((const char*[] ) { "-", "Y" } )[e == a]);
        if (radix == 16) printf("%12d%16X%16X%12s\n", site, e, a, ((const char*[] ) { "-", "Y" } )[e == a]);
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
    name[TM_FAIL] = "TM_FAIL";                   ///< Test failed.
    name[TM_NOTEST] = "TM_NOTEST";               ///< Test was not executed.
    name[TM_PARAM_FAIL] = "TM_PARAM_FAIL";       ///< Parameter check failed.
    name[TM_REPAIRABLE] = "TM_REPAIRABLE";       ///< Repairable memory result
    name[TM_TIMEOUT] = "TM_TIMEOUT";             ///< Timeout occurred during execution.

    printf("%12s%16s%16s%12s\n", "SITE", "expected", "actual", "pass");
    printf("%12s%16s%16s%12s\n", "----", "--------", "------", "----");

    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE site = *siteItr;

        TM_RESULT e = expected[site];
        TM_RESULT a = actual[site];

        printf("%12d%16s%16s%12s\n", site, name[e], name[a], ((const char*[] ) { "-", "Y" } )[e == a]);
    }
}

////////////////////////////////////////////////////////////////////////////////
#if COMPILE_UNUSED_CODE
LOCAL uint32_t reverseBits(uint32_t x)
{
    x = ((x & 0x55555555) << 1) | ((x & 0xAAAAAAAA) >> 1);
    x = ((x & 0x33333333) << 2) | ((x & 0xCCCCCCCC) >> 2);
    x = ((x & 0x0F0F0F0F) << 4) | ((x & 0xF0F0F0F0) >> 4);
    x = ((x & 0x00FF00FF) << 8) | ((x & 0xFF00FF00) >> 8);
    x = ((x & 0x0000FFFF) << 16) | ((x & 0xFFFF0000) >> 16);
    return x;
}
#endif
////////////////////////////////////////////////////////////////////////////////
LOCAL uint32_t calculateCompareMask(const PinML& pinML)
{
    uint32_t numPins = pinML.GetNumPins();
    if (numPins >= 32)
        return 0xFFFFFFFF;
    return (1LL << numPins) - 1;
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
#if COMPILE_DEBUG_CODE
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
#endif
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
        //uint32_t printLimit = 64;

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
                    printf("%c", bit ? 'F' : '.');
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

////////////////////////////////////////////////////////////////////////////
LOCAL bool checkCaptureTimeout(StringS captureName, BoolM expectTimeout = false)
{
    bool pass = true;

    if (BoolS("WaitForCapture"))
    {
        BoolM timeout = DIGITAL.WaitForCapture(captureName);

        if (isSim()) timeout = expectTimeout;

        if (BoolS("ForceFail")) timeout = true;

        pass = checkEqual(expectTimeout, timeout);

        if ((!pass && BoolS("VerboseOnFail")) || (VerboseLevel() > 2))
        {
            printf("\nTimeout\n");
            print(expectTimeout, timeout);
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
LOCAL bool checkCaptureWordCount(StringS captureName, UnsignedM expectWordCount)
{
    bool pass = true;

    if (BoolS("ReadCaptureWordCount"))
    {
        UnsignedM wordCount;
        DIGITAL.ReadCaptureWordCount(captureName, wordCount, UTL_VOID);

        if (isSim()) wordCount = expectWordCount;

        if (BoolS("ForceFail")) wordCount = 0;

        pass = checkEqual(expectWordCount, wordCount);

        if ((!pass && BoolS("VerboseOnFail")) || (VerboseLevel() > 2))
        {
            printf("\nWord Count\n");
            print(expectWordCount, wordCount);
        }
    }
    return pass;
}

////////////////////////////////////////////////////////////////////
LOCAL bool checkCapture(UnsignedM1D& expectData, StringS captureName, UnsignedM offset, UnsignedS numWords, uint32_t mask)
{
    bool pass = true;

    if (BoolS("ReadCapture"))
    {

        UnsignedM1D data;

        if (numWords == UTL_VOID || offset == UTL_VOID)
            DIGITAL.ReadCapture(captureName, data, UTL_VOID);
        else
            DIGITAL.ReadCapture(captureName, offset, numWords, data, UTL_VOID);

        if (isSim()) data = expectData;

        if (BoolS("ForceFail")) data = 0;

        pass = checkEqual(expectData, data, mask);

        if ((!pass && BoolS("VerboseOnFail")) || (VerboseLevel() > 3))
        {
            printf("\nCaptured Data\n");
            print(expectData, data, mask);
        }
    }
    return pass;
}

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

