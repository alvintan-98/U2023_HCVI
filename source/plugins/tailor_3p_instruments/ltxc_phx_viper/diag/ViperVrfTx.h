// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: Mar 2 2016
// File: ViperVrfTx.h
// Description: ViperVrfTx DCV header file
//

#pragma once

#include "ViperBase.h"
//#include "gpib_N1914.h"


class ViperVrfTx : public ViperBase
{


    struct plotStruct
{
  StringS   name;
  FloatS1D  xDataArray;
  FloatS1D  yDataArray;
  StringS1D dataLables; 
  StringS   xLabel;
  StringS   yLabel;
};   
bool plotEnabled;
    void plotData (plotStruct plotFFT);

RFCalPortFreqList ViperFreqList;
RFCalPortFreqList::iterator  ViperFreqListIterator;
double verifyLevel;


    void InitParams(const utl_IPinML& ipins);           // Used to initialize Task data
   
    void TaskSetup(const utl_IPinML& ipins);            // Hardware setup
   
    LTXC::DCVAPI::DiagStatus Execute(const utl_IPinML& ipins);        // Used to execute a Task
   
    void TaskCleanup(const utl_IPinML& ipins);          // Cleanup hardware setup
        
    void UpdateCharParams(const utl_IPinML& ipins);     // Used to update Char parameters

     
};


