// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: May 15, 2023
// File: RFMUXCalModulationAwg.h
// Description: RFMUX DCV source file
//

#pragma once


#include "RFMUXBase.h"

#include "UnisonDlog.h"

#include <UDIAGS_ControlLayer.h>

#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]


class RFMUXCalModulationAwg : public RFMUXBase
{
struct structCalFactor
{
   double iOffset;
   double qOffset;
   double iGainImbalance;
   double qGainImbalance; 
   double phaseError;
   double awgLevel;
};
structCalFactor calFactors;


enum IterType
{
 PHASE,
 IGAIN,
 QGAIN,
 IOFFSET,
 QOFFSET
};

IntS SelectedGenOpt;
IntS SelectedAWGFilter;
IntS SelectedFreq;

    BoolS  DlogBool, useRDgainCalfactors; 


    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void REDDRAGON_AwgCalibration();


   FloatS AWGIterator(FloatS Start, FloatS Stop, FloatS Step, IterType Type, BoolS  usePredictMethod , BoolS lsbTarget, structCalFactor *calFactors, structCalParameters calParameters);
   void NormalizeToRss(FloatM1D& I_Array, FloatM1D& Q_Array);
   void LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept);
   //BoolS CheckOverRange(PinM msrPort);
   void plotData(FloatM1D freqArray, FloatS digSampleRate,  StringS  plotName);   
   //void plotResults(plotStruct plotInfo, FloatS2D plotArray, StringS1D plotLables);


}; 
