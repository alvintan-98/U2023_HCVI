// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCheckAwgToGenerator.h
// Description: RAVEN DCV source file
//


#pragma once

#include "RAVENBase.h"



class RAVENCheckMonitors : public RAVENBase
{
    void InitParams();                  // Used to initialize Task data

    void TaskSetup();                   // Hardware setup

    void DCVTaskExecute();              // Used to execute a Task

    void TaskCleanup(bool is_reset);    // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters
    
    void GetCharParameters();           // Encapsulates getting all of the Characterization Parameters used in this task

    void GetTaskParameters();

    void PortModule_CalibratePA();
          
    void ModuleController_CheckMonitors(); 
    void MuxModule_CheckMonitors();  
    void PortModule_CheckMonitors();   

private:
    BoolS       EnableModuleControllerMonitorsCheck;
    BoolS       EnableMuxMonitorsCheck;
    BoolS       EnablePortMonitorsCheck;
    BoolS       EnablePortModuleCalibratePA;

}; 


