/*************************************************************************\
* (c) Copyright 2021-2021, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/

#include <cmath>
#include <cstring>
#include <iomanip>
#include <ostream>
#include <stdarg.h>
#include <string>
#include "unit_test/LtxSutMacros.h"

namespace {
  /* verbose levels:
     0 - test names
     1 - subtest names + all of above
     4 - all calls + all of above
  */
  inline int32_t verboseLevel() {
    static char *tmp(::getenv("VERBOSE"));
    return (tmp) ? atoi(tmp) : 0;
  }
  inline double guardBand() {
    static char *tmp(::getenv("CHECK_CLOSE_GUARDBAND"));
    return (tmp) ? static_cast<double>(atof(tmp)) : 1.0;
  }
  inline bool isLearnMode() {
    static bool tmp(!!::getenv("LTX_UT_ERROR_HANDLER"));
    return tmp;
  }
  char const *passFail[] { "*F*", " P " };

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

  inline std::string className(std::string const &prettyFunction) {
    size_t colons = prettyFunction.find("::");
    if (colons == std::string::npos) return "::";
    size_t begin = prettyFunction.substr(0, colons).rfind(" ") + 5;
    size_t end = colons - begin;

    return prettyFunction.substr(begin, end);
  }

#define __CLASS_NAME__ className(__PRETTY_FUNCTION__)

#define PrintTestName(doNotSkipFlag)                                                    \
  PrologueEpilogue prologueEpilogue(__FILE__, __LINE__, __CLASS_NAME__, doNotSkipFlag); \
  if (!prologueEpilogue.mEnabled) return;

  inline void subTestHeader(std::string const &str, int level = 2) {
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

  inline void dprintf(char const *format, ...) {
    if (verboseLevel() >= 1) {
      va_list arglist;
      va_start(arglist, format);
      vprintf(format, arglist);
      va_end(arglist);
    }
  }

////////////////////////////////////////////////////////////////////////////////
//  The NEGATIVE macro is useful for qualifying error messages.
//  When environment variable LTX_UT_ERROR_HANDLER is set to Learn the macro prints
//  out its argument before it's execution.
//  for example: the file xxLIB.cpp line
//      NEGATIVE(VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING));
// produces output:
//
//  xxLIB.cpp:1124: error: VI.SetGuardDisconnectMode(pins, VI_GUARD_FLOATING) following by
//  Warning: Property not found
//  Property: Guard Disconnect Mode
//  Driver:  xx
#define NEGATIVE(text) {                                          \
    if (isLearnMode() || verboseLevel() >= 4)                     \
      dprintf("%s:%d: error: %s\n", __FILE__, __LINE__, #text); \
    text;                                                         \
  }

#define CHECK_NEGATIVE(text, msg) {                                     \
    if (verboseLevel() >= 4)                                            \
      dprintf("%s:%d: info: %s msg: %s\n", __FILE__, __LINE__, #text, #msg); \
    try {                                                               \
      text;                                                             \
      std::cerr << "  expected exception\n\"" << msg << "\"" << std::endl; \
      CHECK(false);                                                     \
    }                                                                   \
    catch(std::exception const &exc) {                                  \
      bool result(!std::string(msg).empty() && std::string::npos != std::string(exc.what()).find(msg)); \
      if (!result || verboseLevel() >= 5)                               \
        std::cerr << "  expected\n\"" << msg << "\"\n  actual\n\"" << exc.what() << "\"" << std::endl; \
      CHECK(result);                                                    \
    }                                                                   \
  }

#define VERBOSE(text) {                                         \
    if (verboseLevel() >= 4)                                    \
      dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
    text;                                                       \
  }

#define VERBOSE_CHECK(text) {                                   \
    if (verboseLevel() >= 4)                                    \
      dprintf("%s:%d: info:  %s\n", __FILE__, __LINE__, #text); \
    CHECK(text);                                                \
  }

#define VERBOSE_CHECK_EQUAL(expected, actual) {                         \
    if (verboseLevel() >= 4)                                            \
      dprintf("%s:%d: info:  %s == %s\n", __FILE__, __LINE__, #expected, #actual); \
    CHECK_EQUAL(expected, actual);                                      \
  }

  inline bool checkEqual(char const *const expected, char const *const actual) {
    bool const pass(!std::strcmp(expected, actual));
    if (!pass || verboseLevel() >= 4)
      dprintf("Expected \"%s\" but was \"%s\"\n", expected, actual);
    return pass;
  }

  inline bool checkClose(double expected, double actual, double tolerance) {
    double tol(std::fabs(tolerance) * guardBand());
    double lo(expected - tol);
    double hi(expected + tol);
    bool const pass((std::isnan(expected) && std::isnan(actual)) ||
                    (lo <= actual) && (actual <= hi));

    if (!pass || verboseLevel() >= 4) {
      dprintf("   %14s%14s%10s%5s\n", "actual", "expected", "+/-", "P/F");
      dprintf("   %14s%14s%10s%5s\n", "------", "--------", "---", "---");
      dprintf("   %14.6g%14.6g%10.3e%5s\n\n", actual, expected, tol, passFail[pass]);
    }
    return pass;
  }
}
