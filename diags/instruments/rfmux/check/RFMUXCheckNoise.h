// Copyright (C) COHU 2023
// All Rights Reserved
// Author: MC
// Date: June 14, 2023
// File: RFMUXCheckNoise.h
// Description: RFMUX DCV source file

#pragma once
#include "RFMUXBase.h"
#include "UnisonDlog.h"
#include <UDIAGS_ControlLayer.h>

class RFMUXCheckNoise : public RFMUXBase
{
    PinML srcAllPinList;
    PinML msrAllPinList;

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void CheckNoise();
    void GetCharParameters();
    FloatS GetLoadBoardENR(PinM msrPin, FloatS freq);
    void PlotFFT_TimeDomain(PinM msrPin, RFNOISEModeS noiseMode, RFLOModeS loMode, FloatS freq);

}; 
