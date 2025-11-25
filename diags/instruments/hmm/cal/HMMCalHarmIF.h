// Date: July 17,2014
// File: HMMCalHarmIF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"
#include "GNUplotSV.h" 


class HMMCalHarmIF : public HMMBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters

    RFCalPortFreqList* pCalList; 
    RFCalPortFreqList::iterator calListIter;

    IntS selectedPort;
    IntS selectedFilter;
    BoolS bPlotCalData;
    BoolS bPlotFrequencyDomain;
    FloatS selectedDSAValue;

    void CharacterizeGenerator();
};
