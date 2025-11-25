// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia
// Date: Aug 16, 2016
// File: RAVENCheckMuxToPortModule.h
// Description: RAVEN DCV source file
// 


#pragma once

#include "RAVENBase.h"



class RAVENCheckMuxToPortModule : public RAVENBase
{
    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();   // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
     
};


