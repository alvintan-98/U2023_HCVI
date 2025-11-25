// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: REDDRAGONVerifyModulationAwg.h
// Description: REDDRAGON DCV source file
// 


#pragma once

#include "REDDRAGONBase.h"

#include "UnisonDlog.h"

#include <UDIAGS_ControlLayer.h>

#include "REDDRAGONVerifyTestIDRegistry.h"      // for localRegistry[]


class REDDRAGONVerifyModulationAwg : public REDDRAGONBase
{
    IntS SelectedGenOpt;
    IntS SelectedAWGFilter;
    IntS SelectedFreq;
    
    FloatS prevoiusFreq;

    RFCalPortFreqList* pCalList;      // assigned from cal object GetPortList method

    FloatS IFVerFreq;

    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();        // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters

    void REDDRAGON_AwgVerify();

    void plotData(FloatM1D freqArray, FloatS digSampleRate,  StringS  plotName);   

    void NormalizeToRss(FloatS1D& I_Array, FloatS1D& Q_Array);

    void GetSampleParameters(FloatS tone,structCalParameters& calParameters);

    void GetTemps();

    FloatS1D  REDDRAGON_AWGTest(PinM srcPin, PinM msrPin, FloatS RfFreq, structCalParameters calParameters);
    
};



