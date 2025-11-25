#pragma once

#include <Unison.h>
//#include "NHVerifyLibrary.h"

#include <iostream>
#include <fstream>
#include <vector>

bool BBDigAcAccuracy( PinML& digPins, PinML& awgPins, StringS& accSpecFileName, IntS& accSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots, BoolS& RelativeToFMIN );
bool BBDigDcAccuracy( PinML& digPins, PinML& awgPins, StringS& offSpecFileName, IntS& offSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots);
bool BBDigSpectrum( PinML& digPins, PinML& awgPins, StringS& spectrumSpecFileName, IntS& spectrumSpecNum, IntS& fNum, IntS& vNum, IntS& oNum, BoolS& EnablePlots);


// Use for Accuracy, Bandwidth and Offset Tests
//   #   FMIN,  FMAX,   FSTP,  VPKMIN,  VPKMAX, VPKSTEP, VOMIN,  VOMAX,  VOSTEP, AWGZ, DIGZ, DIGFLT, DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS,  TOL,
struct AccuracySpecStruct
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
    double awgZout;        // Ohms 50.0 or anything else is high impedence mode
    double digZin;         // Ohms 50.0 or anthing else is high impedence mode
    char   digFltType;     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
    double digFltFreq;     // Hz
    double digVRng;        // Voltage Range 0.0 is auto
    double digRate;        // Hz
    int    digSamples;     // N
    int    digAvgs;        // N
    double digWait;        // Sec
    double tolerance;      // +/-V for Accuracy and Offset, +/-dB for Bandwidth
}; 
 
typedef std::vector<AccuracySpecStruct> AccuracySpecList; 
IntS BBDigGetAccuracySpec( const StringS &accSpecFileName, AccuracySpecList &accSpecList );


// Use for Spectrum Tests
//   #   F1,    F2,     F3,     F4,     F5,      VPEAK, VOFFSET,  DIGFLT,  DIGFLTFREQ, DIGVRNG, DIGRATE, DIGSAMPS, DIGAVGS, DIGAVGMODE, SNRLIMIT, SFDRLIMIT, THDLIMIT
struct SpectrumSpecStruct
{
    double f1;             // Hz
    double f2;             // Hz
    double f3;             // Hz
    double f4;             // Hz
    double f5;             // Hz
    double vPeak;          // V
    double vOffset;        // V
    double awgZout;        // Ohms 50.0 or anything else is high impedence mode
    double digZin;         // Ohms 50.0 or anthing else is high impedence mode
    char   digFltType;     // B=Bypass L=LowPass P=BandPass N=Noise
    double digFltFreq;     // Hz
    double digVRng;        // Voltage Range
    double digRate;        // Hz
    int    digSamples;     // N
    int    digAvgs;        // N
    char   digAvgMode;     // U=UTP P=Power
    double snrLimit;       // dB
    double sfdrLimit;      // dB
    double thdLimit;       // dB
}; 
 
typedef std::vector<SpectrumSpecStruct> SpectrumSpecList; 
IntS BBDigGetSpectrumSpec( const StringS &spectrumSpecFileName, SpectrumSpecList &spectrumSpecList );

static std::vector<std::string> split_string(const std::string &st );

IntS BBDigGetAccSpecFreqs( AccuracySpecStruct &accSpecStruct, FloatS1D &freqsS1D );
IntS BBDigGetAccSpecVoltages( AccuracySpecStruct &accSpecStruct, FloatS1D &voltagesS1D );
IntS BBDigGetAccSpecOffsets( AccuracySpecStruct &accSpecStruct, FloatS1D &offsetsS1D );

IntS BBDigGetSpectrumSpecFreqs( SpectrumSpecStruct &spectrumSpecStruct, FloatS1D &freqsS1D );

IntS BBDigGetBwMinorID( IntS specIndex, IntS &fIndex, IntS &vIndex );
IntS BBDigGetAcMinorID( IntS specIndex, IntS &fIndex, IntS &vIndex );
IntS BBDigGetDcMinorID( IntS specIndex, IntS &vIndex, IntS &oIndex );
IntS BBDigGetSpectrumMinorID( IntS specIndex, IntS &fIndex );

FloatS3D BBDigMeasureActualACVoltages( FloatS1D& freqsS1D, FloatS1D& voltagesS1D, FloatS1D& offsetsS1D );
