//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:  $
//   $Author: $
//
//****************************************************************************
//
//   $Workfile: $
//
//-----------------------------------------------------------------------------
//
//   Copyright(c) Credence Systems Inc., 2007
//
//   Version:      1.0
//
//   Date:         April, 4, 2007
//
//   Author:       James Abbate
//
//   Description:  Print the criteria file information
//
//
//-----------------------------------------------------------------------------
//
//   Change log:
//
//   Date        Rev ID.   Author       Description
//   --------    ------   --------      -------------------------------------
//   05/29/2008    1.0     Jim Abbate   Create
//
//=============================================================================

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/unistd.h>
#include <sys/param.h>
#include <fcntl.h>
#include <libgen.h>
#include "getopts.h"
#include "CmdResult.h"
#include "CmdNodeFactory.h"
#include "qaCriteriaProps.h"
#include "qaParserUtils.h"
#include "qafFilterProps.h"
#include "qacTypes.h"
using namespace std;

void printCriteria(CSCQaCriteriaOptions& options)
{
  cout << "TEST_NAME: " << options.getTestName() << endl;
  cout << "TEST_DESC: " << options.getTestDesc() << endl;
  cout << "MIN_SW_VERSION: " << options.getMinSwVersion() << endl;
  cout << "MAX_SW_VERSION: " << options.getMaxSwVersion() << endl;

  switch (options.getTestType()) {
  case CSCQaCriteriaOptions::QA_FUNCTIONAL_TEST:
    cout << "TEST_TYPE: FUNCTIONAL" << endl;
    break;
  case CSCQaCriteriaOptions::QA_REGRESSION_TEST:
    cout << "TEST_TYPE: REGRESSION" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PERFORMANCE_TEST:
    cout << "TEST_TYPE: PERFORMANCE" << endl;
    break;
  default:
    cout << "TEST_TYPE: Unknown" << endl;
    break;
  }

  if (options.getOption(CSCQaCriteriaOptions::QaTestStatus))
    cout << "TEST_STATUS: Enabled" << endl;
  else
    cout << "TEST_STATUS: Disable" << endl;

  if (options.getOption(CSCQaCriteriaOptions::QaCmdScript))
    cout << "CMD_SCRIPT: Enabled" << endl;
  else
    cout << "CMD_SCRIPT: Disabled" << endl;
  cout << "MAX_TEST_TIME: " << options.getMaxTestTime() << endl;

  switch (options.getTesterMode()) {
  case CSCQaCriteriaOptions::QA_TESTER_ONLINE:
    cout << "TESTER_MODE: Online" << endl;
    break;
  case CSCQaCriteriaOptions::QA_TESTER_OFFLINE:
    cout << "TESTER_MODE: Offline" << endl;
    break;
  case CSCQaCriteriaOptions::QA_TESTER_BOTH:
    cout << "TESTER_MODE: Online or Offline" << endl;
    break;
  default:
    cout << "TESTER_MODE: Unknown" << endl;
    break;
  }

  // TESTER TYPE(s)
  if (options.getTesterType() & CSCQaCriteriaOptions::QA_TESTER_TYPE_D) 
    cout << "TESTER_TYPE: D-Series " << endl;
  if (options.getTesterType() & CSCQaCriteriaOptions::QA_TESTER_TYPE_X) 
    cout << "TESTER_TYPE: X-Series " << endl;
  if (options.getTesterType() & CSCQaCriteriaOptions::QA_TESTER_TYPE_P) 
    cout << "TESTER_TYPE: Diamondx " << endl;

  // TESTER RESULT(s)
  if (options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_PASS) 
    cout << "TEST_RESULT_MODE: Expect Pass" << endl;
  if (options.getTestResultType() & CSCQaCriteriaOptions::QA_EXPECT_FAIL) 
    cout << "TEST_RESULT_MODE: Expect Fail" << endl;
  if (options.getTestResultType() & CSCQaCriteriaOptions::QA_DONT_CARE) 
    cout << "TEST_RESULT_MODE: Don't Care" << endl;
  if (options.getTestResultType() & CSCQaCriteriaOptions::QA_CMP_FILE) {
    if (options.getOption(CSCQaCriteriaOptions::QaUseLogForCompare))
      cout << "TEST_RESULT_MODE: Compare to Log File" << endl;
    else
      cout << "TEST_RESULT_MODE: Compare to Out File" << endl;
  }
  if (options.getTestResultType() & CSCQaCriteriaOptions::QA_CMP_STDF) 
    cout << "TEST_RESULT_MODE: Compare STDF" << endl;

  // Get the fixture type XML file
  CSCQafFilterOptions& filterOptions = qafFilterProps::getInstance()->getOptions();
  std::map<std::string, long unsigned int>fixtureTypes = filterOptions.getFixtureType();
  std::map<std::string, long unsigned int>::const_iterator ftPos;

  if (options.getFixtureType() == fixtureTypes["Any"]) {
    cout << "FIXTURE_TYPE: Any Fixture" << endl;
  } else {
    for (ftPos = fixtureTypes.begin(); ftPos != fixtureTypes.end(); ++ftPos) {
      if ((options.getFixtureType() & (*ftPos).second) == (*ftPos).second) 
	cout << "FIXTURE_TYPE: " << (*ftPos).first << endl;
    }
  }

  switch (options.getProgramType()) {
  case CSCQaCriteriaOptions::QA_PROG_DMD_EXE:
    cout << "PROGRAM_TYPE: dmd_exe" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_DSC:
    cout << "PROGRAM_TYPE: dsc" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_APGC:
    cout << "PROGRAM_TYPE: apgc" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_LINK:
    cout << "PROGRAM_TYPE: Link" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_SCRIPT:
    cout << "PROGRAM_TYPE: Script" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_HUT_TEST:
    cout << "PROGRAM_TYPE: Hardware Unit Test" << endl;
    break;
  case CSCQaCriteriaOptions::QA_PROG_AUT_TEST:
    cout << "PROGRAM_TYPE: Application Unit Test" << endl;
    break;
  default:
    cout << "PROGRAM_TYPE: Unknown" << endl;
    break;
  }
}
