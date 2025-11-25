// Date: March 16, 2021
// File: HMMVrfLoadboard.h
// Description: HMM DCV tools source file
// 

#pragma once
#include <math.h>  
#include <UnisonDiag.h>
#include "../util/PowerMeter.h"
#include "HMMBase.h"
#include "Unison.h"
#include "diagRegistryClass.hxx"
#include "rssgs.h"
 
class HMMVrfLoadboardTask : public HMMBase
{
  // Characterization Parameters
  IntS SelectedPort;
  FloatS StartFreq;
  FloatS StopFreq;
  FloatS FreqStep;
  StringS BoardSer;
  FloatS SettlingDelay;
  BoolS EnablePlot;

  void InitParams();                  // Used to initialize Task data
   
  void TaskSetup();                   // Hardware setup

  void DCVTaskExecute();              // Used to execute a Task

  void TaskCleanup(bool is_reset);    // Cleanup hardware setup

  void UpdateCharParams();            // Used to update Char parameters
};


//TMResultM Calibrate_HMMLB(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);

IntS PromptUserForOk(std::string message);
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);

