// Date: July 17,2014
// File: HMMVrfFundRF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMVrfFundRF : public HMMBase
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
                         const UTL::IntS &discr,             // Discriminator index
                         const UTL::IntS &levelNum,          // level number
                         const UTL::FloatS &msrlevel
                       );

    int GetScaMsrFreqIndex(FloatS freqS);

    // Characterization Parameters
    BoolS EnableDig;                
    BoolS EnablePlotDig;           
    BoolS EnableDet;                
    BoolS EnablePlotDet;            
    IntS SelectedPort;              
    IntS SelectedLevel;             
    IntS SelectedDiscriminator;     
	BoolS Enable_HIGH_SNR;			                                   
    FloatS SelectedFreq;            
    IntS NumDebugFreqs;             
    BoolS UseDebugFreq;             
    FloatS DebugFreq; 
    FloatS DebugFreqStep;
    IntS DebugFreqLoops;
    
    // Task properties
    RFCalPortFreqList* pCalList;      // assigned from cal object    
};
