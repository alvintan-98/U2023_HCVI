// Copyright (C) Cohu Inc. 2019
//               All Rights Reserved
// Author: Anthony Thongkham
// Date: Sep 24, 2019
// File: THORUtility.h
// Description: THOR DCV utility description file
// 


#pragma once

#include "DCVBase.h"

class THORSetup : public DCVBase
{
  BoolS copyThorCalCfgFile;

  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORChecker : public DCVBase
{
  BoolS useAutoCal;

  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORCalibrate : public DCVBase
{
  BoolS useAutoCal;

  BoolS plotEnabled;

  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORVerify : public DCVBase
{
  BoolS useAutoCal;

  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORPCBChecker : public DCVBase
{
  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORHarmonic : public DCVBase
{
  DCV::GenericDlog *pDatalogger1;

  //Char parameters
  IntS rackNum;
  IntS rackIndex;
  IntS enclosureNum;
  IntS encIndex;
  IntS HPRFPort;
  FloatS HPfreq;
  BoolS useEncLimits;
  BoolS dLogLinear;
  StringS limitString;
  StringS limitStringInternal;
  StringS serialNumber;
  StringS partNumber;
  BoolS ver10BoolS;


  FloatS srcLevelStart;
  FloatS srcLevelStop;
  FloatS srcLevelStep;
  FloatS srcPulseWidth;
  
  BoolS saftyPrompt;
  BoolS enableVNAMeasure;
  BoolS plotFFT;
  BoolS plotResults;

  FloatS2D harmArray;

  void InitParams(); 

  void TaskSetup();  
 
  void DCVTaskExecute();

  void TaskCleanup(bool is_reset);   

  void UpdateCharParams(); 

  void CheckHarmonic(LTXC::ThorRF& THORRF);

  void PlotFFT(FloatS1D timeDomain, StringS plotString);

  void PlotResults(FloatS2D results, StringS plotString);

  BoardInfoStruct ReadThorModuleBoardInfo(int encSite);

};

class THORResetSwitchCounter : public DCVBase
{
  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORDisplaySwitchCounter : public DCVBase
{
  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};


class THORCleanup : public DCVBase
{
  void InitParams();               // Used to initialize Task data
    
  void TaskSetup();                // Hardware setup
    
  void DCVTaskExecute();   // Used to execute a Task
    
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
  void UpdateCharParams();         // Used to update Char parameters
};

class THORCalPermission : public DCVBase
{
  void InitParams();               // Used to initialize Task data
  void TaskSetup();                // Hardware setup
  void DCVTaskExecute();           // Used to execute a Task
  void TaskCleanup(bool is_reset); // Cleanup hardware setup
  void UpdateCharParams();         // Used to update Char parameters
};

