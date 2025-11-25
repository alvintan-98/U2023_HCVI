// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONCalModulationAwg.h
// Description: REDDRAGON DCV source file
//

#pragma once


#include "REDDRAGONBase.h"

#include "UnisonDlog.h"

#include <UDIAGS_ControlLayer.h>

#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]


class REDDRAGONCalModulationAwg : public REDDRAGONBase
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

    BoolS  DlogBool; 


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



