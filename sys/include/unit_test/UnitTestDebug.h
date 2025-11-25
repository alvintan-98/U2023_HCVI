#pragma once

#include <RunTimeData.hxx>
#include <UnisonDriver.h>
#include <dev/unit_test/UTL_UnitTestUtilities.h>
#include "core/testerbus/hwaccess/HWContext.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include <unit_test/LtxUtso.h>
#include <tuple>
#include <vector>
#include <map>
#include <ccomplex>
#include <cmath>
#include <ostream>

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

namespace LTXC
{
    namespace UT_DEBUG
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


        // Verbose Levels Usage
        // When the VerboseLevel is equal to or greater than the listed value.
        // VerboseLevel 1:  Enable output from doprint function.
        // VerboseLevel 2:  Enable output from subTestheader.
        // VerboseLevel 4:  Enable output from VERBOSE macros.
        // VerboseLevel 5:  Enable output from checkxxx functions per pin.
        //

        #define NEGATIVE(text) \
            do \
            {\
                if (isLearnMode() || verboseLevel() >= 4) \
                    dprintf("\n%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
                text;\
            } while (0)

        #define CHECK_NEGATIVE(text, msg) { \
            if (verboseLevel() >= 4) \
                dprintf("%s:%d: info: %s msg: %s\n", __FILE__, __LINE__, #text, #msg); \
            try { \
                text; \
                std::cerr << "  expected exception\n\"" << msg << "\"" << std::endl; \
                CHECK(false); \
            } \
            catch(std::exception const &exc) { \
                bool result(!std::string(msg).empty() && std::string::npos != std::string(exc.what()).find(msg)); \
                if (!result || verboseLevel() >= 5) \
                  std::cerr << "  expected\n\"" << msg << "\"\n  actual\n\"" << exc.what() << "\"" << std::endl; \
                CHECK(result); \
            } \
        }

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
                VERBOSE_CHECK_TRUE(checkEqual(pins, (expected), actual));\
            }   while(0)

        #define VERBOSE_CHECK_EQUAL_2(expected, actual) \
            do \
            { \
              VERBOSE_CHECK_TRUE(checkEqual(expected, actual)); \
            }   while(0)

        #define VERBOSE_CHECK_EQUAL_(_1, _2, _3, N, ...) N
        #define VERBOSE_CHECK_EQUAL(...) VERBOSE_CHECK_EQUAL_(__VA_ARGS__, VERBOSE_CHECK_EQUAL_3, VERBOSE_CHECK_EQUAL_2)(__VA_ARGS__)

        ////////////////////////////////////////////////////////////////////////////////
        //

        #define VERBOSE_CHECK_CLOSE_3(expected,actual,error) \
            do { \
                VERBOSE_CHECK(checkClose(expected, actual, error));\
            } while(0)

        #define VERBOSE_CHECK_CLOSE_4(pins,expected,actual,error) \
            do { \
                VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
            } while(0)

        #define VERBOSE_CHECK_CLOSE_5(pins,expected,actual,error,comment) \
            do { \
                if (verboseLevel() >=4) dprintf("%s\n", comment); \
                    VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
            } while(0)

        #define VERBOSE_CHECK_CLOSE_6(pins,expected,actual,error,units, comment) \
            do { \
                if (verboseLevel() >=4) dprintf("%s\n", comment); \
                    VERBOSE_CHECK(checkClose(pins, expected, actual, error));\
            } while(0)

        #define VERBOSE_CHECK_CLOSE_(_1, _2, _3, _4, _5, _6,  NARG, ...) NARG
        #define VERBOSE_CHECK_CLOSE(...) VERBOSE_CHECK_CLOSE_(__VA_ARGS__, VERBOSE_CHECK_CLOSE_6, VERBOSE_CHECK_CLOSE_5, VERBOSE_CHECK_CLOSE_4, VERBOSE_CHECK_CLOSE_3)(__VA_ARGS__)

