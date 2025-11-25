/*************************************************************************\
* (c) Copyright 2002-2016, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

/** @file 
    @brief Driver message definitions
    @ingroup Drivers */

#include "dev/UTLDriverCommon.h"
#include "cosmlib/numeric/AutoValues.h"

/// Driver message data structure for use with UTL_DRIVER_MANAGER::BroadcastMessage.
class UTL_DRIVER_MESSAGE
{
    /// Unique message ID
    UTL_DRIVER_MESSAGE_ID ID;

public:
    /// Constructor
    UTL_DRIVER_MESSAGE(UTL_DRIVER_MESSAGE_ID id): ID(id) {}
  
    // Destructor
    virtual ~UTL_DRIVER_MESSAGE() {}
  
    /// Obtain the ID
    UTL_DRIVER_MESSAGE_ID GetID() const
    {return ID;}

    /// Send the message
    void Send(); 
};

/// Virtual test wait message - will simulate for the specified duration 
class UTL_DRIVER_MESSAGE_VT_WAIT: public UTL_DRIVER_MESSAGE
{
public:
    /// Wait time in nanoseconds
    LTXC::Cosmos::ulong64 TimeNanoseconds;

    /// Constructor
    UTL_DRIVER_MESSAGE_VT_WAIT(LTXC::Cosmos::ulong64 time_ns): 
        UTL_DRIVER_MESSAGE(UTL_DRIVER_MESSAGE_VT_WAIT_ID),
        TimeNanoseconds(time_ns) {}
};

///  
class UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS: public UTL_DRIVER_MESSAGE
{
public:
    /// 
//+     UTL::StringS syncref;
//+     mutable UTL::PinM TriggerPin;
//+     mutable UTL::DigitalTriggerModeS TriggerMode;
    
    const char* syncref;
    const char* TriggerPin;
    mutable int TriggerMode;

    /// Constructor
    UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS(): 
        UTL_DRIVER_MESSAGE(UTL_DRIVER_MESSAGE_DIGITAL_SYNCREF_STATUS_ID){}
};

