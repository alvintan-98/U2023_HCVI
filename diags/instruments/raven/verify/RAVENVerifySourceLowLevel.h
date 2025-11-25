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

 BoolS PlotEnable;
 IntS  selectedPort;
 FloatS selectedFrequency;



 

   struct plotStruct
    {
        StringS   name;
        FloatS1D  xDataArray;
        FloatS1D  yDataArray;
        StringS1D dataLables; 
        StringS   xLabel;
        StringS   yLabel;
    };




struct structMsrParameters
{
   RF_RCV_PATH msrPath;
   FloatS rfFreq;
   FloatS loOffset;
   FloatS msrFilter;

   FloatS digSampleRate;
   IntS   digNumSamples;
   IntS   digNumAverages;
   FloatS digFilter;

};


class RAVENVerifySourceLowLevel : public RAVENBase
{

 FloatS levelStart;
 FloatS levelStop;
 FloatS levelStep;
 BoolS plotEnable;

    structMsrParameters msrParameters;

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS IFVerFreq;

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    void RAVEN_SourceLowLevelVerify();

    void plotData(plotStruct plotFFT);

    FloatS1D MeasureSourceLowLevels(PinML srcPin,PinML msrPin,FloatS srcFrequency,FloatS levelStart,FloatS levelStop,FloatS levelStep);

    IntS BinNumberReal(const FloatS& signal_freq, const FloatS& sample_rate, const UnsignedS& num_samples);

    void GetTemps();
     
};



