// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: REDDRAGONCheckAwgToGenerator.h
// Description: REDDRAGON DCV source file
//


#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONCheckAwgksToGenerator : public REDDRAGONBase
{
    void InitParams();                  // Used to initialize Task data

    void TaskSetup();                   // Hardware setup

    void DCVTaskExecute();              // Used to execute a Task

    void TaskCleanup(bool is_reset);    // Cleanup hardware setup

    void GetCharParameters();           // Encapsulates getting all of the Characterization Parameters used in this task

    void UpdateCharParams();            // Used to update Char parameters

    void DigitizeAndMeasurePower(PinM rfPin, FloatS level, FloatS frequency, double modulationFreq, double& centerFreqPower, double& lowerSideBandFreqPower, double& upperSideBandFreqPower);

    void StartSineWaveModulation(const StringS& Wave, PinM rfPin, FloatM rate, FloatM max_voltage, FloatM frequency, FloatM phase, const RFModulationModeS mode);

    void PlotTimeAndFrequencyDomain(StringS SeriesName, FloatS level, FloatS frequency, FloatS ModulationFreq, StringS pinNameS);    // Plot time and frequency domain

    void GetAwgksValues(double& genLevel);

private:
    FloatM1D    TimeDataM1D;
    FloatS1D    TimeDataS1D;
    FloatM1D    FreqDataM1D;
    FloatS1D    FreqDataS1D;
    FloatS      DigSampleRate;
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

