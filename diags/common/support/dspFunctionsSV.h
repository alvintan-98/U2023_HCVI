#ifndef DSP_FUNCTIONS_SV_H
#define DSP_FUNCTIONS_SV_H

#include "BasicVars.h"

void Pwrfft (UTL::IntS inPoints, bool avgPwr, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray);
void LogdBm (UTL::IntS inPoints, UTL::FloatS impedance, UTL::FloatS1D &timeArray ,UTL::FloatS1D &dBmArray);

void cMagfft (UTL::IntS inPoints, bool vrms, UTL::FloatS1D &timeArray, UTL::FloatS1D &outArray);
void cLogdBm (UTL::IntS inPoints, UTL::FloatS impedance, UTL::FloatS1D &timeArray ,UTL::FloatS1D &dBmArray);
void Magfft (UTL::IntS inPoints, bool vrms, UTL::FloatS1D &timeArray, UTL::FloatS1D &outArray);
void LogdBc (UTL::IntS inPoints, UTL::IntS refBin, UTL::FloatS1D &timeArray ,UTL::FloatS1D &dBcArray);
void LogdBV (UTL::IntS inPoints, UTL::FloatS1D &timeArray,UTL::FloatS1D &dBVArray);
void LogdBmV (UTL::IntS inPoints, UTL::FloatS1D &timeArray, UTL::FloatS1D &dBmVArray);
void LogdBu (UTL::IntS inPoints, UTL::FloatS1D &timeArray , UTL::FloatS1D &dBuArray);
void HilbertXfrm (UTL::IntS inPoints, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray);
void CrossSpectrum (UTL::IntS inPoints, UTL::FloatS1D &refArray ,UTL::FloatS1D &dataArray ,UTL::FloatS1D &outArray);
void CrossCorrelation (UTL::IntS inPoints, UTL::FloatS1D &refArray ,UTL::FloatS1D &dataArray ,UTL::FloatS1D &outArray);
void ZeroPad (UTL::IntS inPoints, UTL::IntS  numZeros, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void ZeroRemove (UTL::IntS inPoints, UTL::IntS  numZeros, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void ZeroPack (UTL::IntS inPoints, UTL::IntS  numZeros, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void Xsinx (UTL::IntS inPoints, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void TimeDelay (UTL::IntS inPoints, UTL::FloatS percentDelay, UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void upSampleData (UTL::IntS inPoints, UTL::IntS  outPoints ,UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void downSampleData (UTL::IntS inPoints, UTL::IntS  outPoints ,UTL::FloatS1D &inArray ,UTL::FloatS1D &outArray);
void Derivative (UTL::IntS inPoints, UTL::FloatS1D &timeArray, UTL::FloatS1D &outArray);
void Integral (UTL::IntS inPoints, UTL::FloatS1D &timeArray, UTL::FloatS1D &outArray);
void Window(UTL::IntS winType, UTL::IntS inPoints, UTL::FloatS windowParameter,bool powerNormalize, UTL::FloatS1D &windowArray);
void Convolution (UTL::IntS inPoints, UTL::FloatS1D &inArray1 ,UTL::FloatS1D &inArray2 ,UTL::FloatS1D &outArray);
void PhaseResponse (UTL::IntS inPoints, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray, bool unWrap);
void ComplexEnvelope (UTL::IntS inPoints, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray);
void FirResponse (UTL::IntS inPoints, UTL::IntS  numTaps, UTL::FloatS1D &firCoef, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray);
void CFFT(UTL::FloatS1D &inArray, UTL::FloatS1D &outArray, UTL::IntS inPoints);
void CIFFT(UTL::FloatS1D &inArray, UTL::FloatS1D &outArray, UTL::IntS inPoints);
void RFFT(UTL::FloatS1D &inArray, UTL::FloatS1D &outArray, UTL::IntS inPoints);
void RIFFT(UTL::FloatS1D &inArray, UTL::FloatS1D &outArray, UTL::IntS inPoints);
void decimateBy2 (UTL::IntS inPoints, UTL::IntS numTaps, UTL::FloatS1D &inArray, UTL::FloatS1D &firCoef, UTL::FloatS1D &outArray);
void decimateBy2N (UTL::IntS inPoints, UTL::IntS  decimationFactor, UTL::IntS numTaps, UTL::FloatS1D &inArray, UTL::FloatS1D &firCoef, UTL::FloatS1D &outArray);
void interpolateBy2 (UTL::IntS inPoints, UTL::IntS numTaps, UTL::FloatS1D &inArray, UTL::FloatS1D &firCoef, UTL::FloatS1D &outArray);
void interpolateBy2N (UTL::IntS inPoints, UTL::IntS interpolationFactor, UTL::IntS numTaps, UTL::FloatS1D &inArray, UTL::FloatS1D &firCoef, UTL::FloatS1D &outArray);

void PowerSeriesResponse (UTL::IntS inPoints, UTL::IntS  numCoef, UTL::FloatS1D &pwrCoef, UTL::FloatS1D &timeArray ,UTL::FloatS1D &outArray);
void PowerSeriesResponse (UTL::IntS inPoints, UTL::IntS  numCoef, UTL::IntS1D &pwrCoef, UTL::IntS1D &timeArray ,UTL::IntS1D &outArray);
#endif
