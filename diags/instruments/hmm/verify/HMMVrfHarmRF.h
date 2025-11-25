// Date: July 17,2014
// File: HMMVrfHarmRF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMVrfHarmRF : public HMMBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
  
    // Task Specific
    void GetDlogComment( UTL::StringS &dlogComment,          // returned with Description, discriminator, and frequency in the string
                         const UTL::StringS &description,    // Describe the test
                         const UTL::FloatS &freq,            // frequency Hz
                         const UTL::IntS &levelNum,          // level number
                         const UTL::FloatS &msrlevel
                       );

    // Characterization Parameters
    BoolS EnableDig;                
    BoolS EnablePlotDig;           
    BoolS EnableDet;                
    BoolS EnablePlotDet;            
    IntS SelectedPort;              
    IntS SelectedLevel;             
    IntS SelectedDiscriminator;     		                                   
    FloatS SelectedFreq;            
    IntS NumDebugFreqs;             
    BoolS UseDebugFreq;             
    FloatS DebugFreq; 
    FloatS MsrLevelBelowMax;
	BoolS Run_In_High_SNR_Mode; 
    
    // Task properties
    RFCalPortFreqList* pCalList;      // assigned from cal object                 
};
