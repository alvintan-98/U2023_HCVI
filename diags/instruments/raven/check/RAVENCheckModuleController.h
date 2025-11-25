// Copyright (C) LTX-Credence Corporation 2010
//               All Rights Reserved
// Author: Dennis Lia, David Goddard
// Date: Aug 16, 2016
// File: RAVENCheckModuleController.h
// Description: RAVEN DCV source file
//


#pragma once

#include "RAVENBase.h"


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


class RAVENCheckModuleController : public RAVENBase
{
    void InitParams();               // Used to initialize Task data

    void TaskSetup();                // Hardware setup

    void DCVTaskExecute();   // Used to execute a Task

    void TaskCleanup(bool is_reset); // Cleanup hardware setup

    void UpdateCharParams();         // Used to update Char parameters

    void GetCharParameters();           // Encapsulates getting all of the Characterization Parameters used in this task

    // Module Controller tests
    void CheckModuleController();              

    bool HasUserRequestedReset();

private:

    // Charactarization variables
    BoolS       ModuleControllerEnableAllTests;
    BoolS       ModuleControllerEnableSCBBusTest;
    BoolS       ModuleControllerEnableSerialBusTest;
    UnsignedS   ModuleControllerSerialBusTestNumCycles;

}; 


