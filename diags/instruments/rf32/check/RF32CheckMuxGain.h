//#pragma once

#ifndef RF32CHECKMUXGAIN_H
#define RF32CHECKMUXGAIN_H

#include "RF32Base.h"

class RF32CheckMuxGain : public RF32Base
{
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();
    void InitParams();
    
    void CheckDSA();

};

#endif