// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperCalTx.h
// Description: ViperCalTx DCV header file
//

#pragma once

#include "ViperBase.h"
#include "ViperGNUplotSV.h"
#include "ViperHardware.h"


class ViperCalTx : public ViperBase
{
    double startGain;
    double stopGain;
    double stepGain;
    double startPhase;
    double stopPhase;
    double stepSizePhase;
    bool plotEnabled;
    int numSamples;
    double sampleRate;
    int numAverages;

   PinML   swgPins;
   PinM digPinI;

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

    ViperMath MD_MATH;

    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

    FloatS GetMaxGain(PinM swgPin, PinM digPin,  double  startGain , double  stopGain , double  stepGain , int carrierBin ,int USB_Data_Bin );

    FloatS GetMaxPhase(PinML  swgPin,PinM  DigPin, FloatS maxQGain ,double sampleRate, int numSamples, double modLevel, double modFrequency, double startPhase, double stopPhase, double stepSizePhase, int Carrier_Freq_Bin, int USB_Data_Bin, bool plotEnabled);

    FloatS GetInterceptPoint(FloatS1D line1X,FloatS1D line1Y,FloatS1D line2X,FloatS1D line2Y);


    void plotData (plotStruct plotFFT);
};
