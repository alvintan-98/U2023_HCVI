/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#ifndef DSP_FILTERS_H
#define DSP_FILTERS_H
void GaussianLPF (int inPoints, int numSymbols, int osf, double btProduct, double *outArray);
void RaisedCosineLPF (int inPoints, int numSymbols, int osf, double alpha, double *outArray);
void RootRaisedCosineLPF (int inPoints, int numSymbols, int osf, double alpha, double *outArray);
void LowPassFilter (int inPoints, int passbandBin, int stopbandBin, double minAtten, double *outArray);

void GaussianLPF (int inPoints, int numSymbols, int osf, float btProduct, float *outArray);
void RaisedCosineLPF (int inPoints, int numSymbols, int osf, float alpha, float *outArray);
void RootRaisedCosineLPF (int inPoints, int numSymbols, int osf, float alpha, float *outArray);
void LowPassFilter (int inPoints, int passbandBin, int stopbandBin, float minAtten, float *outArray);
#endif
