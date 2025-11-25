/*
 * @file RFMUXVerifySourceMeasureDSA.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Hussain Vali Uddin        08/10/2023           Created.
 *
 */
#pragma once

#include "../RFMUXBase.h"

class RFMUXVerifySourceMeasureDSA : public RFMUXBase
{

public:

    StringS1D plotLables;
    FloatS2D plotArraySourceError;
    FloatS2D plotArrayMeasureError;
    RFMUXBase::plotStruct structSourceError;
    RFMUXBase::plotStruct structMeasureError;
    
    FloatS2D plotArraySourceError1;
    FloatS2D plotArrayMeasureError1;
    RFMUXBase::plotStruct structSourceError1;
    RFMUXBase::plotStruct structMeasureError1;

    FloatM1D dsasArr;

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();           // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char
    void buildFreqList(std::vector<double> &freqList, const TestFreqPortStructure &calStruct);
    void VerifySourceUserDsa();              //Verify User DSA with source pin
    void VerifyMeasureUserDsa();              //Verify User DSA with measure pin  
    static BoolM1D CheckForOverrange(const PinML &msrPins);  
   
private:
    // Characterization Parameter Variable Declarations
    IntS SelectedSourceMode;
    IntS SelectedPerformanceMode;
    FloatS FreqStart;        
    FloatS FreqStop;        
    FloatS FreqStep;
    BoolS UsePowerSensor;
    BoolS MeasureDSAVerify;
    BoolS SourceDSAVerify;
    BoolS PlotData;
    BoolS RunParallelVrf;
    FloatS Resband;        
    FloatS UTPAvg;        
    FloatS srcVrfLevel;
    FloatS msrVrfLevel;
    FloatS LimitScale;
    FloatS1D DSAS1D;
    int numDSACodes;
};
