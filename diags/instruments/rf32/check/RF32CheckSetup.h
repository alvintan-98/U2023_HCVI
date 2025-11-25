// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckSetup.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKSETUP_H
#define RF32CHECKSETUP_H

#include "RF32Base.h"
#include "system/diag/SYSTEMDiag.h"



class RF32CheckSetup : public RF32Base
{
    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();   // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
     
};

#endif

