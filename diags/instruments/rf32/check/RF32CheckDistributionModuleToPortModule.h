// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: May 10, 2010
// File: RF32CheckDistributionModuleToPortModule.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKDISTRIBUTIONMODULETOPORTMODULE_H
#define RF32CHECKDISTRIBUTIONMODULETOPORTMODULE_H

#include "RF32Base.h"



class RF32CheckDistributionModuleToPortModule : public RF32Base
{
    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();   // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
     
};

#endif

