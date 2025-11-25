// Date: July 17,2014
// File: HMMVrfHarmIF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"


class HMMVrfHarmIF : public HMMBase
{
    // Task properties
    RFCalPortFreqList* pCalList; 

    // Characterization Parameters
    BoolS EnablePathError;       
    BoolS EnableDigError;        
    BoolS EnableDetError;        
    BoolS EnablePlotPathError;   
    BoolS EnablePlotDigError;    
    BoolS EnablePlotDetError;    
    IntS SelectedPort;         
    IntS SelectedFilter;         
    IntS SelectedLevelNum;       
    FloatS MsrLevel1BelowMax;    
    FloatS MsrLevel2BelowMax;    

    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
     
    void GetDlogComment( 	UTL::StringS &dlogComment,          // returned Description
                            const UTL::StringS &description,    // Describe the test   
                            const RFHmmIFFilterS& filter,
                            const UnsignedS& converterOption,		
                            const UTL::FloatS &msrlevel         // msrlevel in dBm 
                       );

};
