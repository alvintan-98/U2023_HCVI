// Copyright (C) COHU 2010
// All Rights Reserved
// Author: Michael Collins
// Date: Nov 2019
// File: REDDRAGONCalScalarMeasureIFFreq.h
// Description: REDDRAGON DCV source file


#pragma once

#include "REDDRAGONBase.h"
#include "REDDRAGONCalTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          // for svRow2Column
#include "reddragon_cal_object.h"



StringS1D plotLables;




//For Noise Receive
FloatS2D plotArrayCold;
FloatS2D plotArrayHot;
FloatS2D plotArrayRxYCal;
FloatS2D plotArrayNFsys;
FloatS2D plotArrayGBW;
REDDRAGONBase::plotStruct structRxNoiseCold;
REDDRAGONBase::plotStruct structRxNoiseHot;
REDDRAGONBase::plotStruct structRxYcal;
REDDRAGONBase::plotStruct structNFSys;
REDDRAGONBase::plotStruct structGBW;

//For Noise Source
FloatS2D plotArraySrcCold;
FloatS2D plotArraySrcHot;
FloatS2D plotArraySrcEnr;
FloatS2D plotArraySrcPortDSA;
REDDRAGONBase::plotStruct structSrcCold;
REDDRAGONBase::plotStruct structSrcHot;
REDDRAGONBase::plotStruct structSrcENR;
REDDRAGONBase::plotStruct structPortDSA;








class REDDRAGONCalNoise : public REDDRAGONBase
{
public:
   RFCalPortFreqList PortFreqStructList;
   RFCalPortFreqList::iterator  PortFrequencyListIterator;

   BoolS       DlogBool;
   BoolS       bPlotData;
   BoolS       bRunReceiveCal;
   BoolS       bRunSourceCal;
   IntS        selectedPort;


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

   void InitalizeMsrPlotData(FloatS1D freqArray);     //initalize the plotting Data
   void InitalizeSrcPlotData(FloatS1D freqArray);     //initalize the plotting Data

   FloatS1D freqArray;

};



