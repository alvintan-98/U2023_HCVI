#ifndef DSP_FILTERS_SV_H
#define DSP_FILTERS_SV_H

#include "BasicVars.h"

void GaussianLPF (UTL::IntS inPoints, UTL::IntS numSymbols, UTL::IntS osf, UTL::FloatS btProduct, UTL::FloatS1D &outArray);
void RaisedCosineLPF (UTL::IntS inPoints, UTL::IntS numSymbols, UTL::IntS osf, UTL::FloatS alpha, UTL::FloatS1D &outArray);
void RootRaisedCosineLPF (UTL::IntS inPoints, UTL::IntS numSymbols, UTL::IntS osf, UTL::FloatS alpha, UTL::FloatS1D &outArray);
void LowPassFilter (UTL::IntS inPoints, UTL::IntS passbandBin, UTL::IntS stopbandBin, UTL::FloatS minAtten, UTL::FloatS1D &outArray);

#endif