        ////////////////////////////////////////////////////////////////////////////////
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
        bool isValgrind()
        {
            static const char *do_valgrind = getenv("DO_VALGRIND");
            return do_valgrind != 0;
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
        const char* passFail[] = { "*F*", " P " };

        ////////////////////////////////////////////////////////////////////////////////
        // NAN has odd behavior - NAN is not equal to anything, including itself
        bool isNan(double x)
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

        #define dout  if (verboseLevel()>=1) std::cout
        #define derr  if (verboseLevel()>=1) std::cout <<__FILE__ << ":" << __LINE__ << ": error: "
        #define dinfo if (verboseLevel()>=1) std::cout <<__FILE__ << ":" << __LINE__ << ": info: "
        #define dwarn if (verboseLevel()>=1) std::cout <<__FILE__ << ":" << __LINE__ << ": warning: "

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
        bool boolVar(const char* name, bool result = true)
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
        int32_t verboseCount()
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
        double getGuardBand()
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
        // Common label usage: AfterTest, AfterSetup, AfterStart, AfterNext, OnFail
        //
        // BREAKPOINT("AfterTest", "User defined context message", passFlag)
        ////////////////////////////////////////////////////////////////////////////////
        void Breakpoint(const char* file, int line, const char* func, const char* label, const char* msg_in, bool passFlag)
        {
            char msg[512];
            char any[512];
            char byFunc[512];
            char byLabel[512];

            snprintf(msg, sizeof(msg), "Breakpoint \"%s\" at TEST(%s) : %i", msg_in, func, line);

            snprintf(any, sizeof(any), "%s", "Any");
            if (RunTime.BreakpointActive(any))
            {
            }

            snprintf(byLabel, sizeof(byLabel), "%s", label);
            if (RunTime.BreakpointActive(byLabel))
            {
            }

            snprintf(byFunc, sizeof(byFunc), "TEST(%s)", func);
            if (RunTime.BreakpointActive(byFunc))
            {
            }

            if (RunTime.BreakpointActive("OnFail") && !passFlag)
            {
                std::cout << msg << std::endl;
                RunTime.Breakpoint("OnFail", msg);
            }
            else if (boolVar("CompoundBreakpoints", true))
            {
                if (RunTime.BreakpointActive(byFunc) && RunTime.BreakpointActive(byLabel))
                {
                    std::cout << msg << std::endl;
                    RunTime.Breakpoint(byLabel, msg);
                }
                else if (RunTime.BreakpointActive(any))
                {
                    std::cout << msg << std::endl;
                    RunTime.Breakpoint(any, msg);
                }
            }
            else
            {
                bool bp_executed = false;
                if (RunTime.BreakpointActive(byFunc))
                {
                    bp_executed = true;
                    std::cout << msg << std::endl;
                    RunTime.Breakpoint(byFunc, msg);
                }
                if (RunTime.BreakpointActive(byLabel))
                {
                    bp_executed = true;
                    std::cout << msg << std::endl;
                    RunTime.Breakpoint(byLabel, msg);
                }
                if (!bp_executed && RunTime.BreakpointActive(any))
                {
                    std::cout << msg << std::endl;
                    RunTime.Breakpoint(any, msg);
                }
            }
        }

        void Breakpoint(const char* file, int line, const char* func, string label, string msg)
        {
            Breakpoint(file, line, func, label.c_str(), msg.c_str());
        }

        #define BREAKPOINT_2(label, passFlag)  LTXC::UT_DEBUG::Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(), (label), (label), passFlag)
        #define BREAKPOINT_3(label, msg, passFlag)  LTXC::UT_DEBUG::Breakpoint(__FILE__,__LINE__,__CLASS_NAME__.c_str(), (label), (msg), passFlag)
        #define BREAKPOINT_(_1, _2, _3,  N, ...) N
        #define BREAKPOINT(...) BREAKPOINT_(__VA_ARGS__, BREAKPOINT_3, BREAKPOINT_2)(__VA_ARGS__)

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
        size_t enumColumnWidthMax(EnumM<T> var)
        {
            size_t szMax = 9;
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr) {
                SITE siteNo = *siteItr;
                szMax = max(szMax, strlen(strstr(var[siteNo].GetText(), "::") + 2));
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
        int stringColumnWidthMax(StringS1D var) {
            int szMax = 9;
            for (uint32_t idx = 0; idx < var.GetSize(); ++idx)
                szMax = max(szMax, var[idx].Length().operator int());
            return szMax + 1;
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        void displayPins(PinML pins, Sites sites = LoadedSites, char separator = ' ', bool displayNullPins = false)
        {
            uint32_t pinColumnWidth = pinColumnWidthMax(pins);
            uint32_t resourceColumnWidth = resourceColumnWidthMax(pins, sites);
            char format[64];
            snprintf(format, sizeof(format), "   %%-*s%c", separator);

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
                std::cout << "================================================================" << std::endl;

                if (boolVar(mTestName.c_str(), true) && doNotSkipFlag)
                {
                    mEnabled = true;
                    std::cout << "TEST(" << mTestName << "):" << mLineNo << " begin" << std::endl;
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
                    std::cout << "TEST(" << mTestName << "):" << mLineNo << " end" << " elapsed time (sec) = " << LTXC::Cosmos::CpuTickTime().time(StartTime);
                    std::cout << std::endl << std::endl;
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
        void subTestHeader(std::string const &str, int level = 2) {
            if (verboseLevel() >= level) {
                static char const padding[] = "----";
                std::string pad(padding);
                for (int idx(2); idx < level; ++idx)
                    pad += padding;
                std::ostringstream stm;
                stm << "  " << pad << " " << str << " " << pad;
                std::cout << stm.str() << std::endl;
            }
        }


        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, UnsignedM1D expectedValues)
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
        bool checkRegister(PinML pinML, const char* regName, uint32_t regNo, uint32_t mask, uint32_t offset, uint32_t expected)
        {
            return checkRegister(pinML, regName, regNo, mask, offset, UnsignedM1D(pinML.GetNumPins(), expected));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        #define  CHECK_REGISTER(pins,reg,mask,offset,expected) VERBOSE_CHECK_TRUE(checkRegister(pins, #reg,reg, mask, offset, expected))

        /////////////////////////////////////////////////////////////////////////////////
        //                                                                             //
        //                           BOOL                                              //
        //                                                                             //
        /////////////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////////////
        //
        void dump(ArrayOfBoolS values)
        {
            const char* trueFalse[] = { "FALSE", "TRUE" };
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
        void dump(PinM pin, BoolM value)
        {
            dump(pin, BoolM1D(1, value));
        }

        ////////////////////////////////////////////////////////////////////////////////
        // PinM PinML
        bool checkEqual(PinM const &expected, PinM const &actual)
        {
            return expected == actual;
        }
        bool checkEqual(PinML const &expected, PinML const &actual)
        {
            return expected == actual;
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
                BoolS1DRef expectedRef (expected [*it]);
                BoolS1DRef actualRef   (actual   [*it]);
                bool *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                bool *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] == expectedPtr[pinNo]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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


        ////////////////////////////////////////////////////////////////////////////////
        // BoolM1D
        bool checkNotEqual(PinML pins, BoolM1D expected, BoolM1D actual)
        {
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();

            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                BoolS1DRef expectedRef (expected [*it]);
                BoolS1DRef actualRef   (actual   [*it]);
                bool *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                bool *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] != expectedPtr[pinNo]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
                            bool result = actual[siteNo][pinNo] != expected[siteNo][pinNo];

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
        bool checkNotEqual(PinML pins, bool expected, BoolM1D actual)
        {
            return checkNotEqual(pins, BoolM1D(pins.GetNumPins(), expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinM pin, bool expected, BoolM actual)
        {
            return checkNotEqual(pin, expected, BoolM1D(1, actual));
        }


        /////////////////////////////////////////////////////////////////////////////////
        //                                                                             //
        //                                String                                       //
        //                                                                             //
        /////////////////////////////////////////////////////////////////////////////////

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(StringS1D expected, StringS1D actual)
        {
            bool pass(expected == actual);
            if (!pass || verboseLevel() >= 5) {
                uint32_t columnWidth1 = stringColumnWidthMax(actual);
                uint32_t columnWidth2 = stringColumnWidthMax(expected);
                uint32_t size = expected.GetSize();
                if (actual.GetSize() != size) {
                    std::cout << "checkEqual StringS1D expected numSamples: " << size << " != actual numSamples: " << actual.GetSize() << std::endl;
                    return false;
                }

                dprintf("    %4s %-*s%-*s%5s\n", "no  ", columnWidth1, "actual", columnWidth2, "expected", "P/F");
                dprintf("    %4s %-*s%-*s%5s\n", "----", columnWidth1, "------", columnWidth2, "--------", "---");

                for (uint32_t ndx = 0; ndx < size; ++ndx) {
                    char const *result = passFail[expected[ndx] == actual[ndx]];
                    dprintf("    %4d %-*s%-*s%5s\n", ndx,
                            columnWidth1,   actual[ndx].operator char const *(),
                            columnWidth2, expected[ndx].operator char const *(),
                            result);
                }
                if (size == 1) dprintf("\n");
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(PinML pins, StringM1D expected, StringM1D actual)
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
        bool checkEqual(PinML pins, StringM expected, StringM1D actualM1D)
        {
            return checkEqual(pins, StringM1D(pins.GetNumPins(), expected), actualM1D);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(PinM pins, StringM expected, StringM actual)
        {
            return checkEqual(pins, StringM1D(1, expected), StringM1D(1, actual));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(StringS expected, StringS actual)
        {
            bool pass = expected==actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("   %14s%14s%6s\n", "actual", "expected", "P/F");
                dprintf("   %14s%14s%6s\n", "------", "--------", "---");
                dprintf("   %14s%14s%6s\n",  (const char*)actual, (const char*)expected, passFail[pass]);
                dprintf("\n");
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(StringM expected, StringM actual)
        {
            bool pass = expected==actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5) {
                dprintf("   %6s%14s%14s%5s\n", "site", "actual", "expected", "P/F");
                dprintf("   %6s%14s%14s%5s\n", "----", "------", "--------", "---");
                for (SiteIter itr = ActiveSites.Begin(); !itr.End(); ++itr) {
                    SITE siteNo = itr.GetValue();
                    bool const result(actual[siteNo] == expected[siteNo]);
                    if (!result || (result && verboseLevel() >= 5))
                        dprintf("   %6d%14s%14s%5s\n", siteNo, actual[siteNo].operator const char *(), expected[siteNo].operator const char *(), passFail[result]);
                }
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, StringM1D expected, StringM1D actual)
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
                        pass = (actual[siteNo][pinNo] != expected[siteNo][pinNo]);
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
                            bool result = actual[siteNo][pinNo] != expected[siteNo][pinNo];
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
        bool checkNotEqual(PinML pins, StringM expected, StringM1D actualM1D)
        {
            return checkNotEqual(pins, StringM1D(pins.GetNumPins(), expected), actualM1D);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinM pins, StringM expected, StringM actual)
        {
            return checkNotEqual(pins, StringM1D(1, expected), StringM1D(1, actual));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(StringS expected, StringS actual)
        {
            bool pass = expected != actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("   %14s%14s%6s\n", "actual", "expected", "P/F");
                dprintf("   %14s%14s%6s\n", "------", "--------", "---");
                dprintf("   %14s%14s%6s\n",  (const char*)actual, (const char*)expected, passFail[pass]);
                dprintf("\n");
            }
            return pass;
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
                IntS1DRef expectedRef (expected [*it]);
                IntS1DRef actualRef   (actual   [*it]);
                int *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                int *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] == expectedPtr[pinNo]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, IntM1D expected, IntM1D actual)
        {
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();

            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                IntS1DRef expectedRef (expected [*it]);
                IntS1DRef actualRef   (actual   [*it]);
                int *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                int *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] != expectedPtr[pinNo]);
                    }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
                            bool result = actual[siteNo][pinNo] != expected[siteNo][pinNo];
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
        bool checkNotEqual(PinML pins, int32_t expected, IntM1D actual)
        {
            return checkNotEqual(pins, IntM1D(pins.GetNumPins(), expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, int32_t expected, IntM actual)
        {
            return checkNotEqual(pins, expected, IntM1D(pins.GetNumPins(), actual));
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
                UnsignedS1DRef expectedRef (expected [*it]);
                UnsignedS1DRef actualRef   (actual   [*it]);
                unsigned *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                unsigned *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] == expectedPtr[pinNo]);
                    }
                }
            }

            if (!pass || verboseLevel() >= 5)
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
            uint32_t numSamplesAct = actual.GetSize(1);

            if (numSamples != numSamplesAct) {
                std::cout << "checkEqual UnsignedM2D expected numSamples: " << numSamples << " != actual numSamples: " << numSamplesAct << std::endl;
                return false;
            }
            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    UnsignedS2DRef expectedRef (expected [*it]);
                    UnsignedS2DRef actualRef   (actual   [*it]);
                    unsigned *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    unsigned *actualPtr    = nullptr, *actualEnd    = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                uint32_t index = pinNo * numSamples + sampleNo;
                                uint32_t indexAct = pinNo * numSamplesAct + sampleNo;
                                pass = pass && (actualPtr[indexAct] == expectedPtr[index]);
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
            bool pass = expected==actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("   %6s%14s%14s%6s\n", "site", "actual", "expected", "P/F");
                dprintf("   %6s%14s%14s%6s\n", "----", "------", "--------", "---");

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    bool result = actual[siteNo] == expected[siteNo];
                    if (!result || (result && verboseLevel() >= 5))
                        dprintf("   %6d%14d%14d%6s\n", siteNo, (unsigned) actual[siteNo], (unsigned) expected[siteNo], passFail[result]);
                }
                dprintf("\n");
            }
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

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(PinML pins, UnsignedM expected, UnsignedM1D actual)
        {
            return checkEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkEqual(PinML pins, UnsignedM expected, UnsignedM actual)
        {
            return checkEqual(pins, expected, UnsignedM1D(pins.GetNumPins(), actual));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, UnsignedM1D expected, UnsignedM1D actual)
        {
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();

            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                UnsignedS1DRef expectedRef (expected [*it]);
                UnsignedS1DRef actualRef   (actual   [*it]);
                unsigned *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                unsigned *actualPtr    = nullptr, *actualEnd    = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);

                for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                {
                    if (pins[pinNo].GetChannelName(siteNo) != "")
                    {
                        pass = pass && (actualPtr[pinNo] != expectedPtr[pinNo]);
                    }
                }
            }

            if (!pass || verboseLevel() >= 5)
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
                            bool result = actual[siteNo][pinNo] != expected[siteNo][pinNo];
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
        bool checkNotEqual(PinML pins, UnsignedM2D expected, UnsignedM2D actual)
        {
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();
            uint32_t numSamples = expected.GetSize(1);
            uint32_t numSamplesAct = actual.GetSize(1);

            if (numSamples != numSamplesAct) {
                std::cout << "checkNotEqual UnsignedM2D expected numSamples: " << numSamples << " != actual numSamples: " << numSamplesAct << std::endl;
                return false;
            }
            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    UnsignedS2DRef expectedRef (expected [*it]);
                    UnsignedS2DRef actualRef   (actual   [*it]);
                    unsigned *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    unsigned *actualPtr    = nullptr, *actualEnd    = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                uint32_t index = pinNo * numSamples + sampleNo;
                                uint32_t indexAct = pinNo * numSamplesAct + sampleNo;
                                pass = pass && (actualPtr[indexAct] != expectedPtr[index]);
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
                                    bool result = (actual[siteNo][pinNo][sampleNo] != expected[siteNo][pinNo][sampleNo]);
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
        bool checkNotEqual(UnsignedM expected, UnsignedM actual)
        {
            bool pass = true;

            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();
                pass = pass && (actual[siteNo] != expected[siteNo]);
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("   %6s%14s%14s%6s\n", "site", "actual", "expected", "P/F");
                dprintf("   %6s%14s%14s%6s\n", "----", "------", "--------", "---");

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    bool result = actual[siteNo] != expected[siteNo];

                    dprintf("   %6d%14d%14d%6s\n", siteNo, (int) actual[siteNo], (int) expected[siteNo], passFail[result]);
                }
                dprintf("\n");
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(int expected, UnsignedM actual)
        {
            return checkNotEqual(UnsignedM(expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, int32_t expected, UnsignedM1D actual)
        {
            return checkNotEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, int32_t expected, UnsignedM actual)
        {
            return checkNotEqual(pins, expected, UnsignedM1D(pins.GetNumPins(), actual));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, UnsignedM expected, UnsignedM1D actual)
        {
            return checkNotEqual(pins, UnsignedM1D(pins.GetNumPins(), expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotEqual(PinML pins, UnsignedM expected, UnsignedM actual)
        {
            return checkNotEqual(pins, expected, UnsignedM1D(pins.GetNumPins(), actual));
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
        bool checkClose(FloatM expected, FloatM actual, FloatM tolerance)
        {
            tolerance = tolerance * getGuardBand();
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
            if (!pass || verboseLevel() >= 5)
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


        // FloatM1D
        bool checkClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
        {
            tolerance = tolerance * getGuardBand();
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();

            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS1DRef expectedRef (expected [*it]);
                    FloatS1DRef actualRef   (actual   [*it]);
                    FloatS1DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double val = actualPtr[pinNo];
                            double lo = expectedPtr[pinNo] - fabs(tolerancePtr[pinNo]);
                            double hi = expectedPtr[pinNo] + fabs(tolerancePtr[pinNo]);

                            //make sure we will not compare nan values
                            if (((lo == lo) || (val == val)))
                                pass = pass && (lo <= val) && (val <= hi);
                        }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
                            if (((lo == lo) || (val == val)))
                                result = (lo <= val) && (val <= hi);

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
                    if (numPins > 1)
                        dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1)
                    dprintf("\n");
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        // FloatM1D PinM
        bool checkClose(PinM pin, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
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
                FloatS1DRef expectedRef (expected [*it]);
                FloatS1DRef actualRef   (actual   [*it]);
                FloatS1DRef toleranceRef(tolerance[*it]);
                double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                double *actualPtr    = nullptr, *actualEnd    = nullptr;
                double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);                
                toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                if (pin.GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; sampleNo++)
                    {
                        double val = actualPtr[sampleNo];
                        double tol(fabs(tolerancePtr[sampleNo]) * guardBand);
                        double lo = expectedPtr[sampleNo] - tol;
                        double hi = expectedPtr[sampleNo] + tol;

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
                uint32_t pinColumnWidth = pinColumnWidthMax(pin);
                uint32_t resourceColumnWidth = resourceColumnWidthMax(pin);
                uint32_t maxCount = verboseCount() + firstRecord;
                count = 0; // reset count

                dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "diff", "P/F");
                dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------", "-------", "---", "-----", "---");

                for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
                {
                    SITE siteNo = it.GetValue();
                    if (pin.GetChannelName(siteNo) != "")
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
                                        pinColumnWidth, (const char*) pin.GetName(),
                                        siteNo,
                                        resourceColumnWidth, resourceName(pin, siteNo).c_str(),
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
        bool checkClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
        {
            double guardBand = getGuardBand();

            bool pass = true;
            uint32_t numPins = pins.GetNumPins();
            uint32_t numSamples = expected.GetSize(1);
            uint32_t numSamplesAct = actual.GetSize(1);
            uint32_t numSamplesTol = tolerance.GetSize(1);

            if (numSamples != numSamplesAct) {
                std::cout << "checkClose FloatM2D expected numSamples: " << numSamples << " != actual numSamples: " << numSamplesAct << std::endl;
                return false;
            }
            if (numSamples != numSamplesTol) {
                std::cout << "checkClose FloatM2D expected numSamples: " << numSamples << " != tolerance numSamples: " << numSamplesTol << std::endl;
                return false;
            }
            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS2DRef expectedRef (expected [*it]);
                    FloatS2DRef actualRef   (actual   [*it]);
                    FloatS2DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                uint32_t index = pinNo * numSamples + sampleNo;
                                uint32_t indexAct = pinNo * numSamplesAct + sampleNo;
                                uint32_t indexTol = pinNo * numSamplesTol + sampleNo;
                                double val = actualPtr[indexAct];
                                double toleranceAbs = fabs(tolerancePtr[indexTol] * guardBand);
                                double lo = expectedPtr[index] - toleranceAbs;
                                double hi = expectedPtr[index] + toleranceAbs;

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
                                    double tol = fabs(tolerance[siteNo][pinNo][sampleNo] * guardBand);
                                    double lo = expected[siteNo][pinNo][sampleNo] - tol;
                                    double hi = expected[siteNo][pinNo][sampleNo] + tol;

                                    int result = true;
                                    if (!isNan(lo) || !isNan(val)) result = (lo <= val) && (val <= hi);

                                    dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                            pinColumnWidth,
                                            (const char*) pins[pinNo].GetName(),
                                            siteNo,
                                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                            sampleNo,
                                            val, expected[siteNo][pinNo][sampleNo], tol, expected[siteNo][pinNo][sampleNo] - val, passFail[result]);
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
            double guardBand = getGuardBand();

            bool pass = true;
            uint32_t numPins = pins.GetNumPins();
            uint32_t numSamples = actual.GetSize(1);

            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS1DRef expectedRef (expected [*it]);
                    FloatS2DRef actualRef   (actual   [*it]);
                    FloatS1DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double tol = fabs(tolerancePtr[pinNo] * guardBand);
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                double val = actualPtr[pinNo * numSamples + sampleNo];
                                double lo = expectedPtr[pinNo] - tol;
                                double hi = expectedPtr[pinNo] + tol;

                                //int pass = true; // why this line is needed??
                                if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && (lo <= val) && (val <= hi);
                            }
                        }
                    }
                }

                ////////////////////////////////////////////////////////////////////////////
                if (!pass || verboseLevel() >= 5)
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
                                double tol = fabs(tolerance[siteNo][pinNo] * guardBand);
                                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                                {
                                    double val = actual[siteNo][pinNo][sampleNo];
                                    double lo = expected[siteNo][pinNo] - tol;
                                    double hi = expected[siteNo][pinNo] + tol;

                                    int pass = true;
                                    if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && (lo <= val) && (val <= hi);

                                    dprintf("    %-*s%5d %-*s%7d%14.6g%14.6g%10.2e%5s\n",
                                            pinColumnWidth,
                                            (const char*) pins[pinNo].GetName(),
                                            siteNo,
                                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                            sampleNo,
                                            val, expected[siteNo][pinNo], tol, passFail[pass]);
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

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinM pin, FloatM expected, FloatM measure, double tolerance)
        {
            return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinM pin, FloatM expected, FloatM measure, FloatM tolerance)
        {
            return checkClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinML pins, double expected, FloatM1D measure, double tolerance)
        {
            return checkClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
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
        
        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinM pin, FloatM1D expected, FloatM1D actual, double tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkClose(pin, expected, actual, FloatM1D(numSamples, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinM pin, double expected, FloatM1D actual, FloatM1D tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkClose(pin, FloatM1D(numSamples, expected), actual, tolerance);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(PinM pin, double expected, FloatM1D actual, double tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkClose(pin, FloatM1D(numSamples, expected), actual, FloatM1D(numSamples, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        // FloatM no pins
        bool checkNotClose(FloatM expected, FloatM actual, FloatM tolerance)
        {
            tolerance = tolerance * getGuardBand();
            bool pass = true;
            ////////////////////////////////////////////////////////////////////////////
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                SITE siteNo = it.GetValue();

                double val = actual[siteNo];
                double lo = expected[siteNo] - tolerance[siteNo];
                double hi = expected[siteNo] + tolerance[siteNo];
                pass = pass && !((lo <= val) && (val <= hi));
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("   %5s%14s%14s%10s%5s\n", "site", "actual", "expected", "+/-", "P/F");
                dprintf("   %5s%14s%14s%10s%5s\n", "----", "------", "--------", "---", "---");

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();

                    double val = actual[siteNo];
                    double lo = expected[siteNo] - tolerance[siteNo];
                    double hi = expected[siteNo] + tolerance[siteNo];

                    bool result = !((lo <= val) && (val <= hi));

                    dprintf("   %5d%14.6g%14.6g%10.3e%5s\n", siteNo, (double) val, (double) expected[siteNo], (double) tolerance[siteNo], passFail[result]);
                }
                dprintf("\n");
            }
            return pass;
        }


        // FloatM1D
        bool checkNotClose(PinML pins, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
        {
            tolerance = tolerance * getGuardBand();
            bool pass = true;
            uint32_t numPins = pins.GetNumPins();

            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS1DRef expectedRef (expected [*it]);
                    FloatS1DRef actualRef   (actual   [*it]);
                    FloatS1DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double val = actualPtr[pinNo];
                            double lo = expectedPtr[pinNo] - fabs(tolerancePtr[pinNo]);
                            double hi = expectedPtr[pinNo] + fabs(tolerancePtr[pinNo]);

                            //make sure we will not compare nan values
                            if (((lo == lo) || (val == val)))
                                pass = pass && !((lo <= val) && (val <= hi));
                        }
                }
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
                            if (((lo == lo) || (val == val)))
                                result = !((lo <= val) && (val <= hi));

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
                    if (numPins > 1)
                        dprintf("\n");
                }
                if (numPins == 1 && ActiveSites.GetNumSites() > 1)
                    dprintf("\n");
            }
            return pass;
        }

        ////////////////////////////////////////////////////////////////////////////////
        // FloatM1D PinM
        bool checkNotClose(PinM pin, FloatM1D expected, FloatM1D actual, FloatM1D tolerance)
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
                FloatS1DRef expectedRef (expected [*it]);
                FloatS1DRef actualRef   (actual   [*it]);
                FloatS1DRef toleranceRef(tolerance[*it]);
                double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                double *actualPtr    = nullptr, *actualEnd    = nullptr;
                double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                actualRef   .GetPointers(actualPtr,    actualEnd);                
                toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                if (pin.GetChannelName(siteNo) != "")
                {
                    for (uint32_t sampleNo = 0; sampleNo < numSamples && pass; sampleNo++)
                    {
                        double val = actualPtr[sampleNo];
                        double tol(fabs(tolerancePtr[sampleNo]) * guardBand);
                        double lo = expectedPtr[sampleNo] - tol;
                        double hi = expectedPtr[sampleNo] + tol;

                        if (!isNan(lo) || !isNan(val)) pass = !((lo <= val) && (val <= hi));
                        if (!pass && verboseLevel() < 5)
                          firstRecord = count;
                        ++count;              
                    }
                }
            }
            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                uint32_t pinColumnWidth = pinColumnWidthMax(pin);
                uint32_t resourceColumnWidth = resourceColumnWidthMax(pin);
                uint32_t maxCount = verboseCount() + firstRecord;
                count = 0; // reset count

                dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "pin", "site", resourceColumnWidth, "resource", "sample", "actual", "expected", "+/-", "diff", "P/F");
                dprintf("    %-*s%5s %-*s%6s%14s%14s%10s%10s%5s\n", pinColumnWidth, "---", "----", resourceColumnWidth, "--------", "------", "-------", "-------", "---", "-----", "---");

                for (SiteIter it = ActiveSites.Begin(); !it.End() && count < maxCount; ++it)
                {
                    SITE siteNo = it.GetValue();
                    if (pin.GetChannelName(siteNo) != "")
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
                                if (!isNan(lo) || !isNan(val)) result = !((lo <= val) && (val <= hi));
                        
                                dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                        pinColumnWidth, (const char*) pin.GetName(),
                                        siteNo,
                                        resourceColumnWidth, resourceName(pin, siteNo).c_str(),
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
        bool checkNotClose(PinML pins, FloatM2D expected, FloatM2D actual, FloatM2D tolerance)
        {
            double guardBand = getGuardBand();

            bool pass = true;
            uint32_t numPins = pins.GetNumPins();
            uint32_t numSamples = expected.GetSize(1);
            uint32_t numSamplesAct = actual.GetSize(1);
            uint32_t numSamplesTol = tolerance.GetSize(1);

            if (numSamples != numSamplesAct) {
                std::cout << "checkNotClose FloatM2D expected numSamples: " << numSamples << " != actual numSamples: " << numSamplesAct << std::endl;
                return false;
            }
            if (numSamples != numSamplesTol) {
                std::cout << "checkNotClose FloatM2D expected numSamples: " << numSamples << " != tolerance numSamples: " << numSamplesTol << std::endl;
                return false;
            }
            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS2DRef expectedRef (expected [*it]);
                    FloatS2DRef actualRef   (actual   [*it]);
                    FloatS2DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                uint32_t index = pinNo * numSamples + sampleNo;
                                uint32_t indexAct = pinNo * numSamplesAct + sampleNo;
                                uint32_t indexTol = pinNo * numSamplesTol + sampleNo;
                                double val = actualPtr[indexAct];
                                double tol = fabs(tolerancePtr[indexTol] * guardBand);
                                double lo = expectedPtr[index] - tol;
                                double hi = expectedPtr[index] + tol;

                                if (!isNan(lo) || !isNan(val)) pass = pass && !((lo <= val) && (val <= hi));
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
                                    double tol = fabs(tolerance[siteNo][pinNo][sampleNo] * guardBand);
                                    double lo = expected[siteNo][pinNo][sampleNo] - tol;
                                    double hi = expected[siteNo][pinNo][sampleNo] + tol;

                                    int result = true;
                                    if (!isNan(lo) || !isNan(val)) result = !((lo <= val) && (val <= hi));

                                    dprintf("    %-*s%5d %-*s%6d%14.6g%14.6g%10.2e%10.2e%5s\n",
                                            pinColumnWidth,
                                            (const char*) pins[pinNo].GetName(),
                                            siteNo,
                                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                            sampleNo,
                                            val, expected[siteNo][pinNo][sampleNo], tol, expected[siteNo][pinNo][sampleNo] - val, passFail[result]);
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
        bool checkNotClose(PinML pins, FloatM1D expected, FloatM2D actual, FloatM1D tolerance)
        {
            double guardBand = getGuardBand();

            bool pass = true;
            uint32_t numPins = pins.GetNumPins();
            uint32_t numSamples = actual.GetSize(1);

            if (numPins)
            {
                ////////////////////////////////////////////////////////////////////////////
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    FloatS1DRef expectedRef (expected [*it]);
                    FloatS2DRef actualRef   (actual   [*it]);
                    FloatS1DRef toleranceRef(tolerance[*it]);
                    double *expectedPtr  = nullptr, *expectedEnd  = nullptr;
                    double *actualPtr    = nullptr, *actualEnd    = nullptr;
                    double *tolerancePtr = nullptr, *toleranceEnd = nullptr;
                    expectedRef .GetPointers(expectedPtr,  expectedEnd);                
                    actualRef   .GetPointers(actualPtr,    actualEnd);                
                    toleranceRef.GetPointers(tolerancePtr, toleranceEnd);

                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        if (pins[pinNo].GetChannelName(siteNo) != "")
                        {
                            double tol = fabs(tolerancePtr[pinNo] * guardBand);
                            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                            {
                                double val = actualPtr[pinNo * numSamples + sampleNo];
                                double lo = expectedPtr[pinNo] - tol;
                                double hi = expectedPtr[pinNo] + tol;

                                int pass = true;
                                if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && !((lo <= val) && (val <= hi));
                            }
                        }
                    }
                }

                ////////////////////////////////////////////////////////////////////////////
                if (!pass || verboseLevel() >= 5)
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
                                double tol = fabs(tolerance[siteNo][pinNo] * guardBand);
                                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                                {
                                    double val = actual[siteNo][pinNo][sampleNo];
                                    double lo = expected[siteNo][pinNo] - tol;
                                    double hi = expected[siteNo][pinNo] + tol;

                                    int pass = true;
                                    if (!isNan(lo) || !isNan(val) || !isNan(hi)) pass = pass && !((lo <= val) && (val <= hi));

                                    dprintf("    %-*s%5d %-*s%7d%14.6g%14.6g%10.2e%5s\n",
                                            pinColumnWidth,
                                            (const char*) pins[pinNo].GetName(),
                                            siteNo,
                                            resourceColumnWidth, resourceName(pins[pinNo], siteNo).c_str(),
                                            sampleNo,
                                            val, expected[siteNo][pinNo], tol, passFail[pass]);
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
        bool checkNotClose(double expected, FloatM measure, double tolerance)
        {
            return checkNotClose(FloatM(expected), measure, FloatM(tolerance));
        }

        //////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(double expected, FloatS measure, double tolerance)
        {
            return checkNotClose(expected, FloatM(measure), tolerance);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, FloatM1D expected, FloatM1D measure, double tolerance)
        {
            return checkNotClose(pins, expected, measure, FloatM1D(pins.GetNumPins(), tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, FloatM expected, FloatM measure, double tolerance)
        {
            return checkNotClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, FloatM expected, FloatM measure, FloatM tolerance)
        {
            return checkNotClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, double expected, FloatM1D measure, double tolerance)
        {
            return checkNotClose(pins, FloatM1D(pins.GetNumPins(), expected), measure, FloatM1D(pins.GetNumPins(), tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, double expected, FloatM measure, double tolerance)
        {
            return checkNotClose(pins, FloatM1D(pins.GetNumPins(), expected), FloatM1D(pins.GetNumPins(), measure), FloatM1D(pins.GetNumPins(), tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, double expected, FloatS measure, double tolerance)
        {
            return checkNotClose(pins, expected, FloatM(measure), tolerance);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, double expected, FloatM measure, double tolerance)
        {
            return checkNotClose(pin, FloatM1D(1, expected), FloatM1D(1, measure), FloatM1D(1, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, FloatM1D expected, FloatM2D actual, double tolerance)
        {
            return checkNotClose(pins, expected, actual, FloatM1D(pins.GetNumPins(), tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, FloatM2D expected, FloatM2D actual, double tolerance)
        {
            uint32_t numSamples = expected.GetSize(1);
            return checkNotClose(pins, expected, actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinML pins, double expected, FloatM2D actual, double tolerance)
        {
            uint32_t numSamples = actual.GetSize(1);
            return checkNotClose(pins, FloatM2D(pins.GetNumPins(), numSamples, expected), actual, FloatM2D(pins.GetNumPins(), numSamples, tolerance));
        }
        
        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, FloatM1D expected, FloatM1D actual, double tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkNotClose(pin, expected, actual, FloatM1D(numSamples, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, double expected, FloatM1D actual, FloatM1D tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkNotClose(pin, FloatM1D(numSamples, expected), actual, tolerance);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkNotClose(PinM pin, double expected, FloatM1D actual, double tolerance)
        {
            uint32_t numSamples = actual.GetSize();
            return checkNotClose(pin, FloatM1D(numSamples, expected), actual, FloatM1D(numSamples, tolerance));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkGreater(FloatM actual, FloatM expectedMinimum)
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
        bool checkLess(FloatM actual, FloatM expectedMaximum)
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
        bool checkGreaterOrEqual(FloatM actual, FloatM expectedMinimum)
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
        bool checkLessOrEqual(FloatM actual, FloatM expectedMaximum)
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

        ////////////////////////////////////////////////////////////////////////////////
        //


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
        bool checkEqual(EnumM<T> expected, EnumM<T> actual) {
            bool pass(expected == actual);

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5) {
                uint32_t enumColumnWidth1 = enumColumnWidthMax(actual);
                uint32_t enumColumnWidth2 = enumColumnWidthMax(expected);
                dprintf("    %5s %-*s%-*s%5s\n", "site", enumColumnWidth1, "actual", enumColumnWidth2, "expected", "P/F");
                dprintf("    %5s %-*s%-*s%5s\n", "----", enumColumnWidth1, "------", enumColumnWidth2, "--------", "---");

                for (SiteIter str = ActiveSites.Begin(); !str.End(); ++str) {
                    SITE siteNo = str.GetValue();
                    char const *result = passFail[expected[siteNo] == actual[siteNo]];
                    dprintf("    %5d %-*s%-*s%5s\n",
                            siteNo,
                            enumColumnWidth1,
                            strstr(actual[siteNo].GetText(), "::") + 2,
                            enumColumnWidth2,
                            strstr(expected[siteNo].GetText(), "::") + 2,
                            result);
                }
                dprintf("\n");
            }
            return pass;
        }
        template<class T>
        bool checkEqual(T expected, EnumM<T> actual) {
            return checkEqual(EnumM<T>(expected), actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        template<class T>
        bool checkEqual(EnumM1D<T> expected, EnumM1D<T> actual)
        {
            bool pass = expected == actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
            if (!pass || verboseLevel() >= 5)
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
            if (!pass || verboseLevel() >= 5)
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
        bool checkEqual(T expected, EnumS<T> actual)
        {
            return checkEqual((EnumS<T> ) expected, actual);
        }


        ////////////////////////////////////////////////////////////////////////////////
        //
        template<class T>
        bool checkNotEqual(EnumM1D<T> expected, EnumM1D<T> actual)
        {
            bool pass = expected != actual;

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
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
                        const char* result = passFail[expected[siteNo][no] != actual[siteNo][no]];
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
        bool checkNotEqual(PinML pins, EnumM1D<T> expected, EnumM1D<T> actual)
        {
            bool pass = expected != actual;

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

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();

                    for (uint32_t no = 0; no < size; no++)
                    {
                        const char* result = passFail[expected[siteNo][no] != actual[siteNo][no]];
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
        bool checkNotEqual(PinML pins, int expected, EnumM1D<T> actual)
        {
            return checkNotEqual(pins, EnumM1D<T>(pins.GetNumPins(), (T) expected), actual);
        }
        /////////////////////////////////////////////////////////////////////////////////
        //
        template<class T>
        bool checkNotEqual(PinM pin, int expected, EnumM<T> actual)
        {
            return checkNotEqual(pin, expected, EnumM1D<T>(1, actual));
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        template<class T>
        bool checkNotEqual(EnumS<T> expected, EnumS<T> actual)
        {
            bool pass = expected != actual;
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
        bool checkNotEqual(int expected, EnumS<T> actual)
        {
            return checkNotEqual((EnumS<T> ) expected, actual);
        }

        template<class T>
        bool checkNotEqual(T expected, EnumS<T> actual)
        {
            return checkNotEqual((EnumS<T> ) expected, actual);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        template<class T>
        void dump(vector<T> samples, size_t num = 0)
        {
            num = min(num, samples.size());
            if (num == 0)
                num = samples.size();
            printf("   %7s%14s\n", "sample", "   value");
            printf("   %7s%14s\n", "------", "--------");

            for (uint32_t sampleNo = 0; sampleNo < num; sampleNo++)
            {
              std::cout << "    " << setw(7) << sampleNo << setw(14) << samples[sampleNo] << std::endl;
            }
            std::cout << std::endl;
        }



        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(uint32_t numSamples, double* expected, double* actual, double tolerance)
        {
            tolerance = tolerance * getGuardBand();

            bool pass = true;

            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double val = actual[sampleNo];
                double lo = expected[sampleNo] - fabs(tolerance);
                double hi = expected[sampleNo] + fabs(tolerance);

                if (!isNan(lo) || !isNan(val) || !isNan(hi))
                    pass = pass && (lo <= val) && (val <= hi);
            }

            ////////////////////////////////////////////////////////////////////////////
            if (!pass || verboseLevel() >= 5)
            {
                dprintf("    %7s%14s%14s%10s%5s\n", "sample", "actual", "expected", "+/-", "P/F");
                dprintf("    %7s%14s%14s%10s%5s\n", "------", "------", "--------", "---", "---");

                for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
                {
                    double val = actual[sampleNo];
                    double lo = expected[sampleNo] - fabs(tolerance);
                    double hi = expected[sampleNo] + fabs(tolerance);

                    int pass = true;
                    if (!isNan(lo) || !isNan(val) || !isNan(hi))
                        pass = pass && (lo <= val) && (val <= hi);

                    dprintf("    %7d%14.6g%14.6g%10.2e%5s\n", sampleNo, val, expected[sampleNo], tolerance, passFail[pass]);
                }
            }
            return pass;
        }


        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(vector<complex<double>> expected, vector<complex<double>> actual, double tolerance)
        {
            return checkClose(expected.size()*2, (double*) actual.data(), (double*) expected.data(), tolerance);
        }

        bool checkClose(double expected, vector<complex<double>> actual, double tolerance)
        {

            return checkClose(actual.size()*2,(double*) vector<double>(actual.size(), expected).data(), (double*) actual.data(), tolerance);
        }

        ////////////////////////////////////////////////////////////////////////////////
        //
        bool checkClose(vector<double> expected, vector<double> actual, double tolerance)
        {
            return checkClose(expected.size(), (double*) actual.data(), (double*) expected.data(), tolerance);
        }

        bool checkClose(double expected, vector<double> actual, double tolerance)
        {

            return checkClose(actual.size()*2,(double*) vector<double>(actual.size(), expected).data(), (double*) actual.data(), tolerance);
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
    }
}
