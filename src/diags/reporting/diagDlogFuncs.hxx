//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: diagDlogFuncs.hxx
// Created: Jun 16, 2005
// Description:
//
// History:
//    14 Jan 08 Lew Mullen      Use typedefs for compile-time error checking
//    09 Oct 06 Lew Mullen      Add return values.

#ifndef DIAGDLOGFUNCS_HXX
#define DIAGDLOGFUNCS_HXX

#include "DCVDatalog.h"             // For DCV_DATALOG_DLL
#include <diagRegistryClass.hxx>    // For DiagRegistry
#include "StiUnits.h"               // for STI_UNITS

// dcv_DLog()
// Datalog the result of a test (3 overloads; double, long, and
// If both min and max are provided, passing is min <= value <= max
// If only min is provided, passing is min <= value
// If only max is provided, passing is value <= max
// Returns TRUE if the test passes, FALSE if the test fails (or invalid parameters).
//

// Datalog: double version
typedef bool (DCV_DLOG1_FUNC) (
  int         testINumber,
  const char *testName,    // Test name, NULL for none
  double      value,       // Actual measured value, TR_NO_FLOAT for none
  double      min,         // Lower bound of test, TR_NO_FLOAT for none
  double      max,         // Upper bound of test, TR_NO_FLOAT for none
  STI_UNITS   units,       // Units of measured value, U_NULL for none
  const char *comment,     // Comment field, NULL for none
  int         pin,         // Tester pin number
  int         slot);       // Test slot number

// Datalog: long version
typedef bool (DCV_DLOG2_FUNC) (
  int         testINumber,
  const char *testName,    // Test name, NULL for none
  int         value,       // Actual measured value, TR_NO_INT for none
  int         min,         // Lower bound of test, TR_NO_INT for none
  int         max,         // Upper bound of test, TR_NO_INT for none
  STI_UNITS   units,       // Units of measured value, U_NULL for none
  const char *comment,     // Comment field, NULL for none
  int         pin,         // Tester pin number
  int         slot);       // Test slot number

// Datalog: pass/fail version
typedef bool (DCV_DLOG3_FUNC) (
  int         testINumber,
  const char *testName,    // Test name, NULL for none
  double      value,       // Actual measured value, TR_NO_FLOAT for none
  STI_UNITS   units,       // Units of measured value, U_NULL for none
  bool        fail,        // Pass/Fail results (true = fail, false = pass)
  const char *comment,     // Comment field, NULL for none
  int         pin,         // Tester pin number
  int         slot);       // Test slot number

// Set the number of channels per slot in the current instrument
typedef void (DCV_DLOG_SETCHANS_FUNC) (const int channels);

// Display the test title, used at the beginning of a test
typedef void (DCV_DLOG_TITLE_FUNC) (const char * testTitle);

// Display a formatted message with or without dlog control applied
typedef void (DCV_DLOG_MESSAGE_FUNC) (int verbose, const char* msg);

// Display a formatted info 
typedef void (DCV_DLOG_INFO_FUNC) (const char* info);

// Display a formatted message and flag as a failure
typedef void (DCV_DLOG_FAIL_FUNC) (int slot, int channel, int testid, const char* name, const char* msg);

// Display a formatted message and flag as a pass
typedef void (DCV_DLOG_PASS_FUNC) (int slot, int channel, int testid, const char* name, const char* msg); // SPR_166491

// These are the actual function prototypes for the "switchable pointer" functions:
DCV_DATALOG_DLL DCV_DLOG1_FUNC             dcv_DLog;
DCV_DATALOG_DLL DCV_DLOG2_FUNC             dcv_DLog;
DCV_DATALOG_DLL DCV_DLOG3_FUNC             dcv_DLog;
DCV_DATALOG_DLL DCV_DLOG_SETCHANS_FUNC     dcv_DLog_setChansPerSlot;
DCV_DATALOG_DLL DCV_DLOG_TITLE_FUNC        dcv_DLog_displayTestTitle;
DCV_DATALOG_DLL DCV_DLOG_TITLE_FUNC        dcv_DLog_displaySubTitle;
DCV_DATALOG_DLL DCV_DLOG_MESSAGE_FUNC      dcv_DLog_displayMessage;
DCV_DATALOG_DLL DCV_DLOG_INFO_FUNC         dcv_DLog_displayInfo;
DCV_DATALOG_DLL DCV_DLOG_FAIL_FUNC         dcv_DLog_failMessage;
DCV_DATALOG_DLL DCV_DLOG_PASS_FUNC         dcv_DLog_passMessage; // SPR_166491

// These do not use pointers; no switching needed

// Select a private (one-per-diag) test ID registry
DCV_DATALOG_DLL void dcv_DLog_useRegistry(DiagRegistry *registry);

#endif

