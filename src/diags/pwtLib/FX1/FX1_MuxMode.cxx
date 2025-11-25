//
// Copyright (C) Trillium A Division of LTX 2006
//               ALL RIGHTS RESERVED
//
// Author: Peter Reiter
// Module: FX1_MuxMode.cxx
// Created: May 01, 2006
// Description:
//
//
// Diagnostics base class parameters used:
//
// PreExecMicroFlow
// PostExecMicroFlow
// PatternFile        - file containing both drive and mux mode patterns
// pinInfo
// GenericBoolean     - set to true to run the test calibrated
// PeriodEnable       - enable to set period
// NominalPeriod      - frequency at which to run test
// SequenceTableName  - drive mux mode sequence
// SequenceTableName1 - compare mux mode sequence
// ExpectedFile       - drive mux response log
// ExpectedFile1      - compare mux response log
// dlogModeEnum
// stopCount
// NumberOfTests      - return number of response log locations checked
// NumberOfFails      - return number of response log mismatches
// UseDataLogger      - printf extra debugging info

//
#include <FX1_MuxMode.hxx>
#include <breakOnFail.hxx>
#include "include/RunTimeData.hxx"
#include <breakInTest.hxx>
#include <pwtLoadTiming.hxx>


enum { TIMESET_1 = 1, TIMESET_2, TIMESET_3, TIMESET_4, TIMESET_5, TIMESET_6, TIMESET_7};

static int32 NOCHANGE = -1;
const int32 MUX_DISABLE        = 0x00800000;

static int GetStopSount(DiagPinInfo& pinInfo)
{
   int i, pin, stop(0);
   for( i = 0; i < pinInfo.noEntries; i++)
   {
      pin  = pinInfo.availPins[i];
      stop = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
      break;
   }
   return stop;
}

// Note: Set up and restore global settings here so that if the
// user hits reset and bails out of the execute function early,
// then things will get still restored properly
void
runMuxMode (Vx6DiagContext& pwtctx)
{
   //////////////////////////////////////////////////////////////////////////
   // Static HW setup for this test
   tr_write_int(TSSMODE, ~0, 0x300, 0);  //Set ignore shutdown on fail
   MuxMode muxMode(pwtctx);
   muxMode.Execute();
   /////////////////////////////////////////////////////////////////////////
   // HW Reset
   if (muxMode.GenericBoolean)
	   evK_diskload_std_cal(EVk_TIMING_KEY, 0 , "diag_STD");
   tr_write_int(TSSMODE, ~0, 0x200, 0);  //reset ignore shutdown on fail
}

MuxMode::
MuxMode(Vx6DiagContext& pwtctx) :
   Vx6DiagTestObjectBase(pwtctx),
   execPatt(PreExecMicroFlow, PostExecMicroFlow)
{
}

