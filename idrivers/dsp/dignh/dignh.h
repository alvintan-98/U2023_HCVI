#pragma once
/*************************************************************************\
* (c) Copyright 2013-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/********************************************
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/
#include "UTLDriver.h"

// DEFINEs
#define DIGNH_VERSION          	BUILD_ID

//--------------------------------------------------------------------------------------------------------------------------
// class DIGHSB_DRIVER 
//--------------------------------------------------------------------------------------------------------------------------
class DIGNH_DRIVER : public UTL_DRIVER
{
private:
	void InitializeAllBoards();
	void InitializeCache();
	
public:

    int HWTypeDIGNH;;       // Original hardware type prior to baselines
  //bobint HWTypeDIGHSB_BL2;   // Baseline 2 hardware type
  //bob  int HWTypeDIGHSB_BL3;   // Baseline 3 hardware type

    // Constructor
    DIGNH_DRIVER();

    // Destructor
    ~DIGNH_DRIVER();

    // Creates and registers resources and properties
//    void Initialize (UTL_DRIVER_MODE driver_mode, bool notSlotChannelName = false );
    void Initialize (UTL_DRIVER_MODE driver_mode);

    // Handles system events
    void ProcessEvent (UTL_DRIVER_EVENT driver_event);

    // Initialize property cache
    void InitializeEntirePropertyCache();

	// Informs driver manager if there are any DIGHSB boards (if so, keeps driver loaded)
	void SetBoardIDs(std::vector<UTL_BOARD_ENTRY>& crate_board_info, bool& OkayToUnload);

    private:
    UTL_RESOURCE_BOARD_INFO digBoardInfo;

};
