//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Ron Jones
// Module: Vx6DiagContext.cxx
// Created: Jun 22, 2001
// Description: Vx6DiagContext contains the pass-in data from the Vx6Diagnostics object
//
//****************************************************************************************************



#include "common/utlDcvTaskInfo.h"
#include "vx6DiagContext.hxx"

Vx6DiagContext::Vx6DiagContext(const char* testName, const char* subTestName, const EV_Pgid& iPins) :
    Head(1),
    pinInfo(Head, evc_Pgid(iPins))
{
    std::string taskName = testName;
    std::string subTaskName = subTestName;
    UTL_DcvTaskInfo *dcvTaskInfo;
    UTL_DiagContext dcvContext = dcvTaskInfo->create()->getTaskInfo(taskName, subTaskName);

    UseDataLogger = dcvContext.UseDataLogger;

    TestFunction = dcvContext.TestFunction;

    TestObjectName = dcvContext.TestObjectName;

    SubTestName = dcvContext.SubTestName;

    BaseLineMin = dcvContext.BaseLineMin;

    GenericInt = dcvContext.GenericInt;
    GenericInt_1 = dcvContext.GenericInt_1;
    GenericInt_2 = dcvContext.GenericInt_2;
    GenericInt_3 = dcvContext.GenericInt_3;
    GenericInt_4 = dcvContext.GenericInt_4;
    GenericInt_5 = dcvContext.GenericInt_5;
    GenericInt_6 = dcvContext.GenericInt_6;

    GenericFloat = dcvContext.GenericFloat;
    GenericFloat_1 = dcvContext.GenericFloat_1;
    GenericFloat_2 = dcvContext.GenericFloat_2;
    GenericFloat_3 = dcvContext.GenericFloat_3;
    GenericFloat_4 = dcvContext.GenericFloat_4;

    GenericBoolean = dcvContext.GenericBoolean;
    GenericBoolean_1 = dcvContext.GenericBoolean_1;
    GenericBoolean_2 = dcvContext.GenericBoolean_2;
    GenericBoolean_3 = dcvContext.GenericBoolean_3;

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
    genericEnum1 = dcvContext.genericEnum1;
    dlogModeEnum = dcvContext.dlogModeEnum;
    clkselEnum = dcvContext.clkselEnum;
    compareModeEnum = dcvContext.compareModeEnum;
    driveModeEnum = dcvContext.driveModeEnum;
    ssyncEnableEnum = dcvContext.ssyncEnableEnum;
    ssyncSelectEnum = dcvContext.ssyncSelectEnum;

    CheckPatternLog = dcvContext.CheckPatternLog;
    ExpectedPattLog = dcvContext.ExpectedPattLog;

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

    PeriodStepEnable = dcvContext.PeriodStepEnable;
    NominalPeriod = dcvContext.NominalPeriod;
    PeriodEnable = dcvContext.PeriodEnable;
    PeriodStart = dcvContext.PeriodStart;
    PeriodStop = dcvContext.PeriodStop;
    PeriodStep = dcvContext.PeriodStep;

    ExpectedCount = dcvContext.ExpectedCount;
    ExpectedCount_B = dcvContext.ExpectedCount_B;

    LoopAddr = dcvContext.LoopAddr;
    loopMode = dcvContext.loopMode;
    loopAddress = dcvContext.loopAddress;
    loopCount = dcvContext.loopCount;

    //PinLevels(((BaseSymbol**) TM.PinLevels.GetArray())),

    SeqMatchCode = dcvContext.SeqMatchCode;
    SeqMatchMask = dcvContext.SeqMatchMask;
    NoMarkerCal = dcvContext.NoMarkerCal;

    LogMode = dcvContext.LogMode;
    FailCount = dcvContext.FailCount;
  
    BdType = dcvContext.BdType;
    BdDashMin = dcvContext.BdDashMin;
    BdRevMin = dcvContext.BdRevMin;
    BdSerMin = dcvContext.BdSerMin;

    PpTestModeUT = dcvContext.PpTestModeUT;
    PpSpeedModeUT = dcvContext.PpSpeedModeUT;
    PreventMaint = dcvContext.PreventMaint;

    PreExecMicroFlow = 0;
    PostExecMicroFlow = 0;

    FailCounterEnable = dcvContext.FailCounterEnable;
    patternModeEnum = dcvContext.patternModeEnum;
    WaveFormSampleFreq = dcvContext.WaveFormSampleFreq;
    WaveFormVernier = dcvContext.WaveFormVernier;
    WaveFormSampleSource = dcvContext.WaveFormSampleSource;
    VOH = dcvContext.VOH;
    VOL = dcvContext.VOL;
    CVStart = dcvContext.CVStart;
    CVStop = dcvContext.CVStop;
    CVStep = dcvContext.CVStep;

//__FIX_ME__ Is this still used???
//    LBStatus = FALSE;
}
