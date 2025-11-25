#pragma once

#include "REDDRAGONBase.h"

class REDDRAGONCheckVaunix : public REDDRAGONBase
{
    RF_AUTOCAL_TYPE AutoCalLBType;
    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();   // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters
    void GetCharParameters();

};

