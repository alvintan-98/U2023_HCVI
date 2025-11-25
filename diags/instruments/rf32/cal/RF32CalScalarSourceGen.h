// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: MK
// Date: Oct 31, 2024
// File: RF32CalScalarSourceGen.h
// Description: RF32 DCV source file


#include "RF32Base.h"
#include "system/diag/SYSTEMDiag.h"


class RF32CalScalarSourceGen : public RF32Base
{
    void InitParams();                  // Used to initialize Task data
   
    void TaskSetup();                   // Hardware setup
   
    void DCVTaskExecute();              // Used to execute a Task
   
    void TaskCleanup(bool is_reset);    // Cleanup hardware setup
    
    void UpdateCharParams();            // Used to update Char parameters
   
    private:
        IntS    SelectedRFGenerator;
        FloatS  DebugFreq;
        FloatS  StartLevel;
        FloatS  StopLevel;
        FloatS  LevelStep;
      
        void GetCharParams();            // Used to update Char parameters

};
