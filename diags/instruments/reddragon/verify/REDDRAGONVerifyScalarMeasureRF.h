// Copyright (C) LTX-Credence Corporation 2019
//               All Rights Reserved
// Author: Henry Benson
// Date: Sep 19, 2019
// File: REDDRAGONVerifyScalarMeasureRF.h
// Description: REDDRAGON DCV source file
//

#pragma once

#include "REDDRAGONBase.h"


class REDDRAGONVerifyScalarMeasureRF : public REDDRAGONBase
{
    // constexpr functions up front because the class is not scanned before evaluating expressions which use them.
    // Guess these functions aren't simple enough to really be constexpr
    inline constexpr static int Power2Index(double pow_dBm)
    {
        return floor((MaxPowerLimit-pow_dBm)/StepPowerResolution+0.5);
    }
    static double Index2Power(int idx)
    {
        return MaxPowerLimit-idx*StepPowerResolution;
    }
    static constexpr int Freq2Index(double freq_Hz)
    {
        return floor((MaxFreqLimit-freq_Hz)/StepFreqResolution+0.5);
    }

    // Characterization parameters
    IntS SelectedFilterCombo;       // Run test on this one filter combo (0 for all)
    IntS SelectedMode;              // 0 = all, 1 = SCALAR ("normal"), 2 = force REFLECTED coupler
    FloatS SelectedFreqMHz;         // Frequency to plot, if EnablePlotDig is true (0.0 for all)
    FloatS MinFreqMHz;              // Minimum frequency to characterize (if SelectedFreqMHz not set)
    FloatS MaxFreqMHz;              // Maximum frequency to characterize (if SelectedFreqMHz not set)
    FloatS MinPower;                // Minimum Power [dBm] to characterize
    FloatS MaxPower;                // Maximum Power [dBm] to characterize
    FloatS StepPower;               // Power [dB] to step by
    FloatS SelectedRBWkHz;          // Resolution Bandwidth [kHz] (0, 0.1, 0.3, 1, 3, 10, 30, 100; -1 for auto)
    IntS  SelectedAvgs;             // 1 to 1024; 0 for auto
    IntS SelectedFreqRange;         // 0 = All Freq Ranges, 1 = <=MaxSourceFreq, 2 = 6GHz to 8GHz
    BoolS UseExtSourceAbove6GHz;    // Use the Vaunix to cal 6GHz to 8GHz Measure with 12G Gen
    BoolS PowerMeterReference;      // Make power meter measurement, take extra point if necessary
    BoolS EnablePlotDig;            // assigned to Characterization Parameter
    BoolS BreakpointCheckMeter;     // Set "breakpoint" on error to look at RF on ALB power meter
    BoolS BreakpointCheckRF;        // Set "breakpoint" on error to look at RF on ALB debug port
    BoolS BreakpointCheckIF;        // Set "breakpoint" on error to look at IF on test head debug port
    BoolS DoSerialScaMsrRF;         // true= parallel

    // In order for datalog test IDs to have the same value regardless of where the frequency sweep
    // starts or ends, establish fixed grids.
    static constexpr double MaxPowerLimit = 23.0;
//    static constexpr double MinPowerLimit = -120.0;   // If limit < MinPower then "MinPower = xxx" clutters Dataviewer when datalogging Fails only
    static constexpr double MinPowerLimit = -60.0;
    static constexpr double StepPowerResolution = 0.1; //0.25;
    static constexpr double StepPowerHighLimit = 40.0;   // If step is too large then SNR may disap

    static constexpr double MaxFreqLimit = 10.6e9;
    static constexpr double MinFreqLimit = 10e6;
    static constexpr double StepFreqResolution = 1.0;

  public:
    static constexpr int MaxNumPowers = (MaxPowerLimit-MinPowerLimit)/StepPowerResolution + 1;
  private:

    RFCalPortFreqList* pCalList;      // assigned from cal object

    // Datalogging
    void GetDlogComment(StringS &dlogComment,           // returned with specified args in the string
                        const StringS &description,     // Describe the test
                        const RF_MEASURE_MODE rfMode,   // discriminator enum
                        const FloatS &freq,             // frequency Hz
                        const FloatS &level,            // level
                        const FloatS &src,              // src level
                        const FloatS &RBW,              // Resolution Bandwidth
                        const UnsignedS &Avgs,
                        const UnsignedS &fcNum);         // # averages

    void PrintExpandedDlogMessage(double msrLevelS, double srcLevelS,
                                double srcErrorS, double lb_s12MagS,
                                double expDigRdgS, double digRdgS,
                                FloatS desiredLevel, FloatS freqS, double calibratedVaunixLevel, double vaunixCalFactor,
                                FloatS digPointError, FloatS digRdgs1S, FloatS expDeltaRdgS,
                                FloatS lastDigRdgS, FloatS levelDeltaS, FloatS lastSrcLevelS, bool useVaunix);

    // Other utility functions
    void GetUTPAverages(const FloatS& freq, const FloatS& level, const FloatS& nextStep,
                        RF_MEASURE_MODE rfMode, double& resBW, UnsignedS& avgs);

    double GetMinLevel(const FloatS freq, RF_MEASURE_MODE rfMode);

    // Task support
    void GetCharParameters();
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();           // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void ConnectALBExternal(PinM srcPorts, PinM msrPorts, FloatM srcLevelM, FloatM freqM);// Route signal to debug ports for suspicious captures
    void PlotVerifyErrors(ArrayOfFloatS2D ArrayOfVrfMeasErrPlotArrays, std::vector<RF_MEASURE_MODE> rfModes, FloatM1D msrFreqsM1D, int selectedFreqIdx);

};
