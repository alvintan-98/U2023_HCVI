#pragma once
/*************************************************************************\
* (c) Copyright 2013-2014 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// nh_clock.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "UTLDriver.h"
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// DEFINITIONS
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#define NH_CLOCK_VERSION      BUILD_ID

//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// class NH_CLOCK_DRIVER 
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
class NH_CLOCK_DRIVER : public UTL_DRIVER
{
  public:

    // hardware type
    int HWTypeNHCLK;

    // constructor creates single object 
    NH_CLOCK_DRIVER();

    // create and register resource and properties
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // handle each event accordingly
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // initialize properties cache
    void InitializeEntirePropertyCache ();

   // Informs driver manager if there are any NH boards (if so, keeps driver loaded)
 	void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
};
