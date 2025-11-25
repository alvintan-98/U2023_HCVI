// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckAwgToGenerator.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKAWGTOGENERATOR_H
#define RF32CHECKAWGTOGENERATOR_H

#include "RF32Base.h"



class RF32CheckAwgToGenerator : public RF32Base
{
    void InitParams();                  // Used to initialize Task data
    
    void TaskSetup();                   // Hardware setup
    
    void DCVTaskExecute();              // Used to execute a Task
    
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
     
    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    void UpdateCharParams();            // Used to update Char parameters

    void DigitizeAndMeasurePower(PinM rfPin, FloatS level, FloatS frequency, double modulationFreq, double& centerFreqPower, double& lowerSideBandFreqPower, double& upperSideBandFreqPower);

    void StartSineWaveModulation(const StringS& Wave, PinM rfPin, FloatM rate, FloatM max_voltage, FloatM frequency, FloatM phase, const RFModulationModeS mode);

    int CalculateBin(int    NumSamples, // (in)    number of samples
                     double Fs,         // (in)    sampling frequency (in kHz)
                     double *Ftone);    // (inout) desired tone frequency (in kHz)


    void PlotTimeAndFrequencyDomain(StringS SeriesName, StringS pinNameS);    // Plot time and frequency domain

private:
    FloatM1D    TimeDataM1D;
    FloatS1D    TimeDataS1D;
    FloatM1D    FreqDataM1D;
    FloatS1D    FreqDataS1D;
    double      DigSampleRate;
    BoolS       IsTesterSimulated;
    BoolS       IsSysCoax;
    BoolS       DlogBool;
    BoolS       EnablePlot;
    BoolS       EnablePlotSave;
    FloatS      GeneratorLevel;
    FloatS      ModulationFreq;
    FloatS      QuadraturePhaseAdj;
    RFGeneratorM1D  GeneratorID;
    BoolS       IsDigitizerSettled;
    BoolS       IsAwgSettled;

     
};

#endif

