/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

#include "dev/UTLProperty.h" // for Property types

// DeviceSetup driver enum(s), struct(s), function(s) for resolver/executive
enum class UTL_DeviceSetupTaskEnum
{
    // Levels task
    Vil,                   // Sets the driver low  level.
    Vih,                   // Sets the driver high level.
    Vol,                   // Sets the comparator low  level.
    Voh,                   // Sets the comparator high level.
    Rlv,                   // Sets the resistive load value.
    Vref,                  // Sets the reference voltage value for loads.

    // Modes & States task
    DriveMode,             // Sets the drive   mode  of the channel (e.g., DS_DriveMode:Pattern, DS_DriveMode:Low, ...).
    CompareMode,           // Sets the comapre mode  of the channel (e.g., DS_CompareMode:Pattern, DS_CompareMode:Mask, ...).
    LoadMode,              // Sets the load    mode  of the channel (e.g., DS_LoadMode:Off, DS_LoadMode:VTT, ...).
    DriveState,            // Sets the drive   state of the channel (e.g., DS_DriveState:Low, DS_DriveState:High, ...).

    // Pattern tasks
    KeepAlivePattern,      // Set the active keep-alive pattern to be used with the sub-sequent pattern burst.
    ExecutePattern,        // Run a pattern or a pattern-burst to termination without performing a test.

    // ForceV tasks
    SetVoltage,            // Transitions the state of the VI from its current state to: force voltage mode, connected to the DUT, and gated-on.
    Unused_1,              //
    MaxExpectedVoltage,    // Controls the force voltage range of the instrument.
    MaxAllowedCurrent,     // max current clamp
    MinAllowedCurrent,     // min current clamp

    // ForceI tasks
    SetCurrent,            // Transitions the state of the VI from its current state to: force current mode, connected to the DUT, and gated-on.
    Unused_2,              //
    MaxExpectedCurrent,    // Controls the force current range of the instrument.
    MaxAllowedVoltage,     // max voltage clamp
    MinAllowedVoltage,     // min voltage clamp

    // Connect tasks
    SupplyConnectMode,     // Sets the connection mode of the instrument (e.g., DS_SupplyConnectMode:Local, DS_SupplyConnectMode:Remote, ...).
    RemoveSupply,          // Transition the state of the VI from its current state to a disconnected state.

    // Miscellaneous
    CBit,                  // Load board relay control (e.g., DS_CBit:Open, DS_CBit:Close, ...).
    Delay,                 // Delay statement. Single site expression that resolves to seconds.

    // Pattern tasks
    HaltPattern,           // Halts a running pattern unconditionally.

    // Current levels
    Iol,                   // Sets the drive output current low level.
    Ioh,                   // Sets the drive output current high level.

};

// DeviceSetup driver enum(s), struct(s), function(s) for resolver/executive
enum class UTL_DeviceSetupTaskAction
{
    PREP,      // perform EXEC_PREP stage of DeviceSetup (build   the cache)
    EXECUTE,   // perform EXECUTE   stage of DeviceSetup (execute the cache)
    CLEAR,     // perform DELETE    stage of DeviceSetup (remove  the cache)
    DUMP       // perform DebugDump of the DeviceSetup cache to stdout (for unit testing)
};

struct UTL_DeviceSetupTask
{
    UTL_DeviceSetupTaskEnum TaskEnum;  // Task enumeration value
    UTL::PinML Pins;            // pins parameter for this task
    UTL::BasicVar Value;        // value parameter for this task
    bool RtvFlag;               // this task is runtime variant if true
    uint64_t TransactionCount;  // increments when the task changes, exclusive of RTV changes
    std::string CxtInfo;        // context information detail to use for error reporting
};

struct UTL_DeviceSetupStruct : public UTL_GENERIC_STRUCT {
    UTL_DeviceSetupStruct()
        : UniqueID(0)
        , Action(UTL_DeviceSetupTaskAction::DUMP)
        , GlobalTransactionCount(0)
    { /* Intentionally left blank */ }
    virtual ~UTL_DeviceSetupStruct() { /* Intentionally left blank */ }

    uint64_t UniqueID;                   // a unique identifier for this call
    UTL_DeviceSetupTaskAction Action;       // action to be performed
    std::vector<UTL_DeviceSetupTask> Tasks; // list of tasks to be executed
    uint64_t GlobalTransactionCount;     // increments when any of the tasks changes, exclusive of RTV changes
};
