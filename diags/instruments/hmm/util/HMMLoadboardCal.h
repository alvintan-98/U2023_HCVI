//Cal File functions
#pragma once
#include <math.h>  
#include <UnisonDiag.h>
#include "PowerMeter.h"
#include "HMMRFUserCal.h"
#include "HMMBase.h"
#include "Unison.h"
#include "diagRegistryClass.hxx"
#include "rssgs.h"

static HMMRFUserCal* GeneratorCalObject;

class GeneratorSupport
{
  private: 
    ViSession sgs_handle;
    int serialNum;

  public:
    GeneratorSupport(std::string &errCode);
    ViSession GetHandle();

    ~GeneratorSupport();
};
 
class HMMLoadboardCal : public HMMBase
{
  // Characterization Parameters
  IntS SelectedPort;
  FloatS StartFreq;
  FloatS StopFreq;
  FloatS FreqStep;
  StringS BoardSer;
  FloatS SettlingDelay;
  BoolS EnablePlot;

  void InitParams();
  void TaskSetup();
  void TaskCleanup(bool /*is_reset*/) { };
  void DCVTaskExecute();
  void UpdateCharParams();
};


//TMResultM Calibrate_HMMLB(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);

IntS PromptUserForOk(std::string message);
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);

