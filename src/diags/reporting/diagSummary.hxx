#pragma once
/*************************************************************************\
* (c) Copyright 2001-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "diagTestSummary.hxx"          // for DiagTestSummary
#include "DCVDatalog.h"                 // for DCV_DATALOG_DLL

#include <list>
#include <set>
#include <string>
#include <time.h>

class StiInstrumentConfig;
class StiTestHeadBoard;
class StiFlashHeader;

//g_DCV_TesterConfig pointer must point on g_testerConfiguration object defined in
//..\testscape\Source\IDrivers\InitTester.cpp file
extern DCV_DATALOG_DLL StiInstrumentConfig* g_DCV_TesterConfig;//pointer must be initialized once for all slots

namespace DCV {

class DCV_DATALOG_DLL DiagSummaryReport {

static DiagSummaryReport* singleton;

  DiagSummaryReport();                                // Make constructor private to avoid
                                                      // any suprises.
 ~DiagSummaryReport();                  // Private destructor avoids accidental delete singleton

  std::string       my_tester_name;
  DCV::DiagTestSummary* cur;                          // Current test when non-zero

  DCV::dcvList         tests;                         // List of all tests

  bool             testIdOutOfRange;

public:

  void setProgramName(const std::string& program_name);
  static DiagSummaryReport* create();                 // Returns pointer to single instance

  static void               kill();                   // deletes singleton

  void setCurrentTest(const char* Name);              // Creates a summary node if necessary
                                                      // and sets current ptr (cur) to point
                                                      // to it.
  void storeInfo(const char* info);                   // store program info (i.e. loadboard info) in the summary
  void printInfo(FILE* lu);                // retrieve program info (i.e. loadboard info) from the summary
  void setTestIdOutOfRange() { testIdOutOfRange = true; }
  bool getTestIdOutOfRange() { return testIdOutOfRange; }

  // Accumulate slot state for the current (cur) test
  void setSlotState(int slot, DiagState tstState);

  const char  *currentTitle()    { return (cur) ? cur->name() : NULL;} // Return current test title
  DiagState currentState()    { return (cur) ? cur->currentState()    : DiagNotRun;}

  // Get combined result of all tests for the specified slot
  // SPR 121666
  DiagState getSlotState(int slot);

  // Get combined result of all slots for the program
  DiagState getProgramState();
  void displayStart(FILE* lu = stdout);                                // Display start of run.
  void displaySummary(FILE* lu = stdout);      // Display summary

private:
  void    outputSlotSummary(                      FILE* lu = stdout);
  std::string       getTimeStg();

  void    printTimeStamp(const char* type, const char* event, FILE* lu = stdout);
}; // end class DiagSummaryReport

}; // end namespace DCV

