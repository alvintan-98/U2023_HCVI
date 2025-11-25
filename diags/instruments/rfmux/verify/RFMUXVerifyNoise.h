// Copyright (C) COHU 2010
// All Rights Reserved
// Author: Hussain Vali Uddin
// Date: Aug 2023
// File: RFMUXVerifyNoise.h
// Description: RFMUX DCV source file


#pragma once

#include "RFMUXBase.h"
#include "RFMUXVerifyTestIDRegistry.h"      // for localRegistry[]
#include "GNUplotSV.h"                  // for GNUPlotSV
#include "DiagCommonSupport.h"          // for svRow2Column
#include "rfmux_cal_object.h"


StringS1D plotVerLables;
FloatS2D plotArrayRxCold;
FloatS2D plotArrayRxHot;
FloatS2D plotArrayYCal;
FloatS2D plotArrayNFsysdB;
FloatS2D plotArrayNFsysdBError;

RFMUXBase::plotStruct structNoiseCold;
RFMUXBase::plotStruct structNoiseHot;
RFMUXBase::plotStruct structYcal;
RFMUXBase::plotStruct structNFSysdB;
RFMUXBase::plotStruct structNFSysdBError;

class RFMUXVerifyNoise : public RFMUXBase
{
public:
   RFCalPortFreqList PortFreqStructList;
   RFCalPortFreqList::iterator  PortFrequencyListIterator;

   BoolS       DlogBool;
   BoolS       bPlotData;


   void InitParams();                // Used to initialize Task data
   void TaskSetup();                 // Hardware setup
   void DCVTaskExecute();            // Used to execute a Task
   void TaskCleanup(bool is_reset); // Cleanup hardware setup
   void UpdateCharParams();         // Used to update Char parameters

   void VerifyNoise();              //Verify Noise


   FloatS1D GetSrcENR(FloatS1D freqArray, PinM srcPin);
   FloatS1D GetLoadBoardLoss(FloatS1D freqArray,PinM srcPin, PinM msrPin);
   FloatS1D GetReceiveFSys(FloatS1D freqArray,PinM msrPin, int LOSide, int noiseMode);

   void InitalizeMsrPlotData(FloatS1D freqArray);     //initalize the plotting Data
   void InitalizeSrcPlotData(FloatS1D freqArray);     //initalize the plotting Data

   FloatS1D freqArray;

};
