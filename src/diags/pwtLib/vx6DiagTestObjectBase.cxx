//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Ron Jones
// Module: Vx6DiagTestObjectBase.cxx
// Created: Jun 04, 2001
// Description:   This Object is the Adapter Interface used by each DCV Test Object.  Each of these
//                Functions need to at minimum be declared in each new Test Object.
//
//****************************************************************************************************


#include "vx6DiagTestObjectBase.hxx"
#include "diagFindFile.hxx"
#include <verilogSim.hxx>


//---------------------------------------------------------------------------------------------------
// **************************************************************************************************
// ***     Set up Test Context Parameters
// **************************************************************************************************

Vx6DiagTestObjectBase::Vx6DiagTestObjectBase(Vx6DiagContext& TestCTX) : 
    ctx(TestCTX),
    //    column(ctx.column),
    //    testMethodName(ctx.testMethodName),
    //    LBStatus(ctx.LBStatus)
    //    columnName(ctx.columnName),
    TestObjectName(ctx.TestObjectName),
    NumberOfTests(ctx.NumberOfTests),
    NumberOfFails(ctx.NumberOfFails),
    pinInfo(ctx.pinInfo),
    Criteria(ctx.Criteria),

    UseDataLogger(ctx.UseDataLogger),

    BaseLineMin(ctx.BaseLineMin),
  
    GenericInt(ctx.GenericInt),
    GenericInt_1(ctx.GenericInt_1),
    GenericInt_2(ctx.GenericInt_2),
    GenericInt_3(ctx.GenericInt_3),
    GenericInt_4(ctx.GenericInt_4),
    GenericInt_5(ctx.GenericInt_5),
    GenericInt_6(ctx.GenericInt_6),

    GenericFloat(ctx.GenericFloat),
    GenericFloat_1(ctx.GenericFloat_1),
    GenericFloat_2(ctx.GenericFloat_2),
    GenericFloat_3(ctx.GenericFloat_3),
    GenericFloat_4(ctx.GenericFloat_4),

    GenericBoolean(ctx.GenericBoolean),
    GenericBoolean_1(ctx.GenericBoolean_1),
    GenericBoolean_2(ctx.GenericBoolean_2),
    GenericBoolean_3(ctx.GenericBoolean_3),

    UseAllPinWrite(ctx.UseAllPinWrite),
    IgnoreAllFails(ctx.IgnoreAllFails),

    TestExecMode(ctx.TestExecMode),

    genericEnum (ctx.genericEnum),
    genericEnum1(ctx.genericEnum1),

    dlogModeEnum(ctx.dlogModeEnum),
    clkselEnum(ctx.clkselEnum),
    compareModeEnum(ctx.compareModeEnum),
    driveModeEnum  (ctx.driveModeEnum),
    patternModeEnum(ctx.patternModeEnum),
    ssyncEnableEnum(ctx.ssyncEnableEnum),
    ssyncSelectEnum(ctx.ssyncSelectEnum),

    ExpectedCount(ctx.ExpectedCount),
    ExpectedCount_B(ctx.ExpectedCount_B),

    CheckPatternLog(ctx.CheckPatternLog),
    ExpectedPattLog(ctx.ExpectedPattLog),

    PeriodEnable(ctx.PeriodEnable),
    NominalPeriod(ctx.NominalPeriod),
    PeriodStepEnable(ctx.PeriodStepEnable),
    PeriodStart(ctx.PeriodStart),
    PeriodStop(ctx.PeriodStop),
    PeriodStep(ctx.PeriodStep),

    VOH(ctx.VOH),
    VOL(ctx.VOL),
    CVStart(ctx.CVStart),
    CVStop(ctx.CVStop),
    CVStep(ctx.CVStep),
    SeqMatchCode(ctx.SeqMatchCode),
    SeqMatchMask(ctx.SeqMatchMask),
    NoMarkerCal(ctx.NoMarkerCal),

    WaveFormSampleFreq(ctx.WaveFormSampleFreq),
    WaveFormVernier(ctx.WaveFormVernier),
    WaveFormSampleSource(ctx.WaveFormSampleSource),
  
    FailCounterEnable(ctx.FailCounterEnable),
    FailCount(ctx.FailCount),
  
    LoopAddr(ctx.LoopAddr),
    loopMode(ctx.loopMode),
    loopAddress(ctx.loopAddress),
    loopCount(ctx.loopCount),
  
    BdType(ctx.BdType),
    BdDashMin(ctx.BdDashMin),
    BdRevMin(ctx.BdRevMin),
    BdSerMin(ctx.BdSerMin),
  
    PpTestModeUT(ctx.PpTestModeUT),
    PpSpeedModeUT(ctx.PpSpeedModeUT),
    PreventMaint(ctx.PreventMaint),

    SimulateMode(!diagUseHW()),
    SimulateErrors(ctx.SimulateErrors),
    Head(ctx.Head)
  {
      removeQuotes(ctx.SequenceTableName, SequenceTableName);
      removeQuotes(ctx.SequenceTableName1, SequenceTableName1);
      removeQuotes(ctx.SequenceTableName2, SequenceTableName2);
      removeQuotes(ctx.SequenceTableName3, SequenceTableName3);
      removeQuotes(ctx.SequenceTableName4, SequenceTableName4);

      removeQuotes(ctx.PatternFile, PatternFile);
      removeQuotes(ctx.PatternFile1, PatternFile1);
      removeQuotes(ctx.PatternFile2, PatternFile2);
      removeQuotes(ctx.PatternFile3, PatternFile3);
      removeQuotes(ctx.PatternFile4, PatternFile4);

      removeQuotes(ctx.TimingFile,   TimingFile);
      removeQuotes(ctx.TimingFile1,  TimingFile1);
      removeQuotes(ctx.TimingFile2,  TimingFile2);
      removeQuotes(ctx.TimingFile3,  TimingFile3);
      removeQuotes(ctx.TimingFile4,  TimingFile4);

      removeQuotes(ctx.ExpectedFile,  ExpectedFile);
      removeQuotes(ctx.ExpectedFile1, ExpectedFile1);
      removeQuotes(ctx.ExpectedFile2, ExpectedFile2);
      removeQuotes(ctx.ExpectedFile3, ExpectedFile3);
      removeQuotes(ctx.ExpectedFile4, ExpectedFile4);
  
      removeQuotes(ctx.ExpectedPattLog, ExpectedPattLog);

      PreExecMicroFlow = 0;
      PostExecMicroFlow = 0;
  }


