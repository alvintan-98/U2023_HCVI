// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalRx.h
// Description: ViperCalRx DCV header file
//

#pragma once

#include "ViperBase.h"
#include "ViperGNUplotSV.h"




class ViperCalRx : public ViperBase
{


RFCalPortFreqList ViperFreqList;
RFCalPortFreqList::iterator  ViperFreqListIterator;






       struct plotStruct
    {
        StringS   name;
        FloatS1D  xDataArray;
        FloatS1D  yDataArray;
        StringS1D dataLables; 
        StringS   xLabel;
        StringS   yLabel;
    };

    double CalLevel;
    bool plotEnabled;


    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters


    void plotData (plotStruct plotFFT);







     
   void SetUpSource(PinM swgPinI, PinM swgPinQ,FloatS1D ISine, FloatS1D QSine ,FloatS level, FloatS freq, FloatS awgFilter, IntS numSamples, FloatS sampleRate ,IntS defaultpath);

};
