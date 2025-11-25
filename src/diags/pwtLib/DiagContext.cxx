//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Ron Jones
// Module: DiagContext.cxx
// Created: Jun 22, 2001
// Description: DiagContext contains the pass-in data from the GenDiag object
//
//  09/27/05 -jnn- changed GenDiag to DCV
//
//****************************************************************************************************


#include "common/utlDcvTaskInfo.h"
#include "DiagContext.hxx"

DiagContext::DiagContext(const char* testName, const EV_Pgid& iPins) :
    Head(1),
    pinInfo(Head, evc_Pgid(iPins))
{
    std::string taskName = testName;
    UTL_DcvTaskInfo *dcvTaskInfo;
    UTL_DiagContext dcvContext = dcvTaskInfo->create()->getTaskInfo(taskName);

//#if __NOT_YET__
    UseDataLogger = dcvContext.UseDataLogger;

    TestFunction = dcvContext.TestFunction;

    BaseLineMin = dcvContext.BaseLineMin;

    GenericInt = dcvContext.GenericInt;
    GenericInt_1 = dcvContext.GenericInt_1;
    GenericInt_2 = dcvContext.GenericInt_2;
    GenericInt_3 = dcvContext.GenericInt_3;
    GenericInt_4 = dcvContext.GenericInt_4;
    GenericInt_5 = dcvContext.GenericInt_5;
    GenericInt_6 = dcvContext.GenericInt_6;

    GenericFloat = dcvContext.GenericFloat;

    SequenceTableName = dcvContext.SequenceTableName;
    SequenceTableName1 = dcvContext.SequenceTableName1;
    SequenceTableName2 = dcvContext.SequenceTableName2;
    SequenceTableName3 = dcvContext.SequenceTableName3;
    SequenceTableName4 = dcvContext.SequenceTableName4;

    UseAllPinWrite = dcvContext.UseAllPinWrite;
    IgnoreAllFails = dcvContext.IgnoreAllFails;

    //NOTE: enums dcv_XXXX come from /vobs/src/include/ExprEnums.1
    //NOTE: enums GenEnum, GenEnum1, CompModeEnum, DrvModeEnum,
    //      and dcv_BoardTypecome from /vobs/src/include/ExprEnums.2
    TestExecMode = dcvContext.TestExecMode;
    genericEnum = dcvContext.genericEnum;
    dlogModeEnum = dcvContext.dlogModeEnum;
    clkselEnum = dcvContext.clkselEnum;
    genericEnum1 = dcvContext.genericEnum1;
    compareModeEnum = dcvContext.compareModeEnum;
    driveModeEnum = dcvContext.driveModeEnum;
    ssyncEnableEnum = dcvContext.ssyncEnableEnum;
    ssyncSelectEnum = dcvContext.ssyncSelectEnum;

    PatternFile = dcvContext.PatternFile;
    PatternFile1 = dcvContext.PatternFile1;
    PatternFile2 = dcvContext.PatternFile2;
    PatternFile3 = dcvContext.PatternFile3;
    PatternFile4 = dcvContext.PatternFile4;
    TimingFile = dcvContext.TimingFile;
    TimingFile1 = dcvContext.TimingFile1;
    TimingFile2 = dcvContext.TimingFile2;
    TimingFile3 = dcvContext.TimingFile3;
    TimingFile4 = dcvContext.TimingFile4;

    ExpectedFile = dcvContext.ExpectedFile;
    ExpectedFile1 = dcvContext.ExpectedFile1;
    ExpectedFile2 = dcvContext.ExpectedFile2;
    ExpectedFile3 = dcvContext.ExpectedFile3;
    ExpectedFile4 = dcvContext.ExpectedFile4;

    ExpectedCount = dcvContext.ExpectedCount;
    ExpectedCount_B = dcvContext.ExpectedCount_B;

    PeriodStepEnable = dcvContext.PeriodStepEnable;
    PeriodStart = dcvContext.PeriodStart;
    PeriodStop = dcvContext.PeriodStop;
    PeriodStep = dcvContext.PeriodStep;

    //PinLevels(((BaseSymbol**) TM.PinLevels.GetArray())),

    SeqMatchCode = dcvContext.SeqMatchCode;
    SeqMatchMask = dcvContext.SeqMatchMask;
    NoMarkerCal = dcvContext.NoMarkerCal;

//__FIX_ME__ Is this still used???
//    LogMode = dcvContext.LogMode;
    FailCount = dcvContext.FailCount;

    BdType = dcvContext.BdType;
    BdDashMin = dcvContext.BdDashMin;
    BdRevMin = dcvContext.BdRevMin;
    BdSerMin = dcvContext.BdSerMin;

    PpTestModeUT = dcvContext.PpTestModeUT;
    PpSpeedModeUT = dcvContext.PpSpeedModeUT;
    PreventMaint = dcvContext.PreventMaint;

//__FIX_ME__ Is this still used???
//    LBStatus = FALSE;
//#endif
}
//#if __OLDE_DIAG_CONTEXT__
//This is the original DiagContext
envDCVDiagContext::envDCVDiagContext(const char* TestMethodName, envDCV& TM) :

  DiagContextBase(TestMethodName),

  NumberOfColumns(                                  TM.TestEnabled.GetNumOfElements()),

  TestEnabled(                          ((boolean*) TM.TestEnabled.GetArray())),
  TestResult (                          ((tm_rslt*) TM.TestResult.GetArray())),

  NumberOfTests(                        (int*)      TM.NumberOfTests.GetArray()),
  NumberOfFails(                        (int*)      TM.NumberOfFails.GetArray()),

  Head(                                             ev_ts->TesterHWConfig.GetTestHead()),
  pinInfo(                                          Head, TM.PinsUT),

  UseDataLogger(                          (boolean) TM.UseDataLogger),

  TestFunction(                 (dcv_TestFunction*) TM.TestFunction.GetArray()),

  BaseLineMin(                              ((int*) TM.BaseLineMin.GetArray())),

  GenericInt(                                (int*) TM.GenericInt.GetArray()),
  GenericInt_1(                              (int*) TM.GenericInt_1.GetArray()),
  GenericInt_2(                              (int*) TM.GenericInt_2.GetArray()),
  GenericInt_3(                              (int*) TM.GenericInt_3.GetArray()),
  GenericInt_4(                              (int*) TM.GenericInt_4.GetArray()),
  GenericInt_5(                              (int*) TM.GenericInt_5.GetArray()),
  GenericInt_6(                              (int*) TM.GenericInt_6.GetArray()),
  GenericFloat(                       (tr_float_t*) TM.GenericFloat.GetArray()),

  SequenceTableName(                                TM.SequenceTableName.GetArray()),
  SequenceTableName1(                               TM.SequenceTableName1.GetArray()),
  SequenceTableName2(                               TM.SequenceTableName2.GetArray()),
  SequenceTableName3(                               TM.SequenceTableName3.GetArray()),
  SequenceTableName4(                               TM.SequenceTableName4.GetArray()),
  UseAllPinWrite(                       ((boolean*) TM.UseAllPinWrite.GetArray())),
  IgnoreAllFails(                       ((boolean*) TM.IgnoreAllFails.GetArray())),
  TestExecMode(                     (dcv_ExecMode*) TM.TestExecMode.GetArray()),
  genericEnum(                           (GenEnum*) TM.genericEnum.GetArray()),
  dlogModeEnum(                     (dcv_DlogMode*) TM.dlogModeEnum.GetArray()),
  clkselEnum(                         (dcv_Clksel*) TM.clkselEnum.GetArray()),
  genericEnum1(                         (GenEnum1*) TM.genericEnum1.GetArray()),
  compareModeEnum(                  (CompModeEnum*) TM.compareModeEnum.GetArray()),
  driveModeEnum(                     (DrvModeEnum*) TM.driveModeEnum.GetArray()),
  ssyncEnableEnum(               (dcv_SSyncEnable*) TM.ssyncEnableEnum.GetArray()),
  ssyncSelectEnum(               (dcv_SSyncSelect*) TM.ssyncSelectEnum.GetArray()),

  PreExecMicroFlow(                  (BaseSymbol**) TM.PreExecMicroFlow.GetArray()),
  PatternFile(                                      TM.PatternFile.GetArray()),
  PatternFile1(                                     TM.PatternFile1.GetArray()),
  PatternFile2(                                     TM.PatternFile2.GetArray()),
  PatternFile3(                                     TM.PatternFile3.GetArray()),
  PatternFile4(                                     TM.PatternFile4.GetArray()),
  TimingFile(                                       TM.TimingFile.GetArray()),
  TimingFile1(                                      TM.TimingFile1.GetArray()),
  TimingFile2(                                      TM.TimingFile2.GetArray()),
  TimingFile3(                                      TM.TimingFile3.GetArray()),
  TimingFile4(                                      TM.TimingFile4.GetArray()),
  PostExecMicroFlow(                 (BaseSymbol**) TM.PostExecMicroFlow.GetArray()),
  LastExecMicroFlow(                  (BaseSymbol*) TM.LastExecMicroFlow),
  ExpectedFile(                                     TM.ExpectedFile.GetArray()),
  ExpectedFile1(                                    TM.ExpectedFile1.GetArray()),
  ExpectedFile2(                                    TM.ExpectedFile2.GetArray()),
  ExpectedFile3(                                    TM.ExpectedFile3.GetArray()),
  ExpectedFile4(                                    TM.ExpectedFile4.GetArray()),

  ExpectedCount(                             (int*) TM.ExpectedCount.GetArray()),
  ExpectedCount_B(                           (int*) TM.ExpectedCount_B.GetArray()),


  PeriodStepEnable(                     ((boolean*) TM.PeriodStepEnable.GetArray())),
  PeriodStart(                       ((tr_float_t*) TM.PeriodStart.GetArray())),
  PeriodStop(                        ((tr_float_t*) TM.PeriodStop.GetArray())),
  PeriodStep(                        ((tr_float_t*) TM.PeriodStep.GetArray())),

  PinLevels(                        ((BaseSymbol**) TM.PinLevels.GetArray())),

  SeqMatchCode(                             ((int*) TM.SeqMatchCode.GetArray())),
  SeqMatchMask(                             ((int*) TM.SeqMatchMask.GetArray())),
  NoMarkerCal(                          ((boolean*) TM.NoMarkerCal.GetArray())),

  LogMode(                        (dcv_ResultMode*) TM.LogMode.GetArray()),
  FailCount(                                ((int*) TM.FailCount.GetArray())),

  BdType(                         ((dcv_Boardtype*) TM.BdType.GetArray())),
  BdDashMin(                                ((int*) TM.BdDashMin.GetArray())),
  BdRevMin(                                 ((int*) TM.BdRevMin.GetArray())),
  BdSerMin(                                 ((int*) TM.BdSerMin.GetArray())),

  PpTestModeUT(                               (int) TM.PpTestModeUT),
  PpSpeedModeUT(                            ((int*) TM.PpSpeedModeUT.GetArray())),
  PreventMaint(                         ((boolean*) TM.PreventMaint.GetArray())),

  LBStatus(FALSE)
{}
//#endif

