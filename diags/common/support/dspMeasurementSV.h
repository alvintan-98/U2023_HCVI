#ifndef DSP_MEASUREMENT_SV_H
#define DSP_MEASUREMENT_SV_H

#include "IntVars.h"
#include "mathConstants.h"

UTL::FloatS  measureSNHR (UTL::IntS inPoints, UTL::IntS fundBin, UTL::FloatS1D &timeArray, UTL::IntS startBin = 0, UTL::IntS UpperInBandBin = 0);
UTL::FloatS  measureSINAD(UTL::IntS inPoints, UTL::IntS fundBin, UTL::FloatS1D &timeArray, UTL::IntS lowerInBandBin = 0, UTL::IntS UpperInBandBin = 0);
UTL::FloatS  measureSFDR (UTL::IntS inPoints, UTL::IntS fundBin, UTL::FloatS1D &timeDomain, UTL::FloatS percent);

UTL::IntS checkParameters(fftType FftType, UTL::IntS inPoints, UTL::IntS fundBin, UTL::IntS lowerInBandBin, UTL::IntS UpperInBandBin);
UTL::FloatS  measureTHD  (UTL::IntS inPoints, UTL::IntS fundBin, UTL::IntS numHarms, UTL::FloatS1D &timeArray, bool inDB, UTL::IntS lowerInBandBin = 0, UTL::IntS UpperInBandBin = 0);
UTL::FloatS  measureNoiseRms(UTL::IntS inPoints, UTL::IntS fundBin, UTL::FloatS1D &timeDomain, UTL::IntS lowerInBandBin = 0, UTL::IntS UpperInBandBin = 0);
UTL::FloatS  measureNoisePk2Pk(UTL::IntS inPoints, UTL::IntS fundBin, UTL::FloatS1D &timeDomain, UTL::IntS lowerInBandBin = 0, UTL::IntS UpperInBandBin = 0);
UTL::FloatS calculateTOI (UTL::IntS inPoints, UTL::FloatS rfToneFreq1 , UTL::FloatS rfToneFreq2 , UTL::FloatS loFreq , UTL::FloatS sampleFreq ,UTL::FloatS1D &timeArray);
UTL::FloatS calculateTOI (UTL::IntS inPoints, UTL::FloatS rfToneFreq1 , UTL::FloatS rfToneFreq2 , UTL::FloatS sampleFreq ,UTL::FloatS1D &timeArray);
#endif
