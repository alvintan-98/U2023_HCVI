#pragma once
/*************************************************************************\
* (c) Copyright 2020-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*************************************************************************/

#include "unit_test/LtxSutMacros.h"
#include <ccomplex>
#include <iomanip>
#include <iostream>
#include <cmath>
#include <stdarg.h>
#include <string>
#include <vector>

using Cplx       = std::complex<double>;
using CplxList   = std::vector<Cplx>;
using DoubleList = std::vector<double>;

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
#define NEGATIVE(text) {                                        \
    if (isLearnMode() || verboseLevel() >= 3)                   \
      dprintf("%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
    text;                                                       \
  }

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
        } while (0)

#define VERBOSE_CHECK_TRUE(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(result);\
        } while (0)

#define VERBOSE_CHECK_FALSE(text) \
    do \
        {\
            if (verboseLevel() >=3) \
                dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
            int result = text; \
            CHECK(!result);\
        } while (0)

////////////////////////////////////////////////////////////////////////////////
//
#define DUMP_1(var) \
    do \
    { \
        dprintf("%s:%d: info:  DUMP(%s)\n", __FILE__, __LINE__, #var); \
        dump(var); \
    } while (0)

#define DUMP_(_1,  N, ...) N
#define DUMP(...) DUMP_(__VA_ARGS__, DUMP_1)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK_EQUAL_2(expected, actual) \
    do \
    { \
        VERBOSE_CHECK_TRUE(checkEqual(expected, actual));\
    }   while(0)

#define VERBOSE_CHECK_EQUAL_(_1, _2, N, ...) N
#define VERBOSE_CHECK_EQUAL(...) VERBOSE_CHECK_EQUAL_(__VA_ARGS__, VERBOSE_CHECK_EQUAL_2)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
#define VERBOSE_CHECK_CLOSE_3(expected,actual,error) \
    do { \
        VERBOSE_CHECK(checkClose(expected, actual, error));\
    } while(0)

#define VERBOSE_CHECK_CLOSE_(_1, _2, _3,  NARG, ...) NARG
#define VERBOSE_CHECK_CLOSE(...) VERBOSE_CHECK_CLOSE_(__VA_ARGS__, VERBOSE_CHECK_CLOSE_3)(__VA_ARGS__)

////////////////////////////////////////////////////////////////////////////////
//
inline bool isLearnMode() {
    static bool tmp(!!::getenv("LTX_UT_ERROR_HANDLER"));
    return tmp;
  }

////////////////////////////////////////////////////////////////////////////////
//
  char const *passFail[] { "*F*", " P " };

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
    std::size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    std::size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    std::size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
}

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

////////////////////////////////////////////////////////////////////////////////
//
inline int32_t verboseLevel()
{
    static char *tmp(::getenv("VERBOSE"));
    return (tmp) ? atoi(tmp) : 0;
}

////////////////////////////////////////////////////////////////////////////////
//
inline double guardBand()
{
    static char *tmp(::getenv("CHECK_CLOSE_GUARDBAND"));
    return (tmp) ? static_cast<double>(atof(tmp)) : 1.0;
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
//
  class PrologueEpilogue {
  public:
    PrologueEpilogue(std::string const &fileName, uint32_t lineNo, std::string const &testName, bool doNotSkipFlag) :
      mFileName(fileName), mLineNo(lineNo), mTestName(testName), mEnabled(doNotSkipFlag) {
      std::cout << "================================================================\n"
                << "TEST(" << mTestName << "):" << mLineNo
                << ((mEnabled) ? " begin" : " skipping... The test is disabled.") << std::endl;
    }

    ~PrologueEpilogue() {
      if (mEnabled)
        std::cout << "TEST(" << mTestName << "):" << mLineNo << " end" << std::endl << std::endl;
    }

  public:
    bool mEnabled;

  private:
    std::string mFileName;
    uint32_t mLineNo;
    std::string mTestName;
  };

#define PrintTestName(doNotSkipFlag)                                                    \
  PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
  if (!prologueEpilogue.mEnabled) return;

  void subTestHeader(std::string const &str, int level = 2) {
    if (verboseLevel() >= level) {
      static char const padding[] = "--";
      std::string pad(padding);
      for (int idx(2); idx < level; ++idx)
        pad += padding;
      std::ostringstream stm;
      stm << "  " << pad << " " << str << " " << pad;
      std::cout << stm.str() << std::endl;
      //busTracer.tracerMark(stm.str());
    }
  }

////////////////////////////////////////////////////////////////////////////////
//
template<class T>
inline void dump(std::vector<T> const &samples, std::size_t num = 0)
{
    num = std::min(num, samples.size());
    if (!num)
        num = samples.size();
    printf("   %7s%20s\n", "sample", "       value");
    printf("   %7s%20s\n", "------", "------------");

    for (uint32_t sampleNo = 0; sampleNo < num; ++sampleNo)
        std::cout << "   " << std::setw(7) << sampleNo << std::setw(20) << samples[sampleNo] << std::endl;
    std::cout << std::endl;
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(uint32_t numSamples, double const *const expected, double const *const actual, double tolerance)
{
    tolerance *= guardBand();

    bool pass = true;
    for (uint32_t sampleNo = 0; sampleNo < numSamples; ++sampleNo)
    {
        double val = actual[sampleNo];
        double lo = expected[sampleNo] - fabs(tolerance);
        double hi = expected[sampleNo] + fabs(tolerance);

        if (!isNan(lo) || !isNan(val) || !isNan(hi))
            pass = pass && (lo <= val) && (val <= hi);
    }

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        dprintf("    %7s%14s%14s%10s%5s\n", "sample", "actual", "expected", "+/-", "P/F");
        dprintf("    %7s%14s%14s%10s%5s\n", "------", "------", "--------", "---", "---");

        for (uint32_t sampleNo = 0; sampleNo < numSamples; ++sampleNo)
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
inline bool checkClose(CplxList const &expected, CplxList const &actual, double tolerance)
{
    return checkClose(expected.size()*2, (double*) expected.data(), (double*) actual.data(), tolerance);
}

inline bool checkClose(double expected, CplxList const &actual, double tolerance)
{

    return checkClose(actual.size()*2, (double*) DoubleList(actual.size(), expected).data(), (double*) actual.data(), tolerance);
}

////////////////////////////////////////////////////////////////////////////////
//
inline bool checkClose(DoubleList const &expected, DoubleList const &actual, double tolerance)
{
    return checkClose(expected.size(), (double*) expected.data(), (double*) actual.data(), tolerance);
}

inline bool checkClose(double expected, DoubleList const &actual, double tolerance)
{

    return checkClose(actual.size()*2,(double*) DoubleList(actual.size(), expected).data(), (double*) actual.data(), tolerance);
}
}
