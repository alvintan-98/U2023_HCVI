//Cal File functions
#pragma once

//#include <Unison.h>
#include <dirent.h>
#include <math.h>  
#include <UnisonDiag.h>


#include "../KestrelLibs/ecbit.h" 
#include "../KestrelLibs/gpib_N1914.h"  


static const   bool debugPrint = false;

//static const   PinML EBandSrcCtrlPins = "E_UP_RF_1 + E_UP_RF_2 + E_UP_RF_3 + E_UP_RF_4";                             ;
//static const   PinML EBandMsrCtrlPins = "E_DOWN_RF_1 + E_DOWN_RF_2 + E_DOWN_RF_3 + E_DOWN_RF_4";
//static const   PinML EBandSrcLOCtrlPins = "E_UP_LO1 + E_UP_LO2 + E_UP_LO3 + E_UP_LO4";                             ;
//static const   PinML EBandMsrLOCTRLPins = "E_DOWN_LO1 + E_DOWN_LO2 + E_DOWN_LO3 + E_DOWN_LO4";
//static const   int maxEBandChannels = 4;
//static const   int maxQBandChannels =1;


static   StringS calfilePath = "/opt/ltx_nic/calfiles/RF77GHZ/";
static   StringS frequencyFilename = "/opt/ltx_nic/calfiles/RF77GHZ/CalFreqFile/KestrelFFF.txt";


static BoolS ApplyModuleFactor;
static BoolS ApplyCableFactors;




 

static RFUserCal* combinedCalFile;
//static RFUserCal* EBandCalObject[4];
//static RFUserCal* EBandDutCalObject[4];

static RFUserCal* newEBandCalObject;
static RFUserCal* newEBandDutCalObject;

static RFUserCal* QBandCalObject;
static RFUserCal* QBandDutCalObject;

//Cable Calibration object
static RFUserCal* EBandCableCalObject;
static RFUserCal* QBandCableCalObject;







static FloatS EBandBaseFreq = 82e9; //this is used to convert EBand Frequencies to RF (1-6Ghz) range and visa Versa
static FloatS QBandBaseFreq = 44e9;  //this is used to convert QBand Frequencies to RF (3-6Ghz) range and visa Versa

static FloatS EBandMinFreq = 77.0e9;
static FloatS QBandMinFreq = 38.0e9;  


static FloatS1D frequencyList;


void ReadTemp();
void KestrelGetTemp(IntS tempChan);


FloatS1D    KestrelReadFrequencyFile(StringS Filename);

FloatS1D    KestrelGetRIPairEBandSource( int sourceIndex,FloatS srcFrequency);
void        KestrelSetRIPairEBandSource ( int sourceIndex,FloatS srcFrequency, FloatS calValue);
FloatS1D    KestrelGetRIPairEBandSourceCable ( FloatS Frequency);
void        KestrelSetRIPairEBandSourceCable ( FloatS Frequency, FloatS calValue);
FloatS1D    KestrelGetRIPairEBandSourceDUT(int sourceIndex,FloatS Frequency);


FloatS1D    KestrelGetRIPairEBandMeasure (int sourceIndex,FloatS srcFrequency);
void        KestrelSetRIPairEBandMeasure ( int measureIndex,FloatS srcFrequency, FloatS calValue);
FloatS1D    KestrelGetRIPairEBandMeasureCable ( FloatS srcFrequency);
void        KestrelSetRIPairEBandMeasureCable ( FloatS srcFrequency, FloatS calValue);
FloatS1D    KestrelGetRIPairEBandMeasureDUT (int measureIndex,FloatS srcFrequency);



FloatS1D    KestrelGetRIPairQBandSource(FloatS srcFrequency);
void        KestrelSetRIPairQBandSource (FloatS srcFrequency, FloatS calValue);

FloatS1D    KestrelGetRIPairQBandSourceCable(FloatS Frequency);
void        KestrelSetRIPairQBandSourceCable ( FloatS Frequency, FloatS calValue);


FloatS1D    KestrelGetRIPairQBandMeasure (FloatS srcFrequency);
void        KestrelSetRIPairQBandMeasure ( FloatS srcFrequency, FloatS calValue);

FloatS1D    KestrelGetRIPairQBandMeasureCable (FloatS srcFrequency);
void        KestrelSetRIPairQBandMeasureCable ( FloatS srcFrequency, FloatS calValue);


FloatS1D    KestrelGetRIPairQBandSourceDUT(FloatS Frequency);
FloatS1D    KestrelGetRIPairQBandMeasureDUT (FloatS srcFrequency);




void KestrelWriteFileEBand ();
void KestrelWriteFileQBand ();






TMResultM   KestrelGetDutBoardInfo(); 
TMResultM   Kestrel_Dlog(UnsignedS dlogID, PinM Pin,FloatS value,FloatS target, FloatS lowLimit, FloatS hiLimit,StringS units,StringS dlogString);
TMResultM   Kestrel_Dlog(UnsignedS dlogID, PinM Pin,UnsignedS value,UnsignedS target, UnsignedS lowLimit, UnsignedS hiLimit,StringS units,StringS dlogString);

void        KestrelInit();
void        KestrelOpenCalfiles(PinML EBandPins, PinML QBandPins);
void 				 KestrelOpenCableCalfiles(PinML EBandPins,PinML QBandPins);

void        KestrelCloseCalfiles();

void        KestrelSetEBandSource(PinM EBandSrcRFPin,int sourceIndex, FloatS freq, FloatS level, BoolS ApplyModuleFactor,BoolS ApplyDUTFactors, BoolS ApplyCableFactors);
void        KestrelSetQBandSource(PinM QBandSrcRFPin,FloatS freq, FloatS level,  BoolS ApplyModuleFactor,BoolS ApplyDUTFactor,BoolS ApplyCableFactor);


FloatS      KestrelMeasureEBand (PinM EBandMsrRFPin, int measureIndex,FloatS freq, BoolS ApplyModuleFactor ,BoolS ApplyDUTFactor , BoolS ApplyCableFactors);
FloatS      KestrelMeasureQBand (PinM QBandMsrRFPin, FloatS freq,  BoolS ApplyModuleFactor,BoolS ApplyDUTFactor,BoolS ApplyCableFactor);



void        KestrelCloseCBits(PinML ECBits);
void        KestrelOpenCBits(PinML ECBits);
BoolS1D     KestrelReadCBits(PinML ECBits);


bool        KestrelCheckCalfilesExist();


FloatS1D KestrelCalc_SParameters(FloatS1D Tparameters);
FloatS1D KestrelCalc_TParameters(FloatS1D Sparameters);


