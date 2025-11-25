// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckCleanup.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKCLEANUP_H
#define RF32CHECKCLEANUP_H

#include "RF32Base.h"



class RF32CheckCleanup : public RF32Base
{
    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();   // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
     
};

#endif

