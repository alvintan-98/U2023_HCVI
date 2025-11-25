// Copyright (C) LTX-Credence Corporation 2022
//               All Rights Reserved
// Author: Daniel Crawley
// Date: Jun 29, 2022
// File: REDDRAGONCheckPXISwitch.h
// Description: REDDRAGON DCV source file
//


#pragma once
#include "REDDRAGONBase.h"
 

class REDDRAGONCheckPXISwitch : public REDDRAGONBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void CycleSwitch(PinM srcPin); //Cycle the Switch between legs 
    
//    FloatS getSrcPathNomGain(RFSrcPathS srcPath, FloatS freqS, RFSetupModeS rfToneSetup,  UnsignedS genOptS);
//    
//    FloatS getMsrPathNomGain( RFRcvPathS msrPath, FloatS freqS);
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters
   
private:

    FloatM measureAWGKS(PinM srcPin, PinM msrPin);
    FloatM measureSWG(PinM srcPin, PinM msrPin);
    FloatM getMeasurement(PinM srcPin, PinM msrPin, FloatS bbFreq);
   
    StringS setupName;
    StringS swgSetup, swgWvName;
    StringS awgksSetup, awgksName;
    
    FloatS msrLvl = 0.0;
    FloatS LOOffset = -40e6;
    FloatS DigSampleRate = 819.2e6;
    FloatS numSamples = 8192;
    FloatS digFres = DigSampleRate/ numSamples;
    FloatS RFCarrier;
    FloatS SWGBasebandFreq, AWGKSBasebandFreq;

    FloatM swgBaseline, awgksBaseline;
    
    IntS NumCyclesBetween ;
    IntS TotNumCycles;
    IntS SelectedGenOpt;
    
    BoolS MeasureSWG;
    BoolS MeasureAWGKS;
    
    UnsignedS utpAvgs;

}; 
