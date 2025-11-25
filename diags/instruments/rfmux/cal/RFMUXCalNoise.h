// Copyright (C) Cohu Corporation 2023
//               All Rights Reserved
// Author: HV
// Date: June 2023
// File: RFMUXCalNoise.h
// Description: RFMUX DCV source file

#pragma once

#include "RFMUXBase.h"
#include "RFMUXCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          // for svRow2Column
#include "rfmux_cal_object.h"


StringS1D plotLables;


//For Noise Receive
FloatS2D plotArrayCold;
FloatS2D plotArrayHot;
FloatS2D plotArrayRxYCal;
FloatS2D plotArrayNFsys;
FloatS2D plotArrayGBW;
RFMUXBase::plotStruct structRxNoiseCold;
RFMUXBase::plotStruct structRxNoiseHot;
RFMUXBase::plotStruct structRxYcal;
RFMUXBase::plotStruct structNFSys;
RFMUXBase::plotStruct structGBW;

//For Noise Source
FloatS2D plotArraySrcCold;
FloatS2D plotArraySrcHot;
FloatS2D plotArraySrcEnr;
FloatS2D plotArraySrcPortDSA;
RFMUXBase::plotStruct structSrcCold;
RFMUXBase::plotStruct structSrcHot;
RFMUXBase::plotStruct structSrcENR;
RFMUXBase::plotStruct structPortDSA;


class RFMUXCalNoise : public RFMUXBase
{
public:
   RFCalPortFreqList PortFreqStructList;
   RFCalPortFreqList::iterator  PortFrequencyListIterator;

   BoolS       DlogBool;
   BoolS       bPlotData;
   BoolS       bRunReceiveCal;
   BoolS       bRunSourceCal;
   IntS        selectedPort;
   BoolS NOISE_CAL_PLOT;
   BoolS NOISE_CAL_RECEIVE;
   BoolS NOISE_CAL_SOURCE;


   void InitParams();                // Used to initialize Task data
   void TaskSetup();                 // Hardware setup
   void DCVTaskExecute();            // Used to execute a Task
   void TaskCleanup(bool is_reset); // Cleanup hardware setup
   void UpdateCharParams();         // Used to update Char parameters

   void CalNoiseRecieve();         //Get The reciever NFsys
   void CalNoiseSource();          //Get The Source ENR

   FloatS1D GetLoadBoardENRs(PinM msrPin, FloatS1D freqArray);
   FloatS1D GetLoadBoardLoss(PinM srcPin,PinM  msrPin,FloatS1D freqArray);
   FloatS1D GetReceiveFSys(PinM msrPin, FloatS1D freqArray, int LOIndex, int noiseMode);
   FloatS GetDutDsaCalFactors(PinM srcPin,FloatS freq, FloatS dsaValue);
   int MapPMEportToRDrefPort(int PMEport);

   void InitalizeMsrPlotData(FloatS1D freqArray);     //initalize the plotting Data
   void InitalizeSrcPlotData(FloatS1D freqArray);     //initalize the plotting Data

   FloatS1D freqArray;

};



