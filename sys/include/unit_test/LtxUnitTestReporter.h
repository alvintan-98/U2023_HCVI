#pragma once

//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//
// Author: Diana Snitily
// Module: LtxUnitTestReporter.h
// Created: Nov 13, 2007
// Description:
//

#include <unit_test_plus_plus/TestReporter.h>
#include <unit_test_plus_plus/TestDetails.h>

#include <cstdio>


class LtxUnitTestReporter : public UnitTest::TestReporter
{
public:
  LtxUnitTestReporter(bool failsOnly = false, bool reportTime = true)
    : summarizeFailsOnly(failsOnly), reportTestTime(reportTime) { }
  
  virtual void ReportTestStart(UnitTest::TestDetails const&) { } 
  virtual void ReportTestFinish(UnitTest::TestDetails const&, float) { }
  
  virtual void ReportFailure(UnitTest::TestDetails const& details, char const* failure)
  {
    const char* errorFormat = "%s:%d: error: Failure in %s: %s\n";
    std::printf(errorFormat, details.filename, details.lineNumber,
                details.testName, failure);
  }
  
  virtual void ReportSummary(int totalTestCount, int failedTestCount,
                             int failureCount, float secondsElapsed)
  {
    if (failedTestCount > 0)
      std::printf("FAILURE: %d out of %d tests failed (%d failures).\n",
                  failedTestCount, totalTestCount, failureCount);
    else if (!summarizeFailsOnly)
      std::printf("Success: %d tests passed.\n", totalTestCount);

    if (reportTestTime)
      std::printf("Test time: %.2f seconds.\n", secondsElapsed);
  }
  
private:
  bool summarizeFailsOnly;
  bool reportTestTime;
};



