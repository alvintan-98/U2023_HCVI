//Cal File functions
#pragma once
#include <math.h>  
#include <UnisonDiag.h>
#include "PowerMeter.h"
#include "gpib_N1914.h"


static RFUserCal* GeneratorCalObject;

TMResultM Calibrate_HMMLB(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);
TMResultM N1916_Verify(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);
TMResultM Check_HMM_LBGen(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);
TMResultM Check_HMM_LBGenLinearity(FloatS startFreq = 50e6,FloatS stopFreq = 18e9,FloatS freqStep = 5e6);
void MakeUnityGeneratorCalFile();

IntS PromptUserForOk(std::string message);
BoolS ContinueMessagePrompt(StringS OperatorString, BoolS NoNeedToPromptUser, BoolS& PreviousQuit);

