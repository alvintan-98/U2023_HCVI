// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCalModulationAwg.h
// Description: RAVEN DCV source file
//

#pragma once


#include "RAVENBase.h"



#include "RAVENCalTestIDRegistry.h"      // for localRegistry[]




struct structCalFactor
{
   double iGainImbalance;
   double qGainImbalance; 
   double phaseError;
   double iOffset;
   double qOffset;
   double awgLevel;
};
structCalFactor calFactors;



struct structCalParameters
{

   FloatS genLevel;
   FloatS awgTone;


   FloatS awgSampleRate;
   IntS   awgNumSamples;
   FloatS awgFilter;

   FloatS digSampleRate;
   IntS   digNumSamples;
   IntS   digNumAverages;
   FloatS digFilter;

   FloatS LoOffset;
   FloatS msrFilter;

};

enum IterType
{
 PHASE,
 IGAIN,
 QGAIN,
 IOFFSET,
 QOFFSET
};




class RAVENCalModulationAwg : public RAVENBase
{

structCalParameters calParameters;

    struct plotStruct
    {
        StringS   name;
        FloatS1D  xDataArray;
        FloatS1D  yDataArray;
        StringS1D dataLables; 
        StringS   xLabel;
        StringS   yLabel;
    };

    BoolS       DlogBool; 

    BoolS nominalCal;
    BoolS bAWGCAL_PlotEnable;
    BoolS bAWGVER_SweepEnable;
    FloatS toneStart; 
    FloatS toneStop;  
    FloatS toneStep;  
    FloatS awgSampleRate; 
    IntS awgNumSamples; 
    FloatS digSampleRate; 
    IntS digNumSamples;
    FloatS digFilter;
    IntS digNumAverages;
    FloatS LoOffset;
    FloatS msrFilter;
    FloatS calTone;

    BoolS phaseEnabled;

    FloatS IFCalFreq;
    FloatM1D freqArray;
    FloatM1D plotArray;
    FloatM1D simData;

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void RAVEN_AwgCalibration();
    void GetCharParameters();


    void plotData(plotStruct plotFFT);

    FloatS RAVEN_AWGIterator(PinM srcPin,PinM msrPin,FloatS RfFreq,FloatS Tone,FloatS Start, FloatS Stop, FloatS Step, IterType Type, structCalFactor *calFactors, structCalParameters calParameters);

    void GetSampleParameters(FloatS tone,structCalParameters& calParameters);

    void NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array);

    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);

    void CalibratePowerLevel();

    void GetTemps();

    void LeastSquaresFit(const FloatS1D &y_values, const FloatS1D &x_values, FloatS &slope, FloatS &intercept);

}; 



