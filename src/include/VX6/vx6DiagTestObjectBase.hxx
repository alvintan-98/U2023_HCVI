//******************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2001
//               ALL RIGHTS RESERVED
//
// Author: Ron Jones
// Module: DiagTest.hxx
// Created: May 30, 2001
// Description:
//
//******************************************************************************************************

#pragma once

#include "diagLoaders.hxx"
#include "include/VX6/diagSequence.hxx"
#include "diagRunPattern.hxx"
#include "vx6DiagContext.hxx"
  //#include "DiagContext.hxx"


struct Vx6DiagTestObjectBase {

    Vx6DiagContext&              ctx;
                            
    //int                          column;
                            
    //NewString&                   testMethodName;                 // Use reference to avoid copy
    EV_String&                   TestObjectName;
    //NewString&                   columnName;
                            
    int&                         NumberOfTests;                  // Results are returned using
    int&                         NumberOfFails;                  // these two values
                            
    int                          Head;
    DiagPinInfo&                 pinInfo;                        // Pin Group and derived

    boolean                      UseDataLogger;

    int                          BaseLineMin;

    int                          GenericInt;                     // Generic arguments for Tests
    int                          GenericInt_1;                   // Defined in Test Method code.
    int                          GenericInt_2;                   // Defined in Test Method code.
    int                          GenericInt_3;                   // Defined in Test Method code.
    int                          GenericInt_4;                   // Defined in Test Method code.
    int                          GenericInt_5;                   // Defined in Test Method code.
    int                          GenericInt_6;                   // Defined in Test Method code.
    tr_float_t                   GenericFloat;
    tr_float_t                   GenericFloat_1;
    tr_float_t                   GenericFloat_2;
    tr_float_t                   GenericFloat_3;
    tr_float_t                   GenericFloat_4;
    boolean                      GenericBoolean;  
    boolean                      GenericBoolean_1;  
    boolean                      GenericBoolean_2;  
    boolean                      GenericBoolean_3;  

    NewString                    SequenceTableName;
    NewString                    SequenceTableName1;
    NewString                    SequenceTableName2;
    NewString                    SequenceTableName3;
    NewString                    SequenceTableName4;
    boolean                      UseAllPinWrite;

    dcv_DlogMode                 dlogModeEnum;                // dlogMode enum for SubTests
    dcv_Clksel                   clkselEnum;                  // clock select enum for SubTests
    GenEnum                      genericEnum;                 // Generic enum for SubTests
    GenEnum1                     genericEnum1;                   // Generic enum1 for SubTests --mk
    CompModeEnum                 compareModeEnum;
    DrvModeEnum                  driveModeEnum;
    PatModeEnum                  patternModeEnum;
    dcv_SSyncEnable              ssyncEnableEnum;
    dcv_SSyncSelect              ssyncSelectEnum;

    boolean                      IgnoreAllFails;                 // When true, ignore all fails
    dcv_ExecMode                 TestExecMode;                   // Execute Mode for Test

    BaseSymbol*                  PreExecMicroFlow;               // Microflow executed just 
                                                             // before pattern is executed
    NewString                    PatternFile;
    NewString                    PatternFile1;
    NewString                    PatternFile2;
    NewString                    PatternFile3;
    NewString                    PatternFile4;
    NewString                    TimingFile;
    NewString                    TimingFile1;
    NewString                    TimingFile2;
    NewString                    TimingFile3;
    NewString                    TimingFile4;

    BaseSymbol*                  PostExecMicroFlow;              // Microflow executed just 
                                                             // after pattern is executed
    NewString                    ExpectedFile;
    NewString                    ExpectedFile1;
    NewString                    ExpectedFile2;                           
    NewString                    ExpectedFile3;                           
    NewString                    ExpectedFile4;                           

    int                          ExpectedCount;
    int                          ExpectedCount_B;

    int                          CheckPatternLog;
    NewString                    ExpectedPattLog;
    int                          LogMode;                            

    boolean                      PeriodEnable;
    tr_float_t                   NominalPeriod;
    boolean                      PeriodStepEnable;
    tr_float_t                   PeriodStart;
    tr_float_t                   PeriodStop;
    tr_float_t                   PeriodStep;
                            
    tr_float_t                   VOH;
    tr_float_t                   VOL;
    tr_float_t                   CVStart;
    tr_float_t                   CVStop;
    tr_float_t                   CVStep;

    int                          SeqMatchCode;
    int                          SeqMatchMask;
    boolean                      NoMarkerCal;

    dcv_WaveFormSampleRate       WaveFormSampleFreq;
    dcv_WaveFormVern             WaveFormVernier;
    dcv_WaveFormSource           WaveFormSampleSource;

    boolean                      FailCounterEnable;
    int                          FailCount;

    int                          LoopAddr;
    dcv_LoopMode                 loopMode;
    int                          loopAddress;
    int                          loopCount;

    dcv_Boardtype                BdType;
    int                          BdDashMin;
    int                          BdRevMin;
    int                          BdSerMin;

    int                          PpTestModeUT;   //  Price Performance Test Mode Under Test - 1 per test object
    int                          PpSpeedModeUT;  //  Price Perfomance Speed Mode Under Test - 1 per column
                            
    boolean                      SimulateMode;
    DCV::DiagCriteriaInt&             Criteria;                       // Reference the object in ctx
    boolean                      SimulateErrors;      
    //boolean&                     LBStatus;      
    boolean                      PreventMaint;

public:
    Vx6DiagTestObjectBase(Vx6DiagContext& TestCtx);
    ~Vx6DiagTestObjectBase();

    void initializeNormalRun(dcv_DlogMode logMode, DiagNormalRun& normalRun);

    boolean FileLoaded(DiagLoaders& load) 
    {
	return load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);
    }
};
