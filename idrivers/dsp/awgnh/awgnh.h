#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk AWG Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "UTLDriver.h"

//--------------------------------------------------------------------------------------------------------------------------
// class AWGNH_DRIVER 
//--------------------------------------------------------------------------------------------------------------------------
class AWGNH_DRIVER : public UTL_DRIVER
{
  public:
    int HWTypeAWGNH;       // Original hardware type prior to baselines

    // Constructor
    AWGNH_DRIVER();

    // Destructor
    ~AWGNH_DRIVER();

    // Creates and registers resources and properties
//    void Initialize (UTL_DRIVER_MODE driver_mode, bool notSlotChannelName = false );
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // Initialize all awghsb boards
    void InitializeAllBoards();

    // Handles system events
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // Initialize property cache
    void InitializeEntirePropertyCache();

    // Informs driver manager if there are any AWGHSB boards (if so, keeps driver loaded)
    void SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload);
    
  private:
    UTL_RESOURCE_BOARD_INFO awgBoardInfo;

};
