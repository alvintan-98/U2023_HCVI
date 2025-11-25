//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Ron Jones
// Module: DiagContext.cxx
// Created: Jun 22, 2001
// Description:  All currently commented members may be uncommented if their features are required in
//               your test object.  They are only commented out at this point because I do not need them
//               yet.
//
//******************************************************************************************************

#pragma once

#include "include/RunTimeData.hxx"
  #include "diagContextBase.hxx"
#include "diagCriteria.hxx"
#include "diagPinInfo.hxx"
  #include "envDCV.hxx"
 // #include "utlDiagContext.hxx"

struct DiagContext //: public UTL_DiagContext
{
    DCV::DiagCriteriaInt   Criteria;

    int                           NumberOfTests;
    int                           NumberOfFails;

    int                           Head;                 // Must be before pinInfo
    DiagPinInfo                   pinInfo;

    boolean                       UseDataLogger;

    dcv_TestFunction              TestFunction;
    EV_String                     TestObjectName;
    EV_String                     SubTestName;          //new

    int                           BaseLineMin;          // Baseline value of test.

    int                           GenericInt;           // Generic arguments for Tests
    int                           GenericInt_1;         // Defined in Test Method code.
    int                           GenericInt_2;         // Defined in Test Method code.
    int                           GenericInt_3;         // Defined in Test Method code.
    int                           GenericInt_4;         // Defined in Test Method code.
    int                           GenericInt_5;         // Defined in Test Method code.
    int                           GenericInt_6;         // Defined in Test Method code.

    tr_float_t                    GenericFloat;
    tr_float_t                    GenericFloat_1;
    tr_float_t                    GenericFloat_2;
    tr_float_t                    GenericFloat_3;
    tr_float_t                    GenericFloat_4;

    boolean                       GenericBoolean;
    boolean                       GenericBoolean_1;
    boolean                       GenericBoolean_2;
    boolean                       GenericBoolean_3;

    EV_String                    SequenceTableName;
    EV_String                    SequenceTableName1;
    EV_String                    SequenceTableName2;
    EV_String                    SequenceTableName3;
    EV_String                    SequenceTableName4;

    boolean                      UseAllPinWrite;       // Use all-pin-write in pattern  loader when true.
    dcv_DlogMode                 dlogModeEnum;      // dlogMode enum for SubTests
    dcv_Clksel                   clkselEnum;        // clock select enum for SubTests
    GenEnum                      genericEnum;       // Generic enum for SubTests
    GenEnum1                     genericEnum1;      // Generic enum1 for SubTests --mk

    CompModeEnum                  compareModeEnum;
    DrvModeEnum                   driveModeEnum;
    PatModeEnum                   patternModeEnum;
    dcv_SSyncEnable               ssyncEnableEnum;
    dcv_SSyncSelect               ssyncSelectEnum;

    boolean                       IgnoreAllFails;       // When true, ignore all failures
    dcv_ExecMode                  TestExecMode;         // Execute Mode for Test

    EV_String                     PatternFile;
    EV_String                     PatternFile1;
    EV_String                     PatternFile2;
    EV_String                     PatternFile3;
    EV_String                     PatternFile4;

    EV_String                     TimingFile;
    EV_String                     TimingFile1;
    EV_String                     TimingFile2;
    EV_String                     TimingFile3;
    EV_String                     TimingFile4;

    EV_String                     ExpectedFile;         // Files containing expected
    EV_String                     ExpectedFile1;        // values.  Used when needed.
    EV_String                     ExpectedFile2;
    EV_String                     ExpectedFile3;
    EV_String                     ExpectedFile4;
    int                           ExpectedCount;        // Expected count when appropriate
    int                           ExpectedCount_B;

    int                           CheckPatternLog;
    EV_String                     ExpectedPattLog;

    boolean                       PeriodEnable;
    tr_float_t                    NominalPeriod;
    boolean                       PeriodStepEnable;
    tr_float_t                    PeriodStart;
    tr_float_t                    PeriodStop;
    tr_float_t                    PeriodStep;

    tr_float_t                    VOH;
    tr_float_t                    VOL;
    tr_float_t                    CVStart;
    tr_float_t                    CVStop;
    tr_float_t                    CVStep;

    int                           SeqMatchCode;
    int                           SeqMatchMask;
    boolean                       NoMarkerCal;

    dcv_WaveFormSampleRate        WaveFormSampleFreq;
    dcv_WaveFormVern              WaveFormVernier;
    dcv_WaveFormSource            WaveFormSampleSource;

    boolean                       FailCounterEnable;
    int                           FailCount;

    int                           LoopAddr;
    dcv_LoopMode                  loopMode;
    int                           loopAddress;
    int                           loopCount;

    dcv_Boardtype                 BdType;
    int                           BdDashMin;
    int                           BdRevMin;
    int                           BdSerMin;

