// Date: July 17,2014
// File: HMMVrfHarmIFF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMVrfHarmIFF : public HMMBase
{
    // Task properties
    RFCalPortFreqList* pCalList; 

    // Characterization Parameters
    IntS SelectedPort;             
    IntS SelectedFilter;                         
    IntS SelectedConverter;         
    IntS SelectedIFFreqNum; 
    IntS SelectedFreqIncrement;         
    BoolS EnableDigFreq;             
    BoolS EnableDetFreq;             
    BoolS EnablePlotDigFreq;         
    BoolS EnablePlotDetFreq;         
    FloatS DebugIFFreq;              
    FloatS MsrLevel1BelowMax;        
    FloatS MsrLevel2BelowMax;        

    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
     
        void GetDlogComment(UTL::StringS& dlogComment,          // returned Description
                        const UTL::StringS& description,    // Describe the test
                        const RFHmmIFFilterS& filter,
                        const UnsignedS& digOption,
                        const UnsignedS& converterOption,
                        const int fIndex,
                        const FloatS ifFreq
                        );

};
