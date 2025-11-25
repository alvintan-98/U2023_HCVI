// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckIFToDigitizer.h
// Description: RAVEN DCV source file
//


#pragma once

#include "RAVENBase.h"

#undef MSB_BIT
#define MSB_BIT(bit)                        (1 << bit)


class RAVENCheckIFToDigitizer : public RAVENBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters


    // Support methods
    bool GetDigitizerInfoString(PinM rfPin, StringS& digInfoString);

    bool DigitizeAndMeasurePower(PinM rfPin, UnsignedS digitizerOption, FloatS level, FloatS frequency, bool useHighLOOffset, double& power);

    void FlipIFMatrixInputSwitch(unsigned int outputSwitchNum);

    void FlipIFMatrixOutputSwitch(unsigned int outputSwitchNum);

    void FlipIFMatrixOutputGainSwitch(unsigned short output);

    void FlipIFMatrixOutputGainRelay(unsigned short output, bool gain);
    int CalculateBin(int    NumSamples, // (in)    number of samples
                     double Fs,         // (in)    sampling frequency (in kHz)
                     double *Ftone);    // (inout) desired tone frequency (in kHz)

private:
    int         BrickNum;
    int         PortModuleNum;
    FloatM1D    TimeDataM1D;
    FloatM1D    FreqDataM1D;
    double      SampleRate;
    BoolS       IsSysCoax;
    BoolS       DlogBool;
    BoolS       IsDigitizerSettled;

}; 



