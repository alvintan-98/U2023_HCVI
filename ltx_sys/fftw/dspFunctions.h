/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DSP_FUNCTIONS_H
#define DSP_FUNCTIONS_H
void cMagfft(int inPoints, bool vrms, double *timeArray, double *outArray);
void cPwrfft (int inPoints, bool avgPwr, double *timeArray ,double *outArray);
void cLogdBm(int inPoints,double impedance, double *timeArray ,double *dBmArray);
void Magfft (int inPoints, bool vrms, double *timeArray ,double *outArray);
void Pwrfft (int inPoints, bool avgPwr, double *timeArray ,double *outArray);
void LogdBc (int inPoints, int refBin, double *timeArray ,double *dBcArray);
void LogdBm (int inPoints, double impedance, double *timeArray ,double *dBmArray);
void LogdBV (int inPoints, double *timeArray ,double *dBVArray);
void LogdBmV (int inPoints, double *timeArray ,double *dBmVArray);
void LogdBu (int inPoints, double *timeArray ,double *dBuArray);
void HilbertXfrm (int inPoints, double *timeArray ,double *outArray);
void CrossSpectrum (int inPoints, double *refArray ,double *dataArray ,double *outArray);
void CrossCorrelation (int inPoints, double *refArray ,double *dataArray ,double *outArray);
void ZeroPad (int inPoints, int numZeros, double *inArray ,double *outArray);
void ZeroRemove (int inPoints, int numZeros, double *inArray ,double *outArray);
void ZeroPack (int inPoints, int numZeros, double *inArray ,double *outArray);
void Xsinx (int inPoints, double *inArray ,double *outArray);
void TimeDelay (int inPoints, double percentDelay, double *inArray ,double *outArray);
void upSampleData (int inPoints, int outPoints ,double *inArray ,double *outArray);
void downSampleData (int inPoints, int outPoints ,double *inArray ,double *outArray);
void Derivative (int inPoints, double *timeArray ,double *outArray);
void Integral (int inPoints, double *timeArray ,double *outArray);
void Window(int winType, int inPoints, double windowParameter,bool powerNormalize, double *windowArray);
void Convolution (int inPoints, double *inArray1 ,double *inArray2 ,double *outArray);
void PhaseResponse (int inPoints, double *timeArray ,double *outArray, bool unWrap);
void ComplexEnvelope (int inPoints, double *timeArray ,double *outArray);
void FirResponse (int inPoints, int numTaps, double *firCoef, double *timeArray ,double *outArray);
void cFirResponse (int inPoints, int numTaps, double *firCoef, double *timeArray ,double *outArray);
void PowerSeriesResponse (int inPoints, int numCoef, double *pwrCoef, double *timeArray ,double *outArray);
void CFFT(double *inArray, double *outArray, int inPoints);
void CIFFT(double *inArray, double *outArray, int inPoints);
void RFFT(double *inArray, double *outArray, int inPoints);
void RIFFT(double *inArray, double *outArray, int inPoints);
void decimateBy2 (int inPoints, int numTaps, double *inArray, double *firCoef, double *outArray);
void decimateBy2N (int inPoints, int decimationFactor, int numTaps, double *inArray, double *firCoef, double *outArray);
void interpolateBy2 (int inPoints, int numTaps, double *inArray, double *firCoef, double *outArray);
void interpolateBy2N (int inPoints, int interpolationFactor, int numTaps, double *inArray, double *firCoef, double *outArray);

// Single Precision
void cMagfft(int inPoints, bool vrms, float *timeArray, float *outArray);
void cPwrfft (int inPoints, bool avgPwr, float *timeArray ,float *outArray);
void cLogdBm(int inPoints,float impedance, float *timeArray ,float *dBmArray);
void Magfft (int inPoints, bool vrms, float *timeArray ,float *outArray);
void Pwrfft (int inPoints, bool avgPwr, float *timeArray ,float *outArray);
void LogdBc (int inPoints, int refBin, float *timeArray ,float *dBcArray);
void LogdBm (int inPoints, float impedance, float *timeArray ,float *dBmArray);
void LogdBV (int inPoints, float *timeArray ,float *dBVArray);
void LogdBmV (int inPoints, float *timeArray ,float *dBmVArray);
void LogdBu (int inPoints, float *timeArray ,float *dBuArray);
void HilbertXfrm (int inPoints, float *timeArray ,float *outArray);
void CrossSpectrum (int inPoints, float *refArray ,float *dataArray ,float *outArray);
void CrossCorrelation (int inPoints, float *refArray ,float *dataArray ,float *outArray);
void ZeroPad (int inPoints, int numZeros, float *inArray ,float *outArray);
void ZeroRemove (int inPoints, int numZeros, float *inArray ,float *outArray);
void ZeroPack (int inPoints, int numZeros, float *inArray ,float *outArray);
void Xsinx (int inPoints, float *inArray ,float *outArray);
void TimeDelay (int inPoints, float percentDelay, float *inArray ,float *outArray);
void upSampleData (int inPoints, int outPoints ,float *inArray ,float *outArray);
void downSampleData (int inPoints, int outPoints ,float *inArray ,float *outArray);
void Derivative (int inPoints, float *timeArray ,float *outArray);
void Integral (int inPoints, float *timeArray ,float *outArray);
void Window(int winType, int inPoints, float windowParameter,bool powerNormalize, float *windowArray);
void Convolution (int inPoints, float *inArray1 ,float *inArray2 ,float *outArray);
void PhaseResponse (int inPoints, float *timeArray ,float *outArray, bool unWrap);
void ComplexEnvelope (int inPoints, float *timeArray ,float *outArray);
void FirResponse (int inPoints, int numTaps, float *firCoef, float *timeArray ,float *outArray);
void cFirResponse (int inPoints, int numTaps, float *firCoef, float *timeArray ,float *outArray);
void PowerSeriesResponse (int inPoints, int numCoef, float *pwrCoef, float *timeArray ,float *outArray);
void CFFT(float *inArray, float *outArray, int inPoints);
void CIFFT(float *inArray, float *outArray, int inPoints);
void RFFT(float *inArray, float *outArray, int inPoints);
void RIFFT(float *inArray, float *outArray, int inPoints);
void decimateBy2 (int inPoints, int numTaps, float *inArray, float *firCoef, float *outArray);
void decimateBy2N (int inPoints, int decimationFactor, int numTaps, float *inArray, float *firCoef, float *outArray);
void interpolateBy2 (int inPoints, int numTaps, float *inArray, float *firCoef, float *outArray);
void interpolateBy2N (int inPoints, int interpolationFactor, int numTaps, float *inArray, float *firCoef, float *outArray);

void PowerSeriesResponse (int inPoints, int numCoef, int *pwrCoef, int *timeArray ,int *outArray);

#endif
