
/*
 * @file RFMUXVerifyScalarSource.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Venkat Kandasamy          04/27/2023           Created.
 *@author Hussain Valiuddin         05/14/2024           Turned Obsolete. Done in Scalar verify
 *
 */
#pragma once

#include "../RFMUXBase.h"
#include "common/RFMUXSourceAlgs.h"


class RFMUXVerifyScalarSource : public RFMUXBase
{
public:
    RFMUXVerifyScalarSource();

private:

    // Characterization Parameter Variable Declarations
    IntS SelectedRFMUXpath;
    IntS SelectedPerformanceMode;
    FloatS SelectedFreq;
    FloatS FreqStart;        
    FloatS FreqStop;        
    FloatS FreqStep;
    FloatS LevelStart;
    FloatS LevelStop;
    FloatS LevelStep;
    BoolS DatalogTemperature;
    
    std::vector<std::vector<double>> LevelTable;
    const int NUM_FREQ = 9;
    const double UNSUPPORTED_LEVEL = -200;
   
    const int LEVEL_BAND_3 = 3;
    const int LEVEL_BAND_4 = 4;
    const int LEVEL_BAND_6 = 6;
    const int LEVEL_BAND_7 = 7;    
    int NUM_LEVELS;
       
    BoolS dlogTemp;         
    BoolS EnablePlot;
    BoolS RunSource;
    BoolS RunSourceSplit;
    BoolS MaxDSAs;
    BoolS ExtendedSplitVerify;
    IntS Selected_SrcLvlMode;
    FloatS SplitPortsLevelDiff;
    
    StringS1D plotLables;
    FloatS2D plotArrayMeasureError;
    RFMUXBase::plotStruct structMeasureError;

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();        // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    
    void RunSourceVerify();
    void RunSourceSplitVerify();
	std::vector<double> GetInputSourceLevels(double freq, bool isSNR, bool splitMode = false);
	void SetSourceLevels(int portNum, double freq, bool isSNR, bool splitMode, RFMUXSourceAlgs& _sourceAlgs, Plottable::LevelList& _levelList);
	void GenerateSourceLevelTable();
	void EnablePlots(PinML& srcPins, PinML& msrPins, std::vector<double>& freqList, Plottable::LevelList& _levelList, bool splitMode,  RFMUXSourceAlgs& sourceCalObject);	
};
