#pragma once

#include <Unison.h>
//#include "NHVerifyLibrary.h"

#include <iostream>
#include <fstream>
#include <vector>

bool BBAwgAcAccuracy( PinML& digPins, PinML& awgPins, StringS& acSpecFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);

bool BBAwgDcAccuracy( PinML& awgPins, PinML& digPins, StringS& specFileName, IntS specNum, IntS fNum, IntS vNum, IntS oNum, BoolS EnablePlots);


//   #   FMIN,   FMAX,     FSTP,   VPKMIN,  VPKMAX, VPKSTEP, VOMIN,  VOMAX,  VOSTEP, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE,   TOL,
struct AwgAccSpecStruct
{
    double fMin;           // Hz
    double fMax;           // Hz
    double fStep;          // Hz
    double vPkMin;         // V
    double vPkMax;         // V
    double vPkStep;        // V
    double vOffMin;        // V
    double vOffMax;        // V
    double vOffStep;       // V
    char   digFltType;     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
    double digFltFreq;     // Hz
    double digVRng;        // Voltage Range
    double digRate;        // Hz
    int    digSamples;     // N
    int    digAvgs;        // N
    char   digAvgMode;     // U=UTP P=Power
    double tolerance;      // V
}; 
 
typedef std::vector<AwgAccSpecStruct> AwgAccSpecList; 
IntS BBAwgGetAccSpec( const StringS &awgSpecFileName, AwgAccSpecList &awgAccSpecList );


static std::vector<std::string> split_string(const std::string &st );


IntS BBAwgGetAccSpecFreqs( AwgAccSpecStruct &accSpecStruct, FloatS1D &freqsS1D );
IntS BBAwgGetAccSpecVoltages( AwgAccSpecStruct &accSpecStruct, FloatS1D &voltagesS1D );
IntS BBAwgGetAccSpecOffsets( AwgAccSpecStruct &accSpecStruct, FloatS1D &offsetsS1D );

IntS BBAwgGetAcMinorID( IntS specIndex, IntS &fIndex, IntS &vIndex );
IntS BBAwgGetDcMinorID( IntS specIndex, IntS &vIndex, IntS &oIndex );

FloatS3D BBAwgMeasureActualAwgAcVoltages( FloatS1D& freqsS1D, FloatS1D& voltagesS1D, FloatS1D& offsetsS1D );

