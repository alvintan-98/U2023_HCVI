// Copyright (C) LTX-Credence Corporation 2023
//               All Rights Reserved
// Author: Xucheng You
// Date: May 22, 2023
// File: RFMUXVerifyScalarMeasureHarmonic.h
// Description: RFMUX DCV source file


#pragma once

#include "RFMUXBase.h"



class RFMUXVerifyScalarMeasureHarmonic : public RFMUXBase
{
    void GetCharParameters();        // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();        // Encapsulates getting all of the Task Parameters used in this task

    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();          // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void AddCharParameters();
    
};