void MuxMode::
Execute()
{
   pwtLoadTiming lt;
   int stopCount = 0; // number of cycles read from TSTCA
   static const char *testName = "MUX Mode";
   //
   // Load pattern and timing
   DiagLoaders load;
   if (GenericBoolean)
      evK_diskload_std_cal(EVk_TIMING_KEY, 0 , "diag_MUX");
   if (!load.both (PatternFile, &pinInfo, NULL, NoMarkerCal, clkselEnum, BdEnumToBd(BdType)))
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
      // 01  DRV DiagAllPins  60nS   ONL  0.0nS   HIGH 7.5nS   LOW  22.5nS  NOP  0.0nS
      // 01  RSP DiagAllPins  60nS   ESH  15nS    ESL  30nS    ESH  45nS    ESL  60nS
      // 02  DRV DiagAllPins  60nS   ONL  0.0nS   HIGH 37.5nS  LOW  52.5nS  NOP  0.0nS
      // 02  RSP DiagAllPins  60nS   NOP  0.0nS   NOP  0.0nS   NOP  0.0nS   NOP  0.0nS
      // 03  DRV DiagAllPins  60nS   ONL  0.0nS   HIGH 7.5nS   LOW  22.5nS  NOP  0.0nS
      // 03  RSP DiagAllPins  60nS   ESL  15nS    ESH  30nS    ESL  45nS    ESH  60nS
      // 04  DRV DiagAllPins  60nS   ONH  7.5nS   LOW  22.5nS  HIGH 37.5nS  LOW  52.5nS
      // 04  RSP DiagAllPins  60nS   ESH  15nS    ESL  30nS    NOP  0.0nS   NOP  0.0nS
      // 05  DRV DiagAllPins  60nS   ONL  0.0nS   NOP  0.0nS   NOP  0.0nS   NOP  0.0nS
      // 05  RSP DiagAllPins  60nS   ESH  45nS    ESL  60nS    NOP  0.0nS   NOP  0.0nS
      // 06  DRV DiagAllPins  60nS   ONH  7.5nS   LOW  22.5nS  HIGH 37.5nS  LOW  52.5nS
      // 06  RSP DiagAllPins  60nS   ESL  15nS    ESH  30nS    NOP  0.0nS   NOP  0.0nS
      // 07  DRV DiagAllPins  60nS   ONL  0.0nS   NOP  0.0nS   NOP  0.0nS   NOP  0.0nS
      // 07  RSP DiagAllPins  60nS   ESL  45nS    ESH  60nS    NOP  0.0nS   NOP  0.0nS
      //
      // The above timing is all based on a 60nS period. The code below modifies the
      // edge times to work with a period that is passed into the test method.
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_1,    // Drive Mux, Even Channel, Passing
                 NominalPeriod * .125, T1_ON_HIGH,
                 NominalPeriod * .375, T2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .50,  T1_ES1_LOW,
                 NominalPeriod * .75,  T2_ES2_HIGH,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_2,    // Drive Mux, Odd Channel, Passing
                 NominalPeriod * .625, T1_ON_HIGH,
                 NominalPeriod * .875, T2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_3,    // Drive Mux, Even Channel, Failing
                 NominalPeriod * .125, T1_ON_HIGH,
                 NominalPeriod * .375, T2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .50,  T1_ES1_HIGH,
                 NominalPeriod * .75,  T2_ES2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_4,    // Compare Mux, Even Channel, Passing
                 NominalPeriod * .125, T1_ON_HIGH,
                 NominalPeriod * .375, T2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .25,  T1_ES1_HIGH,
                 NominalPeriod * .5,   T2_ES2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_5,    // Compare Mux, Odd Channel, Passing
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .25,  T1_ES1_HIGH,
                 NominalPeriod * .5,   T2_ES2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_6,    // Compare Mux, Even Channel, Failing
                 NominalPeriod * .125, T1_ON_HIGH,
                 NominalPeriod * .375, T2_LOW,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .25,  T1_ES1_LOW,
                 NominalPeriod * .5,   T2_ES2_HIGH,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.timeset((evc_Pgid)getValidPins(pinInfo,BdEnumToBd(BdType)), TIMESET_7,    // Compare Mux, Odd Channel, Failing
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE,
                 NominalPeriod * .25,  T1_ES1_LOW,
                 NominalPeriod * .5,   T2_ES2_HIGH,
                 NOCHANGE,             NOCHANGE,
                 NOCHANGE,             NOCHANGE);
      lt.period (0, NominalPeriod);
   }
   //
   // Drive Mux testing
   write_int(TGMODE, getValidPins(pinInfo,BdEnumToBd(BdType)), DMUX_ENABLE);

   BreakInTest::create()->now("before drive mux pattern run", testName);
   if (!load.setSequence(SequenceTableName))
   {
      printf ("%s ERROR: Unable to set drive mux pattern sequence %s\n",
	      testName, (const char *)SequenceTableName);
      return;
   }
   execPatt.start (3000); // run pattern with 3s timeout
   // Check response log
   stopCount = tr_read_int(Head, TSTCA, ~0, 0); // Read number of cycles run in pattern
   boolean result = responseMuxLogCheck(ExpectedFile, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                            NumberOfTests, NumberOfFails, UseDataLogger, 0, BdEnumToBd(BdType));
   if (!result)
   {
      BreakOnFail::create()->now("FAILED: after drive mux pattern run", testName);
   }
   BreakInTest::create()->now("after drive mux pattern run", testName);
   //
   // Compare Mux testing
   write_int(TGMODE, getValidPins(pinInfo,BdEnumToBd(BdType)), CMUX_ENABLE);

   BreakInTest::create()->now("before compare mux pattern run", testName);
   if (!load.setSequence(SequenceTableName1))
   {
      printf ("%s ERROR: Unable to set compare mux pattern sequence %s\n",
	      testName, (char *)SequenceTableName1);
      return;
   }
   execPatt.start (3000); // run pattern with 3s timeout
   // Check response log
   stopCount = GetStopSount(pinInfo); // Read number of cycles run in pattern
   result = responseMuxLogCheck(ExpectedFile1, Head, pinInfo, stopCount, Criteria, dlogModeEnum,
                            NumberOfTests, NumberOfFails, UseDataLogger, 0, BdEnumToBd(BdType));
   if (!result)
   {
      BreakOnFail::create()->now("FAILED: after compare mux pattern run", testName);
   }
   BreakInTest::create()->now("after compare mux pattern run", testName);
   //
   // Reset Mux mode
   write_int(TGMODE, getValidPins(pinInfo,BdEnumToBd(BdType)), MUX_DISABLE);
}
