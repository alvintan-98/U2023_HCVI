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

//BoolS RFSourceAccuracy( PinML &msrPins, PinML &srcPins, const StringS &srcSpecFile, FloatS2D (*funcPtrGetRFInCableCalfactors)(void) = NULL );
BoolS RFSourceAccuracy( PinML &msrPins, PinML &srcPins, const StringS &srcSpecFile, IntS specNum, IntS rfNum, IntS lvlNum, BoolS EnablePlots);

struct SrcSpecStruct
{
    double rfFreqMin;   // Hz
    double rfFreqMax;   // Hz
    double rfFreqStep;  // Hz
    bool   useFreqFile;    // 1=True 0=False
    double srcLvlMin;      // dBm
    double srcLvlMax;      // dBm
    double srcLvlStep;     // dB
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
// RF.SetMeasureUser( msrPin, msrRfMode, (FloatM&)srcLevel, (FloatM&)rfFreq, (FloatM&)msrIfFreq, msrIfFltType, (FloatM&)msrIfFltFreq, (FloatM&)msrIfDplxFreq, msrPerformMode, msrSyncMode, (UnsignedM&)msrRfHarm);
 
typedef std::vector<SrcSpecStruct> SrcSpecList; 
BoolS GetNHSourceSpec( const StringS &srcSpecFile, SrcSpecList &srcSpecList );

typedef std::vector<double> MeasLevelList;

IntS GetRFSrcFreqs( SrcSpecStruct &srcSpecStruct, FloatS1D &rfFreqs );
IntS GetRFSrcLevels( SrcSpecStruct &srcSpecStruct, FloatS1D &levels );

IntS GetMinorID(SrcSpecStruct& srcSpecStruct, IntS& specIndex, IntS& rfFreqIndex, IntS& rfLevelIndex);

StringS GetDlogString( IntS &specIndex, SrcSpecStruct &srcSpecStruct, IntS &rfFreqIndex, FloatS &rfFreq, IntS &rfLevelIndex, FloatS &srcLevel, bool& usePowerSensor);

std::vector<std::string> split_string(const std::string &st );

IntS ReadSrcSpecFile( const StringS &filename, SrcSpecList &srcSpecList );

void NHSetMeasure(  PinM            msrPin, 
                    RFMeasureModeS  mode, 
                    FloatM          maxLevel, 
                    FloatM          freq, 
                    FloatM          resBand, 
                    UnsignedS       averages, 
                    RFAverageModeS  avgMode, 
                    RFPerformanceS  msrPerformMode, 
                    RFSyncModeS     syncMode,
                    BoolS           lowP);

FloatM NHReadPower(PinM MsrPin);

typedef std::vector< ArrayOfFloatS1D > Array2DOfFloatS1D;

void PlotXYArrayOfFloatS1D(
   ArrayOfFloatS1D& plotArrayOfS1D,    // the plot ArrayOfFloatS1D
   FloatS1D plotLimitsMaxS1D,          // the plot LimitsMax array
   FloatS1D plotLimitsMinS1D,          // the plot LimitsMin array
   const StringS& plotFileName,        // plotFileName,
   const StringS& title,               // plotTitle,
   PinML& pins,                        // pin names are used for series labels
   const StringS& xLabel,              // X-axis Label,
   const StringS& yLabel,              // Y-axis Label,
   FloatS1D& xData,                    // X-axis data test points ( array of freqs, levels)
   FloatS xScaleFactor=1.0,            // X-axis scale multiplier
   const BoolS& enablePlots=false,
   const BoolS& showGridBool=true,     // Show Grid
   const IntS& plotLinesPointsStyle=0  // LinesPointsStyle, 0=line, 1=point, 2=linepoint
   );

