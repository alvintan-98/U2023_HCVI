// Date: July 17,2014
// File: HMMCalHarmIFF.h
// Description: HMM DCV source file
// 

#pragma once

#include "HMMBase.h"
#include <math.h>       /* floor */
#include "GNUplotSV.h" 


class HMMCalHarmIFF : public HMMBase
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters

    RFCalPortFreqList* pCalList; 
    RFCalPortFreqList::iterator calListIter;

    FloatS1D GetIFFFrequencyList(FloatS fStep,FloatS fNom);
    void PlotTimeDomain(FloatM1D timeDomainData,StringS plotTitle);
    void PlotFrequencyDomain();

    PinM pinHmmMeasure;
    IntS numSamples;
    FloatS sampleFrequency;
    StringS dLogString;

    //TaskParameters
    IntS selectedPort;
    IntS selectedFilter;
    FloatS selectedDSAValue;
    IntS numberOfTestFrequencies;
    BoolS bEnableDetectorCal;
    BoolS bPlotCalData;
    BoolS bPlotFrequencyDoamin;
    BoolS bPlotTimeDoamin;
    FloatS plotFrequencyValue;
};
