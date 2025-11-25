#pragma once

#include <Unison.h>
#include "NHVerifyLibrary.h"

#include <iostream>
#include <fstream>
#include <vector>


// Macros
//#define APP_TRACE( name , val ) if( APPTrace) std::cout << "APP_TRACE " << __FILE__ << " " << __LINE__ << ": "<< name << " = " << val << std::endl;
//#define RF_TRACE_BEGIN if( RFTrace ) RFDIAG.SetDebug( (UTL::RF_DEBUG)(RF_DEBUG_INFO | RF_DEBUG_TRACE) );
//#define RF_TRACE_END RFDIAG.SetDebug( RF_DEBUG_OFF );

//BoolS RFMeasureAccuracy( PinML &msrPins, PinML &srcPins, const StringS &measSpecFile, FloatS2D (*funcPtrGetRFInCableCalfactors)(void) = NULL );
BoolS RFMeasureAccuracy( PinML &msrPins, PinML &srcPins, const StringS &measSpecFile, IntS specNum, IntS rfNum, IntS lvlNum, IntS ifNum, BoolS EnablePlots, FloatS2D &rfInCableCalfactors, FloatS (*fp_getGenToRFPinCalfactorgetGenToRFPinCalfactor)(PinML &measPin) );

struct MeasSpecStruct
{
    double msrRfFreqMin;   // Hz
    double msrRfFreqMax;   // Hz
    double msrRfFreqStep;  // Hz
    double msrLvlMin;      // dBm
    double msrLvlMax;      // dBm
    double msrLvlStep;     // dB
    double msrIfFreqMin;   // Hz
    double msrIfFreqMax;   // Hz
    double msrIfFreqStep;  // Hz
    char   msrRfMode;      // S=Scalar I=Incident R=Reflected L=Loopback
    char   msrIfFltType;   // L=lowpass B=bandpass H=highpass
    double msrIfFltFreq;   // Hz
    double msrIfDplxFreq;  // Hz
    char   msrPerformMode; // H=High S=SNR
    char   msrSyncMode;    // S=Sync A=Async
    int    msrRfHarm;      // N    
    double digRate;        // Hz
    int    digSamples;     // N
    char   digFltType;     // B=Bypass L=LowPass P=BandPass N=Noise R=BandReject
    double digFltFreq;     // Hz
    char   digPrecision;   // H=High L=Low                  
    int    digAvgs;        // N
    char   digAvgMode;     // U=UTP P=Power
    int    digLoops;       // N
    bool   digLowSample;   // 1=True 0=False
    bool   digSyncDDC;     // 1=True 0=False
    bool   digUTPSync;     // 1=True 0=False
    double tolerance;      // dB
}; 
// RF.SetDigitizer( msrPin, digRate, digSamples, digFltType, digFltFreq, digPrecision, digAvgs, digAvgMode, digLoops, digLowSample, digSyncDDC, digUTPSync);
// RF.SetMeasureUser( msrPin, msrRfMode, (FloatM&)msrRfLevel, (FloatM&)msrRfFreq, (FloatM&)msrIfFreq, msrIfFltType, (FloatM&)msrIfFltFreq, (FloatM&)msrIfDplxFreq, msrPerformMode, msrSyncMode, (UnsignedM&)msrRfHarm);
 
typedef std::vector<MeasSpecStruct> MeasSpecList; 
BoolS GetNHMeasureSpec( const StringS &measSpecFile, MeasSpecList &measSpecList );

typedef std::vector<double> MeasLevelList;

IntS GetRFFreqs( MeasSpecStruct &measSpecStruct, FloatS1D &rfFreqs );
IntS GetRFLevels( MeasSpecStruct &measSpecStruct, FloatS1D &levels );
IntS GetIFFreqs( MeasSpecStruct &measSpecStruct, FloatS1D &ifFreqs );

FloatS2D MeasureRFGenLevels( FloatS1D &rfFreqsS1D, IntS& rfNum, FloatS1D &rfLevelsS1D, IntS lvlNum, PinM& MsrPin, IntS& digSamples, FloatS& digRate, FloatS& msrIfFreq );

IntS GetMinorID( MeasSpecStruct &measSpecStruct, IntS &rfFreqIndex, IntS &numRFFreqs, IntS &rfLevelIndex, IntS &numRFLevels, IntS &ifFreqIndex, IntS &numIFFreqs);

StringS GetDlogString( IntS &specIndex, MeasSpecStruct &measSpecStruct, IntS &rfFreqIndex, FloatS &msrRfFreq, IntS &rfLevelIndex, FloatS &msrRfLevel, IntS &ifFreqIndex, FloatS &msrIfFreq);



IntS ReadMeasSpecFile( const StringS &filename, MeasSpecList &measSpecList );

void RFReadPower(PinM& MsrPin, FloatM& pwrRdg, FloatM& pwrSim, IntS& digSamples, FloatS& digRate, FloatS& msrIfFreq );
