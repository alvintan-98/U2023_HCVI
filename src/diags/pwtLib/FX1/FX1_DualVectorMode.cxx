//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_DualVectorMode.cxx
// Created: May 01, 2006
// Description:
//
// Diagnostics base class parameters used:
//
// PreExecMicroFlow
// PostExecMicroFlow
// PatternFile        - file containing  pattern
// pinInfo
// GenericBoolean     - set to true to run the test calibrated
// PeriodEnable       - enable to set period
// NominalPeriod      - frequency at which to run test
// SequenceTableName  - pattern sequence
// ExpectedFile       - expected response log
// dlogModeEnum
// stopCount
// NumberOfTests      - return number of response log locations checked
// NumberOfFails      - return number of response log mismatches
// UseDataLogger      - printf extra debugging info
//
#include <FX1_DualVectorMode.hxx>
#include <pwtLoadTiming.hxx>
#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"
#include <breakInTest.hxx>

using namespace DCV;

static int32 TIMESET_1 = 1;
static int32 TIMESET_2 = 2;
static int32 NOCHANGE = -1;

// Note: Set up and restore global settings here so that if the
// user hits reset and bails out of the execute function early,
// then things will get still restored properly
void
runDualVectorMode (Vx6DiagContext& pwtctx)
{  /////////////////////////////////////////////////////////////////////////
   // Static HW Setup for this test
   tr_write_int (CPATM1, ~0, 0x10, 0);   // stop disabled
   tr_write_int (EXECMD, ~0, 0x11, 0);   // Exec Mode DVM
   tr_write_int(TSSMODE, ~0, 0x300, 0);  // Set ignore shutdown on fail
   tr_write_int(PMDG, ~0, 0xC0, 0);      // Dual Vector Mode on
   DualVectorMode dualVectorMode(pwtctx);
   dualVectorMode.Execute();
   /////////////////////////////////////////////////////////////////////////
   // HW Reset
   tr_write_int(TSSMODE, ~0, 0x200, 0);  //reset ignore shutdown on fail
   tr_write_int (EXECMD, ~0, 0x10, 0);   // Exec Mode SVM
   tr_write_int (CPATM1, ~0, 0x12, 0);   // Stop on Count
   tr_write_int(PMDG, ~0, 0x80, 0);      // Dual Vector Mode off

}

DualVectorMode::
DualVectorMode(Vx6DiagContext& pwtctx) :
   Vx6DiagTestObjectBase(pwtctx),
   execPatt(PreExecMicroFlow, PostExecMicroFlow)
{
}

void DualVectorMode::
Execute()
{
   static const char* testName = "Dual Vector Mode";

   Criteria.setAddressPresent();

   pwtLoadTiming lt;
   //
   // Load pattern and timing
   DiagLoaders load;
   if (!load.both (PatternFile, &pinInfo, NULL))
   {
     printf ("%s ERROR: Unable to load pattern %s\n",
	     testName, (const char *)PatternFile);
      return;
   }
   lt.setCalibrated (GenericBoolean);   // Set calibration flag if called for
   if (PeriodEnable)
   {
      //
      // Original timesets look like this:
      // 01  DRV DiagAllPins  60nS   ONL  0.0nS     HIGH 15nS     LOW  45nS  NOP  0.0nS
      // 01  RSP DiagAllPins  60nS   ESH  22.5nS    ESL  52.5nS   NOP  0.0nS NOP  0.0nS
      // 02  DRV DiagAllPins  60nS   ONL  0.0nS     HIGH 15nS     LOW  45nS  NOP  0.0nS
      // 02  RSP DiagAllPins  60nS   ESL  22.5nS    ESH  52.5nS   NOP  0.0nS NOP  0.0nS
      //
      // Our goal is to change the TGD1 (High event) and TGD2 (Low event) times to be 1/4
      // and 3/4 of the period respectively. the strobes TGR1 and TGR2 will be set to 3/8
      // and 7/8 of the period.

      lt.timeset(pinInfo.pinGroup, TIMESET_1,
                 NominalPeriod * .25,  T1_ON_HIGH,     // TGD1 Drive High
                 NominalPeriod * .75,  T2_LOW,      // TGD2 Drive Low
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .375, T1_ES1_HIGH, // TGR1 Strobe High
                 NominalPeriod * .875, T2_ES2_LOW,  // TGR2 Strobe Low
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);

      lt.timeset(pinInfo.pinGroup, TIMESET_2,
                 NominalPeriod * .25,  T1_ON_HIGH,     // TGD1 Drive High
                 NominalPeriod * .75,  T2_LOW,      // TGD2 Drive Low
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .375, T1_ES1_LOW,  // TGR1 Strobe Low (supposed to fail)
                 NominalPeriod * .875, T2_ES2_HIGH, // TGR2 Strobe High (supposed to fail)
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);

      lt.period (0, NominalPeriod);
   }

   BreakInTest::create()->now("before pattern run", testName);
   execPatt.start (3000); // run pattern with 3s timeout
   // Check response log
   boolean result = responseLogCheck(ExpectedFile, Head, pinInfo, Criteria, NumberOfTests, NumberOfFails,
                                     UseDataLogger, BdEnumToBd(BdType));
   if (!result)
      BreakOnFail::create()->now("FAILED: after pattern run", testName);
   BreakInTest::create()->now("after pattern run", testName);
}
