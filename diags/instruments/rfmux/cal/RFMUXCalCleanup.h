// Copyright (C) COHU 2023
//               All Rights Reserved
// Author: MK
// Date: Mar 22, 2023
// File: RFMUXCalCleanup.h
// Description: RFMUX DCV header file
//

#pragma once

#include "../RFMUXBase.h"


class RFMUXCalCleanup : public RFMUXBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();        // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters
};