Vx6DiagTestObjectBase::~Vx6DiagTestObjectBase() {
   
  if (IgnoreAllFails)
     tr_write_int(TSSMODE,  ~0, 0x80, 0);
  if (TestExecMode == dcv_HFM)
  {
     tr_write_int(CBALL, ~0, 0x03, 0);
     tr_write_int(PMDG,  ~0, 0x80, 0);
     tr_write_int(EXECMODE,  ~0, 0x10, 0);//for hardware tool to display properly
//     tr_write_int(REGCNL,  ~0, 0x8, 0);
//     tr_write_int(CAPCNL,  ~0, 0x8, 0);
     tr_write_int(CBALL, ~0, 0x02, 0);
  }
}


void Vx6DiagTestObjectBase::initializeNormalRun(dcv_DlogMode logMode, DiagNormalRun& normalRun) {
  
  normalRun.headX           = Head;                           // Current Test Head
  normalRun.SeqMatch        = SeqMatchCode;                   // Sequential Match mode
  normalRun.SeqMatchMask    = SeqMatchMask;                   // Sequential Match mask
  normalRun.logMode         = logMode;

  // Check for IgnoredFail status
  if (IgnoreAllFails)
     tr_write_int(TSSMODE,  ~0, 0xC0, 0);
  else 
     tr_write_int(TSSMODE,  ~0, 0x80, 0);

  // Select PTS clock
  tr_write_int(CLKSEL,  ~0, clkselEnum, 0);
  if (TestExecMode == dcv_HFM)
  {
     tr_write_int(CBALL, ~0, 0x03, 0);
     tr_write_int(PMDG,  ~0, 0xC0, 0);
     tr_write_int(EXECMODE,  ~0, 0x11, 0);//for hardware tool to display properly
//     tr_write_int(REGCNL,  ~0, 0xC, 0);
//     tr_write_int(CAPCNL,  ~0, 0xC, 0);
     tr_write_int(CBALL, ~0, 0x02, 0);
  }

  }