    int                           PpTestModeUT;   //  Price Performance Test Mode Under Test - 1 per test object
    int                           PpSpeedModeUT;  //  Price Perfomance Speed Mode Under Test - 1 per column
    boolean                       PreventMaint;

    boolean                        SimulateMode;
    boolean                        SimulateErrors;

    BaseSymbol**                   PreExecMicroFlow;     // Microflow executed just before pattern is executed
    BaseSymbol**                   PostExecMicroFlow;    // Microflow executed just after pattern is exeucted
    //BaseSymbol**                   PinLevels;

    //boolean                        LBStatus;

    DiagContext(const char* testName, const EV_Pgid& iPins);
    ~DiagContext() {}
};

//#if __OLDE_DIAG_CONTEXT__

struct envDCVDiagContext : public DiagContextBase {
int                           const NumberOfColumns;
int*                          const NumberOfTests;
int*                          const NumberOfFails;
boolean*                      const TestEnabled;
tm_rslt*                      const TestResult;

int                                 Head;                 // Must be before pinInfo
DiagPinInfo                         pinInfo;

boolean                       const UseDataLogger;

dcv_TestFunction*             const TestFunction;

int*                          const BaseLineMin;          // Baseline value of test.

int*                          const GenericInt;           // Generic arguments for Tests
int*                          const GenericInt_1;         // Defined in Test Method code.
int*                          const GenericInt_2;         // Defined in Test Method code.
int*                          const GenericInt_3;         // Defined in Test Method code.
int*                          const GenericInt_4;         // Defined in Test Method code.
int*                          const GenericInt_5;         // Defined in Test Method code.
int*                          const GenericInt_6;         // Defined in Test Method code.
tr_float_t*                   const GenericFloat;

EV_String*                    const SequenceTableName;
EV_String*                    const SequenceTableName1;
EV_String*                    const SequenceTableName2;
EV_String*                    const SequenceTableName3;
EV_String*                    const SequenceTableName4;
boolean*                      const UseAllPinWrite;       // Use all-pin-write in pattern
                                                          // loader when true.
dcv_DlogMode*                 const dlogModeEnum;      // dlogMode enum for SubTests
dcv_Clksel*                   const clkselEnum;        // clock select enum for SubTests
GenEnum*                      const genericEnum;       // Generic enum for SubTests
GenEnum1*                     const genericEnum1;      // Generic enum1 for SubTests --mk


CompModeEnum*                 const compareModeEnum;
DrvModeEnum*                  const driveModeEnum;
dcv_SSyncEnable*              const ssyncEnableEnum;
dcv_SSyncSelect*              const ssyncSelectEnum;

boolean*                      const IgnoreAllFails;       // When true, ignore all failures
dcv_ExecMode*                 const TestExecMode;         // Execute Mode for Test
BaseSymbol**                  const PreExecMicroFlow;     // Microflow executed just before
                                                          // pattern is executed
EV_String*                    const PatternFile;
EV_String*                    const PatternFile1;
EV_String*                    const PatternFile2;
EV_String*                    const PatternFile3;
EV_String*                    const PatternFile4;
EV_String*                    const TimingFile;
EV_String*                    const TimingFile1;
EV_String*                    const TimingFile2;
EV_String*                    const TimingFile3;
EV_String*                    const TimingFile4;
BaseSymbol**                  const PostExecMicroFlow;    // Microflow executed just after
BaseSymbol*                   const LastExecMicroFlow;    // Microflow executed just before system reset
                                                          // pattern is exeucted
EV_String*                    const ExpectedFile;         // Files containing expected
EV_String*                    const ExpectedFile1;        // values.  Used when needed.
EV_String*                    const ExpectedFile2;
EV_String*                    const ExpectedFile3;
EV_String*                    const ExpectedFile4;
int*                          const ExpectedCount;        // Expected count when appropriate
int*                          const ExpectedCount_B;

dcv_ResultMode*               const LogMode;

boolean*                      const PeriodStepEnable;
tr_float_t*                   const PeriodStart;
tr_float_t*                   const PeriodStop;
tr_float_t*                   const PeriodStep;

BaseSymbol**                  const PinLevels;

int*                          const SeqMatchCode;
int*                          const SeqMatchMask;
boolean*                      const NoMarkerCal;

int*                          const FailCount;

dcv_Boardtype*                          const BdType;
int*                          const BdDashMin;
int*                          const BdRevMin;
int*                          const BdSerMin;

int                           const PpTestModeUT;   //  Price Performance Test Mode Under Test - 1 per test object
int*                          const PpSpeedModeUT;  //  Price Perfomance Speed Mode Under Test - 1 per column
boolean*                      const PreventMaint;

boolean                             SimulateMode;
boolean                             SimulateErrors;
boolean                             LBStatus;


// Local variables;

DCV::DiagCriteriaInt   Criteria;

envDCVDiagContext(const char* TestMethodName, envDCV& pwtd);
 ~envDCVDiagContext() {}
  };

//#endif

