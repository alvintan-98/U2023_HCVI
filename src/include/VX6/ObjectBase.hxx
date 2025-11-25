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
#include "diagrunPatt.hxx"
#include "DiagContext.hxx"


struct ObjectBase {

DiagContext&                 ctx;
                            
    //int                          column;
                            
    //NewString&                   testMethodName;                 // Use reference to avoid copy
    EV_String&                   testObjectName;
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
double                   GenericFloat;
                            
NewString                   SequenceTableName;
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
NewString                   ExpectedFile;
NewString                    ExpectedFile1;
NewString                    ExpectedFile2;                           
NewString                    ExpectedFile3;                           
NewString                    ExpectedFile4;                           

int                          ExpectedCount;
int                          ExpectedCount_B;

dcv_ResultMode               LogMode;
                            
boolean                      PeriodStepEnable;
double                   PeriodStart;
double                   PeriodStop;
double                   PeriodStep;
                            
int                          SeqMatchCode;
int                          SeqMatchMask;
boolean                      NoMarkerCal;
                            
boolean                      FailCounterEnable;
int                          FailCount;
                            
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
int                          WfcplogSkip[PINS_PER_TPA +1];
public:

  // Define the Constructor/Destructor pair

  ObjectBase(DiagContext& TestCtx);
 ~ObjectBase();

  void initializeNormalRun(dcv_DlogMode logMode, diagNorRun& normalRun);

  boolean FileLoaded(DiagLoaders& load) 
                        {return load.both(PatternFile, &pinInfo, TimingFile, NoMarkerCal);}
  };
