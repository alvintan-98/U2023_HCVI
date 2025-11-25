/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DSP_MEASUREMENT_H
#define DSP_MEASUREMENT_H

enum fftType {FFT_PWR, FFT_R
};

int checkParameters(fftType FftType, int inPoints, int fundBin, int lowerInBandBin, int UpperInBandBin);

double measureTHD  (int inPoints, int fundBin, int numHarms, double *timeArray, bool inDB, int lowerInBandBin = 0, int UpperInBandBin = 0);
double measureSNHR (int inPoints, int fundBin, double *timeArray, int startBin = 0, int UpperInBandBin = 0);
double measureSINAD(int inPoints, int fundBin, double *timeArray, int lowerInBandBin = 0, int UpperInBandBin = 0);
double measureSFDR (int inPoints, int fundBin, double *timeDomain, double percent);
double  measureNoiseRms(int inPoints, int fundBin, double *timeDomain, int lowerInBandBin = 0, int UpperInBandBin = 0);
double  measureNoisePk2Pk(int inPoints, int fundBin, double *timeDomain, int lowerInBandBin = 0, int UpperInBandBin = 0);
double calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double loFreq , double sampleFreq ,double *timeArray);
double calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double sampleFreq ,double *timeArray);
double calculatePhaseNoise (int inPoints, double carrierFreq , double offsetFreq , double LoFreq, double sampleFreq ,double *timeArray);

float  measureTHD  (int inPoints, int fundBin, int numHarms, float *timeArray, bool inDB, int lowerInBandBin = 0, int UpperInBandBin = 0);
float  measureSNHR (int inPoints, int fundBin, float *timeArray, int startBin = 0, int UpperInBandBin = 0);
float  measureSINAD(int inPoints, int fundBin, float *timeArray, int lowerInBandBin = 0, int UpperInBandBin = 0);
float  measureSFDR (int inPoints, int fundBin, float *timeDomain, float percent);
float  measureNoiseRms(int inPoints, int fundBin, float *timeDomain, int lowerInBandBin = 0, int UpperInBandBin = 0);
float  measureNoisePk2Pk(int inPoints, int fundBin, float *timeDomain, int lowerInBandBin = 0, int UpperInBandBin = 0);
float calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double loFreq , double sampleFreq ,float *timeArray);
float calculateTOI (int inPoints, double rfToneFreq1 , double rfToneFreq2 , double sampleFreq ,float *timeArray);
float calculatePhaseNoise (int inPoints, double carrierFreq , double offsetFreq , double LoFreq, double sampleFreq ,float *timeArray);

#endif

