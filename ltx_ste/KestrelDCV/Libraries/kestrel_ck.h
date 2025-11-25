#pragma once

#include "../../Kestrel/KestrelLibs/kestrel_IO.h"
StringS CalFreqFileName = "/opt/ltx_nic/calfiles/RF77GHZ/CalFreqFile/kestrelFFF.csv";




















FloatS1D psValue(2);
UnsignedS numSamples = 128;
FloatS sampleRate = 1.0e3;


struct KestrelTaskLimits
{
  FloatS hiLimit;
  FloatS lowLimit;
  FloatS target;
  StringS dlogString;
} ;

enum limitType
{
   QBandSourceMeasureLimit,
   QBandSourceLimit,
   QBandNoiseLimit,
   EBandSourceMeasureLimit,
   EBandSourceLimit,
   EBandNoiseLimit

};





void ScratchPadArea (void);


FloatS1D    PowerSupply(PinM srcPin,PinM msrPin,PinML cBits,FloatS &target ,FloatS &settelingTime); 
void        Calc_Risetime_Result(FloatM1D arrayResult,FloatS &psValue, FloatS &settelingTime);


TMResultM   CheckAllPowerSupply(void);
TMResultM   CheckPLOLock();
TMResultM   CheckQBandModule();
TMResultM   CheckEBandModule();
TMResultM   CheckEBandNoise(FloatS freqStart = 77.1e9, FloatS  freqStop = 83e9, FloatS freqStep = 100e6, BoolS enablePlot = false);
TMResultM   CheckQBandNoise(FloatS freqStart = 38.1e9, FloatS  freqStop = 41e9, FloatS freqStep = 100e6, BoolS enablePlot = false);


FloatS1D    GetEBandFrequencyArray();
FloatS1D    GetQBandFrequencyArray();
KestrelTaskLimits  GetTaskLimits(limitType limitType,FloatS srcLevel,FloatS freq,PinM srcPin,PinM msrPin);

FloatS      InterpolateLimit(FloatS val, FloatS x1, FloatS x2,FloatS y1, FloatS y2);



void        TestModuleCBits();

void        CheckCalFileFormat();

FloatM      NoisePowerAverage(const FloatM1D data,unsigned averages,bool removeSpurs);







//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double QBandSourceMeasureFreqLimitArray[7] = { 38.0e9,38.5e9,39.0e9,39.5e9, 40.0e9,40.5e9,41.0e9};
//QBandSourceMeasureFreqLimitArray = 0,1e9,2e9,3e9,4e9,5e9,6e9these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double QBandSourceMeasureLimitArray[7] = {6.0,5.0,3.0,4.0,3.5,3.5,2.0};

//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double QBandSourceFreqLimitArray[7] = { 0,1e9,2e9,3e9,4e9,5e9,6e9};


//these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double QBandSourceLimitArray[7] =  {1.0,2.0,3.0,4.0,5.0,6.0,7.0};


//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double EBandSourceMeasureFreqLimitArray[11] = {76e9,76.5e9,77e9,77.5e9,78e9,78.5e9,79e9,79.5e9,80e9,80.5e9,81.0e9};


//these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double EBandSourceMeasureLimitArray[11]  =  {15, 15 ,15 ,15 ,15 , 15 ,15  , 15 , 15 ,15 ,15 };

//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double EBandSourceFreqLimitArray[7] = { 0,1e9,2e9,3e9,4e9,5e9,6e9};


//these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double EBandSourceLimitArray[7]  =  {1.0,2.0,3.0,4.0,5.0,6.0,7.0};


//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double EBandNoiseFreqLimitArray[7] = { 0,1e9,2e9,3e9,4e9,5e9,6e9};


//these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double EBandNoiseLimitArray[7]  =  {1.0,2.0,3.0,4.0,5.0,6.0,7.0};



//if more points are neeeded add freqs here and add Values to limitArray
//keep in ascending order
double QBandNoiseFreqLimitArray[7] = { 0,1e9,2e9,3e9,4e9,5e9,6e9};


//these values are used with the test level to generate the target, high and low limits
//these numbers represent attenuation 
double QBandNoiseLimitArray[7]  =  {1.0,2.0,3.0,4.0,5.0,6.0,7.0};

