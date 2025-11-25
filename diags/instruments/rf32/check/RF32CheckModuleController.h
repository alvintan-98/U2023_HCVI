// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: May 10, 2010
// File: RF32CheckModuleController.h
// Description: RF32 DCV source file
// 


#ifndef RF32CHECKMODULECONTROLLER_H
#define RF32CHECKMODULECONTROLLER_H

#include "RF32Base.h"


//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ENUMS
//---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// serial bus tests
enum RFD_SERIAL_BUS_TEST
{
    RFD_SERIAL_BUS_TEST_DATA_BOUNDARY,
    RFD_SERIAL_BUS_TEST_DATA_CROSS_COUPLE,
    RFD_SERIAL_BUS_TEST_NUM,
};

class RF32CheckModuleController : public RF32Base
{
    void InitParams();               // Used to initialize Task data
    
    void TaskSetup();                // Hardware setup
    
    void DCVTaskExecute();          // Used to execute a Task
    
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
     
    void UpdateCharParams();         // Used to update Char parameters
     
    void GetCharParameters();		    // Encapsulates getting all of the Characterization Parameters used in this task

    // Module Controller tests
    void CheckFPGA();               // Check FPGA Test registers

    void CheckMonitors();           // Check the MSB module monitors

    //Relay counter
    void CheckRelayCount();        //Check the relay switch Count
    void ResetRelayCount();        //Reset a relay count

    bool HasUserRequestedReset();


private:
    int         BrickNum;
    int         PortModuleNum;

    // Charactarization variables
    BoolS       ModuleControllerEnableAllTests;
    BoolS       ModuleControllerEnableSCBBusTest;
    BoolS       ModuleControllerEnableSerialBusTest;
    BoolS       ModuleControllerEnableMonitorsTest;
    UnsignedS   ModuleControllerSerialBusTestNumCycles;
    BoolS       ModuleControllerEnableRelayReset;
    BoolS       ModuleControllerEnableRelayCount;
};

#endif

