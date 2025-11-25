// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENVerifyModulationAwg.h
// Description: RAVEN DCV source file
// 


#pragma once

#include "RAVENBase.h"



#include "RAVENVerifyTestIDRegistry.h"      // for localRegistry[]

 BoolS bAWGVER_PlotEnable;
 BoolS bAWGVER_PlotResults;
 BoolS bTempEnable;
 BoolS bAWGVER_SweepEnable;
 FloatS toneStart;
 FloatS toneStop;
 FloatS toneStep;
 FloatS awgSampleRate;
 IntS awgNumSamples;
 FloatS digSampleRate;
 IntS digNumSamples;
 IntS digNumAverages;
 FloatS digFilter;
 FloatS LoOffset;
 FloatS msrFilter;
 FloatS calTone;
 FloatS waveFormPhase;


   struct plotStruct
    {
        StringS   name;
        FloatS1D  xDataArray;
        FloatS1D  yDataArray;
        StringS1D dataLables; 
        StringS   xLabel;
        StringS   yLabel;
    };




struct structCalParameters
{


   FloatS genLevel;
   FloatS calTone;

   FloatS awgFilter;
   FloatS awgSampleRate;
   IntS   awgNumSamples;

   FloatS digSampleRate;
   IntS   digNumSamples;
   IntS   digNumAverages;
   FloatS digFilter;

   FloatS LoOffset;
   FloatS msrFilter;
};


class RAVENVerifyModulationAwg : public RAVENBase
{
    structCalParameters calParameters;

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS IFVerFreq;

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);
    void RAVEN_AwgVerify();

    void plotData(plotStruct plotFFT);

    void NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array);

    void GetSampleParameters(FloatS tone,structCalParameters& calParameters);

    void GetTemps();
     
};



