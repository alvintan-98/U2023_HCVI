//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison CHu
// Module: ObjectBase.cxx
// Created: April 11, 2005
// Description:   This Object is the Adapter Interface used by each DCV Test Object.  Each of these
//                Functions need to at minimum be declared in each new Test Object.
//
//****************************************************************************************************


#include "ObjectBase.hxx"
#include "diagFindFile.hxx"
#include <verilogSim.hxx>


//---------------------------------------------------------------------------------------------------
// **************************************************************************************************
// ***     Set up Test Context Parameters
// **************************************************************************************************

ObjectBase::ObjectBase(DiagContext& TestCTX) : 
    ctx(TestCTX),
    //    column(ctx.column), 
    //    testMethodName(ctx.testMethodName),
    //    columnName(ctx.columnName),
    //    LBStatus(ctx.LBStatus)
    testObjectName(ctx.TestObjectName),
    NumberOfTests(ctx.NumberOfTests),
    NumberOfFails(ctx.NumberOfFails),
    pinInfo(ctx.pinInfo),
    Criteria(ctx.Criteria)
  {
  
  UseDataLogger       = ctx.UseDataLogger;

  BaseLineMin         = ctx.BaseLineMin;
  
  GenericInt          = ctx.GenericInt;
  GenericInt_1        = ctx.GenericInt_1;
  GenericInt_2        = ctx.GenericInt_2;
  GenericInt_3        = ctx.GenericInt_3;
  GenericInt_4        = ctx.GenericInt_4;
  GenericInt_5        = ctx.GenericInt_5;
  GenericInt_6        = ctx.GenericInt_6;

  GenericFloat = ctx.GenericFloat;

  removeQuotes(ctx.SequenceTableName, SequenceTableName);
  removeQuotes(ctx.SequenceTableName1, SequenceTableName1);
  removeQuotes(ctx.SequenceTableName2, SequenceTableName2);
  removeQuotes(ctx.SequenceTableName3, SequenceTableName3);
  removeQuotes(ctx.SequenceTableName4, SequenceTableName4);

  UseAllPinWrite      = ctx.UseAllPinWrite;
  dlogModeEnum        = ctx.dlogModeEnum;
  clkselEnum          = ctx.clkselEnum;
  genericEnum         = ctx.genericEnum;
  genericEnum1        = ctx.genericEnum1;
  compareModeEnum     = ctx.compareModeEnum;
  driveModeEnum       = ctx.driveModeEnum;
  ssyncEnableEnum     = ctx.ssyncEnableEnum;
  ssyncSelectEnum     = ctx.ssyncSelectEnum;
  IgnoreAllFails      = ctx.IgnoreAllFails;
  TestExecMode        = ctx.TestExecMode;
  
  removeQuotes(ctx.PatternFile , PatternFile);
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
  
  ExpectedCount       = ctx.ExpectedCount >= TR_NO_INT ? 0x0 : ctx.ExpectedCount;
  ExpectedCount_B     = ctx.ExpectedCount_B >= TR_NO_INT ? 0x0 : ctx.ExpectedCount_B;

  //__FIX_ME__ - still used???
  //  LogMode             = ctx.LogMode;

  LogMode = dcv_BIST;
  PeriodStepEnable    = ctx.PeriodStepEnable;
  PeriodStart         = ctx.PeriodStart >= TR_NO_INT ? 0x0 : ctx.PeriodStart;
  PeriodStop          = ctx.PeriodStop >= TR_NO_INT ? 0x0 : ctx.PeriodStop;
  PeriodStep          = ctx.PeriodStep >= TR_NO_INT ? 0x0 : ctx.PeriodStep;
  
  SeqMatchCode        = ctx.SeqMatchCode;
  SeqMatchMask        = ctx.SeqMatchMask;
  NoMarkerCal         = ctx.NoMarkerCal;
  
  FailCount           = ctx.FailCount >= TR_NO_INT ? 0x0 : ctx.FailCount;
  
  BdType              = ctx.BdType;
  BdDashMin           = ctx.BdDashMin;
  BdRevMin            = ctx.BdRevMin;
  BdSerMin            = ctx.BdSerMin;
  
  PpTestModeUT        = ctx.PpTestModeUT;
  PpSpeedModeUT       = ctx.PpSpeedModeUT;

  SimulateMode        = !diagUseHW();                         // true when simulating hardware.
  SimulateErrors      = ctx.SimulateErrors;
  Head                = ctx.Head;
  PreExecMicroFlow    = 0;
  PostExecMicroFlow   = 0;
  memset(WfcplogSkip, 0, sizeof(WfcplogSkip));
  }


ObjectBase::~ObjectBase() {

  if (IgnoreAllFails)
     tr_write_int(TSSMODE,  ~0, 0x80, 0);
  if (TestExecMode == dcv_HFM)
  {
     tr_write_int(CBALL, ~0, 0x03, 0);
     tr_write_int(PMDG,  ~0, 0x80, 0);
     tr_write_int(EXECMODE,  ~0, 0x10, 0);
//     tr_write_int(REGCNL,  ~0, 0x8, 0);
//     tr_write_int(CAPCNL,  ~0, 0x8, 0);
     tr_write_int(CBALL, ~0, 0x02, 0);
  }

}

void ObjectBase::initializeNormalRun(dcv_DlogMode logMode, diagNorRun& normalRun) {
  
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
